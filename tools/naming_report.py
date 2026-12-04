#!/usr/bin/env python3
"""naming_report.py - how much of the US (or EU) build has real names, and where those names came from.

Counts functions, globals, types, struct fields and enum members that still carry a placeholder (func_..., D_...,
Unk..., unk.., *_UNK..) against those with a real name, and splits the named ones by the source tag and confidence
of their marker (docs/naming-conventions.md). Globals named D_ plus 6 or 7 hex digits are splat segment-address
placeholders and are counted in their own segment_address bucket; every kind carries the key (0 outside globals).
The counting lives in tools/naming_coverage/. --version eu counts what the PAL build compiles
(tools/naming_coverage/versions.py); the JSON has the same shape for both versions.

Usage:
  python3 tools/naming_report.py [--version {us,eu}]   print a summary table
  python3 tools/naming_report.py [--version {us,eu}] --output docs/naming.json [--items]
                                                         write the totals (and, with --items, every item) as JSON
"""

import argparse
import json
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from tools.naming_coverage import functions, types, variables  # noqa: E402

KINDS = ("functions", "globals", "types", "fields", "enum_members")


def collect_all(root: Path, version: str = "us") -> dict:
    """Run every collector for one build view ("us" or "eu") and return {kind: result} in KINDS order."""
    found = {"functions": functions.collect(root, version), "globals": variables.collect(root, version)}
    found.update(types.collect(root, version))
    return {kind: found[kind] for kind in KINDS}


def git_head(root: Path) -> str | None:
    """The checked-out commit, or None outside a git checkout."""
    try:
        return subprocess.run(["git", "rev-parse", "HEAD"], cwd=root, capture_output=True, text=True,
                              check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def without_items(result: dict) -> dict:
    """A collector result without its per-item list."""
    return {key: value for key, value in result.items() if key != "items"}


def percent(part: int, whole: int) -> str:
    """part/whole as a percentage with one decimal, or '-' when whole is 0."""
    return f"{100.0 * part / whole:.1f}%" if whole else "-"


def summary(results: dict) -> str:
    """A plain-text table of the headline numbers."""
    header = (f"{'kind':<14}{'total':>8}{'named':>8}{'seg addr':>9}{'unnamed':>9}{'named %':>9}"
              "   game only (no libultra)   sources")
    lines = [header, "-" * len(header)]
    for kind, result in results.items():
        game = result.get("excluding_libultra")
        game_text = f"{game['named']}/{game['total']} {percent(game['named'], game['total'])}" if game else "-"
        sources = " ".join(f"{name}={count}" for name, count in result["by_source"].items() if count)
        lines.append(f"{kind:<14}{result['total']:>8}{result['named']:>8}{result.get('segment_address', 0):>9}"
                     f"{result['unnamed']:>9}{percent(result['named'], result['total']):>9}   {game_text:<24}"
                     f"  {sources}")
    return "\n".join(lines)


def main() -> int:
    """Command-line entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--version", choices=("us", "eu"), default="us",
                        help="which build to count: us (NTSC, the default) or eu (PAL)")
    parser.add_argument("--output", type=Path, help="write JSON here instead of printing the summary")
    parser.add_argument("--items", action="store_true", help="include every counted item in the JSON")
    args = parser.parse_args()

    results = collect_all(args.repo_root, args.version)
    if args.output is None:
        print(summary(results))
        return 0
    document = {
        "generated": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "commit": git_head(args.repo_root),
        "version": args.version,
        "kinds": results if args.items else {kind: without_items(result) for kind, result in results.items()},
    }
    args.output.write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8", newline="\n")
    print(f"wrote {args.output}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
