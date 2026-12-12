# Add the occupied alien bound to the probe and cache build

[Alien stress test](README.md)

**Exclude the scan bound from this stacked build.** The two runs occupied the same number of fields and their mean CPU preparation was within 0.08 ms. The category pass saved 0.13 ms inclusive while refreshing the bound cost 0.12 ms. The timer stream reported an extra update in the after window, and its maximum CPU sample was 3.69 ms slower.

## Change and scope

Apply the per-update occupied-table scan bound to the stacked probe and building-cache variant. This checks whether the scan wins carry over when the main obstacle paths already cost less.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,building-cache`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,building-cache,scan-tail`.

The local artifact prefixes are `build/alien-stress/probe-cache` and `build/alien-stress/probe-cache-tail`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1290 | 1290 | +0 |
| Frame rate (fps) | 13.91 | 13.91 | +0.00 |
| CPU preparation samples | 300 | 301 | +1 |
| CPU preparation mean (ms) | 71.204 | 71.278 | +0.074 |
| CPU preparation median (ms) | 71.737 | 71.056 | -0.681 |
| CPU preparation p95 (ms) | 79.560 | 79.191 | -0.369 |
| CPU preparation max (ms) | 82.481 | 86.169 | +3.688 |
| Graphics task latency samples | 300 | 301 | +1 |
| Graphics task latency mean (ms) | 72.129 | 72.150 | +0.020 |
| Graphics task latency median (ms) | 72.550 | 72.089 | -0.461 |
| Graphics task latency p95 (ms) | 80.701 | 79.783 | -0.918 |
| Graphics task latency max (ms) | 85.740 | 86.912 | +1.172 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 65 | 76 / 73 / 67 |
| active | 27 / 27 / 20 | 27 / 26 / 22 |
| inView | 17 / 22 / 11 | 17 / 22 / 14 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `RefreshAlienScanLimit` | - / 1.00 | - / 111.40 | - / 122.66 |
| `func_8007AF8C_89F3C` | 1.00 / 1.00 | 207.21 / 82.80 | 217.10 / 86.53 |
| `DisplayScanner` | 1.00 / 1.00 | 224.01 / 210.64 | 536.07 / 556.26 |
| `func_80126B80_135B30` | 1.13 / 1.10 | 229.65 / 229.77 | 438.23 / 376.92 |
| `GetTerrainHeightFixed` | 1462.73 / 1433.80 | 1661.35 / 1547.62 | 1759.79 / 1641.84 |
