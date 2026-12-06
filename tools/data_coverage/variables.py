"""
variables.py - how well typed the game's global variables are, by count and by bytes.

Scope: every file-scope variable the build's C sources (tools/naming_coverage/versions.py) define or declare, read
with the naming tool's statement parser, one record per name: the first C definition wins, else the first extern
declaration (data defined outside C, in a bin, an .s file or the linker). Headers are not read; a variable only a
header declares is used by C but defined elsewhere and is left to the naming figures.

Typing rule, from the declaration's base type (qualifiers dropped):
  typed    a struct, union, enum or typedef that is not a bare integer (Mtx, Vec3f, ALCSeq, Unk800311A0), a float type,
           or any pointer or function pointer
  scalar   one bare integer (`s32 counter;`): a lone integer is a type of its own, so it is counted apart
  raw      an array of bare integers (`u8 D_x[0x40]`, `extern u32 D_y[]`): bytes whose structure is not written down
Bare integers: u8 s8 u16 s16 u32 s32 u64 s64 and the C integer keywords.

Bytes: a variable's size comes from the build's object files when the Pages job has them (tools/symbol_sizes.py, run
by the build workflow), else from the declaration when its base type has a known size and every array dimension is a
literal, else it is unsized. Unsized variables are counted, never guessed: the byte figures cover sized variables only
and the unsized count is reported beside them.
"""

from __future__ import annotations

import re
from pathlib import Path

from tools.naming_coverage import variables as naming_variables
from tools.naming_coverage import versions

INTEGER_SIZES = {
    "u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "u64": 8, "s64": 8,
    "char": 1, "short": 2, "int": 4, "long": 4, "unsigned": 4, "signed": 4,
}
FLOAT_SIZES = {"f32": 4, "f64": 8, "float": 4, "double": 8}
POINTER_SIZE = 4
QUALIFIERS = frozenset({"static", "const", "volatile", "extern", "register", "struct", "union", "enum"})
CLASSES = ("typed", "scalar", "raw")
RE_DIMENSION = re.compile(r"\[([^\]]*)\]")
RE_WORD = re.compile(r"[A-Za-z_]\w*")


def classify(declaration: str, name: str) -> tuple:
    """(class, size from the declaration or None) of one declarator's text, e.g. `static u8 D_x[0x10]`."""
    head = declaration.split("=", 1)[0]
    if "{}" in head:
        head = head.rsplit("}", 1)[1]
    dims = RE_DIMENSION.findall(head)
    flat = RE_DIMENSION.sub(" ", head)
    pointer = "*" in flat or "(" in flat
    words = [w for w in RE_WORD.findall(flat) if w not in QUALIFIERS and w != name]
    base = words[-1] if words else ""
    integer = not pointer and all(w in INTEGER_SIZES for w in words) and bool(words)
    if pointer:
        cls, element = "typed", POINTER_SIZE
    elif integer:
        cls, element = ("raw" if dims else "scalar"), INTEGER_SIZES[base]
    else:
        cls, element = "typed", FLOAT_SIZES.get(base)
    if element is None:
        return cls, None
    count = 1
    for dim in dims:
        try:
            count *= int(dim.strip().rstrip("uUlL") or "x", 0)
        except ValueError:
            return cls, None
    return cls, element * count


def _declarators(statement: str, names: tuple) -> list:
    """The declarator text of each name in a statement, with the shared type prefix kept on every one."""
    pieces = naming_variables._split_top_commas(statement)
    if len(pieces) == 1:
        return [(names[0], statement)] if names else []
    first = pieces[0].split("=", 1)[0]
    prefix = first[:first.rfind(names[0])] if names and names[0] in first else ""
    prefix = re.sub(r"\*+\s*$", "", prefix)
    return [(name, piece if k == 0 else prefix + " " + piece) for k, (name, piece) in enumerate(zip(names, pieces))]


def records(root: Path, version: str = "us") -> list:
    """One {name, file, line, defined, class, size} per variable the build's C files define or declare."""
    chosen: dict = {}
    for path in versions.c_files(Path(root), version):
        text = path.read_text(encoding="utf-8", errors="replace")
        scan = naming_variables._blank_comments_and_literals(text)
        code = naming_variables._blank_preprocessor(versions.version_branches(scan.code, version))
        rel = path.relative_to(root).as_posix()
        for statement in naming_variables._top_level_statements(code):
            kind, names = naming_variables._declared_names(statement.text)
            if not names:
                continue
            for name, declarator in _declarators(statement.text, names):
                if naming_variables.is_section_label(name):
                    continue
                cls, size = classify(declarator, name)
                record = {"name": name, "file": rel, "line": statement.start_line, "defined": kind == "def",
                          "class": cls, "size": size}
                old = chosen.get(name)
                if old is None or (record["defined"] and not old["defined"]):
                    chosen[name] = record
    return list(chosen.values())


def summarise(items: list, sizes: dict | None = None) -> dict:
    """Counts and bytes per class, the unsized count and where sizes came from, over the given records."""
    out = {cls: {"count": 0, "bytes": 0} for cls in CLASSES}
    unsized = 0
    for item in items:
        size = (sizes or {}).get(item["name"]) or item["size"]
        out[item["class"]]["count"] += 1
        if size:
            out[item["class"]]["bytes"] += size
        else:
            unsized += 1
    return {
        "total": len(items),
        **out,
        "unsized": unsized,
        "sizes_from": "build" if sizes else "declarations",
    }


def collect(root: Path, version: str = "us", sizes: dict | None = None) -> dict:
    """The variables block of data.json: every variable, and the C-defined and extern-only ones apart."""
    items = records(root, version)
    return {
        "all": summarise(items, sizes),
        "defined_in_c": summarise([i for i in items if i["defined"]], sizes),
        "extern_only": summarise([i for i in items if not i["defined"]], sizes),
    }
