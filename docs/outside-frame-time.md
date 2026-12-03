# Outdoor frame-time experiments

The target is half the retail US frame time in normal outdoor play. The retail ROM has SHA-1 `bbb6666f5014a473747ee4145f036d9fb25d7348`. Work started at `610d94808`.

## Measurement

Run the same Greece controller inputs in the local ares N64 core, with Angrylion rendering and the CPU profiler enabled during each sample window. Read the game's CPU preparation timer after each video field and divide fresh CP0 Count readings by 46,875 to obtain milliseconds. Check that the game reached the outdoor phase, that the player and actors are comparable, and that frames continue to advance. Report game-frame cadence separately. Retail normally schedules an outdoor update every three NTSC fields, about 50.15 ms between frames.

The existing Greece profile measured median CPU preparation of 31.95 ms at landing, 49.74 ms during harvester arrival and 41.36 ms in the second road fight. The corresponding half-time targets are 15.98, 24.87 and 20.68 ms. [Greece measurements](greece-outside-performance.md)

## Experiments

1. **Replay calibration.** Two runs with rendering disabled during boot stayed in the frontend. The game-frame counter was zero in their nominal landing windows. Those captures were discarded. Retrying with the renderer active from power-on.
2. **Remove uncalled functions.** Used the US static audit, which includes callbacks and indirect branches, to select candidates across core and overlays. The first link exposed a source-level use of the audio helper `_ldexpf` that IDO had inlined in retail. Replaced its three constant-exponent uses with the equivalent scaling operations. The layout experiment reserves the original data and BSS bases because packed game data contains absolute addresses. Runtime results follow below.
