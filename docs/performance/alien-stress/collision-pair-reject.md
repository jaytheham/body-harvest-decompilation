# Reject distant collision pairs early

[Alien stress test](README.md)

**Keep as a stress option.** Mean CPU preparation fell 1.93 ms. The original 2D and 3D distance functions went from 594 combined calls per frame to 20.

## Change and scope

The pair test checks the horizontal axes against the radius sum with a two-unit allowance for halving and square-root rounding. Coordinates outside the guarded range fall through to the original distance calculation to preserve its signed-overflow behavior.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject`.

The local artifact prefixes are `build/alien-stress/windows-base` and `build/alien-stress/windows-pair`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1325 | 1290 | -35 |
| Frame rate (fps) | 13.55 | 13.91 | +0.37 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 73.284 | 71.357 | -1.927 |
| CPU preparation median (ms) | 73.091 | 71.067 | -2.024 |
| CPU preparation p95 (ms) | 82.598 | 80.096 | -2.502 |
| CPU preparation max (ms) | 87.647 | 87.452 | -0.195 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 74.138 | 72.135 | -2.003 |
| Graphics task latency median (ms) | 73.826 | 71.841 | -1.985 |
| Graphics task latency p95 (ms) | 83.335 | 80.838 | -2.498 |
| Graphics task latency max (ms) | 88.506 | 88.265 | -0.241 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 71 / 68 | 76 / 73 / 67 |
| active | 27 / 25 / 24 | 27 / 26 / 22 |
| inView | 17 / 18 / 15 | 17 / 22 / 14 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `func_8007E500_8D4B0` | 589.77 / 646.32 | 726.71 / 762.11 | 1797.86 / 849.49 |
| `func_8007E608_8D5B8` | 589.77 / 646.32 | 902.42 / 882.47 | 2722.79 / 1757.71 |
| `ResolveAlienCollisions` | 32.85 / 34.58 | 860.48 / 844.31 | 6273.97 / 5529.50 |
| `func_80084E54_93E04` | 144.87 / 6.31 | 183.61 / 23.64 | 250.48 / 28.24 |
| `func_80084F00_93EB0` | 449.13 / 13.76 | 622.41 / 45.85 | 819.37 / 52.88 |
