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

## Searching for a new layout

`link_order.us.txt` and `link_order.eu.txt` list the objects in link order. `<object> @<index>` pads the code before an object so that it starts at that instruction cache index, which keeps the objects after it in place while the code before them changes size (`tools/link_order.py`). `tools/class_alignment.py` does the same for the start of the gameplay overlays. Profiling builds have the same layout as normal ones: their extra code comes after everything else in core (`sched.c`, `FD80.c`) and in the overlay (`trigger.c`), or is absorbed by the padding after `7F220.c`. `7F220.c` has to come first in the overlay, because core calls all gameplay overlays at one address.

The padding is used up when the code before an object grows by more than it (`text end` moves, and later objects change index). Then, or after larger changes to hot code, search again:

| File | Purpose |
|---|---|
| `trace_windows.js` | `ares-test trace_windows.js <rom> <out> 3 <showDemoText> <D_800313C8> <D_80052ACA> <gameplayMode> <cpuFramePrepTime>` traces 3 updates at each of 8 points of the 8× alien demo's measured window into `<out>_0.xtrace` to `<out>_7.xtrace` (60 MB in all) |
| `object_units.py` | `object_units.py <map> <units>` lists the code of core, the outside overlay and Greece by object |
| `search.c`, `search.sh` | `search.sh <units> <state in or -> <out> <seconds> <trace>...` runs two searches over object order and padding and writes `<out>_1.st` and `<out>_2.st`. `gcc -O3 -march=native -o search search.c -lm` first. 20 minutes is enough; start from the last state with a low `TEMP` for small changes |
| `write_order.py` | `write_order.py <units> <state>` writes the layout to both order files |

Keep the total padding (`PADMAX`) at 4 KB or below. Normal builds have about 9 KB of memory left in the menus on the Comet (`tools/check_memory_limits.py --verbose`), and the data after the code moves in steps of 8 KB. Builds with `BOOT_TO_DEMO` or `BOOT_TO_BOSS` are only checked for the level that they play, because their CPU traces make them too large for the others.

Build: `gcc -O3 -o icx icx.c` and `gcc -O3 -o lay lay.c -lm`. Run ares-test from `build/alien20/ares-test-edges` or `tools/ares-cpu-profiler/prebuilt/ares-test` with `Firmware/` beside it. Keep traces in `/tmp`: a 600-frame trace is about 860 MB.
