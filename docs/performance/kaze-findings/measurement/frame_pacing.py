# usage: python3 frame_pacing.py demo.json [...]
# Video fields per game frame in normal gameplay, from the rows demo.js writes
# (the game-frame counter is sampled once per field).
import json, collections, sys
for p in sys.argv[1:]:
    rows = json.load(open(p))['rows']
    c = collections.Counter(); last = None
    for vi, mode, phase, frame, cpu, gfx in rows:
        if last is None:
            last, lastvi = frame, vi; continue
        if frame != last:
            if mode == 1: c[vi - lastvi] += 1
            last, lastvi = frame, vi
    n = sum(c.values()); m = sum(k * v for k, v in c.items()) / n
    print(p, ', '.join(f'{k} fields: {v} ({100 * v / n:.1f}%)' for k, v in sorted(c.items())),
          f'| {n} frames, mean {m:.3f} fields = {59.826 / m:.1f} fps')
