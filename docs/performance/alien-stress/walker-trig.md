# Share trig between a walker's foot anchor radii

[Alien stress test](README.md)

**Keep as a stress option.** The walker anchor function fell from 0.51 to 0.40 ms inclusive per frame. The 0.26 ms change in the full-frame mean is small relative to the layout variation seen in the earlier series.

## Change and scope

For each side of a limb pair, compute one sine and cosine at the original angle. Apply each result independently to the short and long radii with the original arithmetic and stores. The center anchor's calculations are separate.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment walker-trig`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/walker-trig`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1279 | -5 |
| Frame rate (fps) | 13.98 | 14.03 | +0.05 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 70.722 | -0.255 |
| CPU preparation median (ms) | 70.815 | 70.707 | -0.108 |
| CPU preparation p95 (ms) | 79.537 | 79.337 | -0.201 |
| CPU preparation max (ms) | 89.687 | 88.086 | -1.601 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 71.592 | -0.326 |
| Graphics task latency median (ms) | 72.228 | 71.538 | -0.690 |
| Graphics task latency p95 (ms) | 80.254 | 80.018 | -0.236 |
| Graphics task latency max (ms) | 90.420 | 88.848 | -1.572 |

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
| `func_800F2980_101930` | 8.32 / 8.32 | 316.01 / 284.09 | 506.27 / 399.08 |
| `coss` | 1230.81 / 1173.72 | 368.94 / 357.92 | 1064.96 / 1046.06 |
| `sins` | 2501.69 / 2384.68 | 1293.09 / 1240.44 | 1394.47 / 1338.49 |
| `GetTerrainHeightFixed` | 1429.08 / 1421.08 | 1968.10 / 2211.72 | 2068.04 / 2320.40 |
