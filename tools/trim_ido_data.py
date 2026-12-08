#!/usr/bin/env python3
"""Trim IDO's 16-byte padding from the .data of an asset object.

IDO pads every object's .data to a multiple of 16 bytes. The model banks pack
display lists and vertex arrays at 8-byte granularity, so a generated
`.gfx.inc.c` / `.vtx.inc.c` of an odd number of commands would leave 8 bytes
the original does not have. This shrinks .data to the end of the last object
defined in it (the padding is always at the end).

usage: trim_ido_data.py <object>...
"""
import struct
import sys
from pathlib import Path


def trim(path: Path):
    data = bytearray(path.read_bytes())
    if data[:4] != b"\x7fELF" or data[5] != 2:
        raise SystemExit(f"{path}: not a big-endian ELF object")
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    sec = lambda i: struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize)
    strtab = sec(shstrndx)[4]
    name = lambda off: data[off:data.index(b"\0", off)].decode()
    index = next((i for i in range(shnum) if name(strtab + sec(i)[0]) == ".data"), None)
    if index is None:
        return
    size = sec(index)[5]
    end = 0
    for i in range(shnum):
        s = sec(i)
        if s[1] != 2:  # SHT_SYMTAB
            continue
        for j in range(s[5] // 16):
            st_name, value, st_size, info, other, shndx = struct.unpack_from(">IIIBBH", data, s[4] + j * 16)
            if shndx == index and (info & 0xF) == 1:  # STT_OBJECT
                end = max(end, value + st_size)
    if 0 < end < size and size - end < 16:
        struct.pack_into(">I", data, shoff + index * shentsize + 0x14, end)
        path.write_bytes(data)


if __name__ == "__main__":
    for arg in sys.argv[1:]:
        trim(Path(arg))
