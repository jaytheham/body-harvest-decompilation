# Use fixed directions for the first eight obstacle probes

[Alien stress test](README.md)

**Keep as a stress option.** Mean CPU preparation fell 1.09 ms. The first pass ran about 207 probes per frame and now gets both trig values from the table. Across the whole frame, `coss` fell by 214 calls and `sins` by 430, including the calls inside `coss`.

## Change and scope

Store the eight `coss` and `sins` pairs for `i << 13` from libultra's table. The reflected table indices make the two diagonal magnitudes differ slightly, so the table retains both 23151 and 23187. Keep the original float-to-double scaling, truncation and probe order.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions`.

The local artifact prefixes are `build/alien-stress/windows-combined` and `build/alien-stress/probe-directions`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1284 | 1266 | -18 |
| Frame rate (fps) | 13.98 | 14.18 | +0.20 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.977 | 69.891 | -1.086 |
| CPU preparation median (ms) | 70.815 | 69.628 | -1.187 |
| CPU preparation p95 (ms) | 79.537 | 78.796 | -0.742 |
| CPU preparation max (ms) | 89.687 | 84.819 | -4.869 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.917 | 70.853 | -1.065 |
| Graphics task latency median (ms) | 72.228 | 70.789 | -1.440 |
| Graphics task latency p95 (ms) | 80.254 | 79.519 | -0.735 |
| Graphics task latency max (ms) | 90.420 | 85.653 | -4.767 |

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
| `func_800831A4_92154` | 25.80 / 25.80 | 528.16 / 512.47 | 2238.15 / 2061.66 |
| `func_80083060_92010` | 206.63 / 206.63 | 194.55 / 191.61 | 1602.08 / 1624.54 |
| `coss` | 1230.81 / 1017.25 | 368.94 / 326.88 | 1064.96 / 942.39 |
| `sins` | 2501.69 / 2071.73 | 1293.09 / 1142.11 | 1394.47 / 1232.99 |
| `ResolveAlienCollisions` | 34.58 / 34.58 | 837.88 / 897.06 | 5301.53 / 5016.32 |
