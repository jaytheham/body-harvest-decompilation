#!/usr/bin/env python3
"""Drop undefined_syms_auto entries for symbols defined elsewhere.

splat writes every symbol that its disassembly references but that no splat
segment defines into undefined_syms_auto as `name = address;`. When C defines
the symbol, that assignment overrides the object's definition and pins it to
the address it had in the original ROM, so it would not move with the code.
Removing it lets the linker use the definition. The matching build is
unaffected wherever the definition is already at that address (the SHA1 check
catches it if not).

Entries for symbols that undefined_syms.<version>.txt assigns are dropped too:
the auto file is linked last, so it would otherwise override the hand-written
definition (typically an address made relative to the data it lives in).

Entries that pin a name to an address in the RAM that the layout moves
(0x80000400 to 0x803FFFFF) are dropped when nothing references the name: no
object, linker script or undefined_syms expression. splat lists them because the
original asm used them, but the C that replaced it uses other names. Kept, they
would label an address that is only right in the matching build; dropped, a new
use fails to link instead of silently reading the old address.

usage: filter_undefined_syms.py <undefined_syms_auto> <linker script> <output> [<undefined_syms>]
The objects are the ones the linker script names.
"""
import re
import struct
import sys
from pathlib import Path


def archive_members(path: Path):
    """Yield (name, bytes) for each member of a System V / GNU ar archive."""
    data = path.read_bytes()
    if data[:8] != b"!<arch>\n":
        return
    pos = 8
    longnames = b""
    while pos + 60 <= len(data):
        header = data[pos:pos + 60]
        name = header[:16].decode("latin-1").rstrip()
        size = int(header[48:58].decode("latin-1").strip())
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == "//":
            longnames = body
            continue
        if name in ("/", "/SYM64/", "__.SYMDEF", "__.SYMDEF SORTED"):
            continue
        if name.startswith("#1/"):  # BSD: name stored at the start of the body
            n = int(name[3:])
            name, body = body[:n].rstrip(b"\0").decode("latin-1"), body[n:]
        elif name.startswith("/") and name[1:].isdigit():  # GNU long name
            off = int(name[1:])
            name = longnames[off:longnames.index(b"\n", off)].decode("latin-1")
        yield name.rstrip("/"), body


def read_object(obj: str):
    """Bytes of an object path, or of an `archive.a:member.o` member; None if missing."""
    archive, sep, member = obj.rpartition(".a:")
    if sep:
        path = Path(archive + ".a")
        if not path.is_file():
            return None
        for name, body in archive_members(path):
            if name == member:
                return body
        return None
    path = Path(obj)
    return path.read_bytes() if path.is_file() else None


def defined_globals(data: bytes):
    return object_globals(data)[0]


def object_globals(data: bytes):
    """(names defined, names referenced) by an object's symbol table."""
    if data[:4] != b"\x7fELF":
        return set(), set()
    endian = ">" if data[5] == 2 else "<"
    shoff = struct.unpack_from(endian + "I", data, 0x20)[0]
    shentsize, shnum = struct.unpack_from(endian + "HH", data, 0x2E)
    sections = [struct.unpack_from(endian + "IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names, refs = set(), set()
    for sh in sections:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sections[sh[6]][4]
        for i in range(sh[5] // 16):
            st_name, _, _, info, _, shndx = struct.unpack_from(endian + "IIIBBH", data, sh[4] + i * 16)
            if (info >> 4) not in (1, 2) or not st_name:
                continue
            end = data.index(b"\0", strtab + st_name)
            name = data[strtab + st_name:end].decode("latin-1")
            # global or weak, defined in a real section (not UNDEF, ABS or COMMON)
            if shndx not in (0, 0xFFF1, 0xFFF2) and shndx < 0xFF00:
                names.add(name)
            elif shndx == 0:
                refs.add(name)
    return names, refs


IDENT = re.compile(r"[A-Za-z_.$][\w.$]*")
MOVING_RAM = re.compile(r"\s*([A-Za-z_.$][\w.$]*)\s*=\s*0x(80[0-3][0-9A-Fa-f]{5})\s*;")


def main():
    auto, script, output = map(Path, sys.argv[1:4])
    manual = Path(sys.argv[4]) if len(sys.argv) > 4 else None
    objects = sorted(set(re.findall(r"(\S+\.o)\(", script.read_text(encoding="utf-8"))))
    defined, referenced = set(), set()
    for obj in objects:
        # Members are named `archive.a:member.o`; never hand that to Path
        # directly, since on Windows `file:name` is an NTFS alternate data stream.
        data = read_object(obj)
        if data is not None:
            names, refs = object_globals(data)
            defined |= names
            referenced |= refs
    script_text = script.read_text(encoding="utf-8")
    referenced |= set(IDENT.findall(re.sub(r"/\*.*?\*/", "", script_text, flags=re.S)))
    if manual is not None:
        manual_text = re.sub(r"/\*.*?\*/", "", manual.read_text(encoding="utf-8"), flags=re.S)
        defined |= set(re.findall(r"(?m)^\s*(?:PROVIDE\(\s*)?([A-Za-z_.$][\w.$]*)\s*=", manual_text))
        for rhs in re.findall(r"=([^;]*);", manual_text):
            referenced |= set(IDENT.findall(rhs))
    kept = []
    for line in auto.read_text(encoding="utf-8").splitlines():
        match = re.match(r"\s*([A-Za-z_.$][\w.$]*)\s*=", line)
        if match and match.group(1) in defined:
            continue
        match = MOVING_RAM.match(line)
        if match and int(match.group(2), 16) >= 0x80000400 and match.group(1) not in referenced:
            continue
        kept.append(line)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text("\n".join(kept) + "\n", encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
