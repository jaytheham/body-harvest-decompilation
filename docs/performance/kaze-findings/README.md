# Kaze's N64 optimisation findings applied to outdoor gameplay

[kaze_findings.md](https://github.com/zoncabe/kaze-optimization-findings/blob/main/kaze_findings.md) collects Kaze Emanuar's N64 optimisation advice, written up as a to-do list for a libdragon/tiny3d project. The findings that could apply to Body Harvest's outdoor gameplay (the `overlay_gameplay/outside` mode the attract demo plays) were implemented on `n64/quality-of-life` (`996ccd793`) and measured with the attract-demo method of the [earlier series](../README.md). Changes were applied cumulatively: each document's *before* is the previous **kept** state. A change was kept if it did not make normal-gameplay CPU time worse by more than the ~0.3 ms layout noise floor and had no other cost. Nothing was committed.

The earlier series' kept changes are not in this tree (it was clean at `996ccd793`), so the baseline here is plain QoL. The figures are comparable with that series' *QoL* column (40.0 ms normal-gameplay CPU mean in both).

## Overall result (all kept changes)

| Normal gameplay frames | QoL | All kept changes | Change |
|---|---:|---:|---:|
| CPU frame preparation, median (ms) | 39.86 | 37.32 | -2.55 |
| CPU frame preparation, mean (ms) | 40.04 | 37.67 | -2.37 |
| CPU frame preparation, p95 (ms) | 50.14 | 46.84 | -3.30 |
| CPU frame preparation, max (ms) | 65.30 | 62.06 | -3.24 |
| Graphics task latency, median (ms) | 43.50 | 41.32 | -2.18 |
| Graphics task latency, mean (ms) | 43.79 | 42.18 | -1.61 |
| Graphics task latency, p95 (ms) | 53.21 | 51.26 | -1.95 |
| Graphics task latency, max (ms) | 66.08 | 66.41 | +0.33 |
| Demo length (video fields) | 4673 | 4493 | -180 |

Both builds simulated the same 1,833 game frames. About 0.7 ms of the gain is attributable in the profiler to code that actually changed: libultra at `-O2` (~0.3 ms), the single-precision arctangent (0.16 ms) and single precision in game code (0.27 ms). The rest is instruction-cache layout and may not survive unrelated changes (see [0.47-no-ido-loop-unrolling.md](0.47-no-ido-loop-unrolling.md)).

**Main takeaway:** Kaze's build and layout advice assumes a hot path that fits, or nearly fits, in the 16 KB instruction cache. Body Harvest's outdoor frame runs about 280 KB of functions that each cost more than 15 µs per frame, so his biggest wins don't carry over. Grouping hot code made things worse, and grouping the audio chain did nothing. The trig finding (polynomial over table) measured slower on IDO-compiled code. The follow-up on double precision found no game code that needs doubles; they come from unsuffixed constants like `0.5`, and switching to single precision was the largest real saving in the series. His RDP findings (AA, dither, overdraw, fog, copy-mode HUD) could matter, but ares doesn't time the RDP, so they need hardware to evaluate.

## Per-change results

Δ values are after − before for normal-gameplay frames, in ms (negative = faster). The file-name number is the whole-demo mean CPU change (positive = faster).

| Kaze finding | Change | CPU mean Δ | CPU median Δ | Gfx mean Δ | Gfx p95 Δ | Status | Document |
|---|---|---:|---:|---:|---:|---|---|
| Drop `-g` / unoptimised code | Build libultra's `-O1` OS routines at `-O2` | -0.30 | +0.03 | -0.09 | -0.47 | kept | [0.23-libultra-os-routines-at-o2.md](0.23-libultra-os-routines-at-o2.md) |
| `-Os` over `-O2`; no loop unrolling | `-Wo,-loopunroll,0` for all game C | -0.70 | -1.33 | -0.50 | +0.98 | kept | [0.47-no-ido-loop-unrolling.md](0.47-no-ido-loop-unrolling.md) |
| Cache blocking via link order | Link the audio pull chain as one 12.7 KB block | -0.02 | +0.07 | +0.11 | -0.43 | not kept (no effect) | [0.05-contiguous-audio-pull-chain.md](0.05-contiguous-audio-pull-chain.md) |
| Cache blocking via link order | Link the eight hottest outdoor files together | +1.42 | +1.75 | +0.90 | +0.30 | rejected | [-1.18-hot-outdoor-files-first.md](-1.18-hot-outdoor-files-first.md) |
| Polynomials beat lookup tables | Exact polynomial `sins`/`coss` | +0.26 | +0.68 | +0.25 | -0.26 | rejected | [-0.33-polynomial-sine.md](-0.33-polynomial-sine.md) |
| Clamp to a divisor of 60 | Lock outdoor gameplay to 20 fps | +0.38 | +1.39 | +7.21 | +1.06 | not kept (trade-off) | [-0.35-locked-20fps-outdoor-frame-pacing.md](-0.35-locked-20fps-outdoor-frame-pacing.md) |
| *(follow-up)* Doubles are costly | Single-precision arctangent (`func_80003740_4340`), bit-identical | -0.83 | -0.99 | -0.41 | -0.20 | kept | [0.61-single-precision-arctangent.md](0.61-single-precision-arctangent.md) |
| *(follow-up)* Doubles are costly | Single precision in all game C (2,120 literals, 912 casts, 145 declarations) | -0.54 | -0.26 | -0.61 | -2.25 | kept | [0.86-single-precision-game-code.md](0.86-single-precision-game-code.md) |
| *(follow-up)* Doubles are costly | Single precision in libultra audio/gu and the HUD text renderer | +1.20 | +1.62 | +1.02 | +0.92 | rejected (layout) | [-1.13-single-precision-libultra-and-text.md](-1.13-single-precision-libultra-and-text.md) |
| Everything else | Not applicable, already true, not measurable in ares, or too small | – | – | – | – | not tested | [na-findings-not-tested.md](na-findings-not-tested.md) |

The 20 fps lock is about smoothness, not speed: frames spanning 3 fields went from 48% to 87%, at 19.8 instead of 23.5 fps on average. See its document.

## Working-tree state

- Nothing in the source tree was changed. The kept changes are patches (`git apply <patch>`):
  - [kept-changes.patch](kept-changes.patch): libultra at `-O2` and no loop unrolling, for both build paths. `src/libultra/sources.json` plus the regenerated `compiler_flags.mk` (checked against `tools/generate_libultra_flags.py`), the `LOOP_UNROLL` overrides in the `Makefile`, and the same flag in `tools/native_build.py`. The measurements used the Makefile build; the `native_build.py` part was not built.
  - [single-precision-game-code.patch](single-precision-game-code.patch): single precision in 59 game C files and `include/structs.h`, including the arctangent. It is large, so [measurement/to_single.py](measurement/to_single.py) is included to regenerate it on a newer tree (run it on `src/core`, `src/overlay_gameplay` and `src/overlay_level` `.c`/`.h` files except `core/AD60.c`, then change the three `f64 value;` fields in `include/structs.h` to `f32`).
  - [single-precision-arctangent.patch](single-precision-arctangent.patch): just the arctangent, if you don't want the rest.
- The rejected changes are shown in their documents.
- `build/perf-shots/kaze/` has side-by-side screenshots (baseline vs the build flags, and before vs after single precision) and can be deleted.

## Measurement

Same demo script, stats script and noise floor as the [earlier series](../README.md#measurement), run with the prebuilt `tools/ares-cpu-profiler/prebuilt/ares-test` (which already has `ares.read8/16/32` and `ARES_AL_SERIAL`). Builds used the repo Makefile in the Linux device shell (binutils `mips-linux-gnu` 2.38 from Ubuntu's packages). One whole-demo run takes about 85 s there. Repeat runs of the same ROM gave identical rows. New here:

- [measurement/profile_demo.js](measurement/profile_demo.js): an ares CPU-profiler scenario over a fixed span of the attract demo (game frames 900-1600 by default), so per-function times and cache fills can be compared between builds. Use it with `tools/ares-cpu-profiler/analyze_profile.py` as `run.sh` does, passing `showDemoText`, `gameplayMode` and `D_80052A8C` addresses from the map.
- [measurement/frame_pacing.py](measurement/frame_pacing.py): video fields per game frame from a `demo.js` output file.
- [measurement/to_single.py](measurement/to_single.py): the double-to-single source conversion.
