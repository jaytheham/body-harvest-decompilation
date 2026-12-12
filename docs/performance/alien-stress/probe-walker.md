# Add walker trig reuse on top of both probe changes

[Alien stress test](README.md)

**Exclude walker trig from the stacked recommendation.** The mean CPU frame took 2.02 ms longer and the run took 36 more video fields. The final checkpoint also had two fewer surviving aliens. The standalone change and this interaction are both available for reproduction.

## Change and scope

Combine the walker foot anchor trig reuse with both probe changes to check whether the standalone local gain carries through.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,walker-trig`.

The local artifact prefixes are `build/alien-stress/probe-combined` and `build/alien-stress/probe-walker`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1263 | 1299 | +36 |
| Frame rate (fps) | 14.21 | 13.82 | -0.39 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 69.742 | 71.762 | +2.020 |
| CPU preparation median (ms) | 69.270 | 72.306 | +3.037 |
| CPU preparation p95 (ms) | 77.968 | 79.832 | +1.864 |
| CPU preparation max (ms) | 84.766 | 84.340 | -0.426 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 70.736 | 72.770 | +2.034 |
| Graphics task latency median (ms) | 70.394 | 73.195 | +2.800 |
| Graphics task latency p95 (ms) | 78.641 | 80.933 | +2.293 |
| Graphics task latency max (ms) | 85.593 | 87.688 | +2.095 |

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
| `func_800F2980_101930` | 8.32 / 9.49 | 326.89 / 342.01 | 515.15 / 476.82 |
| `func_800831A4_92154` | 25.80 / 25.45 | 550.73 / 540.25 | 1753.39 / 1831.97 |
| `GetTerrainHeightFixed` | 1421.12 / 1461.78 | 1954.56 / 2221.49 | 2058.92 / 2341.45 |
| `func_8011D260_12C210` | 436.18 / 439.09 | 933.06 / 969.36 | 995.97 / 1027.10 |
| `coss` | 1017.25 / 990.69 | 304.56 / 292.86 | 951.68 / 947.26 |
| `sins` | 2071.72 / 2030.64 | 1174.35 / 1148.78 | 1271.05 / 1237.99 |
