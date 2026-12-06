#!/usr/bin/env python3
"""symbol_sizes.py - the size of every sized data symbol in a build's object files, for the Data tab's variable figures.

Reads the symbol tables of every *.o under a build directory (stdlib only) and writes {name: size} for each STT_OBJECT
symbol with a non-zero size; a name seen more than once keeps its largest size. The sizes come from the compiler, so
a struct's size is exact. IDO writes an uninitialised global (BSS) as an undefined STT_OBJECT that carries its size and
leaves the linker to place it, so sized undefined objects are kept too; the linked ELF has lost those sizes.

The build workflow runs it on the objects it has just built and uploads the result; the Pages workflow passes it to
tools/data_report.py, which weights the variable typing by these sizes.

Usage:
  python3 tools/symbol_sizes.py build --output symbol_sizes.us.json
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

STT_OBJECT = 1
SHT_SYMTAB = 2


def object_sizes(elf: bytes) -> dict:
    """{name: size} of the sized STT_OBJECT symbols of an ELF32 or ELF64 image, either byte order, defined or not."""
    if elf[:4] != b"\x7fELF":
        raise ValueError("not an ELF file")
    is64 = elf[4] == 2
    endian = ">" if elf[5] == 2 else "<"
    if is64:
        shoff, = struct.unpack_from(endian + "Q", elf, 0x28)
        shentsize, shnum = struct.unpack_from(endian + "HH", elf, 0x3A)
    else:
        shoff, = struct.unpack_from(endian + "I", elf, 0x20)
        shentsize, shnum = struct.unpack_from(endian + "HH", elf, 0x2E)
    sections = []
    for i in range(shnum):
        base = shoff + i * shentsize
        if is64:
            _, sh_type, _, _, offset, size, link, _, _, entsize = struct.unpack_from(endian + "IIQQQQIIQQ", elf, base)
        else:
            _, sh_type, _, _, offset, size, link, _, _, entsize = struct.unpack_from(endian + "IIIIIIIIII", elf, base)
        sections.append((sh_type, offset, size, link, entsize))
    sizes = {}
    for sh_type, offset, size, link, entsize in sections:
        if sh_type != SHT_SYMTAB or not entsize:
            continue
        strtab_offset = sections[link][1]
        for k in range(size // entsize):
            base = offset + k * entsize
            if is64:
                name_off, info, _, shndx, _, sym_size = struct.unpack_from(endian + "IBBHQQ", elf, base)
            else:
                name_off, _, sym_size, info, _, shndx = struct.unpack_from(endian + "IIIBBH", elf, base)
            if info & 0xF != STT_OBJECT or not sym_size:
                continue
            end = elf.index(b"\0", strtab_offset + name_off)
            name = elf[strtab_offset + name_off:end].decode("utf-8", "replace")
            sizes[name] = max(sizes.get(name, 0), sym_size)
    return dict(sorted(sizes.items()))


def build_sizes(build_dir: Path) -> dict:
    """object_sizes() of every *.o under `build_dir`, merged; a name keeps its largest size. An object that cannot be
    read is reported on stderr and skipped."""
    sizes: dict = {}
    for path in sorted(Path(build_dir).rglob("*.o")):
        try:
            found = object_sizes(path.read_bytes())
        except (OSError, ValueError, IndexError, struct.error) as error:
            print(f"skipped {path}: {error}", file=sys.stderr)
            continue
        for name, size in found.items():
            sizes[name] = max(sizes.get(name, 0), size)
    return dict(sorted(sizes.items()))


def main() -> int:
    """Command-line entry point."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("build_dir", type=Path, help="the build directory, e.g. build or build.eu")
    parser.add_argument("--output", type=Path, required=True, help="where to write the {name: size} JSON")
    args = parser.parse_args()
    sizes = build_sizes(args.build_dir)
    if not sizes:
        print(f"no sized symbols under {args.build_dir}", file=sys.stderr)
        return 1
    args.output.write_text(json.dumps(sizes, indent=0) + "\n", encoding="utf-8")
    print(f"wrote {len(sizes)} symbol sizes to {args.output}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
