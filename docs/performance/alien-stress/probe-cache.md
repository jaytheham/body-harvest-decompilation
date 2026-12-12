# Add the global building-cell cache after the probe changes

[Alien stress test](README.md)

**Exclude the global cache from the stacked recommendation.** The lookup took 0.33 ms less per frame, but mean CPU preparation rose 1.46 ms and p95 rose 1.59 ms. The maximum CPU sample improved by 2.28 ms, and the run ended with two fewer living aliens.

## Change and scope

Test whether the 256-entry cache still pays off after repeated lookups within one obstacle test have already been eliminated. The global cache can still reuse cells across tests and across update frames.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,building-cache`.

The local artifact prefixes are `build/alien-stress/probe-combined` and `build/alien-stress/probe-cache`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1263 | 1290 | +27 |
| Frame rate (fps) | 14.21 | 13.91 | -0.30 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 69.742 | 71.204 | +1.462 |
| CPU preparation median (ms) | 69.270 | 71.737 | +2.468 |
| CPU preparation p95 (ms) | 77.968 | 79.560 | +1.592 |
| CPU preparation max (ms) | 84.766 | 82.481 | -2.285 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 70.736 | 72.129 | +1.393 |
| Graphics task latency median (ms) | 70.394 | 72.550 | +2.156 |
| Graphics task latency p95 (ms) | 78.641 | 80.701 | +2.060 |
| Graphics task latency max (ms) | 85.593 | 85.740 | +0.148 |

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
| `func_8011D260_12C210` | 436.18 / 439.37 | 933.06 / 624.47 | 995.97 / 661.64 |
| `func_800831A4_92154` | 25.80 / 25.45 | 550.73 / 555.93 | 1753.39 / 1526.24 |
| `ResolveAlienCollisions` | 34.58 / 35.17 | 846.84 / 870.01 | 4534.42 / 4499.81 |
| `GetTerrainHeightFixed` | 1421.12 / 1462.73 | 1954.56 / 1661.35 | 2058.92 / 1759.79 |
