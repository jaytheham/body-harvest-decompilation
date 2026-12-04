"""
functions.py - naming coverage for function definitions in the US build's C sources.

Counts every function definition in `src/**/*.c` as seen by the US build, and reports how many still carry a
placeholder name and, for the named ones, the source tag and confidence tier from their marker line.

Placeholder ("unnamed") forms, decided from the repo:
  - `func_<8 hex>`                 e.g. `func_80007410` (no ROM suffix)
  - `func_<8 hex>_<hex>`           e.g. `func_80007410_8010` (RAM_ROM form, the usual one)
  - `func_<8 hex>_stub`            e.g. `func_800135A4_stub` (stub definitions in src/core/12C80.c and others)
  Any other name is named. Names are matched case-insensitively for hex digits.

Marker lines: a definition's marker is the comment directly above its declaration, optionally with a
`// EU func_...` line between. Forms accepted: `// US func_<RAM>_<ROM> (src: TAG, tier)`, `// func_...`
(no country prefix) and the bare `// US func_...` line without a tag (untagged). `old` is the placeholder from
the marker; `src` and `tier` come from the tag and are None for a named item without a tag ("untagged"/"none").
Tags are upper-cased and tiers lower-cased before counting. Only EXE, TRACE and GUESS are expected in the repo.

US view: `#if`/`#ifdef`/`#ifndef`/`#else`/`#elif` branches on VERSION_US and VERSION_EU are evaluated, so the
US branch is kept and EU-only branches are dropped. Conditions on any other macro (NON_MATCHING, _DEBUG,
BUILD_VERSION comparisons, compound expressions) keep every branch as written. Because of that, a name defined
twice in the same file is counted once (the first definition); the second is skipped.

Definitions: a function is a `name(...) {` header at file scope (brace depth 0). Prototypes (`;`), initialised
data (`=`) and struct/union/enum bodies are not functions. Comments and string/char literals are blanked before
scanning, so braces inside them are ignored.

Groups: the first path segment under `src` (`core`, `libultra`, `linker`, `overlay_gameplay`, `overlay_level`).
`excluding_libultra` counts every item whose group is not `libultra`.

`eu_marker_lines` counts `// EU func_...` marker lines across `src/**/*.c`, a count of marker lines rather than
of functions.

`auto_trace_names` counts definitions named `<Context>_<Role>_<RAM>_<ROM>` with Role one of Handler, Helper or
PerFrame. Those are also counted as named items in the normal totals.
"""

import bisect
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Optional

SOURCE_SUBDIR = "src"
LIBULTRA_GROUP = "libultra"

PLACEHOLDER_RE = re.compile(r"^func_[0-9A-Fa-f]{8}(?:_[0-9A-Fa-f]+|_stub)?$")
MARKER_RE = re.compile(
    r"^\s*//\s*(?:US\s+)?(func_[0-9A-Fa-f]{8}(?:_[0-9A-Fa-f]+)?)"
    r"(?:\s*\(src:\s*(\w+)\s*,\s*(\w+)\s*\))?\s*$"
)
EU_MARKER_RE = re.compile(r"^\s*//\s*EU\s+func_")
TRACE_NAME_RE = re.compile(r"^[A-Za-z]\w*_(?:Handler|Helper|PerFrame)_[0-9A-Fa-f]{8}_[0-9A-Fa-f]+$")

DIRECTIVE_RE = re.compile(r"^\s*#\s*(\w+)\s*(.*)$")
DEFINED_RE = re.compile(r"^(!?)\s*defined\s*\(\s*(\w+)\s*\)\s*$")
EVALUATED_MACROS = frozenset({"VERSION_US", "VERSION_EU"})
US_DEFINED_MACROS = frozenset({"VERSION_US"})

COMMENT_OR_LITERAL_RE = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
    re.DOTALL,
)
BRACE_OR_SEMI_RE = re.compile(r"[{};]")
HEADER_CALL_RE = re.compile(r"([A-Za-z_]\w*)\s*\(")
NON_FUNCTION_NAMES = frozenset({"if", "while", "for", "switch", "return", "sizeof"})
TAGS_BY_SOURCE = frozenset({"EXE", "TRACE", "GUESS"})
TIERS = frozenset({"high", "medium", "low"})


@dataclass
class _Branch:
    """One open conditional: `unknown` once any branch of its chain could not be evaluated."""

    taken: bool
    branch: bool
    unknown: bool


def _condition(kind: str, rest: str) -> Optional[bool]:
    """Return the value of a US-view condition, or None when it cannot be evaluated."""
    words = rest.split()
    if kind in ("ifdef", "ifndef"):
        if not words or words[0] not in EVALUATED_MACROS:
            return None
        value = words[0] in US_DEFINED_MACROS
        return value if kind == "ifdef" else not value
    if kind in ("if", "elif"):
        match = DEFINED_RE.match(rest.split("//")[0].split("/*")[0].strip())
        if not match or match.group(2) not in EVALUATED_MACROS:
            return None
        value = match.group(2) in US_DEFINED_MACROS
        return not value if match.group(1) else value
    return None


def _us_view_lines(lines: list) -> list:
    """Blank the lines of inactive US-view branches and every preprocessor directive, keeping line numbers."""
    out = []
    stack: list = []
    continuation = False
    for line in lines:
        if continuation:
            continuation = line.rstrip().endswith("\\")
            out.append("")
            continue
        match = DIRECTIVE_RE.match(line)
        if match:
            kind, rest = match.group(1), match.group(2)
            continuation = line.rstrip().endswith("\\")
            if kind in ("if", "ifdef", "ifndef"):
                value = _condition(kind, rest)
                if value is None:
                    stack.append(_Branch(taken=False, branch=True, unknown=True))
                else:
                    stack.append(_Branch(taken=value, branch=value, unknown=False))
            elif kind == "elif" and stack:
                top = stack[-1]
                value = None if top.unknown else _condition("elif", rest)
                if value is None:
                    top.unknown, top.branch = True, True
                else:
                    top.branch = value and not top.taken
                    top.taken = top.taken or value
            elif kind == "else" and stack:
                top = stack[-1]
                top.branch = True if top.unknown else not top.taken
            elif kind == "endif" and stack:
                stack.pop()
            out.append("")
            continue
        active = all(frame.branch for frame in stack)
        out.append(line if active else "")
    return out


def _blank_comments_and_literals(text: str) -> str:
    """Replace comments and string/char literals with spaces, keeping every newline."""
    return COMMENT_OR_LITERAL_RE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)), text)


def _function_name(header: str) -> Optional[tuple]:
    """Return (name, offset in header) when `header` (the text before a file-scope `{`) is a function header."""
    if "=" in header or not header.rstrip().endswith(")"):
        return None
    match = HEADER_CALL_RE.search(header)
    if not match or match.group(1) in NON_FUNCTION_NAMES or "typedef" in header.split():
        return None
    return match.group(1), match.start(1)


def _file_definitions(clean: str) -> list:
    """Return (name, name_offset, declaration_offset) for each file-scope function definition in `clean`."""
    found = []
    depth = 0
    header_start = 0
    for token in BRACE_OR_SEMI_RE.finditer(clean):
        char = token.group()
        if depth == 0:
            if char == "{":
                header = clean[header_start:token.start()]
                parsed = _function_name(header)
                if parsed:
                    name, offset = parsed
                    decl_offset = header_start + len(header) - len(header.lstrip())
                    found.append((name, header_start + offset, decl_offset))
                depth = 1
            else:
                header_start = token.end()
        elif char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0:
                header_start = token.end()
    return found


def _marker_above(lines: list, decl_line: int) -> Optional[re.Match]:
    """Return the marker match on the line above `decl_line` (1-based), skipping one `// EU` line."""
    index = decl_line - 2
    while index >= 0 and EU_MARKER_RE.match(lines[index]):
        index -= 1
    if index < 0:
        return None
    return MARKER_RE.match(lines[index])


def _scan_file(path: Path, root: Path) -> tuple:
    """Return (items, eu_marker_line_count) for one C source file."""
    text = path.read_text(encoding="utf-8", errors="replace")
    raw_lines = text.split("\n")
    clean = _blank_comments_and_literals("\n".join(_us_view_lines(raw_lines)))
    newline_offsets = [m.start() for m in re.finditer(r"\n", clean)]

    def line_of(offset: int) -> int:
        return bisect.bisect_right(newline_offsets, offset - 1) + 1

    rel = path.relative_to(root).as_posix()
    parts = path.relative_to(root / SOURCE_SUBDIR).parts
    group = parts[0] if len(parts) > 1 else SOURCE_SUBDIR
    items = []
    seen = set()
    for name, name_offset, decl_offset in _file_definitions(clean):
        if name in seen:
            continue
        seen.add(name)
        decl_line = line_of(decl_offset)
        marker = _marker_above(raw_lines, decl_line)
        named = not PLACEHOLDER_RE.match(name)
        old = marker.group(1) if marker else None
        src = tier = None
        if marker and marker.group(2):
            src = marker.group(2).upper()
            tier = marker.group(3).lower()
        items.append({
            "name": name,
            "old": old if named else None,
            "group": group,
            "file": rel,
            "line": line_of(name_offset),
            "named": named,
            "src": src,
            "tier": tier,
        })
    eu_lines = sum(1 for line in raw_lines if EU_MARKER_RE.match(line))
    return items, eu_lines


def _tally(items: list) -> dict:
    """Return total, named, unnamed, by_source, by_tier and per-group counts for `items`."""
    by_source = {"EXE": 0, "TRACE": 0, "GUESS": 0, "untagged": 0}
    by_tier = {"high": 0, "medium": 0, "low": 0, "none": 0}
    groups: dict = {}
    named = 0
    for item in items:
        group = groups.setdefault(item["group"], {"total": 0, "named": 0, "unnamed": 0})
        group["total"] += 1
        if item["named"]:
            named += 1
            group["named"] += 1
            by_source[item["src"] if item["src"] in TAGS_BY_SOURCE else "untagged"] += 1
            by_tier[item["tier"] if item["tier"] in TIERS else "none"] += 1
        else:
            group["unnamed"] += 1
    return {
        "total": len(items),
        "named": named,
        "unnamed": len(items) - named,
        "by_source": by_source,
        "by_tier": by_tier,
        "groups": groups,
    }


def collect(root: Path) -> dict:
    """Count US-build function definitions under `root/src` and return the naming-coverage shape.

    :param root: Repository root containing the `src` directory.
    :returns: Dict with kind, totals, by_source, by_tier, groups, items, excluding_libultra, eu_marker_lines
        and auto_trace_names.
    """
    items: list = []
    eu_marker_lines = 0
    for path in sorted((root / SOURCE_SUBDIR).rglob("*.c")):
        file_items, file_eu = _scan_file(path, root)
        items.extend(file_items)
        eu_marker_lines += file_eu
    result = {"kind": "functions", **_tally(items), "items": items}
    rest = [item for item in items if item["group"] != LIBULTRA_GROUP]
    excluded = _tally(rest)
    result["excluding_libultra"] = {
        "total": excluded["total"],
        "named": excluded["named"],
        "unnamed": excluded["unnamed"],
    }
    result["eu_marker_lines"] = eu_marker_lines
    result["auto_trace_names"] = sum(1 for item in items if TRACE_NAME_RE.match(item["name"]))
    return result
