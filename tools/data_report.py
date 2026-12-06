#!/usr/bin/env python3
"""data_report.py - how much of the US (or EU) ROM's data is defined, from the splat config, with a weekly history.

The counting lives in tools/data_coverage/: segments.py for the ROM bytes, variables.py for how well typed the global
variables are (by count, and by bytes from --sizes, the build's symbol sizes, when given). Two data figures per build:
code_reachable (data outside the ROM ranges of the top-level segments tagged `# data: asset` in bh.<version>.yaml) and
whole_rom (data across the whole ROM). Defined means written in C or extracted to a known format.

History: one point per week from 2026-02-01, from the newest commit in that week that changed bh.<version>.yaml; a week
without such a commit carries the previous point forward. Old configs have no tags and were split and named
differently, so today's asset ranges (ROM offsets, which do not move) are applied to them. A config that cannot be read
or parsed carries the previous point forward too.

Usage:
  python3 tools/data_report.py [--version {us,eu}]                  print the headline figures
  python3 tools/data_report.py [--version {us,eu}] --output docs/data.json [--no-history]
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from datetime import date, datetime, timedelta, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from tools.data_coverage import segments, variables  # noqa: E402

HISTORY_START = date(2026, 2, 1)


def git(root: Path, *args: str) -> str:
    """stdout of a git command in `root`, or "" when it fails."""
    try:
        result = subprocess.run(["git", *args], cwd=root, capture_output=True, text=True, encoding="utf-8",
                                errors="replace", check=False, timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return ""
    return result.stdout if result.returncode == 0 else ""


def weekly_commits(root: Path, path: str, start: date) -> dict:
    """{week start: newest commit in that week that changed `path`}, for the weeks from `start`."""
    out: dict = {}
    for line in git(root, "log", "--format=%H|%ad", "--date=short", f"--since={start.isoformat()}", "--",
                    path).splitlines():
        sha, _, day = line.partition("|")
        try:
            when = date.fromisoformat(day.strip())
        except ValueError:
            continue
        if when < start:
            continue
        week = start + timedelta(days=(when - start).days // 7 * 7)
        out.setdefault(week, sha.strip())  # git log is newest first, so the first commit seen is the week's newest
    return out


def history_point(text: str, ranges: list) -> dict | None:
    """The two defined figures of one old config under today's asset ranges, or None when it cannot be parsed."""
    try:
        record = segments.summarise(text, ranges)
    except Exception:  # noqa: BLE001 - any unreadable old config carries the previous point forward
        return None
    return {key: {"defined": record[key]["defined"], "data": record[key]["data"],
                  "defined_pct": record[key]["defined_pct"]} for key in ("code_reachable", "whole_rom")}


def build_history(root: Path, version: str, ranges: list, today: date | None = None) -> list:
    """Weekly points from HISTORY_START to today (see the module docstring)."""
    path = f"bh.{version}.yaml"
    today = today or datetime.now(timezone.utc).date()
    commits = weekly_commits(root, path, HISTORY_START)
    baseline = git(root, "log", "-1", "--format=%H", f"--before={HISTORY_START.isoformat()}T00:00:00", "--",
                   path).strip()
    previous = None
    if baseline:
        point = history_point(git(root, "show", f"{baseline}:{path}"), ranges)
        if point:
            previous = {"commit": baseline[:7], **point}
    history = []
    week = HISTORY_START
    while week <= today:
        sha = commits.get(week)
        point = history_point(git(root, "show", f"{sha}:{path}"), ranges) if sha else None
        if point:
            previous = {"commit": sha[:7], **point}
        if previous:
            history.append({"date": week.isoformat(), **previous})
        week += timedelta(days=7)
    return history


def load_sizes(path: Path | None) -> dict | None:
    """The {name: size} JSON of tools/symbol_sizes.py, or None when no file is given or it cannot be read."""
    if path is None:
        return None
    try:
        sizes = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        print(f"symbol sizes not used ({path}: {error})", file=sys.stderr)
        return None
    return sizes if isinstance(sizes, dict) and sizes else None


def report(root: Path, version: str, with_history: bool = True, sizes: dict | None = None) -> dict:
    """The data.json document of one build."""
    text = (root / f"bh.{version}.yaml").read_text(encoding="utf-8")
    record = segments.summarise(text)
    head = git(root, "rev-parse", "HEAD").strip() or None
    return {
        "generated": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "commit": head,
        "version": version,
        "segments": record,
        "variables": variables.collect(root, version, sizes),
        "history": build_history(root, version, segments.asset_ranges(text)) if with_history else [],
    }


def main() -> int:
    """Command-line entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--version", choices=("us", "eu"), default="us", help="which build: us (NTSC) or eu (PAL)")
    parser.add_argument("--output", type=Path, help="write JSON here instead of printing the figures")
    parser.add_argument("--no-history", action="store_true", help="skip the weekly history")
    parser.add_argument("--sizes", type=Path,
                        help="symbol sizes from tools/symbol_sizes.py; without it, sizes come from the declarations")
    args = parser.parse_args()
    doc = report(args.repo_root, args.version, not args.no_history and args.output is not None,
                 load_sizes(args.sizes))
    if args.output:
        args.output.write_text(json.dumps(doc, indent=2) + "\n", encoding="utf-8")
        print(f"wrote {args.output}")
        return 0
    for key in ("code_reachable", "whole_rom"):
        figure = doc["segments"][key]
        print(f"{key:<15} {figure['defined_pct']:6.2f}% defined  ({figure['defined']} / {figure['data']} data bytes)")
    typing = doc["variables"]["all"]
    print(f"variables       {typing['total']}: typed {typing['typed']['count']}, scalar {typing['scalar']['count']}, "
          f"raw {typing['raw']['count']}, unsized {typing['unsized']} (sizes from {typing['sizes_from']})")
    if doc["segments"]["other_types"]:
        print("unclassified segment types: " + ", ".join(doc["segments"]["other_types"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
