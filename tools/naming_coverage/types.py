"""Naming coverage for struct, union, enum and typedef names, struct fields and enum members.

collect(root, version) returns three objects, "types", "fields" and "enum_members", for the US build view
(version "us", the default) or the EU (PAL) build view ("eu"). Each has the shape from the naming coverage brief:
kind, total, named, unnamed, segment_address, by_source, by_tier, groups, items and excluding_libultra. Items
carry name, old, group, file, line, named, src and tier. segment_address is always 0 here (top level, each group and
excluding_libultra); only globals have segment-address placeholders, and the key keeps the JSON shape uniform.

Sources, US: every .h and .c file under include/ and src/, except files whose name contains ".eu." (the EU
variants, such as structs.eu.h). Preprocessing is evaluated with VERSION_US and _LANGUAGE_C defined and every
other macro undefined (the SDK headers guard their typedefs with `#if defined(_LANGUAGE_C)`). Inactive
branches are blanked, so line numbers stay true. A condition the evaluator cannot read (for example
`#if X == 2`) keeps its first branch. Such conditions are not counted or reported.

Sources, EU: every .h file under include/ and src/ and every .c file under include/, except files whose name
contains ".us."; of src/'s .c files, only the PAL source set (src/core, src/libultra and shared_overlay_files.txt, from
tools/progress.py via versions.py). Preprocessing defines VERSION_EU and _LANGUAGE_C instead. This module keeps its
own #if evaluator (with the macro set as a parameter) rather than progress.py's, because progress.py reads only
VERSION_US/VERSION_EU/NON_MATCHING conditions and this one also evaluates _LANGUAGE_C and compound expressions;
swapping it would change the US numbers.

EU definitions: where a type has a US and an EU definition, the EU view takes the EU one. A definition in a
`.eu.` file (structs.eu.h and friends) wins over every other definition of the name, and a definition in a
`#ifdef VERSION_EU` branch is the only one the EU view reads (its `#else` US branch is blanked). As of this writing
structs.eu.h is empty and no struct has a version branch, so the two views read the same type definitions.

Declarations: `typedef struct|union|enum [Tag] {...} Name;`, `struct|union|enum Tag {...};` (the tag is the
type name), plain and function-pointer typedefs, and typedefs of an existing type. Declarations inside
function and code blocks count, so function-local typedefs are types. Forward declarations, bare variables
and anonymous aggregates that declare only a variable are not types.

Fields: every member of a struct or union, including multi-declarator lines, pointers, arrays, function
pointers and bitfields (the name is the declarator). Unnamed bitfields (`u32 : 3;`) and members without a
declarator are skipped. Members of a nested anonymous (or tagged) struct or union count under the enclosing
struct's group. The declarator naming the nested aggregate (`command` in `struct {...} command;`) is itself
a field of the enclosing struct. Nested enums are not counted.

Enum members: every enumerator, grouped by enum name.

Markers: `// (US OLD) (src: TAG, tier)` and `// new (src: TAG, tier)` on the line of the declaration's last
token (types) or of the member's name (fields and enumerators). A named item with no `src:` tag is untagged,
with tier none. Tags other than EXE, TRACE or GUESS count as untagged.

Placeholders (unnamed):
- types: `Unk` with an optional underscore and four or more hex digits (Unk800A4354, Unk_8013D91C, and
  AAA70Unk8014F618Head); `Unk` plus a letter run and seven or more hex digits (UnkBuildingProp_80118774,
  UnkFunc8013B5E4); or `func_` plus eight hex digits. Frontend52690Unk8Motion (one hex digit) and UnkS8Pair
  count as named.
- fields: `unk`, `pad` or `filler`, optionally followed by an underscore, hex digits and any suffix
  (unk0, pad2C, unk0Unsigned, unk10_word, unk1C_u8). The bare names unk, pad, filler and padding also count.
  Names such as unkValues and padState count as named.
- enum members: `UNK` at the start of a word (GAMEPLAY_MODE_UNKB), including names containing `_UNKNOWN`
  (GAME_PHASE_UNKNOWN is a placeholder).

Groups: types group by file (repo-relative, forward slashes). Libultra types are one group, "libultra".
Fields and enum members group by struct or enum name.

Libultra: a file under src/libultra/, include/2.0* or include/libc/. Its types are in the libultra group.
Its fields and enumerators are counted under their own names and excluded from excluding_libultra.

Duplicates: a name defined in several places is counted once. The winner is the first of: game code over
libultra; a definition with a body over a forward or typedef alias; a .h over a .c; include/ over src/;
then path and line order. Fields and enumerators come only from the winning body. duplicate_definitions()
lists every name defined in more than one file.
"""

from __future__ import annotations

import re
from dataclasses import dataclass, field
from pathlib import Path
from typing import NamedTuple

from tools.naming_coverage import versions

SOURCE_ROOTS: tuple[str, ...] = ("include", "src")
SOURCE_SUFFIXES: tuple[str, ...] = (".h", ".c")
LIBULTRA_PREFIXES: tuple[str, ...] = ("src/libultra/", "include/2.0", "include/libc/")
US_DEFINES: frozenset[str] = frozenset({"VERSION_US", "_LANGUAGE_C"})
EU_DEFINES: frozenset[str] = frozenset({"VERSION_EU", "_LANGUAGE_C"})
DEFINES_BY_VERSION: dict[str, frozenset[str]] = {"us": US_DEFINES, "eu": EU_DEFINES}
TAG_SOURCES: frozenset[str] = frozenset({"EXE", "TRACE", "GUESS"})
TIERS: frozenset[str] = frozenset({"high", "medium", "low"})
SPECIFIERS: frozenset[str] = frozenset({"struct", "union", "enum"})
ATTRIBUTE_WORDS: frozenset[str] = frozenset({"__attribute__", "__attribute"})

TYPE_PLACEHOLDER = re.compile(r"Unk_?[0-9A-Fa-f]{4,}|Unk[A-Za-z]*_?[0-9A-Fa-f]{7,}|func_[0-9A-Fa-f]{8}")
FIELD_PLACEHOLDER = re.compile(r"(?:unk|pad|filler)(?:_?[0-9A-Fa-f]+[A-Za-z0-9_]*)?")
ENUM_PLACEHOLDER = re.compile(r"(?:^|_)UNK[0-9A-Za-z]*")

_SCAN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
_DIRECTIVE = re.compile(r"^\s*#\s*(\w+)(.*)$")
_EXPR_TOKEN = re.compile(r"\s*(defined\b|0[xX][0-9a-fA-F]+|\d+|\w+|&&|\|\||!|\(|\))")
_TOKEN = re.compile(r'[A-Za-z_]\w*|\d\w*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\S')
_SRC_TAG = re.compile(r"\(src:\s*(\w+)(?:,\s*(\w+))?\s*\)")
_OLD_NAME = re.compile(r"\(US\s+(\w+)\)")


class _Tok(NamedTuple):
    """One C token and its 1-based source line."""

    text: str
    line: int


class _Marker(NamedTuple):
    """Parsed `(US OLD) (src: TAG, tier)` comment marker. Every field is None when absent."""

    old: str | None
    src: str | None
    tier: str | None


class _Member(NamedTuple):
    """One struct field or enumerator with its name line and marker."""

    name: str
    line: int
    marker: _Marker


@dataclass
class _Body:
    """A struct, union or enum body: the keyword, optional tag, and token indexes of its braces."""

    kind: str
    tag: str | None
    open: int
    close: int


@dataclass(frozen=True)
class _Decl:
    """One named type declaration found in a file."""

    name: str
    kind: str
    file: str
    name_line: int
    marker: _Marker
    has_body: bool
    fields: tuple[_Member, ...]
    enumerators: tuple[_Member, ...]
    libultra: bool


@dataclass(frozen=True)
class _Entry:
    """One counted item, before summarising."""

    name: str
    old: str | None
    group: str
    file: str
    line: int
    named: bool
    src: str | None
    tier: str | None
    libultra: bool


@dataclass
class _Frame:
    """State of one open preprocessor conditional."""

    parent: bool
    taken: bool
    active: bool = field(default=False)


class _ExprError(ValueError):
    """Raised when a preprocessor condition cannot be read."""


def collect(root: Path, version: str = "us") -> dict:
    """Count types, struct fields and enum members under the repository at root.

    version is "us" (the default) or "eu" and picks the files and macros read (see the module docstring).
    Returns {"types": ..., "fields": ..., "enum_members": ...}, each in the brief's shape with an extra
    "excluding_libultra" block. Each name is counted once; see the module docstring for the winner rule.
    Raises ValueError for an unknown version.
    """
    decls = _scan_repo(Path(root), version)
    type_winner: dict[str, _Decl] = {}
    body_winner: dict[str, _Decl] = {}
    for decl in sorted(decls, key=lambda d: _priority(d, version)):
        type_winner.setdefault(decl.name, decl)
        if decl.has_body:
            body_winner.setdefault(decl.name, decl)

    type_entries = [_type_entry(d) for d in _in_source_order(type_winner.values())]
    bodies = _in_source_order(body_winner.values())
    field_entries = [
        _member_entry(d, m)
        for d in bodies
        if d.kind in ("struct", "union")
        for m in d.fields
    ]
    enum_entries = [
        _member_entry(d, m)
        for d in bodies
        if d.kind == "enum"
        for m in d.enumerators
    ]
    return {
        "types": _summary("types", type_entries),
        "fields": _summary("fields", field_entries),
        "enum_members": _summary("enum_members", enum_entries),
    }


def duplicate_definitions(root: Path, version: str = "us") -> dict[str, list[str]]:
    """Return every type name declared in more than one file, mapped to its `file:line` locations."""
    by_name: dict[str, list[str]] = {}
    for decl in _scan_repo(Path(root), version):
        by_name.setdefault(decl.name, []).append(f"{decl.file}:{decl.name_line}")
    return {
        name: sorted(locations)
        for name, locations in by_name.items()
        if len({loc.rsplit(":", 1)[0] for loc in locations}) > 1
    }


def _priority(decl: _Decl, version: str = "us") -> tuple:
    """Sort key for the winner rule: lower sorts first. The EU view puts `.eu.` files first."""
    eu_variant = version == "eu" and ".eu." in decl.file.rsplit("/", 1)[-1]
    return (not eu_variant, decl.libultra, not decl.has_body, decl.file.endswith(".c"),
            not decl.file.startswith("include/"), decl.file, decl.name_line)


def _in_source_order(decls) -> list[_Decl]:
    """Sort declarations by file and line so output order is stable."""
    return sorted(decls, key=lambda d: (d.file, d.name_line))


def _type_entry(decl: _Decl) -> _Entry:
    """Build the types item for one winning declaration."""
    return _entry(decl.name, decl.marker, "libultra" if decl.libultra else decl.file, decl.file,
                  decl.name_line, decl.libultra, TYPE_PLACEHOLDER.search(decl.name) is not None)


def _member_entry(decl: _Decl, member: _Member) -> _Entry:
    """Build a fields or enum_members item for one member of a winning declaration."""
    if decl.kind == "enum":
        unnamed = ENUM_PLACEHOLDER.search(member.name) is not None
    else:
        unnamed = FIELD_PLACEHOLDER.fullmatch(member.name) is not None
    return _entry(member.name, member.marker, decl.name, decl.file, member.line, decl.libultra, unnamed)


def _entry(name: str, marker: _Marker, group: str, file: str, line: int, libultra: bool,
           unnamed: bool) -> _Entry:
    """Build one item. Named items keep their marker's source and tier; unnamed items carry none."""
    named = not unnamed
    return _Entry(name, marker.old, group, file, line, named,
                  marker.src if named else None, marker.tier if named else None, libultra)


def _summary(kind: str, entries: list[_Entry]) -> dict:
    """Aggregate items into the brief's output shape, with the libultra-excluded totals."""
    by_source = {key: 0 for key in ("EXE", "TRACE", "GUESS", "untagged")}
    by_tier = {key: 0 for key in ("high", "medium", "low", "none")}
    groups: dict[str, dict[str, int]] = {}
    for entry in entries:
        group = groups.setdefault(entry.group, {"total": 0, "named": 0, "unnamed": 0, "segment_address": 0})
        group["total"] += 1
        if entry.named:
            group["named"] += 1
            by_source[entry.src if entry.src in TAG_SOURCES else "untagged"] += 1
            by_tier[entry.tier if entry.tier in TIERS else "none"] += 1
        else:
            group["unnamed"] += 1
    game = [e for e in entries if not e.libultra]
    game_named = sum(1 for e in game if e.named)
    return {
        "kind": kind,
        "total": len(entries),
        "named": sum(1 for e in entries if e.named),
        "unnamed": sum(1 for e in entries if not e.named),
        "segment_address": 0,
        "by_source": by_source,
        "by_tier": by_tier,
        "groups": groups,
        "items": [
            {"name": e.name, "old": e.old, "group": e.group, "file": e.file, "line": e.line,
             "named": e.named, "src": e.src, "tier": e.tier}
            for e in entries
        ],
        "excluding_libultra": {
            "total": len(game), "named": game_named, "unnamed": len(game) - game_named, "segment_address": 0,
        },
    }


def _is_libultra(rel: str) -> bool:
    """True for SDK files, whose declarations form the libultra group."""
    return rel.startswith(LIBULTRA_PREFIXES)


def _source_files(root: Path, version: str = "us") -> list[Path]:
    """Every .h and .c file under the scanned roots, excluding the other view's variants, in path order.

    The EU view reads only the .c files of src/ that the PAL build compiles (versions.c_files).
    """
    variant = versions.other_variant(version)
    pal_sources = set(versions.c_files(root, version)) if version == "eu" else None
    found: list[Path] = []
    for top in SOURCE_ROOTS:
        base = root / top
        if base.is_dir():
            found.extend(
                p for p in base.rglob("*")
                if p.is_file() and p.suffix in SOURCE_SUFFIXES and variant not in p.name
                and (pal_sources is None or top != "src" or p.suffix != ".c" or p in pal_sources)
            )
    return sorted(found, key=lambda p: p.relative_to(root).as_posix())


def _scan_repo(root: Path, version: str = "us") -> list[_Decl]:
    """Parse every scanned file of the view and return all named type declarations."""
    defines = DEFINES_BY_VERSION[versions.check_version(version)]
    decls: list[_Decl] = []
    for path in _source_files(root, version):
        rel = path.relative_to(root).as_posix()
        text = path.read_text(encoding="utf-8", errors="replace")
        code, comments = _strip_comments(text)
        toks = _tokenise(_active_code(code, defines))
        decls.extend(_collect_range(rel, toks, 0, len(toks), comments))
    return decls


def _strip_comments(text: str) -> tuple[str, dict[int, list[str]]]:
    """Blank comments and keep line count. Returns the code and comment bodies keyed by start line."""
    pieces: list[str] = []
    comments: dict[int, list[str]] = {}
    line = 1
    last = 0
    for match in _SCAN.finditer(text):
        gap = text[last:match.start()]
        pieces.append(gap)
        line += gap.count("\n")
        token = match.group(0)
        newlines = token.count("\n")
        if token.startswith("//") or token.startswith("/*"):
            body = token[2:] if token.startswith("//") else token[2:-2]
            comments.setdefault(line, []).append(body.strip())
            pieces.append("\n" * newlines + " ")
        else:
            pieces.append(token)
        line += newlines
        last = match.end()
    pieces.append(text[last:])
    return "".join(pieces), comments


def _active_code(code: str, defines: frozenset[str] = US_DEFINES) -> list[str]:
    """Return the code lines with directives and inactive branches blanked. Line count is preserved."""
    stack: list[_Frame] = []
    out: list[str] = []
    continued = False
    for raw in code.split("\n"):
        if continued:
            continued = raw.rstrip().endswith("\\")
            out.append("")
            continue
        match = _DIRECTIVE.match(raw)
        if match is None:
            active = not stack or stack[-1].active
            out.append(raw if active else "")
            continue
        continued = raw.rstrip().endswith("\\")
        _apply_directive(match.group(1), match.group(2).strip(), stack, defines)
        out.append("")
    return out


def _apply_directive(name: str, rest: str, stack: list[_Frame], defines: frozenset[str] = US_DEFINES) -> None:
    """Update the conditional stack for one preprocessor directive."""
    if name in ("if", "ifdef", "ifndef"):
        parent = not stack or stack[-1].active
        cond = _condition(name, rest, defines)
        stack.append(_Frame(parent=parent, taken=cond, active=parent and cond))
    elif name == "elif" and stack:
        frame = stack[-1]
        cond = _condition("if", rest, defines)
        frame.active = frame.parent and not frame.taken and cond
        frame.taken = frame.taken or cond
    elif name == "else" and stack:
        frame = stack[-1]
        frame.active = frame.parent and not frame.taken
        frame.taken = True
    elif name == "endif" and stack:
        stack.pop()


def _condition(kind: str, rest: str, defines: frozenset[str] = US_DEFINES) -> bool:
    """Truth of a conditional. Unreadable conditions are treated as true, so the first branch is kept."""
    if kind in ("ifdef", "ifndef"):
        ident = re.match(r"\w+", rest)
        if ident is None:
            return True
        defined = ident.group(0) in defines
        return defined if kind == "ifdef" else not defined
    value = _evaluate(rest, defines)
    return True if value is None else value


def _evaluate(text: str, defines: frozenset[str] = US_DEFINES) -> bool | None:
    """Evaluate a #if expression with `defines` defined and all other macros undefined. None if unreadable."""
    tokens = _tokenise_expr(text)
    if not tokens:
        return None
    pos = [0]

    def peek() -> str | None:
        return tokens[pos[0]] if pos[0] < len(tokens) else None

    def take() -> str:
        if pos[0] >= len(tokens):
            raise _ExprError("unexpected end of condition")
        pos[0] += 1
        return tokens[pos[0] - 1]

    def primary() -> bool:
        tok = take()
        if tok == "!":
            return not primary()
        if tok == "(":
            value = or_expr()
            if take() != ")":
                raise _ExprError("missing )")
            return value
        if tok == "defined":
            if peek() == "(":
                take()
                name = take()
                if take() != ")":
                    raise _ExprError("missing ) after defined")
            else:
                name = take()
            return name in defines
        if tok[0].isdigit():
            return int(tok, 0) != 0 if tok[:2].lower() == "0x" else int(tok, 10) != 0
        if re.fullmatch(r"\w+", tok):
            return tok in defines
        raise _ExprError(f"unexpected token {tok!r}")

    def and_expr() -> bool:
        value = primary()
        while peek() == "&&":
            take()
            value = primary() and value
        return value

    def or_expr() -> bool:
        value = and_expr()
        while peek() == "||":
            take()
            value = and_expr() or value
        return value

    try:
        result = or_expr()
    except (_ExprError, ValueError):
        return None
    return result if pos[0] == len(tokens) else None


def _tokenise_expr(text: str) -> list[str]:
    """Split a #if expression into tokens. Empty list when it contains characters the evaluator does not know."""
    tokens: list[str] = []
    pos = 0
    while True:
        match = _EXPR_TOKEN.match(text, pos)
        if match is None:
            return tokens if text[pos:].strip() == "" else []
        tokens.append(match.group(1))
        pos = match.end()


def _tokenise(lines: list[str]) -> list[_Tok]:
    """Tokenise the active code lines, keeping each token's line number."""
    toks: list[_Tok] = []
    for lineno, line in enumerate(lines, start=1):
        toks.extend(_Tok(m.group(0), lineno) for m in _TOKEN.finditer(line))
    return toks


def _is_ident(text: str) -> bool:
    """True for a C identifier token."""
    return re.fullmatch(r"[A-Za-z_]\w*", text) is not None


def _match_close(toks: list[_Tok], open_idx: int) -> int:
    """Index of the '}' that closes the '{' at open_idx (last token index if unbalanced)."""
    depth = 0
    for k in range(open_idx, len(toks)):
        if toks[k].text == "{":
            depth += 1
        elif toks[k].text == "}":
            depth -= 1
            if depth == 0:
                return k
    return len(toks) - 1


def _read_declaration(toks: list[_Tok], start: int, limit: int) -> tuple[list, int, list[tuple[int, int]]]:
    """Read one declaration from start, stopping before limit.

    Returns (parts, end, blocks). parts holds token indexes (int) and _Body records. end is the index of the
    terminating ';', or the closing '}' of a function or code block, or limit when neither is found. blocks
    lists the (open, close) token indexes of every brace group that is not a struct, union or enum body.
    """
    parts: list = []
    blocks: list[tuple[int, int]] = []
    prev = ""
    k = start
    while k < limit:
        text = toks[k].text
        if text == ";":
            return parts, k, blocks
        if text in SPECIFIERS:
            j = k + 1
            tag = None
            if j < limit and _is_ident(toks[j].text):
                tag = toks[j].text
                j += 1
            if j < limit and toks[j].text == "{":
                close = _match_close(toks, j)
                parts.append(_Body(text, tag, j, close))
                prev = "}"
                k = close + 1
                continue
        if text == "{":
            close = _match_close(toks, k)
            blocks.append((k, close))
            if prev == ")":
                return parts, close, blocks
            prev = "}"
            k = close + 1
            continue
        parts.append(k)
        prev = text
        k += 1
    return parts, limit, blocks


def _collect_range(rel: str, toks: list[_Tok], start: int, limit: int,
                   comments: dict[int, list[str]]) -> list[_Decl]:
    """All named type declarations in toks[start:limit], including those inside function and code blocks."""
    decls: list[_Decl] = []
    i = start
    while i < limit:
        parts, end, blocks = _read_declaration(toks, i, limit)
        decls.extend(_declare(rel, toks, parts, end, comments))
        for open_idx, close_idx in blocks:
            decls.extend(_collect_range(rel, toks, open_idx + 1, close_idx, comments))
        i = end + 1
    return decls


def _declare(rel: str, toks: list[_Tok], parts: list, end: int,
             comments: dict[int, list[str]]) -> list[_Decl]:
    """Turn one file-scope declaration into type records."""
    end_line = toks[min(end, len(toks) - 1)].line
    marker = _marker(comments.get(end_line, ()))
    bodies = [p for p in parts if isinstance(p, _Body)]
    words = [p for p in parts if isinstance(p, int)]
    libultra = _is_libultra(rel)
    if any(toks[p].text == "typedef" for p in words):
        declared: list[_Decl] = []
        declarator_words = [p for p in words if toks[p].text != "typedef"]
        for idx, seg in enumerate(_split_commas(toks, declarator_words)):
            hit = _declarator_name(toks, seg, need_type=not bodies and idx == 0)
            if hit is None:
                continue
            body = bodies[0] if bodies and idx == 0 else None
            kind = body.kind if body is not None else "typedef"
            declared.append(_make_decl(hit.text, kind, rel, hit.line, marker, body, toks, comments, libultra))
        return declared
    return [
        _make_decl(body.tag, body.kind, rel, toks[body.open - 1].line, marker, body, toks, comments, libultra)
        for body in bodies
        if body.tag is not None
    ]


def _make_decl(name: str, kind: str, rel: str, line: int, marker: _Marker, body: _Body | None,
               toks: list[_Tok], comments: dict[int, list[str]], libultra: bool) -> _Decl:
    """Build one _Decl, reading the members of its body when it has one."""
    if body is None:
        return _Decl(name, kind, rel, line, marker, False, (), (), libultra)
    if body.kind == "enum":
        return _Decl(name, kind, rel, line, marker, True, (), tuple(_enumerators(toks, body, comments)), libultra)
    return _Decl(name, kind, rel, line, marker, True, tuple(_body_fields(toks, body, comments)), (), libultra)


def _body_fields(toks: list[_Tok], body: _Body, comments: dict[int, list[str]]) -> list[_Member]:
    """Fields of a struct or union body, nested anonymous members flattened into this body."""
    result: list[_Member] = []
    i = body.open + 1
    while i < body.close:
        parts, end, _ = _read_declaration(toks, i, body.close)
        result.extend(_member_fields(toks, parts, comments))
        i = end + 1
    return result


def _member_fields(toks: list[_Tok], parts: list, comments: dict[int, list[str]]) -> list[_Member]:
    """Fields declared by one member line: nested bodies' members, then the declarators."""
    nested = [p for p in parts if isinstance(p, _Body)]
    words = [p for p in parts if isinstance(p, int)]
    result: list[_Member] = []
    for body in nested:
        if body.kind != "enum":
            result.extend(_body_fields(toks, body, comments))
    for idx, seg in enumerate(_split_commas(toks, words)):
        hit = _declarator_name(toks, seg, need_type=not nested and idx == 0)
        if hit is not None:
            result.append(_Member(hit.text, hit.line, _marker(comments.get(hit.line, ()))))
    return result


def _enumerators(toks: list[_Tok], body: _Body, comments: dict[int, list[str]]) -> list[_Member]:
    """Enumerator names of an enum body, with their marker from the name's line."""
    result: list[_Member] = []
    for seg in _split_commas(toks, list(range(body.open + 1, body.close))):
        head = toks[seg[0]]
        if _is_ident(head.text):
            result.append(_Member(head.text, head.line, _marker(comments.get(head.line, ()))))
    return result


def _split_commas(toks: list[_Tok], idxs: list[int]) -> list[list[int]]:
    """Split token indexes at commas that are outside parentheses and brackets. Empty segments are dropped."""
    segments: list[list[int]] = [[]]
    depth = 0
    for i in idxs:
        text = toks[i].text
        if text in ("(", "["):
            depth += 1
        elif text in (")", "]"):
            depth -= 1
        if text == "," and depth == 0:
            segments.append([])
        else:
            segments[-1].append(i)
    return [seg for seg in segments if seg]


def _skip_group(texts: list[str], k: int) -> int:
    """Index just past the parenthesised group that opens at k."""
    depth = 0
    for j in range(k, len(texts)):
        if texts[j] == "(":
            depth += 1
        elif texts[j] == ")":
            depth -= 1
            if depth == 0:
                return j + 1
    return len(texts)


def _declarator_name(toks: list[_Tok], idxs: list[int], need_type: bool) -> _Tok | None:
    """The declared name in one declarator segment, or None when the segment declares no name.

    A function-pointer declarator `(*name)` names the identifier after `*`. Otherwise the name is the last
    identifier before any `[`, `:` or `=`, ignoring attribute groups. need_type requires at least two
    identifiers (a type and a name), which rejects unnamed bitfields such as `u32 : 3`.
    """
    texts = [toks[i].text for i in idxs]
    for a in range(len(texts) - 2):
        if texts[a] == "(" and texts[a + 1] == "*" and _is_ident(texts[a + 2]):
            return toks[idxs[a + 2]]
    ids: list[_Tok] = []
    k = 0
    while k < len(texts):
        text = texts[k]
        if text in ("[", ":", "="):
            break
        if text == "(":
            k = _skip_group(texts, k)
            continue
        if _is_ident(text) and text not in ATTRIBUTE_WORDS:
            ids.append(toks[idxs[k]])
        k += 1
    if not ids or (need_type and len(ids) < 2):
        return None
    return ids[-1]


def _marker(comment_bodies) -> _Marker:
    """Parse the marker from the comments on a line. Missing parts are None."""
    text = " ".join(comment_bodies)
    old = _OLD_NAME.search(text)
    src = _SRC_TAG.search(text)
    return _Marker(
        old=old.group(1) if old else None,
        src=src.group(1) if src else None,
        tier=src.group(2) if src and src.group(2) else None,
    )
