"""
variables.py - how well typed the game's global variables are, by count and by bytes.

Scope: the same globals the Naming tab counts (tools/naming_coverage/variables.py), one record per name. The build's
C files and every header are read with the naming tool's statement parser: the first C definition wins, else the
first extern declaration (data defined outside C, in a bin, an .s file or the linker). A name the naming tool takes
from the symbol files alone has no C declaration, so no type.

Typing rule, from the declaration's base type (qualifiers and trailing attribute macros dropped):
  typed       a struct, union, enum or typedef that is not a bare integer (Mtx, Vec3f, ALCSeq, Unk800311A0), a float
              type, or any pointer or function pointer
  scalar      one bare integer (`s32 counter;`): a lone integer is a type of its own, so it is counted apart
  raw         an array of bare integers (`u8 D_x[0x40]`, `extern u32 D_y[]`): bytes whose structure is not written down
  undeclared  only in the symbol files: no C declaration says what it is
Bare integers: u8 s8 u16 s16 u32 s32 u64 s64 and the C integer keywords.

Bytes: a variable's size comes from the build's object files when the Pages job has them (tools/symbol_sizes.py, run
by the build workflow), else from a `size:0x..` annotation in the build's symbol_addrs files (the only size a variable
defined in a bin has), else from the declaration when its base type has a known size and every array dimension is a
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
CLASSES = ("typed", "scalar", "raw", "undeclared")
RE_SIZE_ANNOTATION = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x[0-9A-Fa-f]+\s*;.*?\bsize:0x([0-9A-Fa-f]+)")
RE_DIMENSION = re.compile(r"\[([^\]]*)\]")
RE_WORD = re.compile(r"[A-Za-z_]\w*")


def classify(declaration: str, name: str) -> tuple:
    """(class, size from the declaration or None) of one declarator's text, e.g. `static u8 D_x[0x10]`."""
    head = declaration.split("=", 1)[0]
    if "{}" in head:
        head = head.rsplit("}", 1)[1]
    dims = RE_DIMENSION.findall(head)
    flat = RE_DIMENSION.sub(" ", head)
    while naming_variables.RE_TRAILING_MACRO.search(flat):  # `u8 buf[32] ALIGNED(0x8)`: drop the attribute macro
        flat = naming_variables.RE_TRAILING_MACRO.sub("", flat)
    pointer = "*" in flat  # a function pointer is written `(*name)(...)`, so it has the star too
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


def annotated_sizes(root: Path, version: str = "us") -> dict:
    """{name: size} from the `size:0x..` annotations of the build's symbol_addrs*.<version>.txt files."""
    sizes: dict = {}
    for path in sorted(Path(root).glob(f"symbol_addrs*.{version}.txt")):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            match = RE_SIZE_ANNOTATION.match(line)
            if match:
                sizes.setdefault(match.group(1), int(match.group(2), 16))
    return sizes


def records(root: Path, version: str = "us") -> list:
    """One {name, file, line, defined, class, size} per global the Naming tab counts, in the naming tool's order.

    `size` is the symbol files' annotation when there is one, else the declaration's own size, else None."""
    root = Path(root)
    declared = _declared(root, version)
    annotated = annotated_sizes(root, version)
    out = []
    for item in naming_variables.collect(root, version)["items"]:
        record = declared.get(item["name"])
        if record is None:
            record = {"name": item["name"], "file": item["file"], "line": item["line"], "defined": False,
                      "class": "undeclared", "size": None}
        else:
            record = dict(record)
        record["size"] = annotated.get(record["name"]) or record["size"]
        out.append(record)
    return out


def _declared(root: Path, version: str) -> dict:
    """{name: record} for every variable the build's C files and the headers define or declare."""
    chosen: dict = {}
    for path in naming_variables._scanned_files(root, version):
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
    return chosen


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
    """The variables block of data.json: every global, the ones defined in C, the ones only declared in C (defined in
    a bin, assembly or the linker), and the ones only the symbol files name."""
    items = records(root, version)
    return {
        "all": summarise(items, sizes),
        "defined_in_c": summarise([i for i in items if i["defined"]], sizes),
        "extern_only": summarise([i for i in items if not i["defined"] and i["class"] != "undeclared"], sizes),
        "symbol_only": summarise([i for i in items if i["class"] == "undeclared"], sizes),
    }
