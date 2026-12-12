# Reuse the building-cell lookup across consecutive probes

[Alien stress test](README.md)

**Keep as a stress option.** Mean CPU preparation fell 0.90 ms. The building lookup ran 124 fewer times per frame. The cost of a lookup rose on the new call path, so the reduction in calls is the more direct result.

## Change and scope

Keep the last signed cell pair and its enabled building index on the stack for one `func_800831A4_92154` call. Reuse that index for another point in the same cell. Building height sampling and point-specific collision checks still run on every probe. This path samples height data and marks its building type in use. It does not modify the cell hash or the building enabled bit between probes.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-cell`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/probe-cell`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1268 | -16 |
| Frame rate (fps) | 13.98 | 14.15 | +0.18 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 70.081 | -0.895 |
| CPU preparation median (ms) | 70.815 | 69.728 | -1.087 |
| CPU preparation p95 (ms) | 79.537 | 77.971 | -1.567 |
| CPU preparation max (ms) | 89.687 | 85.140 | -4.547 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 70.989 | -0.929 |
| Graphics task latency median (ms) | 72.228 | 70.422 | -1.806 |
| Graphics task latency p95 (ms) | 80.254 | 79.031 | -1.223 |
| Graphics task latency max (ms) | 90.420 | 85.983 | -4.437 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 67 | 76 / 73 / 67 |
| active | 27 / 26 / 22 | 27 / 26 / 22 |
| inView | 17 / 22 / 14 | 17 / 22 / 14 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `func_800831A4_92154` | 25.80 / 25.80 | 528.16 / 557.63 | 2238.15 / 1927.01 |
| `func_80083060_92010` | 206.63 / - | 194.55 / - | 1602.08 / - |
| `ProbeAlienObstacle` | - / - | - / - | - / - |
| `func_8011D260_12C210` | 560.68 / 436.42 | 892.95 / 891.03 | 956.81 / 942.71 |
| `func_8011E6FC_12D6AC` | 550.00 / 343.78 | 858.44 / 653.06 | 3164.40 / 2386.54 |
| `GetTerrainHeightFixed` | 1429.08 / 1422.14 | 1968.10 / 1813.37 | 2068.04 / 1911.68 |
