# 2× terrain performance with 20 aliens

[Measured results and trial rankings](results.md)

## Method

The control is the US build of `n64/quality-of-life` at `0f0117c9d` with the uncommitted terrain-distance changes and the [benchmark fixture](scenario.patch). Every candidate uses that control plus one patch. Each ROM is built with `tools/make.ps1 -NonMatching`. The ROM, ELF and map from that build travel together.

The headless ares run enters Greece on Easy through the normal menus. Controller two's C-Up starts the fixture after the opening dialogue. The fixture selects 2× terrain with the Expansion Pak, uses the game's allocator to bring the total to 20 aliens, and places the new aliens around the player at alternating radii of 360 and 620 world units. It protects the player from damage and the measured aliens from death or despawn. This keeps alien AI, collisions, effects and rendering active while preserving the population.

After 40 game updates of warmup, the profiler records 120 game updates. Controller one turns for the first 60 updates and then returns to neutral. At the start and after every video field, the runner requires normal gameplay, 8 MiB RDRAM, 2× terrain and exactly 20 living, non-despawning aliens. The count includes any HCU already present. The results record how many aliens entered the active-object list and came into view.

CPU frame preparation and graphics task latency come from the game's timers. Graphics task latency includes scheduling. FPS comes from the number of video fields used by the 120-update window. The profiler also records function costs per completed framebuffer swap. A lower CPU mean can leave FPS unchanged when pacing or graphics work sets the frame rate. Timing changes can shift the camera and alien trajectories by changing the number of fields between updates.

The baseline's largest terrain costs included rectangle classification at 2.35 ms exclusive per swap, ground command generation at 2.29 ms, terrain height sampling at 1.69 ms, point classification at 1.55 ms and material lookup at 1.24 ms. Point classification also calls the shared arctangent path. Wall-time costs outside those functions include audio, scheduler activity and graphics task execution. The rankings use whole-frame measurements because layout and scheduling can move time between functions.

I inspected screenshots at the start, midpoint and end of each trial and the combined run. The two baseline captures matched byte for byte at all three checkpoints. Differences in effects and actor positions limited the cross-build comparison to checking that the workload ran and that the main geometry was present.

## Reproduce

Run from the repository root in PowerShell 7 with the native toolchain and Ubuntu on WSL. The analyzer uses Windows Python with `pyelftools`. The emulator and firmware come from `tools/ares-cpu-profiler/prebuilt`.

```powershell
$docs = 'docs/performance/2x terrain distance'
git apply -- "$docs/scenario.patch"
& "$docs/measure.ps1" -Name baseline
& "$docs/build-candidates.ps1" -Name water-height
& "$docs/measure.ps1" -Name water-height -ReuseRom
git apply -R -- "$docs/scenario.patch"
```

Pass the other patch names to `build-candidates.ps1` to build the remaining trials. It applies one trial, saves its ROM, ELF and map, then reverses the trial before building the next one. With all ten trial profiles available, run `python "$docs/summarize.py"` to regenerate the results. Raw profiles, timers, symbol reports and three screenshots per run are in `build/terrain-2x-perf/final/`.

The [combined patch](patches/combined.patch) includes the three highest-ranked trials and can be run through the same fixture with `-Name combined`. The isolated and combined experiments were run on the original terrain implementation before the commits described below.

## Fixture debugging

Early boots with the initial fixture reached frame 204 with twenty instances and stopped advancing. The original fixture had spawned three type IDs with null update callbacks in Greece. Selectively withholding either extended draw list produced the same stall. Correcting the type list restored game updates, but one alien had left the live count by frame 317. The final fixture uses the documented Greece type IDs, starts on command after dialogue, and protects the selected population. The failed boots and population check produced no comparative measurement.

## Host-side equivalence checks

- Building hash lookup returned the original initial slot for all 65,536 combinations of the two cell coordinates. The probing loop after that slot is unchanged.
- The extended cone plane fast path used the repo's sine and arctangent tables and agreed with the original angle test on all 2,046,872 accelerated points in a sample of 3,000,000 random and near-edge points.
- All 49 file-backed ELF load segments agreed with the paired ROM in every measured build after accounting for the recalculated ROM header CRC.

## Integration with the saved terrain option

The terrain prerequisite (`40314b569`) limits the pause menu to 1× and 2× and stores the selection in global EEPROM. The emulator test switched 1× → 2× → 1× → 2×, then cold-booted and loaded both 2× terrain and widescreen from EEPROM.

The nine highest-ranked patches were applied in order as separate commits (`1672b35ea` through `3f8fcb005`). The terrain material lookup was adapted to run within the visible vertex spans. The visibility cache was integrated into the extended terrain prepass so the block selection and the renderer share cached tests.

The final stack completed 120 game updates over 523 video fields with 2× terrain and 20 living aliens verified every field. Mean CPU preparation was 71.882 ms, p95 was 78.065 ms, and the measured frame rate was 13.73 FPS. The raw artifact prefix is `build/terrain-2x-perf/final/nine-changes-eeprom`. These are absolute timings on the saved-setting build. The original ranking used the earlier terrain storage layout.
