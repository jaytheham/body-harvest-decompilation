# Execution-trace profiling in ares

The ares CPU profiler ([emulator-cpu-profiling.md](../../docs/performance/emulator-cpu-profiling.md)) misattributes most game-thread time to `osRecvMesg` in the EU SC64 demo builds (for example, it records `DrawScene` 194 times in 600 updates). These tools use the `cpuTraceStart` execution trace instead. The trace counts executed instructions and instruction-cache misses exactly, but it does not count cycles. In the 8× alien PAL demo, the console spends about 3.7 cycles per instruction, mostly in data-cache misses, so check any conclusion on hardware.

| File | Purpose |
|---|---|
| `trace.js` | ares-test scenario that traces N demo updates starting at a given update. 100 updates of the 8× alien demo produce about 200 MB in 30 s. |
| `units_elf.py` | `units_elf.py <elf> <out.tsv>` lists every FUNC symbol in core, the outside overlay and Greece. Gaps between functions are labeled `static_after_<previous>` because IDO does not emit static function symbols. |
| `prof.c` | `gcc -O2 -o prof prof.c`, then `prof <trace> <units.tsv> <updates> [top]` reports instructions and direct-mapped I-cache misses per update for each function. |
| `state.js` | Hashes the alien and vehicle arrays at eight demo updates. Two builds whose hashes match behave identically through the window. Screenshots are not suitable for this check because a change in emulated timing moves the capture by one VI. |

Read the symbol addresses from the build's map: `grep -E "^\s+0x[0-9a-f]+\s+showDemoText\s*$" build.eu/bh.eu.map` and so on.
