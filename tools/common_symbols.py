#!/usr/bin/env python3
"""Make listed .bss definitions common symbols, as the original link had them.

Some C files define a variable that lives in another file, because IDO 5.3 shares one
%hi across a variable's offsets only when it is defined in the same file. In the
original those definitions were common symbols: the code treats the variable as its
own and the linker allocates it once, in the owner's BSS. IDO emits them as plain
.bss storage, so this rewrites the objects the linker script names, before linking:

- each listed name that an object other than its owner defines in .bss becomes a
  common symbol of the same size (the code and relocations are unchanged), so the
  linker resolves it to the owner's definition;
- a .bss left with no symbols and no static (no relocation through the section)
  becomes empty, so the file takes no room in the layout until it gets variables of
  its own.

Every object is checked before any is written. An object is changed in place and only once (a converted symbol is already common),
and it is compiled afresh whenever its source changes. The build stops if a common
symbol has no listed owner, or the owner does not define it or defines it smaller.

usage: common_symbols.py <list> <linker script>
"""
import re
import struct
import sys
from pathlib import Path

SHN_COMMON = 0xFFF2


def read_list(path):
    out = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            name, owner = line.split()
            out[name] = owner
    return out


class Elf:
    def __init__(self, path):
        self.path = path
        self.data = bytearray(path.read_bytes())
        d = self.data
        self.ok = d[:4] == b"\x7fELF" and d[5] == 2
        if not self.ok:
            return
        shoff = struct.unpack_from(">I", d, 0x20)[0]
        shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
        self.shoff, self.shentsize = shoff, shentsize
        self.sections = [list(struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize)) for i in range(shnum)]
        base = self.sections[shstrndx][4]
        self.names = [self.cstr(base + s[0]) for s in self.sections]
        self.bss = self.names.index(".bss") if ".bss" in self.names else None
        self.symtab = next((i for i, s in enumerate(self.sections) if s[1] == 2), None)

    def cstr(self, off):
        return self.data[off:self.data.index(b"\0", off)].decode("latin-1")

    def symbols(self):
        """[(index, offset in file, name, value, size, info, shndx)]"""
        st = self.sections[self.symtab]
        strtab = self.sections[st[6]][4]
        out = []
        for i in range(st[5] // 16):
            off = st[4] + i * 16
            n, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", self.data, off)
            out.append((i, off, self.cstr(strtab + n) if n else "", value, size, info, shndx))
        return out

    def section_relocated(self, index_syms):
        for s in self.sections:
            if s[1] == 9 and s[6] == self.symtab:
                for i in range(s[5] // 8):
                    if struct.unpack_from(">I", self.data, s[4] + i * 8 + 4)[0] >> 8 in index_syms:
                        return True
        return False

    def save(self):
        for i, s in enumerate(self.sections):
            struct.pack_into(">IIIIIIIIII", self.data, self.shoff + i * self.shentsize, *s)
        self.path.write_bytes(bytes(self.data))


def alignment(size):
    for a in (8, 4, 2):
        if size >= a:
            return a
    return 1


def main():
    wanted = read_list(Path(sys.argv[1]))
    script = Path(sys.argv[2]).read_text(encoding="utf-8")
    objects = [Path(o) for o in dict.fromkeys(re.findall(r"(\S+\.o)\(", script)) if ".a:" not in o]
    elfs = [e for e in (Elf(o) for o in objects if o.is_file()) if e.ok and e.symtab is not None]

    def owner_of(elf, name):
        return elf.path.as_posix().endswith("/" + wanted[name] + ".o")

    definitions = {}  # name -> size, as the owner defines it
    for elf in elfs:
        for _, _, name, _, size, info, shndx in elf.symbols():
            if name in wanted and owner_of(elf, name) and info >> 4 == 1 and 0 < shndx < 0xFF00:
                definitions[name] = size

    errors = [f"{name}: {owner} does not define it" for name, owner in wanted.items()
              if name not in definitions and any(owner_of(e, name) for e in elfs)]
    pending = []
    for elf in elfs:
        syms = elf.symbols()
        changed = False
        for index, off, name, value, size, info, shndx in syms:
            if info >> 4 != 1 or name not in wanted or owner_of(elf, name):
                continue
            if shndx == elf.bss:
                struct.pack_into(">I", elf.data, off + 4, alignment(size))
                struct.pack_into(">H", elf.data, off + 14, SHN_COMMON)
                changed = True
        for index, off, name, value, size, info, shndx in (elf.symbols() if changed else syms):
            if shndx != SHN_COMMON:
                continue
            if name not in wanted:
                errors.append(f"{elf.path}: {name} is common but not in {sys.argv[1]}; rebuild this object")
            elif name not in definitions:
                errors.append(f"{elf.path}: {name} has no definition in {wanted[name]}")
            elif definitions[name] < size:
                errors.append(f"{elf.path}: {name} is {size:#x} bytes here but {definitions[name]:#x} in {wanted[name]}")
        if changed and elf.bss is not None:
            syms = elf.symbols()
            in_bss = [s for s in syms if s[6] == elf.bss and s[5] & 0xF != 3]
            section_syms = {s[0] for s in syms if s[6] == elf.bss and s[5] & 0xF == 3}
            if not in_bss and not elf.section_relocated(section_syms):
                elf.sections[elf.bss][5] = 0
        if changed:
            pending.append(elf)
    if errors:
        sys.exit("\n".join(errors))
    # Nothing is written unless every object checks out.
    for elf in pending:
        elf.save()


if __name__ == "__main__":
    main()
