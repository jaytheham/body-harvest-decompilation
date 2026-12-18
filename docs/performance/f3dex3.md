# F3DEX3 renderer

Both versions always draw with F3DEX3: `.\tools\make.ps1` builds `build/bh.us.z64`, and `.\tools\make.ps1 -Version eu` builds `build.eu/bh.eu.z64` (the Makefile builds the same ROMs). The renderer uses the BrZ_NOC_B build of upstream revision `91a85284821181af627d838e47d245718804f388`. The game's original L3DEX microcode still draws its line effects in a separate task on frames that need it. The first task of such a split frame reports completion to its own queue, which the scheduler client drains, so both versions use the unmodified libultra scheduler (EU links it from assembly). [F3DEX3 Microcode - Sauraen](https://github.com/HackerN64/F3DEX3)

- Terrain uses the 56-vertex cache to batch up to 27 adjacent tiles per load, up from 15. Two tiles with the same texture state can emit their four triangles with one TriSnake command.
- The 9×9 water grid requires two vertex loads and 90 vertex transformations, down from four loads and 108 transformations. Each visible quad uses one two-triangle command.
- The extracted model display lists (`*.gfx.inc.c`) are compiled with `BH_ASSET_GBI`, which keeps the original encoding in `include/2.0I/PR/gbi.h`. After linking, `tools/f3dex3_assets.py` translates them to the new command encoding in the ROM while preserving their segmented addresses.

## Greece performance

The baseline was the pre-port F3DEX build of `n64/quality-of-life` at `1dc0b3b2e`. Both ROMs ran in the repository's headless ares with Angrylion, using identical controller inputs and game-frame windows. Graphics-task latency includes scheduler, RSP, and RDP time. CPU frame preparation and graphics latency are emulated hardware counter timings.

| Route | Metric | F3DEX | F3DEX3 | Change |
| --- | --- | ---: | ---: | ---: |
| Land, 200 frames | Median graphics-task latency | 49.78 ms | 14.44 ms | −71.0% |
| Land | 95th percentile graphics-task latency | 52.93 ms | 16.03 ms | −69.7% |
| Land | Median CPU frame preparation | 28.00 ms | 28.28 ms | +1.0% |
| Shoreline and swimming, 100 frames | Median graphics-task latency | 21.34 ms | 15.21 ms | −28.7% |
| Shoreline and swimming | 95th percentile graphics-task latency | 22.79 ms | 16.14 ms | −29.2% |
| Shoreline and swimming | Median CPU frame preparation | 26.29 ms | 26.43 ms | +0.5% |

Both versions delivered one game frame per three VI fields on both routes, about 19.94 FPS. Both shoreline runs started and finished at the same player coordinates and spent 72 sampled frames at or below water level. These measurements cover US Greece in ares.

The F3DEX builds still produced their pre-port ROM hashes for US and EU. This branch's baseline builds already differed from the original cartridge SHA-1 checksums.

## EU Greece demo on a PAL console

Measured on 2026-12-18 with a SummerCart64 ([sc64-hardware-profiling.md](../sc64-hardware-profiling.md)), using the built-in Greece demo (`-d -D SC64_TRACE_CPU_SPLIT -D SC64_TRACE_SIMULATION`, power-cycled before each run). The rows cover the 600 demo updates between the two `DEMO_WINDOW` markers. Values are medians unless noted. "Over budget" counts frames over 40.06 ms, two PAL fields. One run per build.

| Frame pacing | Metric | F3DEX | F3DEX3 | Change |
| --- | --- | ---: | ---: | ---: |
| Normal | Frame rate | 16.62 FPS | 16.62 FPS | 0% |
| Normal | RDP pipeline busy | 34.88 ms | 24.73 ms | −29% |
| Normal | RSP graphics time | 30.34 ms | 21.86 ms | −28% |
| Normal | CPU frame preparation | 31.70 ms | 33.48 ms | +5.6% |
| Normal | Frames with RDP over budget | 118 | 15 | |
| Normal | Frames with CPU over budget | 29 | 34 | |
| `TEST_OUTDOOR_UNCAPPED` | Frame rate | 22.80 FPS | 23.15 FPS | +1.5% |
| `TEST_OUTDOOR_UNCAPPED` | RDP pipeline busy, 95th percentile | 55.07 ms | 40.50 ms | −26% |
| `TEST_OUTDOOR_UNCAPPED` | CPU frame preparation | 32.08 ms | 35.60 ms | +11% |
| `TEST_OUTDOOR_UNCAPPED` | Frames with RDP over budget | 126 | 34 | |
| `TEST_OUTDOOR_UNCAPPED` | Frames with CPU over budget | 30 | 60 | |

The game caps outdoor play at three fields per frame, so the frame rate does not change. Without the cap, F3DEX3 removes most RDP overruns, but the CPU becomes the limit: terrain and scene preparation take longer, and the frame rate rises by only 1.5%. The captures are in `build.eu/sc64prof/eu-demo-f3dex*`.

## Reproducing the comparison

Build and save each ROM with its corresponding link map. F3DEX3 is now the only renderer, so build the F3DEX ROM from commit `88fcacf2f` or earlier with `-NonMatching`, and the F3DEX3 ROM from the current branch. From the repository in Linux or WSL, run the following with each pair of paths. Set `route` to `land` or `water` and use a distinct output prefix for each run.

```bash
rom=/path/to/rom.z64
map=/path/to/rom.map
out=/path/to/output-prefix
route=land
symbols=(gameplayMode D_80052A8C cpuFramePrepTime gfxTaskLatency D_80052ACA D_80052B34 waterLevel)
addresses=()
for symbol in "${symbols[@]}"; do
    addresses+=("$(awk -v sym="$symbol" '$2 == sym && NF == 2 { print $1; exit }' "$map")")
done
ARES_AL_SERIAL=1 tools/ares-cpu-profiler/prebuilt/ares-test \
    tools/ares-cpu-profiler/profile_f3dex3.js "$rom" "$out" "$route" "${addresses[@]}" \
    --timeout 180000
```

The script writes screenshots and a JSON file with the VI count and timing samples. Each row contains the VI number, game frame, CPU frame-preparation ticks, and graphics-task latency ticks. A value of `-1` means the timer value did not change since the previous VI. Divide timing ticks by 46,875 for milliseconds.
