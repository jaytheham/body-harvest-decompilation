# Cache hits and misses in the outdoor building-cell lookup

[Alien stress test](README.md)

**Keep as a stress option.** The lookup fell from 0.96 to 0.75 ms inclusive per frame with almost the same call count. Mean CPU preparation fell 1.11 ms. Terrain exclusive time also fell, and two fewer aliens survived to the last checkpoint.

## Change and scope

Port the building cache from `1247ba455` into the fused lookup. Store the raw result in a 256-entry direct-mapped cache keyed by both cell coordinates. Building insertion invalidates the affected entry and a hash rebuild clears the cache. Check the live enabled bit on every lookup. The earlier commit's projectile eligibility change is outside this experiment.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment building-cache`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/building-cache`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1264 | -20 |
| Frame rate (fps) | 13.98 | 14.20 | +0.22 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 69.872 | -1.105 |
| CPU preparation median (ms) | 70.815 | 70.277 | -0.538 |
| CPU preparation p95 (ms) | 79.537 | 77.716 | -1.822 |
| CPU preparation max (ms) | 89.687 | 82.517 | -7.171 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 70.707 | -1.210 |
| Graphics task latency median (ms) | 72.228 | 71.239 | -0.989 |
| Graphics task latency p95 (ms) | 80.254 | 78.363 | -1.891 |
| Graphics task latency max (ms) | 90.420 | 83.112 | -7.308 |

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
| `func_8011D260_12C210` | 560.68 / 559.70 | 892.95 / 702.47 | 956.81 / 746.17 |
| `func_8011E6FC_12D6AC` | 550.00 / 548.09 | 858.44 / 482.38 | 3164.40 / 2135.32 |
| `func_800831A4_92154` | 25.80 / 25.45 | 528.16 / 489.87 | 2238.15 / 1701.29 |
| `func_8011CC40_12BBF0` | - / - | - / - | - / - |
| `GetTerrainHeightFixed` | 1429.08 / 1460.46 | 1968.10 / 1547.35 | 2068.04 / 1641.97 |
