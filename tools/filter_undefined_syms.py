#!/usr/bin/env python3
"""Drop undefined_syms_auto entries for symbols that a linked object defines.

splat writes every symbol that its disassembly references but that no splat
segment defines into undefined_syms_auto as `name = address;`. When C defines
the symbol, that assignment overrides the object's definition and pins it to
the address it had in the original ROM, so it would not move with the code.
Removing it lets the linker use the definition. The matching build is
unaffected wherever the definition is already at that address (the SHA1 check
catches it if not).

usage: filter_undefined_syms.py <undefined_syms_auto> <linker script> <output>
The objects are the ones the linker script names.
"""
import re
import struct
import sys
from pathlib import Path


def defined_globals(path: Path):
    data = path.read_bytes()
    if data[:4] != b"\x7fELF":
        return set()
    endian = ">" if data[5] == 2 else "<"
    shoff = struct.unpack_from(endian + "I", data, 0x20)[0]
    shentsize, shnum = struct.unpack_from(endian + "HH", data, 0x2E)
    sections = [struct.unpack_from(endian + "IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names = set()
    for sh in sections:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sections[sh[6]][4]
        for i in range(sh[5] // 16):
            st_name, _, _, info, _, shndx = struct.unpack_from(endian + "IIIBBH", data, sh[4] + i * 16)
            # global or weak, defined in a real section (not UNDEF, ABS or COMMON)
            if (info >> 4) in (1, 2) and shndx not in (0, 0xFFF1, 0xFFF2) and shndx < 0xFF00:
                end = data.index(b"\0", strtab + st_name)
                names.add(data[strtab + st_name:end].decode("latin-1"))
    return names


def main():
    auto, script, output = map(Path, sys.argv[1:4])
    objects = sorted(set(re.findall(r"(\S+\.o)\(", script.read_text(encoding="utf-8"))))
    defined = set()
    for obj in objects:
        path = Path(obj)
        if path.exists():
            defined |= defined_globals(path)
    kept = []
    for line in auto.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=", line)
        if match and match.group(1) in defined:
            continue
        kept.append(line)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(kept) + "\n", encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
