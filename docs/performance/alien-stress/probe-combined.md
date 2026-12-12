# Add last-cell reuse on top of fixed probe directions

[Alien stress test](README.md)

**Keep the paired probe changes.** Adding cell reuse to fixed directions saved 0.15 ms in mean CPU preparation and 0.83 ms at p95. Together the two flags saved 1.23 ms in mean CPU preparation relative to the earlier combined control, with all three alien checkpoints matching its counts.

## Change and scope

Add the per-probe building-cell index reuse on top of the eight-entry trig table. The two paths still use point-specific heights and the original collision predicates.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`.

The local artifact prefixes are `build/alien-stress/probe-directions` and `build/alien-stress/probe-combined`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1266 | 1263 | -3 |
| Frame rate (fps) | 14.18 | 14.21 | +0.03 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 69.891 | 69.742 | -0.149 |
| CPU preparation median (ms) | 69.628 | 69.270 | -0.359 |
| CPU preparation p95 (ms) | 78.796 | 77.968 | -0.828 |
| CPU preparation max (ms) | 84.819 | 84.766 | -0.052 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 70.853 | 70.736 | -0.117 |
| Graphics task latency median (ms) | 70.789 | 70.394 | -0.394 |
| Graphics task latency p95 (ms) | 79.519 | 78.641 | -0.879 |
| Graphics task latency max (ms) | 85.653 | 85.593 | -0.060 |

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
| `func_800831A4_92154` | 25.80 / 25.80 | 512.47 / 550.73 | 2061.66 / 1753.39 |
| `func_80083060_92010` | 206.63 / - | 191.61 / - | 1624.54 / - |
| `ProbeAlienObstacle` | - / - | - / - | - / - |
| `func_8011D260_12C210` | 560.88 / 436.18 | 913.25 / 933.06 | 976.57 / 995.97 |
| `ResolveAlienCollisions` | 34.58 / 34.58 | 897.06 / 846.84 | 5016.32 / 4534.42 |
| `coss` | 1017.25 / 1017.25 | 326.88 / 304.56 | 942.39 / 951.68 |
| `sins` | 2071.73 / 2071.72 | 1142.11 / 1174.35 | 1232.99 / 1271.05 |
