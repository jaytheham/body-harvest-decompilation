# Limit the vehicle-versus-alien scan to occupied slots

[Alien stress test](README.md)

**Exclude from the recommended stress build.** The vehicle scan fell from 0.51 to 0.28 ms inclusive per frame. Full-frame mean rose by 0.12 ms and p95 rose by 1.55 ms. The final checkpoint had four fewer living aliens.

## Change and scope

Port `e48fdec3b` on top of the scan-tail experiment. Use the occupied end only when the level's type-zero definition disallows the collision. Empty entries can retain flags, so a type-zero definition with collision enabled still scans all 255 entries.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment scan-tail`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment scan-tail,vehicle-scan`.

The local artifact prefixes are `build/alien-stress/scan-tail` and `build/alien-stress/vehicle-scan`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1277 | 1277 | +0 |
| Frame rate (fps) | 14.05 | 14.05 | +0.00 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 70.567 | 70.687 | +0.121 |
| CPU preparation median (ms) | 70.589 | 69.926 | -0.663 |
| CPU preparation p95 (ms) | 78.504 | 80.051 | +1.547 |
| CPU preparation max (ms) | 83.110 | 91.387 | +8.277 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 71.439 | 71.421 | -0.018 |
| Graphics task latency median (ms) | 71.558 | 70.637 | -0.920 |
| Graphics task latency p95 (ms) | 79.488 | 80.713 | +1.226 |
| Graphics task latency max (ms) | 90.043 | 92.060 | +2.017 |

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
| `func_8010FF84_11EF34` | 2.65 / 2.31 | 359.09 / 132.48 | 513.80 / 275.27 |
| `func_8007E608_8D5B8` | 668.14 / 576.16 | 875.85 / 759.25 | 1687.49 / 1453.79 |
| `ResolveAlienCollisions` | 35.17 / 32.48 | 817.26 / 779.11 | 4759.59 / 4428.89 |
| `GetTerrainHeightFixed` | 1462.54 / 1427.35 | 1644.97 / 1575.12 | 1735.13 / 1667.67 |
