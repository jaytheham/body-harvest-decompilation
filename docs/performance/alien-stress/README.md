# Alien stress test: Greece with 80 aliens (in progress)

The fastest measured 80-alien build averaged **69.74 ms** of CPU preparation, down from **73.28 ms** on the reproduced baseline. The collision, obstacle, activation, walker and scan experiments have opt-in build flags and individual before-and-after logs.

## Stress setup

Build from PowerShell with `.\tools\make.ps1 -PerfAlienStress` or from Linux with `make PERF_ALIEN_STRESS=1`. The stress build skips the retail ROM checksum check.

- `PerfAlienStressSpawn()` (`src/overlay_gameplay/outside/7F220.c`), called at the end of the normal outdoor update `func_80071F28_80ED8`. On the first normal update in Greece it spawns 80 aliens with the game's own allocator `func_8007956C_8851C`, in four rings of 20 at 300/600/900/1200 units around the player (inside the ±0x900 active-object window). Use `-PerfAlienStressCount n` or `PERF_ALIEN_STRESS_COUNT=n` to change the count. Types cycle Scout, Bomber, DoodleBug, Flea, Drone, Gun Flea, Scout, Flea, Spyder, Warrior (all defined in Greece's alien type table). Position, stage (`func_800B0F20_BFED0`), facing and terrain height (`func_80080510_8F4C0`) are set the way the wave spawner `func_800AEE5C_BDE0C` does it. `waveIndex` stays 0xFF, so their deaths don't affect any wave.
- The player is invincible: `func_80123E90_132E40` returns early for `D_80052B34`.
- Note: alien and vehicle `positionX/Z` are in the same units (the quarter-unit note in `AlienInstance` doesn't hold for this comparison; `CheatKillNearbyAliens` compares them directly).

## Measurement

[measurement/run.sh](measurement/run.sh) `<rom> <elf> <map> <outPrefix> [gameFrames=300]` runs [measurement/alien_stress.js](measurement/alien_stress.js) in the prebuilt headless profiler from `tools/ares-cpu-profiler`: cold boot, the same menu route as `profile_greece.js`, dialogue skipped, 40 game frames to let the swarm close in, then a window of **300 game frames** (`D_80052A8C`). Input is keyed to the game frame (turning on the spot, direction changing every 60 game frames), so two builds get the same input over the same game frames. It writes the per-function report, the game's own timers (`cpuFramePrepTime`, `gfxTaskLatency`, read through the data cache each field) and alien counts at the start, middle and end of the window, plus screenshots.

Runs are deterministic: two runs of the same ROM gave identical timer samples and alien counts. As in the attract-demo series, frame-time changes alter how many fields each frame spans, so the simulation drifts between builds; alien counts are recorded so that drift is visible.

Wall time is about 90 s per run in the device VM. Later runs built the ROM on Windows and ran the profiler in WSL with `pyelftools` available to `python3`. Save the ROM, ELF and map together before switching build flags. The profiler uses the map for gameplay variables and the ELF for function names.

## Baseline (QoL `45818f21e`, no earlier perf changes applied)

Same scenario, stress build with 0 and with 80 aliens:

| 300-game-frame window | 0 aliens | 80 aliens |
|---|---:|---:|
| Aliens alive (start / mid / end) | 1 / 1 / 1 | 76 / 71 / 68 |
| Aliens in the active-object list (max 64) | – | 27 / 25 / 24 |
| Aliens on screen (`ALIEN_FLAG_IN_VIEW`) | 1 / 0 / 0 | 17 / 18 / 15 |
| Frame rate (fps) | 29.6 | 13.5 |
| Video fields for 300 game frames | 607 | 1325 |
| CPU frame preparation, mean (ms) | 30.75 | 73.28 |
| CPU frame preparation, median (ms) | 30.58 | 73.09 |
| CPU frame preparation, p95 (ms) | 32.95 | 82.60 |
| CPU frame preparation, max (ms) | 38.02 | 87.65 |
| Graphics task latency, mean (ms) | 34.11 | 74.14 |

The swarm adds about **42.5 ms of CPU per frame**. Part of that is not alien code: work that scales with wall time (audio synthesis, SI interrupts, idle) grows per frame because each frame is now 4.4 fields long instead of 2.0. Audio alone (`alAdpcmPull`, `alResamplePull`, `alEnvmixerPull`, `0x800249A4`, `0x80023D10`, `func_80000B14_1714`) is about +6 ms/frame for that reason.

### Where the alien time goes (exclusive µs per frame, 0 → 80 aliens, biggest increases)

| Function | Calls/frame | Excl µs/frame | Δ | Incl µs/frame (80) | What it is |
|---|---:|---:|---:|---:|---|
| `GetTerrainHeightFixed` | 436 → 1391 | 688 → 2478 | +1790 | 2587 | Terrain height; ~950 extra calls/frame from aliens |
| `func_8011E6FC_12D6AC` | 65 → 535 | 161 → 1279 | +1118 | 4622 | Height including buildings: building-cell hash lookup, then terrain. High I-cache refill (63 KB/frame) |
| `func_8007E608_8D5B8` | 1 → 590 | 2 → 902 | +900 | 2723 | Entity pair overlap test (alien vs alien/vehicle) |
| `ResolveAlienCollisions` | 0 → 33 | 2 → 860 | +858 | **6274** | Alien vs terrain/buildings/vehicles/aliens; O(active²) inner loop, recursive |
| `sins`/`coss` | 647 → 2426 | 385 → 1227 | +842 | 1324 | Many from the 8–22 probe points per call in `func_800831A4_92154` |
| `func_800F554C_1044FC` | 0 → 16 | 0 → 809 | +809 | 958 | Emits walker limb geometry and vertex colours |
| `func_8007E500_8D4B0` | 1 → 590 | 2 → 727 | +725 | 1798 | Body of the pair test: 3D distance with `sqrtf`, then radius/height compare |
| `func_80084F00_93EB0` | 0 → 449 | 0 → 622 | +622 | 819 | 3D distance (`sqrtf`) used by the pair test |
| `func_8011D19C_12C14C` + `func_8011CBD8_12BB88` + `func_8011CC20_12BBD0` + `func_8011D260_12C210` | 75 → 546 each | ~0.3 → 1.5 ms | +1.2 ms | – | Building hash-table lookup: four nested calls and a `% 6500` per probe |
| `func_800831A4_92154` | 0 → 25 | 4 → 486 | +483 | 2955 | Building/terrain obstacle probe: 8 points around the alien (up to 14 more), each via `func_80083060_92010` (2.5 ms incl) |
| `func_800C5D14_D4CC4`, `func_800F63D0_105380`, `func_800F4258_103208`, `func_800F2980_101930` | – | 0 → ~1.5 ms | +1.5 ms | – | Effect ribbon vertices, alternate limb geometry, walker joint calculation, walker foot anchor placement |
| `AddActiveObject` | – | – | – | 2096 | Inactive aliens retry activation every 4 frames; failed tries still run `ResolveAlienCollisions` and terrain lookups |

The original 0-alien run is recorded in the table above. The Windows runs write function reports, timer samples and screenshots under `build/alien-stress/`.

## Measured changes

Each run uses the same 80-alien scenario and covers 300 game frames. The Windows baseline matched the original 80-alien run's timings and alien counts. The flags can be combined to test interactions between the changes.

| Metric | Baseline | Pair reject | Building lookup | Both |
|---|---:|---:|---:|---:|
| Field count | 1325 | 1290 | 1319 | 1284 |
| Frame rate (fps) | 13.55 | 13.91 | 13.61 | 13.98 |
| CPU preparation mean (ms) | 73.28 | 71.36 | 72.86 | 70.98 |
| CPU preparation median (ms) | 73.09 | 71.07 | 72.99 | 70.82 |
| CPU preparation p95 (ms) | 82.60 | 80.10 | 81.42 | 79.54 |
| CPU preparation max (ms) | 87.65 | 87.45 | 91.03 | 89.69 |
| Graphics task latency mean (ms) | 74.14 | 72.13 | 73.85 | 71.92 |
| Aliens alive (start / mid / end) | 76 / 71 / 68 | 76 / 73 / 67 | 76 / 71 / 61 | 76 / 73 / 67 |
| Aliens active (start / mid / end) | 27 / 25 / 24 | 27 / 26 / 22 | 27 / 26 / 16 | 27 / 26 / 22 |
| Aliens in view (start / mid / end) | 17 / 18 / 15 | 17 / 22 / 14 | 17 / 21 / 8 | 17 / 22 / 14 |

The combined build saved **2.31 ms** in mean CPU preparation and **3.06 ms** at p95. Its worst CPU sample was 2.04 ms slower than baseline. The pair-reject and combined runs had matching alien counts at the three checkpoints and identical pair-test counts across the window. The screenshots differed in all comparisons, as did frame pacing, so these runs do not establish identical simulation states.

The local reports are `build/alien-stress/windows-{base,pair,building,combined}_report.md`. The same prefixes identify the timer JSON, per-function CSV and screenshots.

### Collision-pair reject

Add `-PerfAlienPairReject` in PowerShell or `PERF_ALIEN_PAIR_REJECT=1` in Make. `func_8007E500_8D4B0` rejects a pair if either horizontal separation exceeds the sum of the radii by more than two units. This leaves room for both distance functions to halve the coordinate deltas and truncate the square root. The guard caps all three absolute deltas at `0xD100`, where `3 * (0xD100 >> 1)^2` fits in `s32`. Larger deltas use the original distance code.

The pair test fell from **1.80 to 0.85 ms inclusive per frame** despite receiving 646 calls per frame, up from 590. The two distance functions together fell from 594 to 20 calls per frame. `ResolveAlienCollisions` fell from 6.27 to 5.53 ms inclusive per frame. Total CPU preparation fell by 1.93 ms. Other costs moved as well, including terrain lookups, so the full frame improvement cannot be attributed to the reject alone.

### Building lookup

Add `-PerfAlienBuildingLookup` in PowerShell or `PERF_ALIEN_BUILDING_LOOKUP=1` in Make. `func_8011D260_12C210` computes the same hash and walks the same slots directly, with the building's enabled flag checked on a key match. The lookup and table writes still use the same key, probe sequence and empty sentinel. The initial key and slot were checked across all 65,536 cell coordinate pairs.

The standalone lookup fell from **1.55 to 0.98 ms inclusive per frame** at 546 and 553 calls per frame respectively. IDO emitted a leaf function and kept `divu` for `% 6500`. The full-frame mean CPU saving was 0.43 ms, with seven fewer aliens alive at the end of the window. Treat the local lookup saving as the more direct measurement.

### Normal build verification

With all stress options off, the native US build produced SHA-1 `22e4ac1f8b9400506a139f98c3da2f37651767bf` both with the working changes and with the four game source files restored to their tracked versions. The existing QoL build fails the retail SHA-1 check in both cases.

After the follow-up experiments, the rebuilt prior stress control matched its saved ROM byte for byte. The normal US ROM still produced the same QoL SHA-1 shown above.

## Per-change logs

Negative deltas are faster. The later passes use the run with pair rejection and the fused lookup as their control. The persistent and vehicle bounds are measured against `scan-tail` because they depend on its occupied-table limit. The deltas include layout and workload effects, so adding the individual deltas does not predict the result of stacking the flags.

| Change | CPU prep mean Δ | CPU prep p95 Δ | Log |
|---|---:|---:|---|
| Early collision-pair reject | −1.93 ms | −2.50 ms | [Collision pairs](collision-pair-reject.md) |
| Fused building lookup | −0.43 ms | −1.18 ms | [Building lookup](building-lookup.md) |
| Fixed directions for the first eight probes | −1.09 ms | −0.74 ms | [Probe directions](probe-directions.md) |
| Last building cell within an obstacle test | −0.90 ms | −1.57 ms | [Probe cell](probe-cell.md) |
| Reuse terrain height during activation and probes | +0.45 ms | −0.20 ms | [Terrain reuse](terrain-reuse.md) |
| Reject walker activation early when the pool is full | −0.42 ms | +0.21 ms | [Walker retries](walker-retries.md) |
| Reuse trig for the two foot anchor radii | −0.26 ms | −0.20 ms | [Walker trig](walker-trig.md) |
| Bound scans to the occupied alien table | −0.41 ms | −1.03 ms | [Scan tail](scan-tail.md) |
| Carry the occupied bound between updates | +1.04 ms | +3.00 ms | [Persistent scan bound](scan-persistent.md) |
| Bound vehicle collision scans | +0.12 ms | +1.55 ms | [Vehicle scan](vehicle-scan.md) |
| Cache building cell hits and misses | −1.11 ms | −1.82 ms | [Building cell cache](building-cache.md) |

Pass the experiment names in the logs to PowerShell with `-PerfAlienExperiment probe-directions,probe-cell`. Linux Make uses `PERF_ALIEN_EXPERIMENTS="probe-directions probe-cell"`. Keep `scan-tail` in the list when testing `scan-persistent` or `vehicle-scan`.

Each log includes game timer samples, alien counts, exclusive and inclusive function timings, and raw artifact prefixes. [compare.py](measurement/compare.py) regenerates the measurement tables from a pair of prefixes and the function names to compare.

## Recommended stress build

```powershell
.\tools\make.ps1 -PerfAlienStress -PerfAlienPairReject -PerfAlienBuildingLookup -PerfAlienExperiment probe-directions,probe-cell
```

This combination used 1,263 fields over 300 game frames, against 1,325 in the original baseline. Mean CPU preparation fell by **3.54 ms**, p95 by **4.63 ms**, and mean graphics task latency by **3.40 ms**. The final checkpoint had 67 living aliens versus 68 in the original baseline. [Full before-and-after comparison](recommended-build.md)

| Stacked test | CPU prep mean Δ versus preceding configuration | Log |
|---|---:|---|
| Last-cell reuse on fixed probe directions | −0.15 ms | [Both probe changes](probe-combined.md) |
| Walker trig reuse on both probe changes | +2.02 ms | [Walker trig interaction](probe-walker.md) |
| Global building-cell cache on both probe changes | +1.46 ms | [Building cache interaction](probe-cache.md) |
| Occupied table bound on the probe and global cache build | +0.07 ms | [Scan-bound interaction](probe-cache-tail.md) |

The walker trig and global building cache flags improved their target functions in isolation, but made the stacked run slower overall. The early walker rejection bypassed gameplay writes and is excluded on that basis. The terrain reuse, persistent scan bound and vehicle scan bound also stay outside the recommended build.

## Follow-up candidates

The control for this pass was the 69.74 ms recommended build. All five variants ran the same 300-frame scenario. Several reduced local function costs, but none reduced mean CPU preparation over the full window, so the recommended flags stay as shown above.

| Candidate | CPU prep mean | CPU prep mean Δ vs control | CPU prep p95 Δ vs control | Log |
|---|---:|---:|---:|---|
| Remove redundant collision-wrapper writes | 70.88 ms | +1.14 ms | +1.18 ms | [Pair wrapper](pair-wrapper.md) |
| Move the distance guard into the wrapper | 70.05 ms | +0.30 ms | −0.11 ms | [Hoisted guard](pair-hoist.md) |
| Inline the hoisted distance guard | 71.55 ms | +1.81 ms | +2.76 ms | [Inline guard](pair-hoist-inline.md) |
| Share trig in walker limb geometry | 70.30 ms | +0.56 ms | +0.48 ms | [Limb rendering trig](limb-render-trig.md) |
| Return early on flat terrain triangles | 71.65 ms | +1.91 ms | +3.29 ms | [Flat terrain sampling](flat-terrain.md) |

The follow-up flags reproduce each trial. With them off, the rebuilt stress control matched the saved ROM byte for byte. The normal US build also reproduced its existing QoL SHA-1 and retail-check failure.
