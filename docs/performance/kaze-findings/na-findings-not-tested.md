# Kaze findings not tested on outdoor gameplay

Source: [kaze_findings.md](https://github.com/zoncabe/kaze-optimization-findings/blob/main/kaze_findings.md). These findings either don't apply to Body Harvest's outdoor mode, were already true of it, or can't be measured with the ares harness. Profiler figures are from the kept build over the profile window described in the Method section of the other documents (demo game frames 900-1600).

## Already true, or no Body Harvest equivalent

| Finding | Body Harvest |
|---|---|
| Drop `-g` from release builds | Nothing is built with `-g`. The nearest equivalent, libultra's `-O1` files, was tested: [0.23-libultra-os-routines-at-o2.md](0.23-libultra-os-routines-at-o2.md). |
| `-Os` over `-O2` | IDO 5.3 has no `-Os`; loop unrolling was tested instead: [0.47-no-ido-loop-unrolling.md](0.47-no-ido-loop-unrolling.md). |
| Outline rather than inline | IDO `-O2` does not inline across functions. The earlier series' rejected inlining experiments (`dc51e8914` sine/cosine table, `9bf745bff` audio stubs) already point the same way. |
| Skip the fast inverse square root | Already the case: `sqrtf` is the hardware `sqrt.s` (458 calls, 201 µs per frame). |
| 4×3 instead of 4×4 matrices | Object matrices are built directly in the RSP's fixed-point `Mtx` format from angles (`func_800039D0_45D0`, 49 calls, 522 µs per frame). No float 4×4 multiply chain to shorten. |
| Matrix → Euler → matrix round trip; quaternions | No such round trip in the outdoor hot path; this is about the demo64 entity code. |
| Don't cache model matrices | Matches the earlier series: caching ground patch display lists (`2b2e02570`) was rejected. |
| Expansion Pak RAM banking | Body Harvest targets 4 MB. |
| Skip the colour clear when a skybox covers the screen | The outdoor colour clear (`53F0.c`, a fill-mode rectangle in the fog colour) *is* the sky; nothing else covers it. The Z-buffer clear is needed. Fill mode writes four 16-bit pixels per RDP clock, so one 320×240 clear costs about 0.3 ms of RDP time at best, far less than the ~5 ms figure for a full-screen 1-cycle fill. |

## Can't be measured here (RDP fill rate)

ares doesn't model RDP rasterisation time, so these would show only as fewer or different RDP commands, not as time saved. They need real hardware, or an emulator that models RDP timing, to evaluate:

- Anti-aliasing off (reported as about +20-30%) and dithering off (about +15%). Outdoor rendering uses AA render modes throughout (`G_RM_AA_ZB_OPA_SURF` and its relatives), and dither is set per draw (`G_CD_MAGICSQ`, `G_CD_BAYER`, `G_CD_NOISE`). Turning them off would mean changing many render-mode settings, many of them in `GLOBAL_ASM` display-list builders.
- VI blur: purely visual. Boot sets `OS_VI_GAMMA_OFF` and `OS_VI_DITHER_FILTER_ON` (`FD80.c`); QoL's `d8d0f6b18` already changed the resolution to avoid blur.
- Front-to-back depth-bin sorting, batching by material (texture loads), the 2-cycle combiner with detail textures, copy mode for the HUD, and "fog is not an optimisation". Outdoor rendering uses fog throughout; the no-fog ROMs in the repo root would be the starting point for that comparison on hardware.
- No aggressive culling. In ares, culling only shows its CPU cost, never the fill time it saves, so a test would be biased towards removing it.

## Not worth implementing at the measured cost

| Finding | Measured cost of what it would replace |
|---|---|
| Count-register RNG (17× faster) or mantissa float random (6×) | The game's LCG (`func_800038E0_44E0`) runs 29.7 times per frame for 18 µs in total, so at most 0.02 ms could be saved. A non-deterministic RNG would also break the seeded attract demo that this harness relies on. |
| Branchless `abs()` | Not tried. Of the 78 outdoor functions above 50 µs per frame, 4 use `ABS`/`ABSF` (1-5 times each, e.g. `DrawVtxBufferWater`, `func_80126268_135218`). The bit trick only applies to the integer form, and IDO's branch version costs a few cycles per use, so the possible saving is very small. |
| Combined `sincos` | `sins`/`coss` together cost about 0.8 ms per frame over ~1,670 calls. A combined call saves one call and one quadrant decode per sine/cosine pair, but needs changes at many of the ~540 call sites in outdoor C. The polynomial half of the trig finding was tested and rejected ([-0.33-polynomial-sine.md](-0.33-polynomial-sine.md)). |
| Tie physics constants to `dt` | Gameplay logic, outside the scope of this series. The frame-pacing test ([-0.35-locked-20fps-outdoor-frame-pacing.md](-0.35-locked-20fps-outdoor-frame-pacing.md)) explains why it matters with QoL's variable frame cap. |

## Found while profiling (not a Kaze finding)

The arctangent behind `Atan2s` (`func_80003740_4340`) was the most expensive core routine in outdoor gameplay (855 calls, 1.33 ms per frame), partly because of double-precision constants. That led to a follow-up on doubles in general: [0.61-single-precision-arctangent.md](0.61-single-precision-arctangent.md), [0.86-single-precision-game-code.md](0.86-single-precision-game-code.md) and [-1.13-single-precision-libultra-and-text.md](-1.13-single-precision-libultra-and-text.md).
