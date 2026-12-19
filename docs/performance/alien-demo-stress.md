# Alien-heavy Greece demo on a PAL N64

A round of alien performance work, measured on real hardware with the attract demo and a multiplied alien wave.

## Setup

- `DEMO_ALIEN_STRESS=n` (`src/overlay_gameplay/outside/trigger.c`) spawns every ordinary demo wave `n` times, in rings 0x300 units around the original. `n = 1` adds nothing and serves as the control.
- The demo's first wave lands around normal-gameplay update 620, so the stress window is updates 651-1251 instead of 31-631. In the (uncommitted) `src/core/sc64_profile.h`, the `DEMO_WINDOW` markers use `SC64_DEMO_WINDOW_START`, which is 651 when `DEMO_ALIEN_STRESS` is defined and 31 otherwise.
- With `n = 8`, 30-48 aliens are alive in the window and 20-30 are in the active list (mostly types 2, 3 and 4, plus a harvester per wave copy).
- Builds: `SC64_PROFILE BOOT_TO_DEMO SC64_TRACE_CPU_SPLIT SC64_TRACE_SIMULATION DEMO_ALIEN_STRESS=8`, EU, power-cycled for every run. Repeat runs of one ROM agreed within 0.02 ms.

## Where the time goes (n = 8 against n = 1, same window)

| per frame | n = 1 | n = 8 |
|---|---:|---:|
| Frame period | 60.1 ms (3-field cap) | 66.9 ms |
| CPU frame preparation | 30.1 ms | 53.8 ms |
| RSP graphics | 30.6 ms | 44.8 ms |
| RSP audio | 8.8 ms | 16.0 ms |
| RDP pipeline busy | 34.2 ms | 57.3 ms |

Both columns are from the tree before the committed changes below.

**With many aliens the frame rate is bound by the graphics pipeline, not the CPU,** so CPU savings barely move the frame rate in this scene. The RSP graphics time is mostly the RSP waiting for the RDP: a diagnostic build that scissored the 3D scene to 8×8 pixels (identical RSP work, almost no RDP pixels) measured:

| per frame | normal | 8×8 scissor |
|---|---:|---:|
| RSP graphics | 44.7 ms | 18.5 ms |
| RDP pipeline busy | 56.8 ms | 19.7 ms |
| CPU frame preparation | 51.8 ms | 46.0 ms |
| Frame period | 66.2 ms | 60.1 ms (cap) |

So the RSP's own graphics work is about 18.5 ms, the RDP (fill rate and memory) is the limit, and the RDP's memory traffic also slows the CPU by about 6 ms. A display-list walk in ares found only about 900 vertices and 950 triangles per frame for all the aliens, so their RSP geometry cost is small. RSP audio (14-16 ms) is the largest RSP-only cost.

Trial builds that removed one cost each (not committed), against a build with the obstacle-span and knee changes:

| Removed | CPU | RSP gfx | RSP audio | RDP pipe | Period |
|---|---:|---:|---:|---:|---:|
| Nothing | 51.8 | 44.7 | 15.9 | 56.8 | 66.2 |
| Alien shadows | −1.0 | −0.5 | — | −0.9 | −0.4 |
| Alien models (except humans and type 2) | −2.3 | −4.3 | — | −6.2 | −3.2 |
| Positional alien sounds (`func_80137468_146418`) | −3.9 | — | −6.3 | — | −3.3 |
| Effects (`DrawNonZBufferedEffects`, `DisplayFXUnderWater`, `DisplayFXOnWater`) | −5.2 | −4.4 | — | −5.9 | −5.3 |

The alien sounds are the largest single alien cost: every scout plays its buzz (0x151) every frame and re-sends pitch (from its height), volume and pan, and up to 16 voices play at once at audible volumes (about 20,000-30,000). Removing them saves 6.3 ms of RSP audio and 3.9 ms of CPU.

CPU breakdown of the alien update (`func_8007AAEC_89A9C`, 13.0 ms): active-alien update `func_8007D690_8C640` 5.9 ms (type behaviour callbacks 3.5 ms, of which scout sound updates 1.25 ms), `func_8007FDD8_8ED88` 5.8 ms (4.9 ms of it the collision loop), `ProcessAliens` 1.0 ms. Across all callers, obstacle probes (`func_800831A4_92154`) took 2.7 ms and scenery checks (`func_800836D0_92680`) 0.8 ms. The walker update was 2.9 ms, about 1.1 ms of it the knee IK in double precision.

## Committed

| Commit | Change | Stress CPU mean |
|---|---|---:|
| `62aef6903` | Work out an alien's own vertical span once per obstacle test | 53.79 → 53.41 ms |
| `eb5bbd992` | Place walker knees with the sine table in single precision | 53.41 → 51.78 ms |
| `9607c538c` | Restore the tuned outdoor code layout after those changes | 52.01 ms |
| `ace581ac0` | Let only the three nearest sources play each looping alien sound | 51.04 ms |

The sound limit cut RSP audio from 15.91 to 13.89 ms per frame and the frame period from 66.48 to 65.30 ms (15.04 → 15.31 fps). Its code and state sit in the outdoor overlay's existing alignment gaps, so nothing else moved; the normal window measured 27.11 ms. A first version that limited every tracked positional sound, not only aliens', hung the demo's opening cutscene, so other objects' sounds are passed through unchanged.

The first two moved later outdoor code in the instruction cache and the outdoor BSS in the data cache. The normal demo window (updates 31-631) measured 27.48 ms against 27.17 ms, with only terrain and scene drawing slower. Never-called nop blocks and a rodata pad put every later function and the BSS back where `9e14364ee` tuned them: the normal window then measured 27.10 ms.

## Tried and not kept

Each was measured against the build before it, in the stress window.

- Integer anchor arithmetic and shared trig in `func_800F2980_101930` (exact): alien stage −0.15 ms, whole frame −0.04 ms.
- Skipping the scenery height lookup until an object is in range in `func_800836D0_92680` (exact), together with the above: no change.
- Memoising listener terms in the sound pan calculation: not built; the pan and distance calculations measured only 0.36 ms in total.
- Drawing aliens in one-cycle mode when they are nearer than where fog starts (no visible change; their display lists were copied each frame with one-cycle combine modes). In the stress window 7-15 aliens a frame qualified, almost all of those drawn, but the RDP pipeline time did not fall (55.3 → 55.7 ms), the frame period rose from 65.3 to 65.9 ms and CPU time rose 1.4 ms. Alien drawing is limited by RDRAM traffic (Z and colour reads and writes) and triangle setup, not by two-cycle fill rate.
- Frustum culling aliens on the CPU or with F3DEX3's `G_CULLDL`: in ares, with a conservative bounding sphere, only 1 of 74 aliens that passed the existing camera-cone test was wholly off screen, so it was not built.

## Suggested next steps

- RDP fill is the limit with many aliens. Alien models (about 6 ms of RDP time per frame), effects such as explosions and fires (about 6 ms) and alien shadows (about 1 ms) are the alien-related costs. Exact savings there are small, and one-cycle rendering did not help. Smaller or fewer effect sprites under load, or lower-detail distant aliens, would need visual decisions.
- Re-run `tools/icache-layout` with traces of both windows. An unrelated instrumentation build happened to measure 49.0 ms in the stress window, so layout alone can move it by more than 2 ms.
