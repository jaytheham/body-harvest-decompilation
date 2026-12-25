#!/usr/bin/env python3
"""Per-function CPU time on the console from an SC64_TRACE_PC capture (docs/performance/summercart64.md).

Usage: sc64_pc_report.py <capture.log> <map of the ROM> [rows] [function...]

Prints the functions with the most samples, as ms per frame (the frame count comes from the capture's window markers)
and percent of the busy time. Static functions count towards the global symbol before them. With function names, also
prints their samples by address, to look up in a disassembly.
"""
import bisect
import re
import sys

SAMPLE_MS = 23431 / 46875


def load_symbols(path):
    symbols = []
    keep = True
    for line in open(path, encoding="utf-8", errors="replace"):
        section = re.match(r"\.(\w+)", line)
        if section:
            name = section[1]
            keep = not name.startswith("overlay_") or name.startswith(("overlay_gameplay_outside", "overlay_level_greece"))
        symbol = re.match(r"\s+0x([0-9a-f]{8,16})\s+([A-Za-z_][\w.$]*)\s*$", line)
        if symbol and keep:
            symbols.append((int(symbol[1], 16) & 0xFFFFFFFF, symbol[2]))
    return sorted(symbols)


def main(log, map_path, rows="40", *functions):
    symbols = load_symbols(map_path)
    addresses = [address for address, _ in symbols]
    counts, samples = {}, {}
    idle = other = 0
    window = []
    for line in open(log, encoding="utf-8", errors="replace"):
        parts = line.split()
        if parts[:1] == ["P"] and len(parts) == 3:
            address, count = int(parts[1], 16), int(parts[2], 16)
            index = bisect.bisect_right(addresses, address + 15) - 1
            name = symbols[index][1] if index >= 0 else "?"
            counts[name] = counts.get(name, 0) + count
            samples.setdefault(name, []).append((address, count))
        elif parts[:1] == ["I"] and len(parts) == 3:
            idle, other = int(parts[1], 16), int(parts[2], 16)
        elif parts[:1] == ["DEMO_WINDOW"]:
            window.append(int(parts[1], 16))
    frames = window[1] - window[0]
    busy = sum(counts.values()) + other
    print(f"{frames} frames, per frame: busy {busy * SAMPLE_MS / frames:.2f} ms, idle {idle * SAMPLE_MS / frames:.2f} ms")
    for name, count in sorted(counts.items(), key=lambda item: -item[1])[:int(rows)]:
        print(f"{count * SAMPLE_MS / frames:7.3f} ms {100 * count / busy:5.1f}%  {name}")
    for name in functions:
        print(f"\n{name}")
        for address, count in samples.get(name, []):
            print(f"  {address:08x} {count}")


if __name__ == "__main__":
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
