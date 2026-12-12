# Carry the alien scan bound between normal updates

[Alien stress test](README.md)

**Exclude from the recommended stress build.** Mean CPU preparation rose 1.04 ms and p95 rose 3.00 ms relative to scan-tail. The collision bookkeeping loop's exclusive time fell about 0.06 ms, so the local work reduction did not translate to a faster frame.

## Change and scope

Port `33d484846` on top of the scan-tail experiment. Start each refresh at the known upper bound, reset to the full table on overlay entry or outside normal gameplay, and let allocation extend the end. Use the limit in `ProcessAliens` and both collision bookkeeping sweeps. Clear hit flash on every entry that has the flag set. A full-table read still covers direct flag writes by level code.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment scan-tail`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment scan-tail,scan-persistent`.

The local artifact prefixes are `build/alien-stress/scan-tail` and `build/alien-stress/scan-persistent`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1277 | 1294 | +17 |
| Frame rate (fps) | 14.05 | 13.87 | -0.18 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.567 | 71.611 | +1.044 |
| CPU preparation median (ms) | 70.589 | 71.167 | +0.578 |
| CPU preparation p95 (ms) | 78.504 | 81.500 | +2.996 |
| CPU preparation max (ms) | 83.110 | 88.669 | +5.559 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.439 | 72.382 | +0.942 |
| Graphics task latency median (ms) | 71.558 | 72.132 | +0.574 |
| Graphics task latency p95 (ms) | 79.488 | 82.095 | +2.607 |
| Graphics task latency max (ms) | 90.043 | 89.254 | -0.789 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 65 | 76 / 73 / 61 |
| active | 27 / 27 / 20 | 27 / 25 / 18 |
| inView | 17 / 22 / 11 | 17 / 22 / 9 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `RefreshAlienScanLimit` | 1.00 / 1.00 | 114.88 / 3.28 | 123.90 / 3.71 |
| `ProcessAliens` | 1.00 / 1.00 | 34.85 / 30.43 | 436.35 / 455.29 |
| `DrawComplexObjects` | 1.00 / 1.00 | 59.56 / 62.26 | 519.10 / 526.87 |
| `func_8007AF8C_89F3C` | 1.00 / 1.00 | 85.45 / 81.79 | 88.18 / 87.09 |
| `func_8007FDD8_8ED88` | 1.00 / 1.00 | 208.75 / 147.67 | 497.20 / 487.93 |
| `ResolveAlienCollisions` | 35.17 / 32.41 | 817.26 / 741.74 | 4759.59 / 4609.11 |
| `GetTerrainHeightFixed` | 1462.54 / 1425.14 | 1644.97 / 1970.26 | 1735.13 / 2073.82 |
