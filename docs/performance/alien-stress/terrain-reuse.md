# Share terrain height within activation and obstacle queries

[Alien stress test](README.md)

**Exclude from the recommended stress build.** The obstacle probe and activation height path got cheaper, but mean CPU preparation rose 0.45 ms. Terrain call counts grew with the changed trajectory and the end checkpoint had two fewer living aliens.

## Change and scope

Pass the already sampled terrain height into the building height sampler. This covers `SetActiveObjectYPos`, obstacle probes that compare raw ground with building height, and the sampler's zero-height fallback. The uncovered active-alien Y updates can run after movement or in separate branches, so this test leaves cross-update caching out.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment terrain-reuse`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/terrain-reuse`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1291 | +7 |
| Frame rate (fps) | 13.98 | 13.90 | -0.08 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 71.423 | +0.446 |
| CPU preparation median (ms) | 70.815 | 71.583 | +0.768 |
| CPU preparation p95 (ms) | 79.537 | 79.337 | -0.200 |
| CPU preparation max (ms) | 89.687 | 83.972 | -5.716 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 72.201 | +0.284 |
| Graphics task latency median (ms) | 72.228 | 72.284 | +0.056 |
| Graphics task latency p95 (ms) | 80.254 | 80.049 | -0.205 |
| Graphics task latency max (ms) | 90.420 | 84.566 | -5.854 |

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
| `GetTerrainHeightFixed` | 1429.08 / 1450.57 | 1968.10 / 1864.06 | 2068.04 / 1961.40 |
| `SetActiveObjectYPos` | 6.88 / 6.69 | 41.52 / 42.82 | 127.71 / 109.91 |
| `func_80083060_92010` | 206.63 / 203.81 | 194.55 / 232.46 | 1602.08 / 1224.71 |
| `func_800831A4_92154` | 25.80 / 25.45 | 528.16 / 528.77 | 2238.15 / 1895.00 |
| `func_8011E6FC_12D6AC` | 550.00 / 337.41 | 858.44 / 422.89 | 3164.40 / 2161.46 |
| `func_8011DE6C_12CE1C` | 52.23 / 31.87 | 277.27 / 77.90 | 388.73 / 360.80 |
| `SampleBuildingHeight` | - / 48.41 | - / 277.86 | - / 289.17 |
