# Drop redundant type writes in the collision wrapper

[Alien stress test](README.md)

**Exclude from the recommended build.** Removing the writes lowered wrapper self time from 839 to 455 µs per frame, and inclusive cost from 1.65 to 1.38 ms. Overall CPU preparation rose by 1.14 ms. Pair calls rose from 646 to 668 per frame and the run ended with two fewer living aliens.

## Change and scope

`func_8007E608_8D5B8` selects the two type records before testing for overlap. Its save-and-restore code writes back the original `unk8` values, and the level-specific branches do not change them. The overlap routine and its callees only read the records. The experiment retains the original alien-versus-vehicle dispatch and returns the same overlap test directly.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,pair-wrapper`.

The local artifact prefixes are `build/alien-stress/probe-combined` and `build/alien-stress/pair-wrapper`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1263 | 1283 | +20 |
| Frame rate (fps) | 14.21 | 13.99 | -0.22 |
| CPU preparation samples | 300 | 299 | -1 |
| CPU preparation mean (ms) | 69.742 | 70.880 | +1.138 |
| CPU preparation median (ms) | 69.270 | 71.099 | +1.830 |
| CPU preparation p95 (ms) | 77.968 | 79.146 | +1.178 |
| CPU preparation max (ms) | 84.766 | 82.667 | -2.099 |
| Graphics task latency samples | 300 | 299 | -1 |
| Graphics task latency mean (ms) | 70.736 | 71.841 | +1.105 |
| Graphics task latency median (ms) | 70.394 | 71.941 | +1.547 |
| Graphics task latency p95 (ms) | 78.641 | 80.360 | +1.719 |
| Graphics task latency max (ms) | 85.593 | 88.886 | +3.293 |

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
| `func_8007E608_8D5B8` | 646.32 / 667.93 | 838.93 / 455.36 | 1646.85 / 1376.65 |
| `func_8007E500_8D4B0` | 646.32 / 667.93 | 705.27 / 824.30 | 778.05 / 905.37 |
| `ResolveAlienCollisions` | 34.58 / 35.17 | 846.84 / 921.12 | 4534.42 / 4577.76 |
| `func_80084F00_93EB0` | 13.76 / 15.26 | 25.58 / 27.91 | 37.13 / 39.91 |
| `func_80084E54_93E04` | 6.31 / 8.36 | 17.58 / 18.67 | 21.31 / 23.73 |
