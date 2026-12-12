# Reject far collision pairs before entering the distance path

[Alien stress test](README.md)

**Exclude the helper-call version from the recommended build.** It recovered 0.83 ms of the wrapper-only build's 1.14 ms regression. Mean CPU preparation remained 0.30 ms slower than the control. IDO emitted a separate call on every pair, costing 0.50 ms inclusive per frame. Disassembly identifies gameplay-outside address `0x8007B310` as the guard and `0x8007B3A8` as the full overlap check. The CSV labels these static targets with a frontend symbol at the shared address. The full check ran 19.54 times per frame.

## Change and scope

Reuse the existing two-unit bound and overflow guard in the type-selection wrapper. Only possible overlaps reach `CheckEntityOverlap`, and the direct entry from vehicle code still applies the guard. The split keeps distant pairs from entering the full overlap routine even though they still need the type records for their radii.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,pair-wrapper`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,pair-wrapper,pair-hoist`.

The local artifact prefixes are `build/alien-stress/pair-wrapper` and `build/alien-stress/pair-hoist`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1283 | 1268 | -15 |
| Frame rate (fps) | 13.99 | 14.15 | +0.17 |
| CPU preparation samples | 299 | 300 | +1 |
| CPU preparation mean (ms) | 70.880 | 70.046 | -0.834 |
| CPU preparation median (ms) | 71.099 | 70.597 | -0.502 |
| CPU preparation p95 (ms) | 79.146 | 77.854 | -1.292 |
| CPU preparation max (ms) | 82.667 | 83.033 | +0.366 |
| Graphics task latency samples | 299 | 300 | +1 |
| Graphics task latency mean (ms) | 71.841 | 71.024 | -0.817 |
| Graphics task latency median (ms) | 71.941 | 71.488 | -0.453 |
| Graphics task latency p95 (ms) | 80.360 | 78.868 | -1.492 |
| Graphics task latency max (ms) | 88.886 | 83.727 | -5.160 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 65 | 76 / 73 / 65 |
| active | 27 / 27 / 20 | 27 / 27 / 20 |
| inView | 17 / 22 / 11 | 17 / 22 / 11 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `func_8007E608_8D5B8` | 667.93 / 668.14 | 455.36 / 711.71 | 1376.65 / 1319.04 |
| `func_8007E500_8D4B0` | 667.93 / - | 824.30 / - | 905.37 / - |
| `PairOutsideCollisionRadius` | - / - | - / - | - / - |
| `CheckEntityOverlap` | - / - | - / - | - / - |
| `ResolveAlienCollisions` | 35.17 / 35.17 | 921.12 / 867.87 | 4577.76 / 4423.36 |
| `func_80084F00_93EB0` | 15.26 / 15.26 | 27.91 / 29.53 | 39.91 / 41.03 |
| `func_80084E54_93E04` | 8.36 / 8.36 | 18.67 / 22.37 | 23.73 / 28.30 |
