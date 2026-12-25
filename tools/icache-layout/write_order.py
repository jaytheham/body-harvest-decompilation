#!/usr/bin/env python3
"""Write a searched layout to link_order.us.txt and link_order.eu.txt, keeping their comments.

Usage: write_order.py <units> <state>     (from the repository's root)

Objects of the outside overlay that the search padded get an "@<cache index>" (tools/link_order.py).
"""
import sys


def main(units_path, state_path):
    start, size = {}, {}
    for line in open(units_path):
        first, end, name, _ = line.split()
        start.setdefault(name, int(first, 16))
        size[name] = int(end, 16) - start[name]
    lines = []
    address = None
    for line in open(state_path):
        name, pad = line.split()
        if "/overlay_gameplay/outside/" in name:
            address = start[name] if address is None else address + int(pad)
            lines.append(f"{name} @{address & 0x3FFF:#06x}" if int(pad) else name)
            address += size[name]
        else:
            lines.append(name)
    for version in ("us", "eu"):
        path = f"link_order.{version}.txt"
        old = open(path, encoding="utf-8").read().splitlines()
        new = [line.replace("asm/", "asm.eu/", 1) if version == "eu" and line.startswith("asm/") else line for line in lines]
        if {line.split(" @")[0] for line in new} != {line.split(" @")[0] for line in old if line and not line.startswith("#")}:
            sys.exit(f"{path} lists other objects than {state_path}")
        with open(path, "w", encoding="utf-8", newline="\n") as file:
            file.write("\n".join([line for line in old if line.startswith("#")] + new) + "\n")
    print(f"code ends at {address:#x}")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
