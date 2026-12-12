# Inline the hoisted collision guard

[Alien stress test](README.md)

**Exclude from the recommended build.** Mean CPU preparation rose 1.51 ms versus the helper-call version and 1.81 ms versus the control. The wrapper took 0.30 ms less inclusive per frame, but it also received 104 fewer calls per frame. The after run finished with five fewer living aliens than the helper-call build.

## Change and scope

Replace the out-of-line guard with the same arithmetic and predicates at both call sites. IDO disassembly shows one remaining call in the wrapper, reached only when the pair passes the guard. The full overlap routine at gameplay-outside address `0x8007B310` ran 11.47 times per frame. The CSV labels that static target with a frontend symbol at the shared address.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,pair-wrapper,pair-hoist`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,pair-wrapper,pair-hoist,pair-hoist-inline`.

The local artifact prefixes are `build/alien-stress/pair-hoist` and `build/alien-stress/pair-hoist-inline`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1268 | 1295 | +27 |
| Frame rate (fps) | 14.15 | 13.86 | -0.30 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.046 | 71.552 | +1.505 |
| CPU preparation median (ms) | 70.597 | 70.920 | +0.323 |
| CPU preparation p95 (ms) | 77.854 | 80.732 | +2.878 |
| CPU preparation max (ms) | 83.033 | 89.007 | +5.974 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.024 | 72.568 | +1.544 |
| Graphics task latency median (ms) | 71.488 | 71.917 | +0.429 |
| Graphics task latency p95 (ms) | 78.868 | 81.420 | +2.552 |
| Graphics task latency max (ms) | 83.727 | 89.661 | +5.935 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 65 | 76 / 73 / 60 |
| active | 27 / 27 / 20 | 27 / 25 / 16 |
| inView | 17 / 22 / 11 | 17 / 22 / 9 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `func_8007E608_8D5B8` | 668.14 / 564.19 | 711.71 / 923.25 | 1319.04 / 1023.22 |
| `ResolveAlienCollisions` | 35.17 / 32.07 | 867.87 / 771.78 | 4423.36 / 3871.36 |
| `GetTerrainHeightFixed` | 1460.08 / 1423.23 | 1861.91 / 1824.30 | 1963.25 / 1923.98 |
| `func_80084F00_93EB0` | 15.26 / 9.43 | 29.53 / 22.35 | 41.03 / 27.04 |
| `func_80084E54_93E04` | 8.36 / 5.85 | 22.37 / 19.58 | 28.30 / 22.78 |
