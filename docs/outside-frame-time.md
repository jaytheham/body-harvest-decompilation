# Outdoor frame-time experiments

The target is half the retail US frame time in normal outdoor play. The retail ROM has SHA-1 `bbb6666f5014a473747ee4145f036d9fb25d7348`. Work started at `610d94808`.

## Result

**The measured build remains above the half-time target in every comparable window.** At harvester arrival, median CPU preparation fell from 49.28 to 28.54 ms and the 95th percentile fell from 53.29 to 30.10 ms. Greece still runs at 19.94 game frames/s. Direct framebuffer captures using the `building-ambient` ROM measured these presentation intervals at landing (39 intervals of 3 fields) and during movement (1 interval of 2 fields, 37 intervals of 3 fields, 1 interval of 4 fields). In retail, six landing intervals and eight moving intervals lasted four fields (66.87 ms). Three fields take 50.15 ms.

The tables use experiment 96, US ROM SHA-1 `523afe08f247025aca23bf872a4092488eef69f8`. A clean build reproduced this image byte for byte.

| Greece replay window | Fresh timers, retail / branch | Retail CPU ms | Branch CPU ms | Reduction | Half-time target ms |
|---|---:|---:|---:|---:|---:|
| Landing | 39 / 40 | 31.80 | 21.17 | 33.4% | 15.90 |
| Holding forward from landing | 39 / 40 | 32.16 | 22.90 | 28.8% | 16.08 |
| Harvester arrival | 29 / 30 | 49.28 | 28.54 | 42.1% | 24.64 |
| Road fight, first window | 40 / 40 | 40.17 | 25.98 | 35.3% | 20.09 |
| Road fight, second window | 40 / 40 | 40.18 | 25.18 | 37.3% | 20.09 |
| Electrical effects | 60 / 60 | 39.97 | 25.99 | 35.0% | 19.99 |
| Late fight | 39 / 40 | 38.89 | 27.81 | 28.5% | 19.45 |
| Final road window, different enemies | 59 / 60 | 42.88 | 22.00 | â€” | 21.44 |

With the player stationary in front of a live harvester, median preparation was 38.285 ms in retail and 25.085 ms in experiment 96. While firing from that position, it was 37.854 and 24.564 ms respectively. Both builds advanced 40 simulation updates in each window.

The game coordinator starts a normal outdoor update every three retraces. Each update advances the simulation and increments its frame counter once. Preparation time measures how much of that interval the CPU uses. The profiler counted 40 update entries at landing and in both road fights, 30 during arrival and 60 during electrical effects. During movement, the branch game counter advanced 40 ticks while 41 routine entries crossed the profiler window. The timer counts can differ by one depending on the first VI relative to the start of an update. Timing a route with the same controller inputs produced different enemy positions and projectile counts later in combat. The harvester survived the retail final window and had disappeared from the branch's final window. That last row cannot establish a like-for-like saving. [Outdoor update loop](../src/overlay_gameplay/outside/7F220.c)

## Measurement

Run the same Greece controller inputs in the local ares N64 core, with Angrylion rendering and the CPU profiler enabled during each sample window. Read the game's CPU preparation timer after each video field and divide fresh CP0 Count readings by 46,875 to obtain milliseconds. Check that the game reached the outdoor phase, that the player and actors are comparable, and that frames continue to advance. Report game-frame cadence separately. Retail normally schedules an outdoor update every three NTSC fields, about 50.15 ms between frames.

The existing Greece profile measured median CPU preparation of 31.95 ms at landing, 49.74 ms during harvester arrival and 41.36 ms in the second road fight. The corresponding half-time targets are 15.98, 24.87 and 20.68 ms. [Greece measurements](greece-outside-performance.md)

## Comparing the same combat simulation

The VI-timed route enters Greece two fields earlier in experiment 67. The frontend made 5,913 random draws in the branch and 5,912 in retail. The first outdoor particle initializer therefore received the next value in the retail random sequence. One introduction button press also lasted three input latches in the branch and two in retail.

An ares diagnostic replayed each retail controller word at the corresponding game update and mode. Setting the retail random seed at the first *playable* update was too late. The player matched on the initial road, but particles already present from the introduction consumed different numbers of random draws. In a second replay the probe set the seed once, immediately before the first outdoor random draw, and started matching controller latches during the introduction. It then left the generator to run normally. The ROM was identical to experiment 67.

The second replay matched all 1,784 controller latches from the outdoor introduction in sequence. Across all 971 paired normal updates, game frames 202 through 1172, the raw and previous player-one input, sampled player position and orientation word, active actor count, hash of active actor slots, types and coordinate words, and random state agreed with retail on **every update**, including the final harvester fight. This tests those state fields on the recorded Greece route. The ordinary fixed-VI run still has a different final enemy population.

A third capture logged the CPU timer at the instruction that stores it, paired by game-frame number. Its unmodified retail run ended at game frame 1170 and the two branch runs at frame 1172. All 969 common normal updates matched on the recorded simulation fields. This diagnostic has its own retail control. For example, its final window starts with a different actor population from the fixed-VI table above.

| Diagnostic replay window | Paired updates | Retail CPU ms | Experiment 72 ms | Experiment 73 ms | Reduction at 73 |
|---|---:|---:|---:|---:|---:|
| Landing | 40 | 31.927 | 22.024 | 21.818 | 31.7% |
| Harvester arrival | 31 | 49.646 | 29.834 | 29.562 | 40.5% |
| First road fight | 40 | 39.535 | 26.676 | 26.282 | 33.5% |
| Second road fight | 40 | 40.877 | 26.822 | 26.633 | 34.8% |
| Electrical effects | 60 | 40.655 | 26.879 | 26.545 | 34.7% |
| Late fight | 40 | 39.637 | 26.439 | 26.136 | 34.1% |
| Final road | 60 | 32.586 | 22.281 | 22.011 | 32.5% |

For both branch images, captured 15 displayed fields in each of four five-update windows beginning at game frames 310, 660, 895 and 1130. For each branch field, selected the retail field with the smallest total RGB difference within the same window to account for display phase. The proportions of pixels within four intensity units on every channel were 99.687%, 100.000%, 99.760% and 99.966%. The corresponding mean absolute channel differences were 0.067, 0.482, 0.506 and 0.483 on the 0-255 scale. Some fields differ in the HUD and in the play area.

Experiment 86 also matched the recorded input, player, actors and random state on all 971 paired updates. On the timed control its 969 common updates matched. The median at landing was 19.224 ms, at arrival 28.828 ms, in the two road fights 26.025 and 26.213 ms, during electrical effects 26.052 ms, in the late fight 25.901 ms and on the final road 21.412 ms. In the four matched screenshot windows, 99.486%, 100.000%, 99.760% and 99.967% of pixels were within four units of their corresponding retail field on every channel.

Experiment 91 matched the same state fields on all 971 paired updates. Its 969-update timed comparison measured median CPU preparation of 19.194 ms at landing, 28.639 at arrival, 25.798 and 25.976 in the road fights, 25.930 during electrical effects, 25.633 in the late fight and 21.391 on the final road. In the four corresponding screenshot windows, 99.486%, 100.000%, 99.761% and 99.967% of the pixels matched retail within four intensity units on every channel.

The final image (experiment 96) also matched the input, player, sampled actor state and RNG on all 971 paired updates. The 969-update timed control measured median preparation of 19.150 ms at landing, 28.594 at arrival, 25.706 and 25.975 in the two road fights, 25.855 during electrical effects, 25.566 in the late fight and 21.394 on the final road. The four screenshot comparisons found 99.486%, 100.000%, 99.761% and 99.967% of pixels within four units per channel. The instrumented host process reported a heap error on exit after logging field 6,713. The last tick, all 60 screenshots and all three task-latency windows were present. The independent cold combat replay finished normally.

## When the graphics reached the display

A second ares probe followed each task descriptor from its CPU submission to its first RSP start, completion and the first VI origin change selecting its framebuffer. It paired the same game updates across images and handled RSP preemption and the CP0 counter wrap. The VI origin includes the 640-byte scanout offset. Values below are medians in milliseconds from submission to first display. A lower value means that a prepared frame reached the screen earlier.

| Matched Greece window | Updates | Retail | Experiment 80 | Experiment 83 | Experiment 91 | Experiment 96 |
|---|---:|---:|---:|---:|---:|---:|
| Landing | 40 | 35.828 | 45.917 | 29.811 | 31.639 | 31.687 |
| Harvester arrival | 31 | 41.658 | 38.332 | 38.371 | 22.405 | 22.456 |
| Late fight | 40 | 44.571 | 41.362 | 41.500 | 27.316 | 27.314 |

At landing, experiment 80's faster CPU preparation left a completed display list waiting for the next retrace. Experiment 83 let the scheduler start it immediately when the previous graphics task had retired. The RSP-start-to-graphics-completion medians there were 19.392 ms in retail, 19.656 ms in experiment 80 and 19.515 ms in experiment 83. The graphics interval includes time spent servicing audio. The coordinator retained its three-field simulation interval.

## Other outdoor levels

Each test used a disposable copy of the same save fixture for both builds and loaded the level through the game's save menu. The reported window spans 120 NTSC video fields. America and Comet entered dialogue partway through the first attempted captures. Discarded those timings, advanced through the dialogue and verified a complete normal-play window with 40 outdoor updates in each ROM.

| Level | Retail CPU ms | Branch CPU ms | Reduction | Starting player X/Z |
|---|---:|---:|---:|---|
| Java | 28.872 | 17.492 | 39.4% | −256 / 26,700 |
| America | 31.577 | 21.517 | 31.9% | −19,840 / 13,312 |
| Siberia | 28.170 | 16.844 | 40.2% | 14,412 / 24,576 |
| Comet | 25.879 | 14.124 | 45.4% | 25,216 / 26,982 |

Player coordinates and sampled actor types and coordinates matched at the start of each paired window. In Java the game-frame counter advanced from 314 to 354 in both builds. The CPU profiler counted 41 entries to the retail update routine and 40 to the branch at the window boundary. These tests cover the start of each outdoor level. Greece has the extended movement and combat coverage.

## Remaining CPU cost after experiment 27

The landing replay still needed another 9.52 ms per update to reach half the retail CPU time. The moving replay needed another 11.85 ms. The following are exclusive ares CPU milliseconds per game update, averaged across each window.

| Routine | Landing | Harvester arrival | Second road fight |
|---|---:|---:|---:|
| Ground quad and texture-bucket emission | 0.756 | 0.692 | 0.811 |
| ADPCM voice decoding commands | 0.710 | 0.595 | 0.619 |
| Auxiliary audio bus | 0.612 | 0.626 | 0.637 |
| CPU data-cache writeback | 0.540 | 0.618 | 0.569 |
| Terrain height interpolation | 0.398 | 0.486 | 0.460 |
| Ground material lookup | 0.343 | 0.352 | 0.343 |

The audio thread runs at retrace frequency and can preempt gameplay. Its full-window CPU costs overlap the preparation interval only when that thread runs before gameplay signals completion.

## Where preparation time goes

This capture samples the interval between the coordinator’s two preparation-timer calls, across 19 complete updates per window. The probe used the ares emulated clock, inspected the current libultra thread through the CPU data cache and sampled roughly every 11 microseconds. The elapsed times below are means. Movement covers the first 60 held-forward fields, which is shorter than the main 120-field comparison.

| Mean ms per update | Retail landing | Experiment 27 landing | Retail moving | Experiment 27 moving |
|---|---:|---:|---:|---:|
| Gameplay thread | 25.24 | 19.56 | 24.90 | 20.84 |
| Audio thread | 4.04 | 3.67 | 4.28 | 4.08 |
| Controller thread | 1.37 | 1.13 | 1.34 | 1.18 |
| Scheduler thread | 0.45 | 0.36 | 0.46 | 0.38 |
| CPU exception handling | 0.58 | 0.52 | 0.63 | 0.60 |
| Other threads | 0.16 | 0.15 | 0.22 | 0.23 |
| **Elapsed preparation** | **31.83** | **25.38** | **31.84** | **27.33** |

Ares also recorded each cache transfer during these same intervals. At landing, instruction fills, data fills and dirty writebacks cost 6.36, 8.39 and 3.62 ms in retail and 5.73, 7.53 and 3.18 ms in experiment 27. These costs are already included in the thread times above. In experiment 27 the two graphics-task arenas accounted for about 1.08 ms of data fills per landing update. The geometry builder and ground command emitter were the two largest sources of data fills. Tree and vehicle collision routines also ranked among the top ten. Reading the thread pointer only from backing RDRAM initially misattributed controller samples because the running-thread pointer can be dirty in the CPU cache. The table uses the corrected capture.

## Reproducing a capture

Build the US image from this branch with PowerShell. The wrapper uses the project’s IDO toolchain, links the performance layout and updates the N64 CRC. The local replay driver takes a label and an input ROM, makes a disposable copy, clears the copy’s EEPROM and runs the same VI-timed controller route from power-on.

```powershell
.\tools\make.ps1 -Version us -Rebuild
Get-FileHash build/bh.us.z64 -Algorithm SHA1
python .cache/outside-perf/fixed.py verify build/bh.us.z64
python .cache/outside-perf/moving.py verify-moving build/bh.us.z64
Copy-Item build/bh.us.map .cache/outside-perf/verify.map
python .cache/outside-perf/levelstable.py verify-java build/bh.us.z64 2 verify.map
```

Run the level driver with IDs 2 through 5 to check Java, America, Siberia and Comet. To reproduce the Greece measurement with another ares harness, start with an empty EEPROM and enable Angrylion rendering before the first retrace. The controller trace at the end of this report specifies each interval in video fields. Read the game-frame counter at 0x80052A8C, the CPU preparation timer at 0x80052B38 and the graphics completion timer at 0x80052B3C in big-endian RDRAM. For the movement window, keep the stick at X 0, Y −32000 during the 120 fields immediately after landing.

The drivers, local ares runner and raw captures are available under `.cache/outside-perf` and `.cache/ares-greece` in the profiling workspace. They are untracked. The Greece input file has SHA-1 `a158de98aab87aa697e7d0e5e5710b58a8ce37ef`. Each numbered report item identifies the scope of its comparison. A failed trial has no frame-time result. [Unreferenced-function audit](unreferenced-functions.md) · [Small-function audit](short-called-functions.md)

Each capture contains per-field game-frame numbers and CP0 timers in `.timing`, per-procedure calls and inclusive/exclusive master clocks in `.csv`, graphics command counts in `.rdp`, and an end-of-window screenshot in `.ppm`. The symbols must come from the map linked with that ROM. For CPU profiles, 187,500 master clocks equal one millisecond. Scheduler message waits span other threads, so their inclusive totals cannot be added to game-thread work.

## Experiments

1. **Replay calibration.** Two runs with rendering disabled during boot stayed in the frontend. The game-frame counter was zero in their nominal landing windows. Those captures were discarded. Rendering from power-on reached normal Greece gameplay at VI 2745, game frame 271, player X/Z -5273/-7936. This fresh control ran at 19.94 game frames/s throughout. The harvester survived the final window in this replay, so the historical post-destruction timing cannot serve as its baseline.
2. **Remove uncalled functions.** Used the US static audit, which includes callbacks and indirect branches, to select candidates across core and overlays. The first link exposed a source-level use of the audio helper `_ldexpf` that IDO had inlined in retail. Replaced its three constant-exponent uses with the equivalent scaling operations. The layout experiment reserves the original data and BSS bases because packed game data contains absolute addresses. Runtime results follow below.


The compacted image initially faulted during boot. The SDK interrupt dispatcher uses a table of literal code addresses. Reserving its original link address restored boot. The linker also reserves the original locations of the outdoor weapon/property tables and the resident data tables with fixed-address aliases.

At landing, the retail control took **31.799 ms/frame** and the deletion build took **31.894 ms/frame** over 40 game updates each. The difference was +0.095 ms (+0.3%). Both ran at 19.94 game frames/s with the same player coordinates and actor type. The captures had 670.9 and 671.1 triangles/frame respectively. The final landing screenshots differed in 2,423 of 153,600 pixels. These results show no measurable speedup from dead-code removal. This first pass covered 251 of the 256 audited entries. The remaining five audit labels cover anonymous return stubs emitted by IDO for libultra helpers with live inlined uses.

3. **Compiler inlining across the outdoor translation units.** The US audit lists 297 directly called 2–4-line C functions and 87 with indirect-call evidence. Stored callback addresses need a callable entry. Compiled every outdoor C unit with IDO's interprocedural optimizer (`-O3`). IDO reordered the overlay's entry procedure, so the test image used a tail jump at the shared entry address. For the 127 audited outdoor definitions with 2–4 body lines and a retail direct caller, outdoor JAL sites dropped from 657 to 470. This includes ordinary compiler optimization and only counts calls within the outdoor overlay. At VI 2745 the player was still in the introduction at game frame 70. The following 120 fields produced zero normal outdoor updates. Rejected the build and restored the working compiler flags. Its empty timing window cannot establish a speedup.

4. **Terrain lighting during arrival.** Hoisted the fade cosine out of the 19 by 19 cell loop, reused identical normal and water-side lighting factors within each rebuild, and visited the 64 marked tiles once. The arrival median went from 47.245 ms after deletion to 43.516 ms. The corresponding retail replay took 49.282 ms. The landing median was 32.251 ms, where the rebuild had zero calls. Retained for the arrival workload.
5. **Terrain visibility.** Cached exact point-test results, moved the wrapped squared-distance rejection before the angle calculation and short-circuited the rectangle tests in their original order. At landing the median was 31.904 ms, with 671.1 triangles per update. Arctangent helper calls fell from 777 to 466 per update compared with the lighting build. The point helper's own cost increased. An earlier capture with an identical ROM hash was a stale-object rebuild and was discarded. The repeated run used a distinct ROM and map.
6. **Profiler checkpoint validation.** Restored a frontend checkpoint taken before outdoor code is loaded and replayed the deletion build. The checkpoint and cold runs reached landing at the same game frame (271), player coordinates and actor. Both produced 671.1 triangles/frame and 553.0 pipe syncs/frame. The medians were 31.920 and 31.894 ms. Checkpoint timings are identified separately below.

7. **Ground palettes, combat trails and harvester limbs.** Moved palette loading behind visibility, retained the current TLUT between ground buckets, batched consecutive trail vertices and shared each limb's trigonometric samples. This build issued 85 TLUT loads and 537 pipe syncs per landing frame, down from 101 and 553. Triangle count stayed at 671.1. The cold landing median rose from 31.904 to 32.257 ms. The limb mesh, ordered triangle indices, line widths and blending modes were retained. The changes were measured together, so that timing cannot isolate a trail or limb saving.

8. **Terrain grid and ground command generation.** Read material directly in the 18 by 18 grid, hoisted wave samples by column and reused the signed scroll offsets. Loaded grid rows directly into the RSP vertex cache, kept triangle order for each edge shape and reused identical tile state within a texture bucket. The checkpoint landing replay took 29.980 ms versus 31.920 ms for its deletion control. The final landing image differed from the previous rendering build in 664 of 153,600 pixels, all within the top 64 scanlines. The ground region matched. The previous lighting, visibility and palette builds had identical complete landing screenshots to the deletion build. This one snapshot does not verify every combat effect.

9. **Cross-unit inlining of fixed-point trig.** Expanded the SDK quarter-wave table in the US linker script and replaced outdoor sine and cosine calls with a single indexed load. Compared both outputs from the linked ROM against the SDK implementation at every one of the 65,536 phases. All matched. The cold landing median was 29.917 ms with 676.1 triangles/frame. The grid build measured 29.980 ms from the frontend checkpoint. The timing difference is small.

10. **Reuse terrain rectangle decisions across frames.** Stored the visible bit for each terrain patch and its sixteen cells. Camera position, yaw, cone, terrain origin and scrolling invalidate the grid. Each hit restores the retail last-test flag. The special visibility override bypasses the cache. The checkpoint landing median fell to 27.619 ms with 676.1 triangles/frame, and the landing screenshot matched the preceding trig build. Moving the camera invalidates the cache, so the stationary result cannot be extrapolated to driving.

11. **Remove the five remaining audited entries.** Rebuilt the original SDK translation units and resolved the anonymous addresses using IDO's procedure records. The entries were the sample-time conversion, next-audio-client selection, wave-table relocation, sequence tempo setter and single-byte sequence reader. Expanded the live operations at their uses and removed the unused standalone definitions. The bank sound helper was also absorbed into its sole caller, and two sequence readers had lost their last caller during the first deletion pass. This completes all 256 entries in the supplied static audit. The cold landing median was 27.582 ms versus 27.619 ms in the preceding checkpoint build. Both produced 676.1 triangles/frame. The difference is below the resolution of this comparison.

12. **Whole-game small-function compiler trial.** Extended the IDO interprocedural trial to core and all gameplay and level overlays. The assembly splicer rejects the compiler option, so its one translation unit retained its regular flags. IDO also emitted an invalid symbol table for a data-only object, which was excluded from the retry. The code-bearing units compiled, but the Java overlay code exceeded its fixed link boundary by 48 bytes. The linker rejected the image. There is no gameplay timing for this trial. Restored the working compiler flags.

13. **Audio command generation.** Bypassed idle envelope voices only when they have no queued control events, including the original envelope-time clamp. Quantized the resampling ratio on pitch changes and used the direct physical translation for KSEG0/KSEG1 buffers with a fallback for TLB addresses. At landing, envelope pulls fell from 288.0 to 147.7 per game update and calls to the address-translation routine from 1,055.3 to 241.0. Inclusive audio-frame generation fell from 5.79 to 5.60 ms per game update. Median game preparation fell from 27.582 to 27.434 ms. Voice count, command formats, sample rate and effect settings were retained.

14. **Collision scans, scanner clipping and limb reflections.** Tested eight-slot rejection in the reverse-order alien collision scan, cleared the scanner bitmap in one call, clipped offscreen scanner markers as a group, and replaced a fixed-camera reflection calculation with its SDK light constant. Landing took 27.714 ms, compared with 27.434 ms before this group. Scanner self time fell from 0.459 to 0.410 ms. Collision-scan self time rose from 0.360 to 0.375 ms. The grouped collision scan is a rejected candidate. Combat timing is sensitive to the actor population, which diverged between these two runs.

15. **Terrain base colors and fade lookup.** Cached the 19 by 19 decoded base-color window. Compared its source palette and index bytes on reuse, with the original sampler at map edges. Applied the per-frame fade through an exact 256-entry tint table. Replaced the per-byte dynamic-light clear with the SDK clear. The cold arrival median was 35.729 ms, down from 38.996 ms in the preceding build. The base-color sampler made zero calls in this window versus 10,833 in retail. A host differential test compiled the old and new C grid routines and matched all RGB bytes across 1,024 complete grids, covering all five levels, scrolling, palette edits, height edits, marked cells, flash states and map edges.
16. **Water mesh.** Read the live terrain corner height once per vertex. The water grid snaps to 512 units and its vertex offsets are multiples of 256, so the original interpolation reduces to that same corner height. Cached visibility by water-grid origin and camera, retained the final hidden count, and combined adjacent triangles in order. The cold medians moved from 27.446 to 26.765 ms at landing and from 35.729 to 35.184 ms during arrival. A separate differential test exercised 240,000 pairs of the original and new terrain point and rectangle routines, including repeated coordinates, wrapped distances, cone edges and the visibility override. All point results, rectangle results and last-result flags matched.
17. **Restore the retail collision scan.** Removed the slower eight-slot experiment from the selected source. Subsequent builds use the original descending scan.

18. **Selective small-function inlining.** Applied IDO `-O3` to seven hot outdoor translation units while keeping the overlay entry in its original position. This build completed the Greece route. Direct outdoor call sites to the 127 eligible small definitions fell from 657 in the deletion build to 589. The checkpoint medians were 26.925 ms at landing, 35.204 ms at arrival and 31.272 ms in the second fight. This provided no clear improvement over the preceding results. Restored the normal compiler settings.
19. **Reuse ground display commands.** Precomputed ordered triangles for each ground-patch shape and texture tile flags. Ground and road draws share the constant tail of the CI8 texture-loading command sequence. The emitter and road draw saved approximately 0.03 and 0.05 ms of exclusive CPU time per landing update versus the water build, while active RSP cycles rose by 1.2%. The cold medians were 26.917 ms at landing, 35.042 ms at arrival and 31.339 ms in the second fight. The first four screenshots and triangle counts matched experiment 18. Retained for the smaller CPU command-generation cost. Its effect on whole-frame time was small.

20. **Cache building cells and inline projectile eligibility.** The 256-slot cache stores occupied and empty results. Insertion invalidates the matching slot and rebuilding the building table clears the cache. The three projectile scans still inspect actors in retail order. At landing the original building hash ran 12.8 times per update, down from 89.8 in experiment 19. The standalone projectile eligibility test fell from 255 calls per landing update to zero. Landing took 26.863 ms and Java took 23.457 ms, compared with 26.917 and 23.509 ms in experiment 19. The original Java control took 28.872 ms. The first held-stick window took 30.014 ms versus 32.158 ms in retail over 40 updates. Both reached the same road with the same actor type, with a 14-unit difference in final X.

21. **Direct height interpolation.** Used the two shared corners for both terrain triangles and returned the common height for a flat triangle. Every probe still reads live map data. A differential test compiled both functions and compared all 65,536 sub-tile positions for each of 256 flat or randomized tiles. All 16,777,216 results matched. Height self time at landing fell from 0.423 to 0.406 ms per update. The frontend-checkpoint median was 26.738 ms versus 26.863 ms in the preceding cold replay.

22. **Reverb delay-line writes.** Removed an intermediate store of the unfiltered feed-forward buffer. In this path the final store writes identical samples to the same delay-line range. Feedback reads both DMEM buffers and writes only the other one. The landing capture dropped from 252 to 192 save calls per update and inclusive audio-frame CPU time fell from 5.596 to 5.519 ms. Game preparation took 26.764 ms at landing, 30.240 ms during held-forward movement and 23.493 ms in Java. The moving test ended at the retail player position, X/Z −5739/−7936. Both ROMs produced stereo audio at 32,006 Hz. At the best sample offset the landing waveform correlation rounded to 1.0000 and the moving correlation was 0.9751. The recordings have different starting phases and are not bit-identical.

23. **View-cone planes while moving.** Tested two fixed-point half-plane comparisons with the retail arctangent near either boundary, over unusual wide cones and on wrapped long distances. A host test used the linked retail atan table and SDK sine samples. It matched 3,000,000 point decisions concentrated around the cone edges and 240,000 original point/rectangle pairs with their side effects. In the held-stick replay, arctangent helper calls fell from 480.4 to 99.1 per update, and median CPU preparation fell from 30.240 to 29.068 ms. Both builds ended at the retail position with 697.0 triangles per update. Landing rose from 26.764 to 26.866 ms.

24. **Skip empty tails of the actor table.** Found the last occupied alien slot once at the start of a normal outdoor update. Allocation extends the bound immediately, and overlay entry or another game mode defaults to the entire table. The scanner, projectile eligibility, vehicle targeting, building and category scans retain their original iteration order. The vehicle collision test that also inspects flags on empty slots still checks the full table. The first build attempt exposed a missing type declaration in the scanner include order. Corrected it and rebuilt. Landing fell from 26.866 to 26.688 ms and held-forward movement from 29.068 to 28.869 ms. Category rebuilding fell from 0.175 to 0.013 ms of exclusive CPU time per landing update. Java and Siberia reached their retail spawn coordinates and actor types.

25. **Full-frame timing and rendered-image alignment.** Captured ares flame-chart timestamps at outdoor function boundaries. Across 39 complete landing updates, scene drawing took a median 14.229 ms from entry to player control. Terrain drawing accounted for 5.824 ms. The vehicle update between `func_80113CEC_122C9C` and `func_80112F98_121F48` occupied 6.740 ms. During movement those intervals were 16.859, 7.558 and 6.264 ms respectively. These elapsed intervals include preemptions. The two largest intervals led to the next experiments.

The retail and experiment 24 screenshots differed at the final VI of the moving window despite equal player coordinates. Capturing each of the last eight fields showed why field selection matters. Retail field 112 and branch field 113 matched exactly below the top 64 scanlines, and 99.92% of the complete pixels agreed within four channel levels. At landing, retail field 114 and branch field 115 also matched exactly below the top 64 scanlines. HUD pixels differed. These pairs validate the rendered terrain and visible actors in those specific frames.

26. **Vehicle-to-alien collision scans.** Limited the descending search to occupied slots when the level's type-zero definition excludes collisions with empty slots. Levels permitting collisions with flagged empty slots retain the full scan. At landing, collision self time fell from 0.359 to 0.020 ms per update and CPU preparation from 26.688 to 26.066 ms. During held-forward movement the corresponding times fell from 0.338 to 0.016 ms and from 28.869 to 28.389 ms. Both builds emitted 697.0 triangles per moving update.

27. **Share terrain mesh calculations across rows and columns.** Computed each of the 18 axis positions, edge blends, ring neighbors and texture coordinates once. The mesh still samples live tile heights, lighting, water materials and wave phases. A host differential test compiled both C routines and matched all 16 bytes of 663,552 vertices across 2,048 grids, including negative scroll, wrapping and all five levels. Relative to experiment 26, median preparation fell from 26.066 to 25.423 ms at landing and from 28.389 to 27.930 ms during movement. Landing mesh self time fell from 0.242 to 0.192 ms. The moving replay ended at the retail player coordinates, −5739/−7936. On the best-aligned pairs of the last eight fields, the landing and moving images matched retail byte for byte below scanline 64. Across the whole images, 99.89% and 99.92% of pixels respectively agreed within four levels in each color channel. Comparing all eight sampled fields in each window found seven distinct retail images with byte-identical pixels below scanline 64 in the branch capture, at both landing and movement.

28. **Graphics completion and display cadence after experiment 27.** Read the game's second CP0 timer on each field, from graphics submission to the scheduler receiving the completion message. At Greece landing the median was 50.559 ms in retail and 49.960 ms on the branch. During movement it was 49.685 and 49.867 ms respectively. The timer includes scheduling and overlaps CPU work on other frames. It cannot measure the rasterizer alone. The RSP recorded 344,969 active cycles per landing update in retail and 345,776 on the branch, including audio. Landing pipe syncs fell from 553.0 to 536.9, and moving pipe syncs from 548.3 to 531.5. Sampling both timers and the frame counter confirms that the CPU savings increased headroom at the existing display cadence. [Frame coordinator](../src/core/FD80.c)

29. **Isolate all 256 deletions.** Built commit `56800c345` with the four SDK source files from `9bf745bff` in an isolated directory. The ROM had SHA-1 `094cc9f95f2b15cc7999a540a110516fd0f131d7` and contained all audited deletions before any terrain, graphics, collision or audio performance changes. A cold landing took 31.661 ms versus 31.799 ms in retail (0.4% lower). Held-forward movement took 32.037 ms versus 32.158 ms (0.4% lower). Both windows covered 40 game updates in each ROM. At landing the middle half of the fresh timers covered 31.01–32.55 ms in this build and 31.27–32.58 ms in retail. Removing the functions made little difference to ordinary outdoor CPU time. The deletion-only arrival took 47.229 ms versus 49.282 ms in retail, and its second fight took 39.758 ms versus 40.180 ms. Later the actor populations diverged. The deletion-only electrical-effects window took 41.277 ms versus 39.970 ms in retail.

30. **Measure what the video interface displayed.** Sampled the VI origin register after every field. Both the retail ROM and the branch alternated framebuffer addresses `0x267300` and `0x28CB00`. Counted only intervals bounded by two observed origin changes. The table separates differences in display phase at the boundaries from complete intervals within the 120-field captures.

| Build and window | Two fields (33.43 ms) | Three fields (50.15 ms) | Four fields (66.87 ms) |
|---|---:|---:|---:|
| Retail landing | 6 | 27 | 6 |
| Experiment 27 landing | 0 | 38 | 0 |
| Triangle-pairing trial landing | 0 | 39 | 0 |
| Retail movement | 8 | 23 | 8 |
| Experiment 27 movement | 1 | 36 | 1 |
| Triangle-pairing trial movement | 1 | 37 | 1 |

All six windows averaged three fields over their complete intervals. The 95th-percentile displayed interval fell from four to three fields at landing and during movement. This is an improvement in frame pacing with the original average presentation rate. These are emulated NTSC measurements.

31. **Broader compiler inlining with fixed overlay entry points.** Retried IDO `-O3` on the deletion-only control. Selected the 70 eligible translation units out of 79 owning audited small functions. The eight fixed overlay entry units and one assembly-spliced unit retained their normal settings. The ROM linked. Across the 297 directly called 2–4-line functions in the audit, unambiguous direct call sites targeting the same overlay or resident code fell from 2,949 to 2,785. Outdoor calls to the 127 audited outdoor definitions fell from 657 to 472. The cold replay reached Greece's introduction and then stayed in mode 3 at game frame 70. The landing and movement windows recorded zero outdoor updates. Rejected this build. The saved gameplay thread had taken a floating-point exception at `0x800EED38` in the cutscene camera. It was converting a single-precision value loaded from `0x80157FC0`, where the same routine had just written two signed halfword offsets. The normal build reserves eight bytes before the separate float. Retested with normal optimization for this file.

32. **Pair adjacent triangle commands.** Combined 16 pairs of neighboring triangle commands in five outdoor source files. Decoding the source command arguments produced the same 126 triangle index and flag quadruples in order. The clean trial ROM, `d9870144a31f87186980c7ba90414ed6860bd782`, took 25.275 ms at Greece landing, 27.787 ms during movement and 29.276 ms in the second road fight. Experiment 27 took 25.423, 27.930 and 29.524 ms respectively. The Greece landing and movement screenshots matched retail below scanline 64 at the same sampled fields. Java, Siberia and Comet reached normal play. America stayed in its introduction at game frame 8 for more than 100 consecutive checks. A second cold load repeated the stall. After another 180 fields the gameplay thread was waiting for its next scheduler message and the counter was still 8. Rejected the change and restored the version that completed the America route.

33. **Repeat combat with the player stationary.** After harvester arrival, released the controls for 120 fields and then held fire without moving for 120 more. Retail and experiment 27 both stayed at X/Z −7295/−9997 and ran 40 normal outdoor updates per window. Median CPU preparation was 38.285 versus 29.058 ms while standing (24.1% lower), and 37.854 versus 28.628 ms while firing (24.4% lower). The harvester remained present in both. The other enemies moved along different paths. These timings remove player travel as a source of variation while retaining normal enemy AI.

34. **Retain the cutscene camera layout during broad inlining.** Restored `FEC70.c` to `-O2` in the isolated build and left the other 69 units at `-O3`. Greece reached normal play at the retail landing coordinates and game frame 271. The deletion-only control took 31.661 ms at landing and 32.037 ms during movement. The 69-unit build took 31.323 and 31.637 ms, improvements of 1.1% and 1.2%. Both measurements covered 40 game updates. This test isolates compiler settings on the deletion-only code.

35. **Apply broad inlining to the optimized game.** The combined build crossed the fixed outdoor link boundary by 3,472 bytes. Reducing the key-checked terrain visibility cache from 512 to 256 entries freed 4,096 bytes. The resulting ROM, `256a8030a686715004474bb55f4e8d72e499cf95`, completed all five outdoor level starts and the extended Greece replay. Against experiment 27, landing changed from 25.423 to 25.373 ms, moving from 27.930 to 27.675 ms, arrival from 33.678 to 34.206 ms and the second fight from 29.524 to 29.318 ms. Java, America, Siberia and Comet took 22.253, 24.859, 21.124 and 15.902 ms. Kept the previous compiler settings given the arrival regression and the small change in Greece landing time.

36. **Isolate the smaller visibility cache.** Retained normal compiler settings and changed only the cache capacity and its index mask. The same 3 million point queries and 240,000 rectangle cases passed the visibility comparison. Landing took 25.441 ms and movement took 27.966 ms, slightly above experiment 27 in both cases. Kept the 512-entry cache.

37. **Generate terrain vertices for visible patches.** The existing ground renderer first built 324 vertices, then rejected whole patches. Used the same rectangle visibility decisions to find the outermost submitted vertices in each row. Shared patch edges, road vertices, command order and the 324-slot allocation are retained. A differential test compared all 16 bytes of 106,488 submitted vertices across 2,048 generated grids covering single, empty and mixed patch masks. All matched. Eight consecutive fields at Greece landing and eight during movement matched experiment 27 pixel for pixel, including the HUD. Median CPU preparation fell from 25.423 to 25.159 ms at landing and from 27.930 to 27.746 ms during movement. All four other levels completed 40 outdoor updates. Java took 22.115 ms, America 24.671 ms, Siberia 19.910 ms and Comet 16.189 ms. Trial SHA-1 `2e07b8d9c86e96f599f626742d61e54dcf1186a6`.

38. **Index tree slots used by collision queries.** Three reverse scans repeatedly loaded the type from up to 150 separate records. Built an ordered list on the first query each update, invalidating it on allocation and tree-pool setup. The list includes freed records whose retained type still passes the original test. Each query reads the current positions and geometry. A differential test compared 1,916,283 slot visits over 100,000 queries with allocation, release, movement and frame resets. Every visit matched in order. Against experiment 37, Greece landing fell from 25.159 to 24.723 ms and movement from 27.746 to 27.343 ms. Java, America, Siberia and Comet completed 40 normal updates at 21.896, 24.434, 19.036 and 15.797 ms respectively. Seven of eight complete captured fields matched the preceding build exactly at both landing and movement when aligned by image content. Presentation shifted by one field. Trial SHA-1 `b25870de164d1ed2994f3a225dbc9021667ac65e`.

39. **Place outdoor code using its instruction fetch trace.** Recorded transitions between 32-byte instruction lines in twelve landing and twelve moving updates of experiment 38. Replayed 2,752,422 line references against a 512-line direct-mapped instruction-cache model. Used the first two thirds of each trace to choose four object boundaries and reserved 1,792 bytes across them. Predicted misses fell from 215,663 to 208,115 on the training portion and from 105,690 to 101,980 on the withheld portion. The linked ROM then ran in ares. Landing fell from 24.723 to 24.545 ms and moving from 27.343 to 27.234 ms. Java, America, Siberia and Comet took 21.477, 24.272, 18.892 and 15.696 ms over 40 updates each. All eight complete fields at landing and during movement had a pixel-identical match in experiment 38. Seven in each window matched at the same VI. Trial SHA-1 `2097a11b46930c39194b784fb03e6a231cacc5e7`.

40. **Factor the water grid by axis.** For nine columns and nine rows, calculated the squared camera distance, camera and player proximity flags and signed wave phase once per coordinate. Nine cosine values cover every phase pair. Signed integer division reproduces the original truncation when scaling a wave by its depth. A host comparison ran the original and new inner loops on 30,000 grids, including signed wraparound, ordinary and cutscene cameras, all five levels and cached or forced visibility. All 2,430,000 complete vertices, visibility flags and per-grid counts matched. In a separate ROM using experiment 38’s layout, Greece landing fell from 24.723 to 24.382 ms and movement from 27.343 to 26.792 ms. The eight consecutive fields in each window matched experiment 38 at the same VI, including the HUD. Java took 19.248 ms, America 24.078 ms, Siberia 18.655 ms and Comet 15.558 ms across 40 updates each. Whole-frame gains include changes in preemption timing. Isolated trial SHA-1 `6c32b6c757869d94381b55f32ae44fcab514725f`.

41. **Combine water factoring and instruction placement.** With both changes, landing took 24.354 ms, moving 26.623 ms, arrival 31.839 ms, and the two road fights 28.790 and 28.133 ms. Java, America, Siberia and Comet took 19.157, 24.026, 18.580 and 15.546 ms. The cold Greece replay completed all 6,713 fields. SHA-1 `f2a03e622c0f849a668a9119d846d17de10ced4c`.

42. **Compact the ground and road texture buckets.** Replaced the per-bucket temporary arrays with stable lists of cell indices. Compared the old and new C emitters on 40,000 randomized command streams and matched the emitted values, vertices, road records and flags. Landing took 24.350 ms, moving rose to 26.880 ms and arrival rose to 32.115 ms. Java, Siberia and Comet took 19.115, 18.627 and 15.517 ms. On two cold America boots the game stopped at gameplay frame eight. After another 120 retraces ares showed the same graphics task occupying the RSP and RDP, with the next graphics and audio tasks queued. Restored the preceding emitter. Rejected SHA-1 `ecaeb4845c1a628ffe6b626a82ad236d8171a7fe`.

43. **Move the gameplay stack away from a recurring data-cache conflict.** The stack line at physical 0x64B30 and the global line at 0x52B30 mapped to the same cache index. Replayed 12 landing and 12 moving updates and tested aligned offsets within the unused monitor stack. Adding 240 bytes to the gameplay stack reduced simulated data-cache fills from 395,421 to 375,111 in the training portion and from 191,961 to 181,473 in the held-out portion. Moved the US thread stack top and its boundary marker together. In ares, landing fell to 23.964 ms, moving to 26.410 ms and arrival to 31.368 ms. Java, America, Siberia and Comet took 18.860, 23.675, 18.390 and 15.403 ms. Seven of eight full video fields in each Greece visual window had an exact match within the eight reference fields. The timing of presentation shifted. SHA-1 `b7178657a39abfa1413ca1eefef980e565edff13`.

In the fixed-position harvester comparison the retail and experiment 43 player stood at X/Z −7,295/−9,997. Standing took 38.285 ms in retail and 27.345 ms on the branch. Holding fire took 37.854 and 27.633 ms. Both scenes retained the harvester.

44. **Directly pack common object matrices.** In 19 landing updates, ares recorded 418 calls to the resident matrix builder and 32 distinct rotation/scale tuples. Added a direct RSP matrix writer for absent rotations and exact quarter turns around the first axis. The coefficients preserve the signed fixed-point rounding in the SDK sine table, including the difference between an absent rotation and a non-null zero angle. A native comparison of 600,000 transforms with random signed translations and scales matched all 64 bytes in every matrix. Greece landing fell from 23.964 to 23.826 ms and moving from 26.410 to 26.025 ms. All 16 full fields were pixel-identical at the same VI. Java took 18.806 ms, America 23.263 ms, Siberia 18.166 ms and Comet 15.385 ms. Each game counter advanced 40 updates. In Java, ares counted 41 update entries across the timer boundary in both retail and this trial. SHA-1 `30c1f0e8b5209cc50a47755416d0ed7e145731ac`.

45. **Index the audio sample DMA list by ROM page.** Enclosed every fast lookup in the original range and predecessor checks to retain the first containing block. A 500,000-request test compared the returned addresses, transfer counts and full active and free lists, including evictions, overlaps and pool resets. An initial build incorrectly placed the hints over fixed audio storage. Discarded its captures. The corrected trial reserved 128 bytes in the unused monitor area. Against experiment 43 it took 23.856 ms at landing, 26.017 moving, 23.482 in America and 15.351 on Comet. Exclusive callback time fell from 0.430 to 0.393 ms while moving and rose from 0.272 to 0.293 ms at landing. The 16 Greece video fields matched at the same VI. Both 64,202-sample recordings had correlation above 0.99999 at a one-sample offset. SHA-1 `3069074578419b614c81634f25e947b0377d7b85`.

46. **Combine the audio hints and matrix change.** The combined trial took 23.914 ms at landing, 26.002 moving and 18.873, 23.364, 18.277 and 15.420 ms in Java, America, Siberia and Comet. Only movement improved on experiment 44, by 0.023 ms. Kept the simpler matrix-only build. SHA-1 `aa343593c9def98644ef43ef6a714fb262c67175`.

47. **Retain the ground texture and road tile state across consecutive draws.** Avoided reloading the same lower half of texture memory and reissuing the same road render tile. Kept the palette loads and the order of all geometry. Against experiment 44, landing took 23.868 versus 23.826 ms and moving took 26.006 versus 26.025 ms. Landing pipe syncs per update fell from 537.0 to 531.0, and movement from 531.5 to 526.9. All 16 video fields matched at the same VI. Java, America, Siberia and Comet took 18.750, 23.251, 18.204 and 15.374 ms. SHA-1 `4de876c1ab23bf844fea8181e7e99231834bd97b`.

48. **Permute graphics arena regions in the data-cache trace.** Tested all 120 orders of the header, main and auxiliary command buffers, vertices and matrices at their original capacities. The lowest-cost training order swapped the vertex and matrix buffers. Combined modeled fills and writebacks went from 375,111 to 374,109 in training and 181,473 to 180,989 on held-out data. This modeled gain was below 0.3%. Kept the existing binary layout. No ROM timing is claimed for this simulation.

49. **Prebuild five constant graphics command sequences.** The Greece water effect, tree textures, player legs, signposts and HUD number setup now issue one display-list call per sequence in this trial. Landing took 23.734 ms and moving 25.958 ms, compared with experiment 44 at 23.826 and 26.025 ms. America took 23.310 ms and Comet 15.268 ms. Seven of eight fields in each Greece capture had an exact match within the eight reference fields. Submitting the frame crossed a different VI boundary. SHA-1 `69ae4a30850933e27cd1f724213e7d50b7de776c`.

50. **Sample shield-wall terrain in integer eighths.** The four segments use integer end-point differences and sample the terrain at exact eighth intervals. Kept the cumulative floor height and live terrain reads, skipped a repeated endpoint and stopped sampling once the floor reached the minimum representable terrain height. Hoisted the wall color and scrolling phase, and evaluated texture coordinates in fifths. Compared 100,000 clipped links, including vertical, horizontal, signed extremes and flat terrain. All 3.2 million vertices and 400,000 light calls matched. The test issued 2,825,483 height queries versus 3.6 million in the reference. Greece landing took 23.797 ms, movement 25.939 ms, America 23.300 ms and Comet 15.296 ms. All 16 Greece fields matched at the same VI. SHA-1 `03c89247e6dcf0ee8b5dd7ae1c53815f94f359b6`.

51. **Classify a whole terrain square against the visibility cone.** Used the maximum projection of a square onto each cone plane to reject all five point samples, and a center test to accept squares with a visible center. Kept the existing tests at cone edges, irregular sizes and coordinate wraps. Matched 3 million additional rectangle cases, 3 million near-edge points, 240,000 paired point/rectangle calls and their last-result flags. The extra work increased landing to 24.275 ms and moving to 27.352 ms. America took 23.726 ms and Comet 15.473 ms. All 16 sampled fields matched. Rejected SHA-1 `97fb6270cdf0e2c672d2a328d017f37f5fa7d4b0`.

52. **Unroll the SDK data-cache writeback loop.** Replaced one branch per 16-byte cache line with one per 16 lines, retaining all 512 index-writeback-invalidate operations and their order. Moved an assembly comment to its C caller after the project assembler rejected text before the initial global label. The linked ROM took 23.838 ms at landing, 25.983 ms during movement, 23.290 ms in America and 15.370 ms on Comet. These differences from experiment 44 were at most 0.042 ms. Kept the SDK implementation. As a separate upper-bound calculation, retaining every line after writeback would have avoided 2,494 fills across 12 landing updates and 2,073 across 12 moving updates, under 0.1 ms per update at the measured transfer cost. Kept the original invalidation behavior. Trial SHA-1 `87d9bdf66d199d208d1e4bfb4569f682dea6387c`.

53. **Prebuild twenty constant graphics command sequences.** Extended experiment 49 to twelve outdoor source files. The first link placed relocated display lists in the data section. Including that section in the layout fixed the build. Compared with experiment 44, Greece landing took 23.808 ms, moving 26.081 ms and arrival 31.499 ms. Java, America, Siberia and Comet took 18.752, 23.430, 18.208 and 15.107 ms. All 16 sampled Greece video fields matched at the same VI. The larger set helped Comet but regressed Greece movement, arrival and America. Kept experiment 44 as the base. SHA-1 `3e2717710df0d21ff911f54430ab237ec22a1919`.

54. **Reuse the actor-table bound in three more loops.** The quarter-rate AI tick and two collision passes read the live upper bound so newly spawned actors remain eligible in their original slot order. The hit-flag cleanup still visits all 255 slots and writes only when the bit is set. Greece landing took 23.468 ms and movement 25.688 ms. Java, America, Siberia and Comet took 18.501, 23.055, 17.865 and 15.008 ms. During movement the collision routine fell from 0.185 to 0.017 ms exclusive per update and the quarter-rate AI routine from 0.044 to 0.007 ms. Seven of eight full video fields in each Greece window matched experiment 44 at a neighboring VI. SHA-1 `4e6e972b93854256b4afb972d46ef2bac65881db`.

55. **Carry the actor-table bound across ordinary updates.** The game scans the whole resident table after entry or a mode transition. Allocation extends the bound before initializing the slot. A normal update only needs to trim empty slots below the previous bound. This lowered the refresh routine from 0.182 to 0.004 ms per moving update. Landing took 23.282 ms, movement 25.477 ms, America 22.915 ms and Comet 14.793 ms. The first America capture entered dialogue after four updates and was discarded. The repeated normal window advanced 40 updates. Java and Siberia took 18.248 and 17.770 ms. A 250,000-update differential exercise matched slot contents, callback order and bounds through spawn, removal, slot reuse and table restoration. All 16 sampled fields matched experiment 54 at the same VI. SHA-1 `18e4d62df646d0e6e07d6a0acefaca5b595037e8`.

56. **Keep ground wave coefficients in Q15 through vertex submission.** Tested on experiment 54. The ground builder stored the original signed trigonometric table values in 16-bit arrays and truncated each combined numerator once. The native reference initially saturated an out-of-range texture coordinate when converting a double directly to a halfword. Modeling the MIPS word conversion followed by the halfword store matched all 106,488 submitted vertices in 2,048 grids. The ROM took 23.637 ms at landing, 25.867 ms moving, 23.113 ms in America and 15.148 ms on Comet. All four were slower than experiment 54. Rejected SHA-1 `c2439ca24712f182903a474c5cbe921abf73b3c1`.

57. **Keep audio resampler pitch and remainder in Q15.** Each normal pull requests up to 160 samples. Its fixed-point numerator fits the original float's exact integer range. Preserved the floating path for unusual inputs and the independent floating remainder for modulated delay lines, which the initial compile exposed as a second use of the resampler structure. Checked 10,551,296 combinations spanning every pitch step and chunk length. All sample counts and remainders matched. Captured stereo audio matched experiment 55 byte for byte across both Greece windows (256,808 bytes each). Landing took 23.268 ms, movement 25.390 ms, America 22.879 ms and Comet 14.764 ms. Moving resampler cost fell from 0.630 to 0.570 ms per game update. Kept the audio change on the branch. SHA-1 `3bae0713ab734a3ecd78a93bf5e5d44b105583ba`.

58. **Simplify Greece water-effect geometry.** Reserved six vertices per effect together, computed both signed offsets with integer Q15 arithmetic and emitted the existing two triangles as one F3DEX command. The effect's exclusive moving time fell from 0.417 to 0.393 ms per update. Landing took 23.265 ms, moving 25.376 ms and America 22.996 ms. The short Greece windows submitted the same triangle counts as experiment 55. Every sampled full video field had a byte-identical match in its reference window. One landing field shifted in presentation time. SHA-1 `bfc1a035320b2b4f40b311e46ccf2dccb947ebd1`.

59. **Cache the fast terrain point decisions.** Packed in-range point offsets and the visibility bit into one word, with yaw and cone in a second word. The cache checked those keys before recomputing the plane tests. The retail angular path still handled distant coordinates with wrapped squared distances. Three million edge and near points and 240,000 paired point/rectangle calls agreed with the reference. Landing took 23.253 ms, moving 25.955 ms, America 22.884 ms and Comet 14.838 ms. Movement cost 0.478 ms more than experiment 55. Rejected SHA-1 `61e1b561798225704b32d1322e4c178587a31885`.

60. **Invert the retail angle table by octant.** For an ordinary camera cone, derived the inclusive and exclusive limits of the retail slope lookup in each of eight octants. Used integer comparisons inside the distance cutoff and the original floating-point result at steep reciprocal boundaries. Matched 1,230,000 exact slope-boundary cases, three million additional near-edge points and 240,000 paired point/rectangle calls. Landing took 23.233 ms, movement 25.585 ms, America 22.878 ms and Comet 14.824 ms. The point routine rose from 0.869 to 1.038 ms exclusive during movement. Kept the existing plane tests. SHA-1 `7695f6915e66c524611a4c9e787d34383a480bab`.

61. **Combine the actor bounds, audio phase, shield sampling and five static command lists.** Relative to experiment 57, this includes the two rendering changes from experiments 49 and 50. Greece landing took 22.943 ms and moving took 25.241 ms. Java, America, Siberia and Comet took 18.151, 22.717, 17.588 and 14.655 ms. Each level advanced 40 normal updates. Seven of eight complete fields at landing and seven of eight in movement matched within their experiment 55 reference windows. SHA-1 `5a113d79fe3918924aa03c559825a9d8c2ce6165`.

62. **Dispatch only auxiliary voices with work.** Reused an unused field in each envelope mixer to remember its bus slot. A note, control event or voice start wakes the slot. A pull consumes the wake on entry and republishes the source if it is still playing or has pending events. Revised the initial wake-clear order before timing. Bus traversal retains source order and the envelope clamp. Compared with experiment 57, landing fell from 23.268 to 23.145 ms, moving from 25.390 to 25.339 ms, America from 22.879 to 22.823 ms and Comet from 14.764 to 14.712 ms. Auxiliary bus time fell from 0.486 to 0.200 ms per moving update. The cold stereo captures shifted by 512–513 samples relative to experiment 57. The mean absolute error after alignment was 0.3 on the 16-bit sample scale. This build has separate audio and rendering verification from experiment 61. SHA-1 `7d714826a7825ea08c227283ed1eab5c738bb89b`.

63. **Eliminate empty retail debug-print calls.** The SDK's release printer has an empty body. Compiled all 298 outdoor C call sites across 21 source files as discarded expressions, retaining evaluation of the arguments. The retail symbol had zero calls in the monitored movement, arrival, road fight and Comet windows. The changed code layout took 23.249 ms at landing, 25.436 ms moving, 22.972 ms in America and 14.611 ms on Comet, compared with 23.268, 25.390, 22.879 and 14.764 ms in experiment 57. Kept the original debug calls. SHA-1 `054ccceaeffdb83128150fdff2fc9f9faee0b703`.

64. **Simulate moving the controller stack.** Tested 240 aligned stack offsets against the landing and moving CPU data-reference traces with the selected gameplay-stack placement. The best training offset was 240 bytes. Fills plus dirty writebacks fell from 375,111 to 374,523 in training and from 181,473 to 181,186 in the held-out data (0.16% each). The projected saving was under 0.02 ms per update. Kept the existing controller stack.

65. **Specialize terrain rectangles for cardinal camera angles.** The moving-camera trace contained 4,040 rectangle tests in 20 updates. In a north, south, east or west view, two corners at the same forward distance can share the nearer lateral offset. Retained the center sample, exact slope-table boundaries, last-result flag and the existing tests for coordinate wraps and other camera angles. Compared four million rectangle cases with the reference in addition to three million point cases near cone edges and 240,000 paired point and rectangle calls. Relative to experiment 61, the moving median fell from 25.241 to 24.406 ms. Landing changed from 22.943 to 22.973 ms, America from 22.717 to 22.748 ms and Comet from 14.655 to 14.663 ms. All 16 sampled full Greece fields matched experiment 61 at the same VI. SHA-1 `5f30c9862f0db77355ab0791f5796bf5d5813058`.

66. **Combine the dormant audio voice changes with experiment 61.** Greece landing fell from 22.943 to 22.887 ms and movement from 25.241 to 25.122 ms. Java, America, Siberia and Comet took 18.116, 22.670, 17.565 and 14.628 ms. Each level advanced 40 normal updates. The Java CPU profile included an extra function entry at the window boundary. SHA-1 `136d951682729dc7c320e0064c8194127cd43ad6`.

67. **Combine cardinal terrain visibility and auxiliary voice dispatch.** A clean build measured 22.890 ms at Greece landing and 24.336 ms while moving, down from 25.122 ms moving in experiment 66. Each of the eight landing and eight moving video fields matched experiment 66 at the same retrace. Java, America, Siberia and Comet took 18.109, 22.685, 17.635 and 14.604 ms respectively. All four advanced 40 normal game updates. An incremental build after restoring the terrain sources produced the preceding hash because their old modification times predated the objects. Discarded that image and ran the measurements on the clean build, SHA-1 `525c8a67b51a4df31f0ec966597abaa0c2ea288b`.

68. **Skip ADPCM overflow arithmetic inside a sample.** Only the positive overflow path needs to divide by the nine-byte ADPCM frame size and shorten the transfer. Zero-length pulls and the retail loop and end-of-sample logic retain their original paths. Moving decoder self time fell from 0.868 to 0.791 ms per game update. Against experiment 67, landing took 22.861 ms, movement 24.242 ms, America 22.653 ms and Comet 14.561 ms. All 16 sampled Greece video fields matched at the same retrace. SHA-1 `b8ce87819526ea2624ee684486fd12e28a022956`.

69. **Allocate terrain vertex cache lines before writing them.** Each aligned 16-byte vertex in a submitted ground-row span is completely overwritten. Issued the R4300 create-dirty-exclusive cache operation on just those lines to avoid a memory read on a store miss. Rows with unaligned vertex storage retain ordinary stores. Landing took 22.755 ms, moving 24.140 ms, America 22.597 ms and Comet 14.449 ms against experiment 67. All 16 Greece video fields matched at the same retrace. The helper itself cost 0.043 ms per moving update. SHA-1 `28518e4976f4e17ae45dcd85493a9594a535909d`.

70. **Skip vehicle collision scans when the volume table has no eligible entry.** Kept the per-update flag clears before the early return. If any eligible entry exists, the original loop still observes callbacks that edit other entries during the sweep. Moving collision self time fell from 0.185 to 0.013 ms. Landing took 22.669 ms, moving 24.077 ms, America 22.714 ms and Comet 14.568 ms. All 16 sampled fields matched experiment 67 at the same retrace. SHA-1 `da1bb291a9c75666f60cb105acf1ab3543cd8368`.

71. **Cache terrain light intensity across grid rebuilds.** Stored each cell's two signed height differences and quantized brightness. A changed sun direction invalidates brightness. Live tint values invalidate a separate table of RGB multipliers. A differential test matched all 1,478,656 complete vertex colors from 4,096 grids, including sun, palette, height, level and water-plane changes. Against experiment 67, arrival improved from 30.467 to 30.049 ms, but landing rose from 22.890 to 23.155 ms and America from 22.685 to 23.274 ms. The two road fights rose to 27.613 and 26.952 ms. Movement took 24.427 ms and Comet took 14.557 ms. The additional code and scratch data also moved the sine table by 2,640 bytes. Kept this version out of the combined build. SHA-1 `29cd08af168029a337be94083fa5f46cfaaab564`.

72. **Combine the ADPCM, aligned vertex and empty collision-volume changes.** The clean US build took 22.482 ms at landing, 23.900 ms in movement and 29.750 ms during arrival. Java, America, Siberia and Comet took 18.001, 22.584, 17.360 and 14.396 ms. Relative to experiment 67, the individual ADPCM and collision trials both changed the captured PCM by at most three units on the 16-bit scale. The vertex-only trial matched all 256,808 PCM bytes in each window. SHA-1 `1e6a8cbfb4000d7417f7072952d7288eefffb3a8`.

73. **Skip harmless surface checks for parked vehicles.** Computed the possible material types from the level's static lookup table. Checked the live surface properties, including the bridge override, before each sweep. On a harmless map, retained every vehicle state update and the last material pointer. On a potentially damaging map, retained the original callback loop. A 50,000-sweep differential test covered edited properties, bridge cells, vehicle order and the final pointer. Relative to experiment 72, landing fell to 22.156 ms, movement to 23.646 ms, arrival to 29.686 ms and the road fights to 26.644 and 26.085 ms. Java, America, Siberia and Comet took 17.941, 22.468, 17.178 and 14.400 ms. All 16 sampled landing and moving fields matched experiment 72 at the same VI. The diagnostic replay matched retail on every recorded simulation field. SHA-1 `8ba2aeafc7d4e895ea37dff5995918082132ddcb`.

74. **Reuse the last vehicle tile on maps with damaging surfaces.** Consecutive parked vehicles on the same tile can share its material classification. Invalidated the tile after each damage callback. The 50,000-sweep differential comparison also covered map edits during damage callbacks. Comet fell from 14.400 to 14.294 ms and Java from 17.941 to 17.918 ms. Landing rose to 22.220 ms, moving to 23.663 ms, arrival to 29.776 ms, the road fights to 26.767 and 26.106 ms, and America to 22.625 ms. Kept experiment 73. SHA-1 `9dd708ee7da0bab77545fd5dfbd847f5755e6615`.

75. **Reuse ground display lists in alternating graphics tasks.** Kept per-tile visibility decisions and road callbacks in their original order. Compared the complete material and triangle positions for each patch, including its palette and edge shape. Each of the two frame arenas has a separate 6,400-byte command pool in unused core text padding. The RSP can still read one while the CPU prepares the other. A 75,000-patch host comparison expanded every graphics command and checked its arguments, the final visibility flag and the ordered road callbacks. It exercised 23,684 cache hits. Relative to experiment 73, landing fell from 22.156 to 21.944 ms, movement from 23.646 to 23.577 ms and America from 22.468 to 22.070 ms. Arrival took 29.693 ms, the two road fights took 26.590 and 25.998 ms, and the other openings took 17.990 ms in Java, 17.080 ms in Siberia and 14.345 ms on Comet. All 16 Greece landing and moving fields matched the preceding build at the same VI. SHA-1 `3400188a37b61fae3a5f558220de1946c2059379`.

76. **Look up terrain light intensity for common slopes.** Generated 1,024 intensities with the original floating-point rounding and sunlight vector. Larger slopes and edited sunlight continue through the original arithmetic. The color multipliers still use the live land or water tint. A host differential test matched all three floating-point multiplier bit patterns for 5,222,420 inputs spanning five levels, two sunlight vectors and every slope obtainable from two unsigned bytes. On the experiment 73 base, harvester arrival fell from 29.686 to 29.015 ms. Landing took 22.129 ms, motion 23.483 ms, America 22.328 ms and Comet 14.386 ms. All 16 sampled fields had an exact reference field within their respective eight-field windows, including 15 at the same VI. SHA-1 `54745fe5860da8155b73ddcf6b36fb74344e7410`.

77. **Write Greece water-effect vertices in groups of six.** Advanced the graphics vertex cursor once per effect, stored the four color bytes with one aligned word, and calculated the offsets by truncating the signed integer product. The product fits the exact range of the original single-precision expression. The six vertices retain their original texture coordinates, untouched flags and triangle order. Against experiment 73, landing fell from 22.156 to 21.945 ms and the second road fight from 26.085 to 25.954 ms. Movement rose from 23.646 to 23.752 ms. Arrival took 29.632 ms, America 22.309 ms and Comet 14.410 ms. All 16 sampled landing and moving fields matched at the same retrace. SHA-1 `4a84eaa6d79848d65bfecdbe51780d4b4be5a6a1`.

78. **Check complete source rows before visiting a cached patch.** Added a second lookup for the nine interior patches without visible road callbacks. It compared the full aligned tile rows and the live visibility decisions, including the final visibility flag. The first link exceeded the outdoor boundary by 400 bytes. Moved the two 504-byte snapshots beside their respective graphics pools and rebuilt. The 75,000-patch host comparison matched the expanded commands, visibility state and road callbacks. America fell from 22.070 to 21.979 ms, but landing rose from 21.944 to 22.051 ms, motion from 23.577 to 23.810 ms, arrival from 29.693 to 29.858 ms and Comet from 14.345 to 14.604 ms. Kept the simpler cache from experiment 75. SHA-1 `e1402934652b670b67155e1261f4dba4c70a1878`.

79. **Reuse reverb samples already in RSP memory.** For whole aligned vector transfers, copied the first section's freshly mixed input in DMEM. Reused the preceding delay output when the next section reads the same address and the previous section saved the unresampled buffer. The eight-section retail effect has two such adjacent output/input pairs. Against experiment 75, landing took 21.916 ms, moving 23.540 ms, arrival 29.675 ms, America 22.051 ms and Comet 14.327 ms. Landing and movement used about 1,100 fewer active RSP cycles per update. The captured sound was displaced by one stereo sample. After alignment the mean absolute error was 0.25 and the maximum was three on the 16-bit sample scale. Kept this as a measured candidate. SHA-1 `04abcaea65f1c0158eb09510ab586ed4e406bcce`.

80. **Combine terrain display lists, exact slope lighting and water-effect vertices.** Clean-built experiments 75, 76 and 77 together. The Greece landing median was 21.838 ms, movement 23.447 ms, arrival 28.899 ms, the second fight 25.997 ms and the late fight 28.094 ms. Java, America, Siberia and Comet took 17.991, 22.031, 17.080 and 14.350 ms. In 19 complete landing preparation intervals the CPU spent a mean 16.39 ms on the gameplay thread and 3.11 ms on audio, with 21.49 ms elapsed across all threads. SHA-1 `81cfac5e77ec6d868767ff563fbcac66c9e5e1eb`.

81. **Place hot core routines on different instruction-cache lines.** Traced instruction-line transitions in 12 landing and 12 moving updates. Five text spacers preserve the exception and core data addresses. Simulated misses fell from 196,530 to 188,828 on the placement trace and from 96,741 to 92,917 on the held-out trace. Ares measured 21.622 ms at landing, 23.203 ms moving, 28.852 ms at arrival and 25.732 ms in the second road fight. The recorded state matched retail on all 971 paired updates. Kept the layout. SHA-1 `e8b32a429f8ba7954d7e2bd963220abab747d5a4`.

82. **Reserve fully overwritten water-vertex cache lines.** Applied the terrain-vertex technique to the complete aligned lines in the 81-vertex water mesh on experiment 80. Landing improved from 21.838 to 21.760 ms and Comet from 14.350 to 14.286 ms. Movement rose from 23.447 to 23.459 ms and America from 22.031 to 22.111 ms. Dropped the mixed result. SHA-1 `eda2517cc2bc809b34f481a59911c154579a7310`.

83. **Start a ready outdoor graphics task before the next retrace.** On experiment 80, notified the scheduler immediately when the coordinator had no previous graphics task outstanding. The scheduler still checks readiness and audio priority. Traced each submitted task through its first RSP start, completion and the first VI origin change displaying its framebuffer. Across the same 40 landing updates the median CPU-submit-to-start time was 14.376 ms on 80 and 0.257 ms on 83. Start-to-completion took 19.656 and 19.515 ms. Submit-to-display fell from 45.917 to 29.811 ms (retail 35.828 ms). The landing CPU median was 21.493 ms and movement was 23.459 ms. The 971 paired updates matched retail on input, player, actors and RNG. Eight of eight moving fields and four of eight landing fields matched a captured parent field exactly. SHA-1 `cade5c0f9acfb670e2f24dbf738ffecae834734f`.

84. **Defer the scanner's intermediate cache writeback when the previous graphics task has finished.** Used spare task-descriptor padding to carry the decision from the coordinator. Against experiment 81, landing took 21.630 ms, moving 23.315 ms, arrival 28.959 ms and the second road fight 25.750 ms. America took 21.831 ms and Comet 14.249 ms. The common windows showed too little benefit to keep the added state. SHA-1 `3b7765e4822efa6bd49a5150f73aade2e58d2609`.

85. **Combine core placement with immediate graphics submission.** The first link exceeded the fixed exception-table address by 32 bytes. Removed the 32-byte spacer before the SDK sound player to fit the original address. Landing took 21.346 ms, movement 23.122 ms, America 21.642 ms and Comet 14.316 ms. The matched task trace measured 0.266 ms from submission to first RSP start and 30.690 ms to first display at landing. In the isolated graphics test (83), submission to display took 38.371 ms at arrival and 41.500 ms in the late fight, against 38.332 and 41.362 ms on its parent. Those combat windows still waited for the usual retrace. SHA-1 `fb574278fff1c73242e28572ea312d8683ff2dd1`.

86. **Bound the radar's descending harvester scan.** The scan only draws type 25 and reads the highest slots first. Started it at the existing live alien bound, which already expands on allocation. Kept the separate all-slot hit-flag cleanup because level code can mark a slot through a parent. Against experiment 85, landing fell from 21.346 to 21.269 ms, movement from 23.122 to 23.074 ms, arrival from 28.685 to 28.521 ms, and the second road fight from 25.572 to 25.379 ms. America fell from 21.642 to 21.544 ms and Comet from 14.316 to 14.149 ms. Kept the scan. SHA-1 `be58e19897f2bb8f651a2213adfb694504cce6d9`.

87. **Pack shield-wall vertices and share endpoint opacity.** Generated all eight existing vertices in the original order with aligned word stores and reused the previous segment's end opacity at the next segment's start. The native comparison matched all 3.2 million vertices and 400,000 light calls on 100,000 clipped links. On experiment 86, Greece landing changed from 21.269 to 21.336 ms, moving from 23.074 to 23.075 ms, America from 21.544 to 21.907 ms and Comet from 14.149 to 14.227 ms. Rejected the change. SHA-1 `ab2a42331c9282508913e5095def3f273830eb70`.

88. **Submit consecutive ready graphics tasks through the same scheduler queue.** Continued immediate dispatch while the preceding task had used the same FIFO. When changing from retrace-based dispatch, waited for the previous task to retire. Against experiment 85, paired median submission-to-display latency changed from 30.690 to 30.684 ms at landing, 38.479 to 22.275 ms at harvester arrival, and 41.634 to 27.219 ms in the late fight. Arrival submission-to-start fell from 6.988 to 0.234 ms. RSP start through completion took 19.691 and 19.569 ms. The recorded state matched retail on 971 outdoor updates. In the four screenshot windows, 100%, 100%, 99.321% and 100% of pixels matched the parent within four units on each channel. Kept the scheduling change. SHA-1 `b63d96010e8b9326798d20a4b39e910573cc7ec8`.

89. **Publish audio data at its writers and flush only the finished command list while graphics is idle.** Tested on experiment 86. Median CPU preparation changed from 21.269 to 21.149 ms at landing, 23.074 to 23.039 ms in movement, 28.521 to 28.453 ms at arrival and 25.379 to 25.269 ms in the second fight. America and Comet increased by 0.012 and 0.032 ms. The landing profile counted one fewer routine entry. Two 64,202-sample stereo windows differed by at most three 16-bit units after one sample of alignment. Dropped the added cache-management code given the small mixed results. SHA-1 `a9c55f0c52f98f9a2a1bcf26359de6816d890f66`.

90. **Reject distant vehicles using the maximum initialized collision radius.** Computed a conservative extent from all 20 vehicle types and checked live X/Z before fetching each type. A native test matched the ordered candidate identities for 16,777,216 pairs, including contacts on the boundary. Against experiment 86, the landing median fell from 21.269 to 21.075 ms, first road fight rose from 26.070 to 26.169 ms, second road fight fell from 25.379 to 25.314 ms, and America rose from 21.544 to 21.621 ms. Dropped the change. SHA-1 `48e7e6ab0bf060167ee9648bdd0bd9ca7a5ac1e4`.

91. **Combine the radar scan and ordered immediate graphics submission.** Landing took 21.269 ms, movement 23.004 ms, arrival 28.585 ms, and the two road fights 25.997 and 25.229 ms. The moving profile crossed 41 update routine entries while the game counter advanced from 311 to 351 in 120 fields. The three-retrace update schedule stayed in place. SHA-1 `edc3d8898b8dab9f6eed475d07cc65afc191a440`.

92. **Remove division from three SDK message-queue operations.** Wrapped the head or tail index once at the queue capacity. A host comparison matched 5,625,216 cases across capacities 1–256. Against experiment 91, landing changed from 21.269 to 21.233 ms and movement from 23.004 to 22.966 ms. The two road fights rose from 25.997 and 25.229 ms to 26.069 and 25.335 ms. Electrical effects fell from 26.008 to 25.875 ms. Dropped the mixed change. SHA-1 `346ecb7e3a4a87641813d33a542e7ea7256986eb`.

93. **Specialize the fixed-point transform for pure yaw.** Compared all 64 bytes for 524,288 matrices spanning every angle and varied scale and translation. The specialized matrix matched the general calculation. On experiment 91 the landing median rose from 21.269 to 21.411 ms, movement from 23.004 to 23.246 ms, and America from 21.558 to 21.650 ms. Comet changed from 14.149 to 14.142 ms. Dropped the specialization. SHA-1 `e9512c53d4dcbcc93ec0b2799d7d481824ab0080`.

94. **Remove the controller buffer fill before a successful SI read.** The DMA overwrites all 64 bytes. Wrote the original sentinel only on a failed start and decoded all configured channels directly from the returned records. Against experiment 91, median preparation fell from 21.269 to 21.066 ms at landing, 23.004 to 22.946 ms during movement, 28.585 to 28.444 ms at arrival and 25.229 to 25.169 ms in the second fight. America and Comet took 21.446 and 14.120 ms. The late fight increased from 27.870 to 27.930 ms. This was a separate SDK variant. Its interaction with experiment 96 and its transfer-failure path on hardware were untested when work stopped. Left it out of the selected ROM. SHA-1 `123e39a7f46955abd77c60b61756961b4528d7c1`.

95. **Lower controller polling priority for the first field after an outdoor input latch.** Restored normal priority on the next retrace and kept it throughout play whenever a Rumble Pak was detected or an EEPROM operation was pending. Landing took 17.462 ms, movement 18.726 ms, America 17.965 ms and Comet 12.769 ms. The no-accessory probe measured a median age of 0.809 ms for the 40 landing pad samples, against 0.857 ms on experiment 91. On the matched input tape, all 971 sampled simulation states agreed with retail. The game also counts physical polls to decide when to check for a newly attached accessory. Early normal-play probe intervals increased from 175 to 258 video fields, about 2.93 to 4.31 seconds. Rejected the change to preserve accessory response. SHA-1 `b0250dd242831f5ff2f5f6b4836066690ee8ffa4`.

96. **Select the level’s ambient building sound once per update and check the damage-effect timer before testing visibility.** The building loop still visits the same slots in order and reads the Greece mission flag at the point where sound can play. The timer change reduced landing visibility calls from 5,040 to 4,033 across 40 updates. Compared with experiment 91, landing fell from 21.269 to 21.167 ms, movement from 23.004 to 22.897 ms, arrival from 28.585 to 28.536 ms, the second road fight from 25.229 to 25.178 ms and the late fight from 27.870 to 27.810 ms. All four other outdoor level starts improved slightly. The 64,202 stereo samples in each of the landing and movement captures matched the parent exactly. Kept this change and stopped here. A clean US build reproduced SHA-1 `523afe08f247025aca23bf872a4092488eef69f8`.

<details>
<summary>Greece controller trace used by the cold replay</summary>

`go` holds the indicated stick X, stick Y and button for the requested number of NTSC video fields. A minus sign releases the buttons. `prof` releases the controller, profiles the requested number of fields and labels the window. For the held-forward test, profile the first 120-field movement immediately after `baseline2`, keeping the Y axis at −32,000. The approach window contains dialogue and is excluded from timing comparisons.

```text
go 300 0 0 -
go 250 0 0 -
go 10 0 0 Start
go 90 0 0 -
go 10 0 0 Start
go 80 0 0 -
go 12 0 0 Start
go 45 0 0 -
go 12 0 0 Start
go 60 0 0 -
go 12 0 0 A
go 60 0 0 -
go 10 0 0 A
go 35 0 0 -
go 10 0 0 Start
go 45 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 5 0 0 A
go 6 0 0 -
go 15 0 0 Start
go 50 0 0 -
go 10 0 0 A
go 100 0 0 -
go 10 0 0 Start
go 100 0 0 -
go 8 0 0 Start
go 120 0 0 -
go 8 0 0 A
go 90 0 0 -
go 10 0 0 Start
go 600 0 0 -
go 8 0 0 A
go 35 0 0 -
go 8 0 0 A
go 40 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 6 0 0 A
go 12 0 0 -
go 135 0 0 -
go 10 0 0 A
go 100 0 0 -
go 15 0 0 -
prof 120 baseline2
go 120 0 -32000 -
go 75 32000 0 -
go 220 0 -32000 -
go 15 -22000 -22000 -
go 790 0 -32000 -
prof 90 approach
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 520 0 -32000 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
go 8 0 0 A
go 14 0 0 -
prof 90 warningEnd
go 52 -32000 0 -
go 155 0 -32000 -
prof 120 combat
prof 120 combat2
go 105 0 -32000 Z
prof 180 close
go 320 0 0 Z
prof 120 aftermath
go 180 0 0 -
prof 180 cleared
```

</details>
