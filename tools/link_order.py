#!/usr/bin/env python3
"""Rewrite the .text link order of a splat linker script from an order file.

Usage: link_order.py <in.ld> <order.txt> <out.ld>

The order file lists objects as the linker script names them, without the leading build/ (or build.eu/) and
the (.text) selector (src/core/1050.c.o, lib/libultra_rom.a:bzero.o), one per line. Within each
run of .text input lines, the objects the file lists take the run's listed slots in the file's
order; unlisted objects keep their slots. Only code moves: data, rodata and bss keep their
order, and each segment's start and end symbols stay where they are.

"<object> @<index>" also pads the code before the object so that it starts at that address modulo
the 16 KiB instruction cache. This keeps the object's place in the cache while the code before it
changes size, as long as the padding lasts. When it has run out, reaching the index again would take
almost a whole cache's worth of padding, so nothing is padded and the object follows on directly:
the build still works, but it is time to search for a new order.

link_order.us.txt groups the code that runs together in outdoor gameplay so that it competes
less for the 16 KB instruction cache (see tools/link_order_notes.md).
"""
import re
import sys

ICACHE_SIZE = 0x4000
MAX_PAD = 0x2000
CORE_TEXT_START = 0x80000400 & (ICACHE_SIZE - 1)
TEXT = re.compile(r'^(\s+)(build(?:\.eu)?)/(\S+)\(\.text\);\s*$')


def main(source, order_path, target):
    lines = open(source, encoding="utf-8").read().split("\n")
    order = [line.strip() for line in open(order_path, encoding="utf-8") if line.strip() and not line.startswith("#")]
    phases = {}
    for k, line in enumerate(order):
        if "@" in line:
            order[k], phase = line.split("@")
            order[k] = order[k].strip()
            phases[order[k]] = int(phase, 16)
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
            if name in phases:
                # A difference of two addresses, because ld adds the section's address to an absolute value.
                offset = "(ABSOLUTE(.) - ABSOLUTE(_coreSegmentTextStart))"
                pad = f"(({phases[name] - CORE_TEXT_START:#x} - {offset}) & {ICACHE_SIZE - 1:#x})"
                run[slot] = f"{indent}. += {pad} * ({pad} < {MAX_PAD:#x});\n{run[slot]}"
        lines[start:i] = run
    open(target, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
    print(f"link order: {moved} objects moved", file=sys.stderr)


if __name__ == "__main__":
    main(*sys.argv[1:4])
