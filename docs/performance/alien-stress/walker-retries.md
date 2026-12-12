# Reject walker activation earlier when its pool is full

[Alien stress test](README.md)

**Reject for gameplay.** The 0.56 ms saving inside `AddActiveObject` comes with skipped state changes. Mean CPU preparation improved 0.42 ms while the worst frame was 6.96 ms slower. Keep the option for reproducing the experiment.

## Change and scope

Move the hard eight-walker capacity check ahead of height setup, collision checks and component allocation in `AddActiveObject`. The original 64-object capacity check already runs first. With the new check, a failed caller still follows its normal failure path. The early return bypasses `positionY` and `velocityY` writes, and collision processing can also change flags or apply damage before allocation.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment walker-retries`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/walker-retries`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1277 | -7 |
| Frame rate (fps) | 13.98 | 14.05 | +0.08 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 70.559 | -0.417 |
| CPU preparation median (ms) | 70.815 | 70.052 | -0.763 |
| CPU preparation p95 (ms) | 79.537 | 79.749 | +0.212 |
| CPU preparation max (ms) | 89.687 | 96.644 | +6.957 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 71.417 | -0.500 |
| Graphics task latency median (ms) | 72.228 | 70.982 | -1.247 |
| Graphics task latency p95 (ms) | 80.254 | 80.449 | +0.195 |
| Graphics task latency max (ms) | 90.420 | 97.205 | +6.785 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 67 | 76 / 73 / 66 |
| active | 27 / 26 / 22 | 27 / 26 / 21 |
| inView | 17 / 22 / 14 | 17 / 22 / 12 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `AddActiveObject` | 6.88 / 6.93 | 31.32 / 35.06 | 1790.22 / 1230.72 |
| `SetActiveObjectYPos` | 6.88 / 4.54 | 41.52 / 28.54 | 127.71 / 91.91 |
| `ResolveAlienCollisions` | 34.58 / 32.25 | 837.88 / 798.88 | 5301.53 / 4971.03 |
| `AllocateWalker` | 0.03 / 0.01 | 0.66 / 0.65 | 2.56 / 4.31 |
| `ProcessAliens` | 1.00 / 1.00 | 32.20 / 42.61 | 455.64 / 454.06 |
