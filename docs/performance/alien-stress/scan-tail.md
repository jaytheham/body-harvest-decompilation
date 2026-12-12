# Limit outdoor scans to the occupied alien table

[Alien stress test](README.md)

**Keep as a stress option.** The category pass fell from 0.22 to 0.09 ms inclusive. Mean CPU preparation fell 0.41 ms with a different end-of-window alien count.

## Change and scope

Port the alien scan portion of `1f4bba03b`. Refresh the exclusive end by scanning backward before the outdoor update and extend it as soon as a new slot is allocated. Apply the bound to category collection, scanner icons, target selection, projectile scans and building damage. Reverse scans keep descending slot order and safely accept an empty table. `DisplayScanner` now lives in `AAA70.c`.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment scan-tail`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/scan-tail`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1277 | -7 |
| Frame rate (fps) | 13.98 | 14.05 | +0.08 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 70.567 | -0.410 |
| CPU preparation median (ms) | 70.815 | 70.589 | -0.226 |
| CPU preparation p95 (ms) | 79.537 | 78.504 | -1.033 |
| CPU preparation max (ms) | 89.687 | 83.110 | -6.577 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 71.439 | -0.478 |
| Graphics task latency median (ms) | 72.228 | 71.558 | -0.670 |
| Graphics task latency p95 (ms) | 80.254 | 79.488 | -0.767 |
| Graphics task latency max (ms) | 90.420 | 90.043 | -0.377 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 67 | 76 / 73 / 65 |
| active | 27 / 26 / 22 | 27 / 27 / 20 |
| inView | 17 / 22 / 14 | 17 / 22 / 11 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `RefreshAlienScanLimit` | - / 1.00 | - / 114.88 | - / 123.90 |
| `func_8007AF8C_89F3C` | 1.00 / 1.00 | 211.90 / 85.45 | 220.53 / 88.18 |
| `DisplayScanner` | 1.00 / 1.00 | 214.31 / 197.43 | 502.12 / 506.74 |
| `func_800FB504_10A4B4` | 1.00 / 1.00 | 147.89 / 121.95 | 505.28 / 464.54 |
| `func_80126B80_135B30` | 1.10 / 1.13 | 223.59 / 227.42 | 418.13 / 363.52 |
| `func_8012B26C_13A21C` | 1.00 / 1.00 | 57.92 / 60.18 | 117.05 / 113.95 |
| `func_801176F4_1266A4` | - / - | - / - | - / - |
| `GetTerrainHeightFixed` | 1429.08 / 1462.54 | 1968.10 / 1644.97 | 2068.04 / 1735.13 |
