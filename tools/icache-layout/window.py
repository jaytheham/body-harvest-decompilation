#!/usr/bin/env python3
"""window.py <log>...: CPU stats over the frames between the two DEMO_WINDOW markers."""
import statistics, sys
HZ = 46_875_000
def ms(t): return t * 1000.0 / HZ
def pct(v, p): v = sorted(v); return v[min(len(v)-1, int(round(p/100*(len(v)-1))))]
for log in sys.argv[1:]:
    marks, rows = [], {}
    for line in open(log, errors="replace"):
        p = line.split()
        if p[:1] == ["DEMO_WINDOW"]: marks.append(p[1:])
        elif p[:1] == ["F"] and len(p) >= 20: rows[int(p[1], 16)] = [int(x, 16) for x in p[1:]]
    if len(marks) < 2: print(log, "markers missing", marks); continue
    ok = all(m[2:7] == ["00000001","00000002","00000000","00000001","00000008"] for m in marks[:2])
    a, b = int(marks[0][1], 16), int(marks[1][1], 16)
    w = [rows[f] for f in range(a, b) if f in rows]
    cpu = [ms(r[2]) for r in w]; gfx = [ms(r[3]) for r in w]
    ter = [ms(r[16]) for r in w]; sc = [ms(r[17]) for r in w]; sim = [ms(r[18]) for r in w]
    print(f"{log}: n={len(w)}/{b-a} markers_ok={ok} cpu mean {statistics.mean(cpu):.3f} med {statistics.median(cpu):.3f} "
          f"p95 {pct(cpu,95):.2f} | gfx mean {statistics.mean(gfx):.2f} | scene {statistics.mean(sc):.2f} terrain {statistics.mean(ter):.2f} sim {statistics.mean(sim):.2f}")
