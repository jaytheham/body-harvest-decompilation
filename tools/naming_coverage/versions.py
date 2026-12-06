"""
versions.py - which source files and which #if branches each naming-coverage view reads.

Two views exist: "us" (the NTSC build, the default) and "eu" (the PAL build). The source set and the version-branch
reading are taken from tools/progress.py, so this count and the progress pages agree on what each build compiles:

- C files: "us" reads every `src/**/*.c`; "eu" reads the PAL source set of `progress.eu_source_roots()` (src/core and
  the files named in shared_overlay_files.txt).
- Headers: every view reads every header its collector scans, because the PAL build uses the NTSC declarations
  (include/common.eu.h). A file whose name contains `.eu.` is read by the EU view only and one containing `.us.` by the
  US view only.
- Branches: `#if`/`#ifdef`/`#ifndef`/`#elif`/`#else` on VERSION_US and VERSION_EU are evaluated with the view's
  macro defined, as `progress.ntsc_definitions()` does for NTSC. Every other condition (NON_MATCHING included) keeps
  all its branches as written, in both views, so a NON_MATCHING C body is a definition in both.
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from tools.progress import (  # noqa: E402
    EU_DEFINES,
    NTSC_DEFINITION_MACROS,
    eu_source_roots,
    root_files,
    scan_active_branches,
)

VERSIONS = ("us", "eu")
US_DEFINES = frozenset({"VERSION_US"})

_DIRECTIVE_RE = re.compile(r"^\s*#")


def check_version(version: str) -> str:
    """Return `version` when it is a known view, else raise ValueError."""
    if version not in VERSIONS:
        raise ValueError(f"unknown version {version!r}; expected one of {', '.join(VERSIONS)}")
    return version


def version_defines(version: str) -> frozenset:
    """The version macro the view's build defines: {VERSION_US} or {VERSION_EU}."""
    return EU_DEFINES if check_version(version) == "eu" else US_DEFINES


def c_files(root: Path, version: str) -> list:
    """The C files the view's build compiles, sorted by repo-relative path; missing roots are skipped."""
    root = Path(root)
    if check_version(version) == "us":
        return sorted((root / "src").rglob("*.c"))
    found = set()
    for rel in eu_source_roots(str(root)):
        path = root / rel
        if path.exists():
            found.update(root_files(path))
    return sorted(found, key=lambda p: p.relative_to(root).as_posix())


def other_variant(version: str) -> str:
    """The file-name infix of the other view's variant files: `.eu.` for the US view, `.us.` for the EU one."""
    return ".eu." if check_version(version) == "us" else ".us."


def version_branches(text: str, version: str) -> str:
    """`text` with the version branches the view's build does not compile blanked; line count kept.

    Only the directives of version groups are blanked here; see blank_directives for the rest. Raises ValueError
    when `text` holds a line break other than `\\n` (scan_active_branches splits on those too, which would shift
    every later line number).
    """
    lines = scan_active_branches(text, version_defines(version), NTSC_DEFINITION_MACROS,
                                 count_non_matching=False)[0].split("\n")
    total = text.count("\n") + 1
    if len(lines) > total:
        raise ValueError("text holds a line break other than \\n; line numbers would shift")
    return "\n".join(lines + [""] * (total - len(lines)))


def blank_directives(text: str) -> str:
    """Blank every preprocessor directive line, including backslash-continued lines; line count kept."""
    lines = text.split("\n")
    continued = False
    for index, line in enumerate(lines):
        if continued or _DIRECTIVE_RE.match(line):
            continued = line.rstrip().endswith("\\")
            lines[index] = ""
    return "\n".join(lines)
