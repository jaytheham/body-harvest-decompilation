# Fold the building hash lookup into a leaf function

[Alien stress test](README.md)

**Keep as a stress option.** The lookup took 0.57 ms less per frame. Mean CPU preparation fell 0.43 ms, with fewer surviving aliens late in the window.

## Change and scope

Compute the unsigned cell key, initial slot and probe sequence in the final enabled-building lookup. Preserve the empty sentinel and the enabled-bit test. IDO emits a leaf function with unsigned division for the modulo.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienBuildingLookup`.

The local artifact prefixes are `build/alien-stress/windows-base` and `build/alien-stress/windows-building`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1325 | 1319 | -6 |
| Frame rate (fps) | 13.55 | 13.61 | +0.06 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 73.284 | 72.859 | -0.425 |
| CPU preparation median (ms) | 73.091 | 72.991 | -0.100 |
| CPU preparation p95 (ms) | 82.598 | 81.422 | -1.177 |
| CPU preparation max (ms) | 87.647 | 91.026 | +3.379 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 74.138 | 73.845 | -0.292 |
| Graphics task latency median (ms) | 73.826 | 73.972 | +0.146 |
| Graphics task latency p95 (ms) | 83.335 | 82.710 | -0.625 |
| Graphics task latency max (ms) | 88.506 | 91.785 | +3.278 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 71 / 68 | 76 / 71 / 61 |
| active | 27 / 25 / 24 | 27 / 26 / 16 |
| inView | 17 / 18 / 15 | 17 / 21 / 8 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `func_8011D260_12C210` | 546.41 / 552.98 | 275.45 / 910.89 | 1546.28 / 975.01 |
| `func_8011D19C_12C14C` | 546.41 / - | 663.67 / - | 1245.40 / - |
| `func_8011CBD8_12BB88` | 546.41 / - | 381.45 / - | 396.81 / - |
| `func_8011CC20_12BBD0` | 546.41 / - | 148.41 / - | 162.35 / - |
| `func_8011E6FC_12D6AC` | 535.47 / 541.22 | 1279.15 / 894.00 | 4621.63 / 3382.94 |
