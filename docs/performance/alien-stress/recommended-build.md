# Recommended 80-alien stress build

[Alien stress test](README.md)

**Mean CPU preparation fell 3.54 ms, from 73.28 to 69.74 ms.** P95 fell by 4.63 ms and the run finished 62 fields sooner. The number of living aliens differed late in the window, so the full-frame gain includes differences in simulation and cache behavior.

## Change and scope

Enable the conservative collision-pair reject, fused building lookup, fixed probe directions and reuse of the last building cell within each obstacle test. This was the fastest measured combination by mean CPU preparation. The additional walker trig, global building cache and scan-tail stacks are documented separately.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`.

The local artifact prefixes are `build/alien-stress/windows-base` and `build/alien-stress/probe-combined`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1325 | 1263 | -62 |
| Frame rate (fps) | 13.55 | 14.21 | +0.66 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 73.284 | 69.742 | -3.542 |
| CPU preparation median (ms) | 73.091 | 69.270 | -3.822 |
| CPU preparation p95 (ms) | 82.598 | 77.968 | -4.630 |
| CPU preparation max (ms) | 87.647 | 84.766 | -2.881 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 74.138 | 70.736 | -3.402 |
| Graphics task latency median (ms) | 73.826 | 70.394 | -3.432 |
| Graphics task latency p95 (ms) | 83.335 | 78.641 | -4.695 |
| Graphics task latency max (ms) | 88.506 | 85.593 | -2.913 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 71 / 68 | 76 / 73 / 67 |
| active | 27 / 25 / 24 | 27 / 26 / 22 |
| inView | 17 / 18 / 15 | 17 / 22 / 14 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `ResolveAlienCollisions` | 32.85 / 34.58 | 860.48 / 846.84 | 6273.97 / 4534.42 |
| `func_8007E500_8D4B0` | 589.77 / 646.32 | 726.71 / 705.27 | 1797.86 / 778.05 |
| `func_800831A4_92154` | 24.83 / 25.80 | 486.37 / 550.73 | 2955.37 / 1753.39 |
| `func_8011D260_12C210` | 546.41 / 436.18 | 275.45 / 933.06 | 1546.28 / 995.97 |
| `GetTerrainHeightFixed` | 1390.94 / 1421.12 | 2477.93 / 1954.56 | 2586.89 / 2058.92 |
| `coss` | 1191.62 / 1017.25 | 327.64 / 304.56 | 985.06 / 951.68 |
| `sins` | 2426.24 / 2071.72 | 1226.86 / 1174.35 | 1323.70 / 1271.05 |
