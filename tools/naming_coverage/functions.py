"""
functions.py - naming coverage for function definitions in the US or EU build's C sources.

Counts every function definition the chosen build compiles from `src/**/*.c`, and reports how many still carry a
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

Versions: collect(root, version) counts the US (NTSC, default) or EU (PAL) build. The C files and the branch
reading come from tools/progress.py through versions.py: the US view reads every `src/**/*.c`, the EU view the PAL
source set (src/core, src/libultra and shared_overlay_files.txt). `#if`/`#ifdef`/`#ifndef`/`#else`/`#elif` branches on VERSION_US
and VERSION_EU are evaluated with the view's macro defined, so a PAL-only body under `#ifdef VERSION_EU` is an EU
function and not a US one. Conditions on any other macro (NON_MATCHING, _DEBUG, BUILD_VERSION comparisons, compound
expressions) keep every branch as written. Because of that, a name defined twice in the same file is counted once
(the first definition); the second is skipped.

EU markers: in the EU view a named function's `old` is the placeholder on its `// EU func_...` line when it has one,
and the US marker's placeholder otherwise. `src` and `tier` always come from the `// US ... (src: TAG, tier)` line,
because the tag belongs to the name, not to the version. Unnamed means a `func_` placeholder in both views.

Definitions: a function is a `name(...) {` header at file scope (brace depth 0). Prototypes (`;`), initialised
data (`=`) and struct/union/enum bodies are not functions. Comments and string/char literals are blanked before
scanning, so braces inside them are ignored.

Groups: the first path segment under `src` (`core`, `libultra`, `linker`, `overlay_gameplay`, `overlay_level`).
`excluding_libultra` counts every item whose group is not `libultra`.

`segment_address` is always 0 (top level, each group and `excluding_libultra`): only globals have segment-address
placeholders, and the key is kept so every kind's JSON has the same shape.

`eu_marker_lines` counts `// EU func_...` marker lines across the view's C files (every `src/**/*.c` for US, the
PAL source set for EU), a count of marker lines rather than of functions.

`auto_trace_names` counts definitions named `<Context>_<Role>_<RAM>_<ROM>` with Role one of Handler, Helper or
PerFrame. Those are also counted as named items in the normal totals.
"""

import bisect
import re
from pathlib import Path
from typing import Optional

from tools.naming_coverage import versions

SOURCE_SUBDIR = "src"
LIBULTRA_GROUP = "libultra"

PLACEHOLDER_RE = re.compile(r"^func_[0-9A-Fa-f]{8}(?:_[0-9A-Fa-f]+|_stub)?$")
MARKER_RE = re.compile(
    r"^\s*//\s*(?:US\s+)?(func_[0-9A-Fa-f]{8}(?:_[0-9A-Fa-f]+)?)"
    r"(?:\s*\(src:\s*(\w+)\s*,\s*(\w+)\s*\))?\s*$"
)
EU_MARKER_RE = re.compile(r"^\s*//\s*EU\s+func_")
EU_PLACEHOLDER_RE = re.compile(r"^\s*//\s*EU\s+(func_[0-9A-Fa-f]{8}(?:_[0-9A-Fa-f]+)?)\b")
TRACE_NAME_RE = re.compile(r"^[A-Za-z]\w*_(?:Handler|Helper|PerFrame)_[0-9A-Fa-f]{8}_[0-9A-Fa-f]+$")

COMMENT_OR_LITERAL_RE = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
    re.DOTALL,
)
BRACE_OR_SEMI_RE = re.compile(r"[{};]")
HEADER_CALL_RE = re.compile(r"([A-Za-z_]\w*)\s*\(")
NON_FUNCTION_NAMES = frozenset({"if", "while", "for", "switch", "return", "sizeof"})
TAGS_BY_SOURCE = frozenset({"EXE", "TRACE", "GUESS"})
TIERS = frozenset({"high", "medium", "low"})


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


def _marker_above(lines: list, decl_line: int) -> tuple:
    """Return (marker match, EU placeholder) for the declaration on `decl_line` (1-based).

    The marker is the line above, skipping `// EU` lines; the EU placeholder is the name on the `// EU func_...`
    line directly above the declaration, or None.
    """
    index = decl_line - 2
    eu_old = None
    while index >= 0 and EU_MARKER_RE.match(lines[index]):
        if eu_old is None:
            eu_match = EU_PLACEHOLDER_RE.match(lines[index])
            eu_old = eu_match.group(1) if eu_match else None
        index -= 1
    if index < 0:
        return None, eu_old
    return MARKER_RE.match(lines[index]), eu_old


def _scan_file(path: Path, root: Path, version: str) -> tuple:
    """Return (items, eu_marker_line_count) for one C source file as the `version` build compiles it."""
    text = path.read_text(encoding="utf-8", errors="replace")
    raw_lines = text.split("\n")
    clean = _blank_comments_and_literals(versions.blank_directives(versions.version_branches(text, version)))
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
        marker, eu_old = _marker_above(raw_lines, decl_line)
        named = not PLACEHOLDER_RE.match(name)
        old = marker.group(1) if marker else None
        if version == "eu" and eu_old:
            old = eu_old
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
        group = groups.setdefault(item["group"], {"total": 0, "named": 0, "unnamed": 0, "segment_address": 0})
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
        "segment_address": 0,
        "by_source": by_source,
        "by_tier": by_tier,
        "groups": groups,
    }


def collect(root: Path, version: str = "us") -> dict:
    """Count the function definitions one build compiles under `root/src` and return the naming-coverage shape.

    :param root: Repository root containing the `src` directory.
    :param version: "us" (NTSC, the default) or "eu" (PAL); see the module docstring.
    :returns: Dict with kind, totals (segment_address always 0), by_source, by_tier, groups, items,
        excluding_libultra, eu_marker_lines
        and auto_trace_names.
    :raises ValueError: For an unknown version.
    """
    root = Path(root)
    items: list = []
    eu_marker_lines = 0
    for path in versions.c_files(root, version):
        file_items, file_eu = _scan_file(path, root, version)
        items.extend(file_items)
        eu_marker_lines += file_eu
    result = {"kind": "functions", **_tally(items), "items": items}
    rest = [item for item in items if item["group"] != LIBULTRA_GROUP]
    excluded = _tally(rest)
    result["excluding_libultra"] = {
        "total": excluded["total"],
        "named": excluded["named"],
        "unnamed": excluded["unnamed"],
        "segment_address": 0,
    }
    result["eu_marker_lines"] = eu_marker_lines
    result["auto_trace_names"] = sum(1 for item in items if TRACE_NAME_RE.match(item["name"]))
    return result
