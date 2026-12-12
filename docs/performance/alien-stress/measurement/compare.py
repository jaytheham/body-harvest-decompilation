#!/usr/bin/env python3
"""Print before/after Markdown from two alien-stress profile prefixes."""

import argparse
import csv
import json
import statistics
from pathlib import Path


def read_run(prefix):
    timers = json.loads(Path(f"{prefix}_timers.json").read_text(encoding="utf-8"))
    with Path(f"{prefix}_functions.csv").open(encoding="utf-8", newline="") as handle:
        functions = {row["name"]: row for row in csv.DictReader(handle)}
    return timers, functions


def timer_stats(run, index):
    values = sorted(row[index] / 46875 for row in run["rows"] if row[1] == 1 and row[index] > 0)
    return len(values), statistics.mean(values), statistics.median(values), values[int(len(values) * .95)], max(values)


def table(heading, rows):
    print(f"| {heading} | Before | After | Change |")
    print("|---|---:|---:|---:|")
    for name, before, after, decimals in rows:
        print(f"| {name} | {before:.{decimals}f} | {after:.{decimals}f} | {after - before:+.{decimals}f} |")
    print()


def compare(before_prefix, after_prefix, names):
    before, before_functions = read_run(before_prefix)
    after, after_functions = read_run(after_prefix)
    if before["gameFrames"] != after["gameFrames"]:
        raise ValueError("The two profiles must cover the same number of game frames")

    print("## Frame timings\n")
    rows = [("Game frames", before["gameFrames"], after["gameFrames"], 0),
            ("Video fields", before["fields"], after["fields"], 0),
            ("Frame rate (fps)", *(run["gameFrames"] * 59.826 / run["fields"] for run in (before, after)), 2)]
    for index, timer in ((3, "CPU preparation"), (4, "Graphics task latency")):
        old_stats = timer_stats(before, index)
        new_stats = timer_stats(after, index)
        for label, old, new in zip(("samples", "mean (ms)", "median (ms)", "p95 (ms)", "max (ms)"), old_stats, new_stats):
            rows.append((f"{timer} {label}", old, new, 0 if label == "samples" else 3))
    table("Metric", rows)

    print("## Alien counts\n")
    print("| Metric (start / mid / end) | Before | After |")
    print("|---|---:|---:|")
    for label in ("alive", "active", "inView"):
        counts = [" / ".join(str(run["stats"][phase][label]) for phase in ("start", "mid", "end"))
                  for run in (before, after)]
        print(f"| {label} | {counts[0]} | {counts[1]} |")
    print()

    print("## Per-function profile\n")
    print("A dash means the function was absent from the profile. Its work can be included in a caller.\n")
    print("| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |")
    print("|---|---:|---:|---:|")
    for name in names:
        values = []
        for column in ("calls", "excl_us", "incl_us"):
            values.append(" / ".join(f"{float(rows[name][column]):.2f}" if name in rows else "-"
                                     for rows in (before_functions, after_functions)))
        print(f"| `{name}` | {' | '.join(values)} |")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("before", help="prefix of the baseline profile")
    parser.add_argument("after", help="prefix of the variant profile")
    parser.add_argument("functions", nargs="+", help="hotspot and caller names to compare")
    args = parser.parse_args()
    compare(args.before, args.after, args.functions)
