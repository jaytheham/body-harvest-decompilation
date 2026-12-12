# Retest the flat terrain triangle shortcut under alien load

[Alien stress test](README.md)

**Exclude from the recommended build.** Terrain sampling took 0.33 ms less per frame at nearly the same call count. Despite that local improvement, mean CPU preparation rose 1.91 ms and the run ended with six fewer living aliens.

## Change and scope

Port `276f91979` to the current `GetTerrainHeightFixed`. Read the two shared corners once and skip interpolation when all three heights in the selected triangle are equal. The nonflat path preserves the original weighting on each side of the diagonal. A host check compared all 65,536 positions on each of 256 tiles, including all 64 constant heights.

## Method

The native Windows US builds ran in the same WSL ares scenario. Each run started measuring after the 40-frame settle period and recorded 300 game frames. Timing summaries use the game's mode-1 timer samples. Inclusive profiler figures include callees and should be read per function.

The before run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell`. The after run used `.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell,flat-terrain`.

The local artifact prefixes are `build/alien-stress/probe-combined` and `build/alien-stress/flat-terrain`. The screenshot files differed at all three checkpoints. Differences in field pacing can shift execution and rendering within the same game-frame window.

## Frame timings

| Metric | Before | After | Change |
|---|---:|---:|---:|
| Game frames | 300 | 300 | +0 |
| Video fields | 1263 | 1297 | +34 |
| Frame rate (fps) | 14.21 | 13.84 | -0.37 |
| CPU preparation samples | 300 | 300 | +0 |
| CPU preparation mean (ms) | 69.742 | 71.652 | +1.910 |
| CPU preparation median (ms) | 69.270 | 70.954 | +1.684 |
| CPU preparation p95 (ms) | 77.968 | 81.261 | +3.293 |
| CPU preparation max (ms) | 84.766 | 91.909 | +7.142 |
| Graphics task latency samples | 300 | 300 | +0 |
| Graphics task latency mean (ms) | 70.736 | 72.627 | +1.891 |
| Graphics task latency median (ms) | 70.394 | 71.976 | +1.582 |
| Graphics task latency p95 (ms) | 78.641 | 82.112 | +3.471 |
| Graphics task latency max (ms) | 85.593 | 92.627 | +7.034 |

## Alien counts

| Metric (start / mid / end) | Before | After |
|---|---:|---:|
| alive | 76 / 73 / 67 | 76 / 73 / 61 |
| active | 27 / 26 / 22 | 27 / 25 / 18 |
| inView | 17 / 22 / 14 | 17 / 22 / 9 |

## Per-function profile

A dash means the function was absent from the profile. Its work can be included in a caller.

| Function | Calls/frame before / after | Exclusive us/frame before / after | Inclusive us/frame before / after |
|---|---:|---:|---:|
| `GetTerrainHeightFixed` | 1421.12 / 1427.10 | 1954.56 / 1627.50 | 2058.92 / 1719.60 |
| `func_800831A4_92154` | 25.80 / 25.63 | 550.73 / 559.98 | 1753.39 / 1733.01 |
| `ResolveAlienCollisions` | 34.58 / 32.47 | 846.84 / 804.01 | 4534.42 / 4259.85 |
| `SetActiveObjectYPos` | 6.88 / 6.61 | 37.45 / 36.05 | 135.66 / 120.07 |
| `AddActiveObject` | 6.88 / 6.61 | 27.33 / 26.81 | 1567.41 / 1457.60 |
