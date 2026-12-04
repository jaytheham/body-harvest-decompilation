#!/usr/bin/env python3
"""Check that IDO's shared address loads still work after linking.

IDO sometimes loads one `lui` for a variable and reuses the register for a
nearby variable's `%lo` access: the object has a HI16 relocation against one
symbol and LO16 relocations against another. That only works while both
addresses have the same %hi. The original layout guarantees it; a build where
code or data has moved might not.

For each such site in the C objects (found by following which lui reaches the
base register through the function's branches; code reached only through jump
tables is skipped), this reads the linked instructions and checks that the
address they form is the one the LO16 relocation asks for.

usage: check_shared_hi.py <build dir> <elf> <map>   (exit status 1 if any site is broken)
"""
import re
import struct
import sys
from pathlib import Path

CALLER_SAVED = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31}


def elf_sections(data):
    shoff = struct.unpack_from(">I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    secs = [struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    base = secs[shstrndx][4]
    name = lambda off: data[base + off:data.index(b"\0", base + off)].decode("latin-1")
    return [(name(s[0]), s) for s in secs]


def elf_symbols(data, secs):
    """[(name, value, size, info, shndx)]"""
    out = []
    for _, s in secs:
        if s[1] != 2:
            continue
        strtab = secs[s[6]][1][4]
        for i in range(s[5] // 16):
            n, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", data, s[4] + i * 16)
            out.append((data[strtab + n:data.index(b"\0", strtab + n)].decode("latin-1"), value, size, info, shndx))
    return out


def map_places(path):
    """(object, input section) -> (output section, address), from a GNU ld map."""
    out, outsec = {}, None
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    for i, line in enumerate(lines):
        m = re.match(r"^(\.\S+)", line)
        if m:
            outsec = m.group(1)
        m = re.match(r"^ (\.\w+)\s+0x([0-9a-f]+)\s+0x[0-9a-f]+\s+(\S+\.o)$", line)
        if m:
            out[(m.group(3), m.group(1))] = (outsec, int(m.group(2), 16))
        elif re.match(r"^ \.\w+$", line) and i + 1 < len(lines):
            m = re.match(r"^\s+0x([0-9a-f]+)\s+0x[0-9a-f]+\s+(\S+\.o)$", lines[i + 1])
            if m:
                out[(m.group(2), line.strip())] = (outsec, int(m.group(1), 16))
    return out


def written_regs(w):
    op = w >> 26
    if op == 0:
        funct = w & 0x3F
        if funct == 0x09:  # jalr
            return CALLER_SAVED | {(w >> 11) & 31}
        if funct in (0x08, 0x0C, 0x0D, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B):  # jr, syscall, break, mthi/lo, mult/div
            return set()
        return {(w >> 11) & 31}
    if op == 0x03:  # jal
        return set(CALLER_SAVED)
    if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19,
              0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37):
        return {(w >> 16) & 31}
    if op in (0x10, 0x11, 0x12) and ((w >> 21) & 31) in (0, 1, 2):  # mfc, dmfc, cfc
        return {(w >> 16) & 31}
    return set()


def control(w, pc):
    """(kind, target): kind is None, 'call', 'jump', 'branch' or 'end'."""
    op = w >> 26
    if op == 0 and (w & 0x3F) == 0x08:
        return "end", None  # jr: return or jump table
    if op == 0 and (w & 0x3F) == 0x09:
        return "call", None
    if op == 0x03:
        return "call", None
    if op == 0x02:
        return "jump", (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
    target = struct.unpack(">h", struct.pack(">H", w & 0xFFFF))[0] * 4 + pc + 4
    if op == 0x04 and ((w >> 16) & 0x3FF) == 0:  # b (beq $zero, $zero)
        return "jump", target
    if op in (0x01, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17) or (op == 0x11 and ((w >> 21) & 31) == 8):
        return "branch", target
    return None, None


def reaching_luis(code, start, end, case_targets=()):
    """pc -> {reg: offsets of the luis it may hold}; registers that may hold anything else are left out.
    A register keeps its lui through addu/add (an indexed address). Jump table targets in the
    function get the state at the dispatching jr."""
    states, work, seen = {start: {}}, [start], {}
    cases = [t for t in case_targets if start <= t < end]

    def apply(state, pc):
        w = struct.unpack_from(">I", code, pc)[0]
        out = dict(state)
        op, funct = w >> 26, w & 0x3F
        if op == 0 and funct in (0x20, 0x21):  # add/addu: an address plus an index
            rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            a, b = state.get(rs, frozenset([None])), state.get(rt, frozenset([None]))
            luis = (a if None not in a else frozenset()) | (b if None not in b else frozenset())
            only = luis and (None in a or None in b) and not (None not in a and None not in b)
            out[rd] = luis if only else frozenset([None])
            return w, out
        for r in written_regs(w):
            out[r] = frozenset([pc]) if op == 0x0F else frozenset([None])
        return w, out

    def flow(pc, state):
        if not start <= pc < end:
            return
        old = states.get(pc)
        if old is None:
            states[pc] = dict(state)
            work.append(pc)
            return
        merged = {r: old.get(r, frozenset([None])) | state.get(r, frozenset([None])) for r in set(old) | set(state)}
        if merged != old:
            states[pc] = merged
            work.append(pc)

    while work:
        pc = work.pop()
        state = states[pc]
        seen[pc] = state
        w, after = apply(state, pc)
        kind, target = control(w, pc)
        if kind is None:
            flow(pc + 4, after)
            continue
        if pc + 4 < end:  # delay slot
            seen[pc + 4] = after
            _, after = apply(after, pc + 4)
        if kind == "call":
            flow(pc + 8, after)
        elif kind == "jump":
            flow(target, after)
        elif kind == "branch":
            flow(target, after)
            flow(pc + 8, after)
        elif kind == "end" and ((w >> 21) & 31) != 31:
            for t in cases:
                flow(t, after)
    return {pc: {r: v for r, v in st.items() if None not in v} for pc, st in seen.items()}


def main():
    build, elf_path, map_path = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    elf = elf_path.read_bytes()
    elf_secs = elf_sections(elf)
    final = {}
    for n, value, _, info, _ in elf_symbols(elf, elf_secs):
        if n and (info >> 4) in (1, 2):
            final.setdefault(n, value)
    contents = {n: (s[3], s[5], s[4]) for n, s in elf_secs if s[1] == 1}
    places = map_places(map_path)

    def word(section, vram):
        addr, size, off = contents.get(section, (0, 0, 0))
        return struct.unpack_from(">I", elf, off + vram - addr)[0] if addr <= vram < addr + size else None

    checked = broken = 0
    for obj in sorted(build.glob("src/**/*.c.o")):
        data = obj.read_bytes()
        secs = elf_sections(data)
        names = [n for n, _ in secs]
        if ".text" not in names or ".rel.text" not in names:
            continue
        obj_name = obj.as_posix()
        obj_name = obj_name[obj_name.rindex(build.name + "/"):]
        if (obj_name, ".text") not in places:
            continue
        text_sec, text_base = places[(obj_name, ".text")]
        text = secs[names.index(".text")][1]
        rel = secs[names.index(".rel.text")][1]
        code = data[text[4]:text[4] + text[5]]
        syms = elf_symbols(data, secs)
        relocs = [struct.unpack_from(">II", data, rel[4] + i * 8) for i in range(rel[5] // 8)]
        hi_at = {off: info >> 8 for off, info in relocs if info & 0xFF == 5}
        case_targets = []
        if ".rel.rodata" in names and ".rodata" in names:
            rr = secs[names.index(".rel.rodata")][1]
            ro = secs[names.index(".rodata")][1]
            for i in range(rr[5] // 8):
                roff, rinfo = struct.unpack_from(">II", data, rr[4] + i * 8)
                if rinfo & 0xFF == 2 and syms[rinfo >> 8][4] == names.index(".text"):
                    case_targets.append(syms[rinfo >> 8][1] + struct.unpack_from(">I", data, ro[4] + roff)[0])
        reaching = {}
        for _, value, size, info, shndx in syms:
            if shndx == names.index(".text") and info & 0xF == 2 and size:
                reaching.update(reaching_luis(code, value, value + size, case_targets))
        for off, info in relocs:
            if info & 0xFF != 6 or off not in reaching:
                continue
            ins = struct.unpack_from(">I", code, off)[0]
            defs = reaching[off].get((ins >> 21) & 31)
            if not defs or any(d not in hi_at for d in defs):
                continue
            lo_sym = syms[info >> 8]
            addend = struct.unpack_from(">h", code, off + 2)[0]
            if lo_sym[0] and lo_sym[3] >> 4:
                if lo_sym[0] not in final:
                    continue
                want = final[lo_sym[0]] + addend
                lo_name = lo_sym[0]
            else:
                place = places.get((obj_name, names[lo_sym[4]])) if lo_sym[4] < len(names) else None
                if place is None:
                    continue
                want = place[1] + lo_sym[1] + addend
                lo_name = names[lo_sym[4]]
            for lui in defs:
                hi_sym = syms[hi_at[lui]]
                if hi_sym[0] == lo_sym[0] and hi_sym[4] == lo_sym[4]:
                    continue
                hi_word, lo_word = word(text_sec, text_base + lui), word(text_sec, text_base + off)
                if hi_word is None or lo_word is None:
                    continue
                got = (((hi_word & 0xFFFF) << 16) + struct.unpack(">h", struct.pack(">H", lo_word & 0xFFFF))[0]) & 0xFFFFFFFF
                checked += 1
                if got != want & 0xFFFFFFFF:
                    broken += 1
                    hi_name = hi_sym[0] or names[hi_sym[4]]
                    print(f"{obj_name}: {text_base + off:08X} forms {got:08X} for {lo_name} ({want:08X}) with the %hi of {hi_name}")
    print(f"shared %hi sites checked: {checked}, broken: {broken}")
    sys.exit(1 if broken else 0)


if __name__ == "__main__":
    main()
