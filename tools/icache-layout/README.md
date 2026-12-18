# Instruction cache layout tools

Used for [docs/performance/icache-function-layout.md](../../docs/performance/icache-function-layout.md).

| File | Purpose |
|---|---|
| `trace.js` | ares-test scenario: boots a `BOOT_TO_DEMO` EU ROM and writes a CPU execution trace (`cpuTraceStart`) of demo gameplay frames, counted the way `sc64_profile.h` counts them. `ares-test trace.js <rom> <out> 31 600` traces the hardware window. Symbol addresses at the top are for the EU SC64 demo build; update them if they move. |
| `units.py` | `units.py <map> <units.tsv>`: one code unit per global symbol in core, the outside overlay and Greece. |
| `icx.c` | `icx <trace> <units.tsv> [top]`: replays the trace through a 16 KB direct-mapped model next to a 512-line fully associative LRU, splits misses into cold, capacity and conflict, and lists the functions and (missing, evicted) pairs with the most conflict misses. |
| `lay.c` | `lay <trace> <units.tsv> <from> <to> <seconds> <state.txt> [eval]`: simulated annealing over object link order and function order within C files, scored by exact replay. `PENF` = penalty per moved function, `SHIFTS` = outside-overlay shifts averaged for robustness. `eval` scores a saved state. |
| `window.py` | Stats over the 600 frames between the two `DEMO_WINDOW` markers of an SC64 capture. |
| `hwrun.sh` | Upload a ROM, power-cycle the N64, capture 85 s, write the report (paths relative to the repo root). |

Build: `gcc -O3 -o icx icx.c` and `gcc -O3 -o lay lay.c -lm`. Run ares-test from `build/alien20/ares-test-edges` or `tools/ares-cpu-profiler/prebuilt/ares-test` with `Firmware/` beside it. Keep traces in `/tmp`: a 600-frame trace is about 860 MB.
