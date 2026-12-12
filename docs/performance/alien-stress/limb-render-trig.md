# Share sine and cosine in the walker geometry emitters

[Alien stress test](README.md)

**Exclude from the recommended build.** The two emitters together saved 0.03 ms inclusive per frame at the same call counts. The full-frame mean rose 0.56 ms and p95 rose 0.48 ms despite matching alien counts at all three checkpoints.

## Change and scope

Compute two integer sine samples for `func_800F554C_1044FC` and reuse them for the perpendicular and forward vectors. In `func_800F63D0_105380`, use the negated sine directly for the cosine of the quarter-turn angle. Both identities were checked against the libultra table over all 65,536 input angles. The integer conversion and vertex arithmetic keep their original rounding.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,limb-render-trig`.

The local artifact prefixes are `build/alien-stress/probe-combined` and `build/alien-stress/limb-render-trig`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1263 | 1272 | +9 |
| Frame rate (fps) | 14.21 | 14.11 | -0.10 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 69.742 | 70.302 | +0.560 |
| CPU preparation median (ms) | 69.270 | 70.173 | +0.903 |
| CPU preparation p95 (ms) | 77.968 | 78.451 | +0.484 |
| CPU preparation max (ms) | 84.766 | 88.187 | +3.421 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 70.736 | 71.164 | +0.427 |
| Graphics task latency median (ms) | 70.394 | 71.167 | +0.772 |
| Graphics task latency p95 (ms) | 78.641 | 79.177 | +0.537 |
| Graphics task latency max (ms) | 85.593 | 89.014 | +3.422 |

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
| `func_800F554C_1044FC` | 14.02 / 14.02 | 703.46 / 698.42 | 833.10 / 812.13 |
| `func_800F63D0_105380` | 5.82 / 5.82 | 404.05 / 398.24 | 497.12 / 488.73 |
| `coss` | 1017.25 / 983.39 | 304.56 / 292.92 | 951.68 / 913.68 |
| `sins` | 2071.72 / 2043.72 | 1174.35 / 1171.83 | 1271.05 / 1266.86 |
