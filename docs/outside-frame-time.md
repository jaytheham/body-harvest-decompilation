# Outdoor frame-time experiments

The target is half the retail US frame time in normal outdoor play. The retail ROM has SHA-1 `bbb6666f5014a473747ee4145f036d9fb25d7348`. Work started at `610d94808`.

## Measurement

Run the same Greece controller inputs in the local ares N64 core, with Angrylion rendering and the CPU profiler enabled during each sample window. Read the game's CPU preparation timer after each video field and divide fresh CP0 Count readings by 46,875 to obtain milliseconds. Check that the game reached the outdoor phase, that the player and actors are comparable, and that frames continue to advance. Report game-frame cadence separately. Retail normally schedules an outdoor update every three NTSC fields, about 50.15 ms between frames.

The existing Greece profile measured median CPU preparation of 31.95 ms at landing, 49.74 ms during harvester arrival and 41.36 ms in the second road fight. The corresponding half-time targets are 15.98, 24.87 and 20.68 ms. [Greece measurements](greece-outside-performance.md)

## Experiments

1. **Replay calibration.** Two runs with rendering disabled during boot stayed in the frontend. The game-frame counter was zero in their nominal landing windows. Those captures were discarded. Rendering from power-on reached normal Greece gameplay at VI 2745, game frame 271, player X/Z âˆ’5273/âˆ’7936. This fresh control ran at 19.94 game frames/s throughout. The harvester survived the final window in this replay, so the historical post-destruction timing cannot serve as its baseline.
2. **Remove uncalled functions.** Used the US static audit, which includes callbacks and indirect branches, to select candidates across core and overlays. The first link exposed a source-level use of the audio helper `_ldexpf` that IDO had inlined in retail. Replaced its three constant-exponent uses with the equivalent scaling operations. The layout experiment reserves the original data and BSS bases because packed game data contains absolute addresses. Runtime results follow below.


The compacted image initially faulted during boot. The SDK interrupt dispatcher uses a table of literal code addresses. Reserving its original link address restored boot. The linker also reserves the original locations of the outdoor weapon/property tables and the resident data tables with fixed-address aliases.

At landing, the retail control took **31.799 ms/frame** and the deletion build took **31.894 ms/frame** over 40 game updates each. The difference was +0.095 ms (+0.3%). Both ran at 19.94 game frames/s with the same player coordinates and actor type. The captures had 670.9 and 671.1 triangles/frame respectively. The final landing screenshots differed in 2,423 of 153,600 pixels. These results show no measurable speedup from dead-code removal. The source and link edits cover 251 of the 256 audited entries. The remaining five audit labels cover anonymous return stubs emitted by IDO for libultra helpers with live inlined uses.

3. **Compiler inlining across the outdoor translation units.** Compiled every outdoor C unit with IDO's interprocedural optimizer (`-O3`). IDO reordered the overlay's entry procedure, so the test image used a tail jump at the shared entry address. For the 127 audited outdoor definitions with 2–4 body lines and a retail direct caller, outdoor JAL sites dropped from 657 to 470. This includes ordinary compiler optimization and only counts calls within the outdoor overlay. At VI 2745 the player was still in the introduction at game frame 70. The following 120 fields produced zero normal outdoor updates. Rejected the build and restored the working compiler flags. Its empty timing window cannot establish a speedup.
