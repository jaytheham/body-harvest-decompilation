# units.py <map> <out.tsv> [overlay-filter...]: one unit per global symbol in each resident object's .text
import re, sys, bisect
keep = sys.argv[3:] or ['/overlay_gameplay/outside/', '/overlay_level/greece/']
objs, syms = [], []
for line in open(sys.argv[1]):
    m = re.match(r'\s*\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)', line)
    if m:
        s, l = int(m.group(1), 16), int(m.group(2), 16); path = m.group(3)
        if not (l and s >= 0x80000000): continue
        if '/overlay_' in path and not any(k in path for k in keep): continue
        objs.append((s, s + l, re.sub(r'^build(\.eu)?/', '', path))); continue
    m = re.match(r'\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$][\w.$]*)\s*$', line)
    if m: syms.append((int(m.group(1), 16), m.group(2)))
objs.sort(); syms.sort(); sa = [a for a, _ in syms]
out = open(sys.argv[2], 'w'); n = 0
for s, e, o in objs:
    i = bisect.bisect_left(sa, s); pts = [(s, o + ':start')]
    while i < len(syms) and syms[i][0] < e:
        if syms[i][0] > s and syms[i][0] != pts[-1][0]: pts.append(syms[i])
        elif syms[i][0] == s: pts[0] = (s, syms[i][1])
        i += 1
    for k, (a, nm) in enumerate(pts):
        b = pts[k + 1][0] if k + 1 < len(pts) else e
        if b > a: out.write(f"{a:x}\t{b:x}\t{o}\t{nm}\n"); n += 1
print(n, 'units in', len(objs), 'objects')
