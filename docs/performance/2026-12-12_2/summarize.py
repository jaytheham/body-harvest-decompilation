"""Report validated trials from measure.py. Redirect the output to results.md."""

import csv
import hashlib
import json
import math
from pathlib import Path
from statistics import mean
import sys


RUNS = Path('build/terrain-2x-perf/2026-12-12_2')
TRIALS = {
    'terrain-point-cache': (1, 'func_800B9228_C81D8', 'Cache extended grid point results so adjacent tiles can share a classification.'),
    'terrain-point-setup': (1, 'func_800B960C_C85BC', 'Move common cone and coordinate checks out of the five point tests on the eligible extended rectangle path. The named rectangle includes the new point helper.'),
    'ground-tmem-reuse': (2, 'func_800B604C_C4FFC', 'Skip consecutive CI8 texture uploads when the texture is still in lower TMEM. Keep the tile setup for each block.'),
    'ground-local-cursor': (2, 'func_800B604C_C4FFC', 'Generate ground geometry through a local display-list cursor and store the final cursor once per block.'),
    'si-controller-read': (3, 'osContStartReadData', 'Skip dirtying the 64-byte controller response buffer before SI DMA replaces it. The same transactions and interrupts still run.'),
    'adpcm-book': (4, 'alAdpcmPull', 'Cache the physical predictor-book address when the wavetable is selected, alongside the cached book size.'),
    'audio-dma-hit': (5, 'func_80000B14_1714', 'Hoist the DMA request end and use the direct KSEG0 address conversion on cache hits.'),
    'envelope-offset': (6, '0x80024524', 'Pass the output offset to `_pullSubFrame` as a scalar instead of reading it through a pointer for each command.'),
    'terrain-rectangle-planes': (7, 'func_800B960C_C85BC', 'Use the extrema of the existing cone planes across each eligible extended rectangle. Keep the five-point test for ambiguous and wrapped bounds.'),
    'resample-guard': (8, 'alResamplePull', 'Check both Q15 values using one unsigned guard and reuse the loaded accumulator.'),
    'height-shared-corners': (9, 'GetTerrainHeightFixed', 'Read the two corners common to both triangles once, then choose the base corner and weights.'),
    'sine-quadrants': (10, 'sins', 'Fold and sign the original sine table with masks in place of quadrant branches.'),
}


def load(name, suffix):
    return (RUNS / f'{name}_{suffix}').read_bytes()


def timer_metrics(rows, index):
    values = sorted(row[index] / 46875 for row in rows if row[index] > 0)
    return mean(values), values[math.ceil(0.95 * len(values)) - 1], len(values)


def read_trial(name, frames=120):
    timers = json.loads(load(name, 'timers.json'))
    swaps = json.loads(load(name, 'swaps.json'))
    assert (timers['distance'], timers['aliveEveryField']) == (2, 20), name
    assert timers['terrainOptionEveryField'] and timers['invincibleEveryField'], name
    assert timers['gameFrames'] == frames and abs(swaps['frames'] - frames) <= 1, name
    assert all(timers['stats'][key]['alive'] == 20 for key in ('start', 'mid', 'end')), name
    assert timers['fields'] == len(timers['rows']) and all(row[1] == 1 for row in timers['rows']), name
    return {
        'timers': timers,
        'sha': hashlib.sha256((RUNS / f'{name}.z64').read_bytes()).hexdigest(),
        'fps': frames * 59.826 / timers['fields'],
        'swaps': swaps['frames'],
        'cpu': timer_metrics(timers['rows'], 3),
        'gfx': timer_metrics(timers['rows'], 4),
        'functions': {row['name']: row for row in csv.DictReader(load(name, 'functions.csv').decode().splitlines())},
    }


def timing_row(name, run, baseline):
    cpu, cpu_p95, _ = run['cpu']
    gfx, gfx_p95, _ = run['gfx']
    prose = f'[{name}](patches/{name}.patch)' if (Path(__file__).parent / 'patches' / f'{name}.patch').exists() else name
    print(f"| {prose} | {cpu:.3f} | {cpu - baseline['cpu'][0]:+.3f} | {cpu_p95:.3f} | "
          f"{gfx:.3f} | {gfx_p95:.3f} | {run['fps']:.3f} | {run['timers']['fields']} |")


def main():
    names = [*TRIALS, 'point-and-adpcm', 'combined'] if len(sys.argv) == 1 else sys.argv[1:]
    baseline = read_trial('baseline')
    repeat = read_trial('baseline-repeat')
    trials = {name: read_trial(name) for name in names}
    same = all(load('baseline', suffix) == load('baseline-repeat', suffix) for suffix in
               ('timers.json', 'swaps.json', 'start.png', 'mid.png', 'end.png'))
    assert baseline['sha'] == repeat['sha'] and same, 'The baseline repeat differed'
    print('# Trial results\n')
    print('The baseline repeat matched the timer samples, profiler totals and all three screenshots byte for byte.\n')
    print('| Trial | CPU mean (ms) | CPU Δ (ms) | CPU p95 (ms) | Graphics mean (ms) | Graphics p95 (ms) | FPS | VI fields |')
    print('|---|---:|---:|---:|---:|---:|---:|---:|')
    timing_row('baseline', baseline, baseline)
    for name, run in sorted(trials.items(), key=lambda item: item[1]['cpu'][0]):
        timing_row(name, run, baseline)
    timing_row('baseline-repeat', repeat, baseline)

    long_names = ('baseline-long', 'terrain-point-setup-long', 'point-and-adpcm-long')
    long_runs = {}
    if all((RUNS / f'{name}_functions.csv').exists() for name in long_names):
        long_runs = {name: read_trial(name, 240) for name in long_names}
        for name, run in long_runs.items():
            short_name = name.removesuffix('-long')
            if short_name == 'baseline' or short_name in trials:
                short = baseline if short_name == 'baseline' else trials[short_name]
                assert run['sha'] == short['sha'], f'{name}: expected the same ROM as {short_name}'
        print('\n## 240-update confirmation\n')
        print('The script continues by turning in the opposite direction for 60 updates, then returning to neutral. The same per-field checks passed in each run.\n')
        print('| Trial | CPU mean (ms) | CPU Δ (ms) | CPU p95 (ms) | Graphics mean (ms) | Graphics p95 (ms) | FPS | VI fields |')
        print('|---|---:|---:|---:|---:|---:|---:|---:|')
        for name, run in long_runs.items():
            timing_row(name, run, long_runs['baseline-long'])

    print('\n## Changes and function costs\n')
    print('Ranks are from the baseline. Target costs are exclusive and inclusive microseconds per framebuffer swap.')
    print('The point setup records its combined effect in the rectangle caller. SI interrupt time is listed alongside the controller start routine.\n')
    for name, run in trials.items():
        if name not in TRIALS:
            continue
        rank, symbol, description = TRIALS[name]
        print(f'### {rank}. {name}\n\n{description}\n')
        symbols = {'si-controller-read': (symbol, '[IRQ: SI]'),
                   'terrain-point-cache': (symbol, 'func_800B960C_C85BC'),
                   'terrain-rectangle-planes': (symbol, 'func_800B9228_C81D8')}.get(name, (symbol,))
        for key in symbols:
            before, after = baseline['functions'][key], run['functions'][key]
            print(f"- `{key}` averaged {float(before['calls']):.1f} → {float(after['calls']):.1f} calls/swap, "
                  f"{float(before['excl_us']):.1f} → {float(after['excl_us']):.1f} µs exclusive, and "
                  f"{float(before['incl_us']):.1f} → {float(after['incl_us']):.1f} µs inclusive.")
        print()

    if 'point-and-adpcm' in trials or 'combined' in trials:
        print('## Combined changes\n')
        if 'point-and-adpcm' in trials:
            print('- `point-and-adpcm` combines the per-rectangle point setup and cached ADPCM book address.')
        if 'combined' in trials:
            print('- `combined` adds the plane extrema checks to the shared setup, before its point fallback.')
        print()

    print('## Workload and build fingerprints\n')
    print('Every row used 2× terrain, invincibility and 20 living aliens verified at every field.\n')
    print('| Artifact | Updates | Swaps | Active list | In view | CPU / graphics samples | ROM SHA-256 |')
    print('|---|---:|---:|---:|---:|---:|---|')
    for name, run in {'baseline': baseline, **trials, 'baseline-repeat': repeat, **long_runs}.items():
        t = run['timers']
        print(f"| `{name}` | {t['stats']['start']['gameFrame']}–{t['stats']['end']['gameFrame']} | "
              f"{run['swaps']} | {t['minActive']}–{t['maxActive']} | {t['minInView']}–{t['maxInView']} | "
              f"{run['cpu'][2]} / {run['gfx'][2]} | `{run['sha']}` |")


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main()
