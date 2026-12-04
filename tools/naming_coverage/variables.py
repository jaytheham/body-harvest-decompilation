"""
Naming coverage for game globals (US or EU build).

Counts every game global once and reports how many still carry a placeholder name, with the source tag and
confidence of each named one. Stdlib only; scans text, never runs a compiler.

Counting rules:
- Scope: the .c files the chosen build compiles and every .h file under src/ (see versions.py). The US view (the
  default) reads every src/**/*.c; the EU view reads the PAL source set (src/core and shared_overlay_files.txt).
  Functions and types are not counted here.
- Top-level declarations only. Function bodies are skipped entirely, so function-local statics are excluded.
  String and character literals and comments are blanked before scanning, so text inside them is never a
  declaration. #if groups on VERSION_US / VERSION_EU keep only the view's branch; every other #if chain is read
  with all its branches as written. Preprocessor lines are then blanked.
- typedefs, function prototypes and struct/union/enum bodies without a declarator are not variables and are skipped.
  A function-pointer variable (`void (*fp)(void);`) is a variable.
- `extern "C" { ... }` blocks are transparent: their contents are read as top-level declarations.
- Each name is counted once. A C definition (any non-extern file-scope declaration, in a .c or .h file) wins; else
  an extern declaration in a header or .c file; else a symbol-file-only entry. Aliases with the same name are one item.
  The marker is taken from whichever declaration of the name carries one (often the header extern).
- Symbol-file-only entries come from the view's symbol files, symbol_addrs*.<version>.txt and
  undefined_syms*.<version>.txt (`name = 0x...;` or
  `name = other;`). Symbol files do not separate data from code, so these are dropped as functions: `type:func`
  entries; names the C sources define, prototype or call (`name(`); `func_` placeholders; and `<name>_text_<hex>`
  code labels. Addresses from 0xA0000000 up are uncached hardware registers, not game globals, and are dropped.
  Names that appear in C are not counted again. Symbol files carry no segment information, so their group is
  `symbol_only` (libultra is not separated for these entries).
  Known residue: a few untyped function symbols that the C sources only mention in comments are still counted.
- Section-relative labels are dropped entirely, from every source: `<name>_(text|data|rodata|bss|sdata|sbss)_<hex>`
  with an optional `_<hex>` suffix (e.g. cseq_rodata_0000, drvrNew_data_0068). They are offsets inside a splat
  section, not globals, so they appear in neither items nor any total.
- Every symbol-file-only entry counts in the headline totals like any other item (named, unnamed or
  segment_address by its name). Those that no C source or header mentions (any identifier match in the .c/.h text,
  comments included) are also tallied in the top-level `symbol_file_only` block, for information only.
- Group = top-level directory under src (core, libultra, linker, overlay_gameplay, overlay_level, ...). libultra is
  also reported separately under `excluding_libultra` as the complement. `groups` covers the headline only.

Buckets: every item is in exactly one of named, unnamed and segment_address, and total = named + unnamed +
segment_address (top level, each group, excluding_libultra and symbol_file_only). Each item's `bucket` says which.
- segment_address: `D_<6 or 7 hex>` with an optional `_<hex>` or `_unk` suffix (D_1010C80, D_963A70_2,
  D_186998_unk). splat
  names segment addresses this way; they are placeholders, counted apart from the RAM-address ones.
- unnamed: `D_<8 hex>` with an optional `_<hex>` suffix (splat data placeholders); `eu_D_<6 to 8 hex>` with the same
  suffix (`eu_D_800311D0`, the PAL symbol files' form for an address whose US name is not mapped yet); and
  `jtbl_<hex>` with an optional `_<hex>` suffix (jump tables).
- named: anything else.
Marker parsing: the `(US <old>)` comment on the declaration line (any line of the statement) gives `old`;
`(src: TAG, tier)` gives `src` and `tier`; `// new (src: ...)` gives a tag with no old name.
A named item without a tag is `untagged` / tier `none`.
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
from dataclasses import dataclass
from pathlib import Path

from tools.naming_coverage import versions

RE_IDENT = re.compile(r"[A-Za-z_]\w*")
RE_PLACEHOLDER = re.compile(
    r"^(?:D_[0-9A-Fa-f]{8}(?:_[0-9A-F]+)?"
    r"|eu_D_[0-9A-Fa-f]{6,8}(?:_[0-9A-F]+)?"
    r"|jtbl_[0-9A-F]+(?:_[0-9A-F]+)?)$"
)
RE_SEGMENT_ADDRESS = re.compile(r"^D_[0-9A-Fa-f]{6,7}(?:_(?:[0-9A-F]+|unk))?$")
RE_CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
RE_TRAILING_MACRO = re.compile(r"\s+[A-Z_][A-Z0-9_]*\s*\([^()]*\)\s*$")
RE_SECTION_LABEL = re.compile(
    r"^[a-z][A-Za-z0-9]*_(?:text|data|rodata|bss|sdata|sbss)_[0-9A-F]+(?:_[0-9A-F]+)?$"
)
RE_MARKER_OLD = re.compile(r"\(US\s+([^)\s]+)\)")
RE_MARKER_TAG = re.compile(r"\(src:\s*([A-Za-z]+)\s*,\s*([A-Za-z]+)\s*\)")
RE_SYMBOL_LINE = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*([^;]+?)\s*;(.*)$")
RE_ARRAY_DIMS = re.compile(r"\[[^\]]*\]")
RE_FUNC_POINTER = re.compile(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)")
C_KEYWORDS = frozenset({"if", "else", "return", "while", "for", "switch", "case", "do", "goto", "sizeof"})
SYMBOL_ONLY_GROUP = "symbol_only"
LIBULTRA_GROUP = "libultra"
SRC_TAGS = frozenset({"EXE", "TRACE", "GUESS"})
BUCKETS = ("named", "unnamed", "segment_address")
TIERS = frozenset({"high", "medium", "low"})


def is_placeholder(name: str) -> bool:
    """Whether a global name is an unnamed splat placeholder (D_<8 hex>, eu_D_..., jtbl_...). Segment-address
    placeholders are not included; see is_segment_address."""
    return RE_PLACEHOLDER.match(name) is not None


def is_segment_address(name: str) -> bool:
    """Whether a global name is a splat segment-address placeholder: D_ with 6 or 7 hex digits (D_1010C80)."""
    return RE_SEGMENT_ADDRESS.match(name) is not None


def bucket_of(name: str) -> str:
    """The counting bucket of a global name: "segment_address", "unnamed" or "named"."""
    if is_segment_address(name):
        return "segment_address"
    return "unnamed" if is_placeholder(name) else "named"


def is_section_label(name: str) -> bool:
    """Whether a symbol is a section-relative label such as cseq_rodata_0000 or drvrNew_data_0068. These are dropped
    from the count entirely: they are offsets inside a splat section, not globals."""
    return RE_SECTION_LABEL.match(name) is not None


@dataclass
class _Scan:
    """Code text with comments and literals blanked, plus the comments found per line (1-based)."""

    code: str
    comments: dict


def _blank_comments_and_literals(text: str) -> _Scan:
    """Blank comments, string literals and char literals; keep newlines so line numbers survive."""
    out: list = []
    comments: dict = {}
    line = 1
    i, n = 0, len(text)
    while i < n:
        ch = text[i]
        nxt = text[i + 1] if i + 1 < n else ""
        if ch == "/" and nxt == "/":
            end = text.find("\n", i)
            end = n if end == -1 else end
            comments.setdefault(line, []).append(text[i:end])
            out.append(" " * (end - i))
            i = end
        elif ch == "/" and nxt == "*":
            end = text.find("*/", i + 2)
            end = n if end == -1 else end + 2
            chunk = text[i:end]
            comments.setdefault(line, []).append(chunk)
            for c in chunk:
                if c == "\n":
                    out.append("\n")
                    line += 1
                else:
                    out.append(" ")
            i = end
        elif ch in ('"', "'"):
            j = i + 1
            while j < n and text[j] != ch and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            end = min(j + 1, n)
            out.append(" " * (end - i))
            i = end
        elif ch == "\n":
            out.append("\n")
            line += 1
            i += 1
        else:
            out.append(ch)
            i += 1
    return _Scan("".join(out), comments)


def _blank_preprocessor(code: str) -> str:
    """Blank preprocessor directives, including backslash-continued lines, keeping line count."""
    lines = code.split("\n")
    continued = False
    for idx, raw in enumerate(lines):
        if continued or raw.lstrip().startswith("#"):
            continued = raw.rstrip().endswith("\\")
            lines[idx] = ""
    return "\n".join(lines)


@dataclass
class _Statement:
    """A top-level C statement: its text (function bodies removed), its first and last line, and the name of
    the function whose body was removed (empty when the statement is not a function definition)."""

    text: str
    start_line: int
    end_line: int
    function_name: str = ""


def _top_level_statements(code: str) -> list:
    """Split file-scope code into statements ending at a top-level `;`.

    A `{` after a declarator with no `=` and not after `)` opens a struct/union/enum body, kept as the placeholder
    `{}`. A `{` after `)` (or after a declarator with `=`, an initializer) is handled the same way, except a `)`
    head is a function definition: its body is dropped and the statement restarts after it.
    """
    line_starts = [0] + [m.end() for m in re.finditer(r"\n", code)]
    statements: list = []
    buf: list = []
    start = None
    paren = 0
    i, n = 0, len(code)

    def line_of(pos: int) -> int:
        return bisect.bisect_right(line_starts, pos)

    def skip_braces(pos: int) -> int:
        depth = 0
        while pos < n:
            if code[pos] == "{":
                depth += 1
            elif code[pos] == "}":
                depth -= 1
                if depth == 0:
                    return pos + 1
            pos += 1
        return n

    while i < n:
        ch = code[i]
        if ch in " \t\r\n":
            if buf:
                buf.append(ch)
            i += 1
            continue
        if start is None:
            start = i
        if ch in "([":
            paren += 1
        elif ch in ")]":
            paren -= 1
        if ch == "}" and paren == 0:
            buf, start = [], None  # closes an `extern "C"` block, whose braces are transparent
            i += 1
            continue
        if ch == "{" and paren == 0:
            head = "".join(buf).rstrip()
            if head == "extern":  # `extern "C" {`: the literal is blanked, so the brace is a linkage block
                buf, start = [], None
                i += 1
                continue
            is_function = head.endswith(")") and "=" not in head
            i = skip_braces(i)
            if is_function:
                paren_at = head.find("(")
                words = RE_IDENT.findall(head[:paren_at]) if paren_at >= 0 else []
                if words:
                    statements.append(_Statement("", line_of(start), line_of(i - 1), words[-1]))
                buf, start = [], None
                continue
            buf.append("{}")
            continue
        if ch == ";" and paren == 0:
            statements.append(_Statement("".join(buf).strip(), line_of(start), line_of(i)))
            buf, start = [], None
            i += 1
            continue
        buf.append(ch)
        i += 1
    return statements


def _split_top_commas(text: str) -> list:
    """Split a declaration on commas outside brackets."""
    pieces, depth, cur = [], 0, []
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            pieces.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    pieces.append("".join(cur))
    return pieces


def _declared_names(statement: str) -> tuple:
    """Return (kind, names) for one statement: kind is 'extern' or 'def'; names is () for non-variables."""
    text = statement.strip()
    if not text or re.match(r"^typedef\b", text):
        return ("", ())
    kind = "extern" if re.search(r"\bextern\b", text) else "def"
    names = []
    for k, piece in enumerate(_split_top_commas(text)):
        decl = piece.split("=", 1)[0]
        if "{}" in decl:
            decl = decl.rsplit("}", 1)[1]
        decl = RE_ARRAY_DIMS.sub(" ", decl).strip()
        while RE_TRAILING_MACRO.search(decl):  # e.g. `u8 buf[32] ALIGNED(0x8)`: drop the attribute macro
            decl = RE_TRAILING_MACRO.sub("", decl)
        if not decl:
            continue
        if "(" in decl:
            fp = RE_FUNC_POINTER.search(decl)
            if fp is None:
                continue  # a function prototype, not a variable
            names.append(fp.group(1))
            continue
        idents = [w for w in RE_IDENT.findall(decl) if w not in C_KEYWORDS]
        if not idents:
            continue
        names.append(idents[-1] if k == 0 else idents[0])
    return (kind, tuple(names))


def _prototype_name(statement: str) -> str:
    """Name of a function prototype statement, or "" when the statement is not a plain prototype."""
    text = RE_ARRAY_DIMS.sub(" ", statement.strip())
    while RE_TRAILING_MACRO.search(text):
        text = RE_TRAILING_MACRO.sub("", text)
    if not text or "{}" in text or "=" in text or "(" not in text or re.match(r"^typedef\b", text):
        return ""
    if RE_FUNC_POINTER.search(text):
        return ""
    words = RE_IDENT.findall(text.split("(", 1)[0])
    return words[-1] if words else ""


def _marker(comments: dict, first: int, last: int) -> tuple:
    """Return (old, src, tier) from the comments on the statement's lines; the first `(US ...)` marker wins."""
    old = src = tier = None
    for line in range(first, last + 1):
        for comment in comments.get(line, ()):
            if old is None:
                m = RE_MARKER_OLD.search(comment)
                if m:
                    old = m.group(1)
            if src is None:
                t = RE_MARKER_TAG.search(comment)
                if t and t.group(1).upper() in SRC_TAGS:
                    src = t.group(1).upper()
                    tier = t.group(2).lower() if t.group(2).lower() in TIERS else None
    return old, src, tier


def _group_for(rel: Path) -> str:
    """Top-level directory under src, e.g. core, libultra, overlay_gameplay."""
    parts = rel.parts
    return parts[1] if len(parts) > 2 else "src"


def _scanned_files(root: Path, version: str) -> list:
    """The .c files the view's build compiles and every .h under src (minus the other view's variants), in path
    order."""
    variant = versions.other_variant(version)
    headers = [p for p in (root / "src").rglob("*.h") if variant not in p.name]
    return sorted(versions.c_files(root, version) + headers)


def _c_globals(root: Path, version: str = "us") -> tuple:
    """Return (variables, function_names, mentioned): the dicts for every C file-scope variable in the view's
    sources, in file order; the names the C sources define, prototype or call as functions (used to drop function
    symbols); and every identifier that appears anywhere in the C and header text, comments included (used to split
    symbol-file-only entries from those the C sources mention)."""
    found = []
    functions: set = set()
    called: set = set()
    mentioned: set = set()
    for path in _scanned_files(root, version):
        text = path.read_text(encoding="utf-8", errors="replace")
        mentioned.update(RE_IDENT.findall(text))
        scan = _blank_comments_and_literals(text)
        code = _blank_preprocessor(versions.version_branches(scan.code, version))
        rel = path.relative_to(root)
        called.update(RE_CALL.findall(code))
        for stmt in _top_level_statements(code):
            if stmt.function_name:
                functions.add(stmt.function_name)
            proto = _prototype_name(stmt.text)
            if proto:
                functions.add(proto)
            kind, names = _declared_names(stmt.text)
            if not names:
                continue
            old, tag, tier = _marker(scan.comments, stmt.start_line, stmt.end_line)
            for name in names:
                found.append({
                    "name": name, "kind": kind, "file": rel.as_posix(), "line": stmt.start_line,
                    "group": _group_for(rel), "old": old, "src": tag, "tier": tier,
                })
    return found, functions | called, mentioned


def _is_symbol_global(name: str, value: str, comment: str, c_functions: set) -> bool:
    """Whether a symbol-file line names a data global (see the module docstring for the exclusions)."""
    if "type:func" in comment or name in c_functions or name.startswith("func_"):
        return False
    return not value.startswith("0xA")  # 0xA0000000 and up is uncached hardware register space


def _symbol_only(root: Path, c_names: set, c_functions: set, version: str = "us") -> list:
    """Return the view's symbol-file entries whose name is not a C global (first occurrence wins)."""
    paths = sorted(root.glob(f"symbol_addrs*.{version}.txt")) + sorted(root.glob(f"undefined_syms*.{version}.txt"))
    seen = set(c_names)
    entries = []
    for path in paths:
        rel = path.relative_to(root).as_posix()
        for lineno, raw in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
            m = RE_SYMBOL_LINE.match(raw)
            if not m:
                continue
            name, value, comment = m.group(1), m.group(2), m.group(3)
            if name in seen or not _is_symbol_global(name, value, comment, c_functions):
                continue
            seen.add(name)
            old, tag, tier = _marker({1: [comment]}, 1, 1)
            entries.append({
                "name": name, "kind": "symbol", "file": rel, "line": lineno, "group": SYMBOL_ONLY_GROUP,
                "old": old, "src": tag, "tier": tier, "value": value,
            })
    return entries


def _counts(entries: list) -> dict:
    """total plus the named, unnamed and segment_address counts of the given items."""
    counts = {"total": len(entries), **{bucket: 0 for bucket in BUCKETS}}
    for e in entries:
        counts[e["bucket"]] += 1
    return counts


def _summarise(entries: list) -> dict:
    """Totals, by_source, by_tier and per-group counts over the given items."""
    named_items = [e for e in entries if e["bucket"] == "named"]
    by_source = {"EXE": 0, "TRACE": 0, "GUESS": 0, "untagged": 0}
    by_tier = {"high": 0, "medium": 0, "low": 0, "none": 0}
    for e in named_items:
        if e["src"] is None:
            by_source["untagged"] += 1
            by_tier["none"] += 1
        else:
            by_source[e["src"]] = by_source.get(e["src"], 0) + 1
            by_tier[e["tier"] or "none"] += 1
    by_group: dict = {}
    for e in entries:
        by_group.setdefault(e["group"], []).append(e)
    groups = {name: _counts(members) for name, members in by_group.items()}
    return {**_counts(entries), "by_source": by_source, "by_tier": by_tier, "groups": groups}


def collect(root: Path, version: str = "us") -> dict:
    """Count game globals under `root` (repo root) and return the naming-coverage record for kind "globals".

    version is "us" (the default) or "eu" and picks the C files, the version branches and the symbol files read (see
    the module docstring). The returned dict has keys kind, total, named, unnamed, segment_address, by_source,
    by_tier, groups, excluding_libultra, symbol_file_only and items, as defined in the coverage brief. Every item
    counts in the headline; symbol_file_only is an informational tally of the symbol-file entries no C text
    mentions. Each item is a dict with name, old, group, file, line, named, bucket, src and tier. Raises ValueError
    for an unknown version.
    """
    root = Path(root)
    versions.check_version(version)
    c_items, c_functions, mentioned = _c_globals(root, version)
    # One record per name: the first C definition wins; an extern declaration is kept only when no definition exists.
    chosen: dict = {}
    for e in c_items:
        if e["name"] not in chosen or (e["kind"] == "def" and chosen[e["name"]]["kind"] != "def"):
            chosen[e["name"]] = dict(e)
    # The marker sits on whichever declaration carries it (often the header extern), so take the first marker seen.
    for e in c_items:
        best = chosen[e["name"]]
        if best["src"] is None and e["src"] is not None:
            best["src"], best["tier"] = e["src"], e["tier"]
        if best["old"] is None and e["old"] is not None:
            best["old"] = e["old"]
    symbol_entries = _symbol_only(root, set(chosen), c_functions, version)
    items = []
    for e in list(chosen.values()) + symbol_entries:
        if is_section_label(e["name"]):
            continue  # section-relative labels are not globals and are dropped everywhere
        items.append({
            "name": e["name"],
            "old": e["old"],
            "group": e["group"],
            "file": e["file"],
            "line": e["line"],
            "named": bucket_of(e["name"]) == "named",
            "bucket": bucket_of(e["name"]),
            "src": e["src"],
            "tier": e["tier"],
        })
    # Every item counts in the headline. The symbol-file entries no C source or header mentions are also tallied
    # in symbol_file_only, for information.
    unmentioned = {e["name"] for e in symbol_entries if e["name"] not in mentioned}
    summary = _summarise(items)
    return {
        "kind": "globals",
        **{key: summary[key] for key in ("total", *BUCKETS)},
        "by_source": summary["by_source"],
        "by_tier": summary["by_tier"],
        "groups": summary["groups"],
        "excluding_libultra": _counts([i for i in items if i["group"] != LIBULTRA_GROUP]),
        "symbol_file_only": _counts([i for i in items if i["name"] in unmentioned]),
        "items": items,
    }


def main(argv: list | None = None) -> int:
    """Command-line entry: print the globals record as JSON for the given repository root."""
    parser = argparse.ArgumentParser(description="Count named and placeholder game globals.")
    parser.add_argument("--repo-root", default=".", help="Repository root directory")
    parser.add_argument("--version", choices=versions.VERSIONS, default="us", help="Which build to count")
    args = parser.parse_args(argv)
    print(json.dumps(collect(Path(args.repo_root), args.version), indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
