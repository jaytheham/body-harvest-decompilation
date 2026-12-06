#!/usr/bin/env python3
"""Check that the symbols of a moved build moved with what they label.

Build the matching ROM, copy its ELF and map aside, change the code (a custom
build), build again, and compare: every symbol of the reference that lies in an
input section (an object's .text, .data, .bss, ...) must move by as much as that
input section did. A symbol that doesn't is pinned to an address, or is an
offset into something that changed size. A label on the boundary of two input
sections passes if it moved with either; symbols outside every input section
(hardware registers, segmented addresses) are not checked. Fixed RAM addresses
such as the Z-buffer (D_803DA800) are reported, as they don't move by design.

usage: check_moved_symbols.py <ref elf> <ref map> <new elf> <new map>
(exit status 1 if any symbol did not move with its input section; READELF names the readelf to use)
"""
import bisect, os, re, subprocess, sys

READELF = os.environ.get("READELF", "readelf")  # any readelf that reads MIPS ELF
from collections import defaultdict

def sections(elf):
    out = {}
    for l in subprocess.run([READELF, "-SW", elf], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)\s+\S+\s+([0-9a-f]+)", l)
        if m: out[m.group(1)] = m.group(2)
    return out

def symbols(elf):
    secs = sections(elf); out = {}
    for l in subprocess.run([READELF, "-sW", elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) < 8 or not p[0].rstrip(":").isdigit(): continue
        if p[3] in ("SECTION", "FILE"): continue
        name = p[7]
        if name.startswith("$") or name.startswith(".L"): continue
        sec = "ABS" if p[6] == "ABS" else secs.get(p[6], p[6])
        out.setdefault(name, (int(p[1], 16), sec))
    return out

def mapplaces(path):
    places = {}; outsec = None; pending = None
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        m = re.match(r"^(\.\S+)", line)
        if m: outsec = m.group(1)
        if pending:
            m = re.match(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)$", line)
            if m: places[(outsec, m.group(3), pending)] = (int(m.group(1), 16), int(m.group(2), 16))
            pending = None; continue
        m = re.match(r"^ (\.\w+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)$", line)
        if m:
            places[(outsec, m.group(4), m.group(1))] = (int(m.group(2), 16), int(m.group(3), 16)); continue
        m = re.match(r"^ (\.\w+)$", line)
        if m: pending = m.group(1)
    return places

refE, refM, newE, newM = sys.argv[1:5]
rs, ns = symbols(refE), symbols(newE)
rp, np_ = mapplaces(refM), mapplaces(newM)
# index ref input sections by address
ranges = [(a, a + s, k) for k, (a, s) in rp.items()
          if a and not k[2].startswith((".mdebug", ".reginfo", ".gptab", ".options", ".pdr", ".comment"))]
ranges.sort()
starts = [r[0] for r in ranges]
bad = []; checked = 0; missing = 0
for name, (val, sec) in rs.items():
    if name not in ns: missing += 1; continue
    # Labels the linker script makes (segment bounds, <path>_c_bss, ...) are placed by the
    # layout itself, often in alignment gaps between input sections.
    if re.match(r"_\w*Segment|_binary_|\w+_c(_bss|_rodata)?$", name): continue
    nval = ns[name][0]
    i = bisect.bisect_right(starts, val)
    cands = []
    j = i - 1
    while j >= 0 and ranges[j][0] > val - 0x200000:
        a, e, k = ranges[j]
        if a <= val <= e:
            cands.append(k)
        j -= 1
    if not cands: continue
    if sec != "ABS":
        same = [k for k in cands if k[0] == sec]
        if same: cands = same
    deltas = set()
    for k in cands:
        if k in np_: deltas.add(np_[k][0] - rp[k][0])
    if not deltas: continue
    checked += 1
    if (nval - val) not in deltas:
        bad.append((name, val, nval, sec, sorted(deltas), cands[0]))
print(f"checked {checked}, missing in new {missing}, bad {len(bad)}")
for name, val, nval, sec, d, k in sorted(bad, key=lambda b: b[1]):
    print(f"{name:40s} {val:08X} -> {nval:08X} (moved {nval-val:+#x}, expected {' or '.join(hex(x) for x in d)}) in {k[1]}({k[2]})")
sys.exit(1 if bad else 0)
