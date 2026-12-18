#!/usr/bin/env python3
"""Rewrite the .text link order of a splat linker script from an order file.

Usage: link_order.py <in.ld> <order.txt> <out.ld>

The order file lists objects as the linker script names them, without the leading build/ (or build.eu/) and
the (.text) selector (src/core/1050.c.o, lib/libultra_rom.a:bzero.o), one per line. Within each
run of .text input lines, the objects the file lists take the run's listed slots in the file's
order; unlisted objects keep their slots. Only code moves: data, rodata and bss keep their
order, and each segment's start and end symbols stay where they are.

link_order.us.txt groups the code that runs together in outdoor gameplay so that it competes
less for the 16 KB instruction cache (see tools/link_order_notes.md).
"""
import re
import sys

TEXT = re.compile(r'^(\s+)(build(?:\.eu)?)/(\S+)\(\.text\);\s*$')


def main(source, order_path, target):
    lines = open(source, encoding="utf-8").read().split("\n")
    order = [line.strip() for line in open(order_path, encoding="utf-8") if line.strip() and not line.startswith("#")]
    rank = {name: index for index, name in enumerate(order)}
    i = 0
    moved = 0
    while i < len(lines):
        if not TEXT.match(lines[i]):
            i += 1
            continue
        start = i
        while i < len(lines) and TEXT.match(lines[i]):
            i += 1
        run = lines[start:i]
        names = [TEXT.match(line).group(3) for line in run]
        prefix = TEXT.match(run[0]).group(2)
        slots = [k for k, name in enumerate(names) if name in rank]
        listed = sorted((names[k] for k in slots), key=rank.get)
        indent = TEXT.match(run[0]).group(1)
        for slot, name in zip(slots, listed):
            if names[slot] != name:
                moved += 1
            run[slot] = f"{indent}{prefix}/{name}(.text);"
        lines[start:i] = run
    open(target, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
    print(f"link order: {moved} objects moved", file=sys.stderr)


if __name__ == "__main__":
    main(*sys.argv[1:4])
