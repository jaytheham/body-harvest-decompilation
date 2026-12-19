#!/usr/bin/env python3
"""Turn an ares-test CPU profile dump into per-frame tables with overlay-correct names.

Body Harvest's overlays share VRAM (all gameplay overlays at 0x80070270, all level
overlays at 0x802D4CD0), so a bare address can map to several ELF symbols. The
emulator's own resolver just picks one. This script reads which overlay is
actually resident from the RDRAM dump that profile.js writes, and re-resolves
every address against core + the resident overlays only.

usage: analyze_profile.py <bh.us.elf> <prefix>   (reads <prefix>_swaps.json, <prefix>_rdram.json)
       [--top N] [--csv out.csv] [--md out.md] [--symbol-addrs symbol_addrs.us.txt]
       analyze_profile.py <bh.us.elf> --overlay-bases   (prints the code addresses to dump; run.sh
                                                          passes them to the scenario script)
"""
import argparse, json, bisect
from elftools.elf.elffile import ELFFile
from elftools.elf.sections import SymbolTableSection

TICKS_PER_US = 187.5  # profiler timebase: master clock, 2 ticks per CPU cycle (93.75 MHz CPU)


def load_elf(path):
    f = ELFFile(open(path, 'rb'))
    secs = list(f.iter_sections())
    # overlay group of each section: ".overlay_level_greece_data" -> "level_greece"
    def group(name):
        if name.startswith('.overlay_'):
            g = name[len('.overlay_'):]
            for suf in ('_bss', '_data', '_alien_types', '_vehicle_types', '_signposts', '_strings',
                        '_comms_sentence_info', '_doors', '_bc_points'):
                if g.endswith(suf):
                    g = g[:-len(suf)]
            return g
        return 'core'
    code = {}  # overlay group -> (vaddr, first bytes) of its main code section
    for s in secs:
        if s.name.startswith('.overlay_') and group(s.name) == s.name[len('.overlay_'):] and s['sh_type'] == 'SHT_PROGBITS':
            code[group(s.name)] = (s['sh_addr'], s.data()[:256])
    syms = []
    symtab = f.get_section_by_name('.symtab')
    for sym in symtab.iter_symbols():
        shndx = sym['st_shndx']
        if not sym.name or not isinstance(shndx, int):
            continue
        typ = sym['st_info']['type']
        if typ == 'STT_FUNC':
            pri = 0
        elif typ == 'STT_NOTYPE' and secs[shndx]['sh_flags'] & 0x4 and not sym.name.startswith(('.', 'L', 'jtbl', 'D_')):
            pri = 1  # untyped asm label in code (e.g. libultra env_text_03C4): fallback only
        else:
            continue
        syms.append((sym['st_value'], sym['st_size'], sym.name, group(secs[shndx].name), pri))
    syms.sort(key=lambda s: (s[0], s[4]))
    return syms, code


def resident_overlays(code, rdram):
    res = set()
    for g, (vaddr, data) in code.items():
        dump = rdram.get('%x' % vaddr)
        if dump and bytes.fromhex(dump)[:len(data)] == data:
            res.add(g)
    return res


def make_resolver(syms, allowed):
    lst = [s for s in syms if s[3] in allowed]
    starts = [s[0] for s in lst]
    def resolve(addr):
        i = bisect.bisect_right(starts, addr) - 1
        exact = [lst[j] for j in range(i, max(i - 8, -1), -1) if lst[j][0] == addr]
        if exact:
            best = min(exact, key=lambda s: s[4])
            return best[2], best[3]
        for j in range(i, max(i - 8, -1), -1):  # enclosing sized symbol
            a, sz, name, g, _ = lst[j]
            if sz and a <= addr < a + sz:
                return name, g
        return None, None
    return resolve


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf'); ap.add_argument('prefix', nargs='?')
    ap.add_argument('--overlay-bases', action='store_true',
                    help='print the overlay code base addresses (they move in non-matching builds)')
    ap.add_argument('--top', type=int, default=40)
    ap.add_argument('--csv'); ap.add_argument('--md')
    ap.add_argument('--symbol-addrs', help='splat symbol_addrs.us.txt: fallback names for addresses missing from the ELF '
                                           '(only used below the lowest overlay base, i.e. outside the shared overlay VRAM)')
    a = ap.parse_args()

    syms, code = load_elf(a.elf)
    if a.overlay_bases:
        print(' '.join(sorted({'0x%x' % v for v, _ in code.values()})))
        return
    prof = json.load(open(a.prefix + '_swaps.json'))
    rdram = json.load(open(a.prefix + '_rdram.json'))
    res = resident_overlays(code, rdram)
    resolve = make_resolver(syms, {'core'} | res)

    extra = {}
    if a.symbol_addrs:
        import re
        for line in open(a.symbol_addrs, encoding='utf-8', errors='replace'):
            m = re.match(r'\s*([A-Za-z_][\w]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', line)
            if m and int(m.group(2), 16) < min((v for v, _ in code.values()), default=0x80070270):
                extra[int(m.group(2), 16)] = m.group(1)

    frames = max(prof['frames'], 1)
    us = lambda t: t / TICKS_PER_US / frames
    rows = []
    for r in prof['rows']:
        name, grp = (r['name'], 'exception') if r['isException'] else resolve(int(r['addr']))
        if not name and int(r['addr']) in extra:
            name, grp = extra[int(r['addr'])], 'core'
        if not name:
            name, grp = r['name'], '?'
        rows.append(dict(name=name, overlay=grp, addr='%08X' % int(r['addr']), spin=r['isSpin'],
                         calls=r['calls'] / frames, excl_us=us(r['excl']), incl_us=us(r['incl']),
                         wait_us=us(r['wait']), icache_kb=r['icacheFillBytes'] / 1024 / frames,
                         dcache_kb=(r['dcacheFillBytes'] + r['dcacheWriteBytes']) / 1024 / frames))
    total_excl = sum(r['excl_us'] for r in rows) or 1
    for r in rows:
        r['pct'] = 100 * r['excl_us'] / total_excl

    secs = prof.get('seconds')
    fps = frames / secs if secs else None
    out = []
    out.append(f"Frames (framebuffer swaps): {prof['frames']}" + (f" over {secs}s emulated = {fps:.1f} fps" if fps else ""))
    if prof.get('viTicks'):
        out.append(f"VI ticks per frame: {prof['viTicks']/frames:.2f}")
    out.append(f"Resident overlays: {', '.join(sorted(res)) or 'none'}")
    out.append(f"Accounted CPU time per frame: {total_excl/1000:.2f} ms (sum of exclusive)")

    def table(title, key, n):
        out.append(f"\n### {title}\n")
        out.append("| # | Function | Ovl | Calls/frame | Excl us/frame | Incl us/frame | % excl | ICache KB/f | DCache KB/f |")
        out.append("|---|---|---|---:|---:|---:|---:|---:|---:|")
        for i, r in enumerate(sorted(rows, key=lambda r: -r[key])[:n]):
            flag = ' (spin)' if r['spin'] else ''
            out.append(f"| {i} | `{r['name']}`{flag} | {r['overlay']} | {r['calls']:.1f} | {r['excl_us']:.1f} | "
                       f"{r['incl_us']:.1f} | {r['pct']:.1f} | {r['icache_kb']:.2f} | {r['dcache_kb']:.2f} |")
    table('Top by exclusive time (self cost)', 'excl_us', a.top)
    table('Top by inclusive time (incl. callees)', 'incl_us', a.top)
    table('Top by calls per frame', 'calls', a.top)
    text = '\n'.join(out)
    print(text)
    if a.md:
        open(a.md, 'w').write(text + '\n')
    if a.csv:
        import csv
        with open(a.csv, 'w', newline='') as fh:
            w = csv.DictWriter(fh, fieldnames=list(rows[0].keys()))
            w.writeheader()
            for r in sorted(rows, key=lambda r: -r['excl_us']):
                w.writerow(r)


if __name__ == '__main__':
    main()
