# Outdoor performance experiments applied to quality-of-life

Each commit with code changes from `performance-enhancement-experiments` was ported onto `n64/quality-of-life` (`4aca1047c`) in branch order. Each was measured over one full run of the attract demo, from the start-screen demo path through to the end of the Greece demo level. Changes were applied cumulatively: each document's *before* is the previous **kept** state. A change was reverted when it made normal-gameplay CPU time worse by more than the ~0.3 ms layout noise floor, unless later experiment commits depended on it. Nothing was committed.

## Overall result (all kept changes)

| Normal gameplay frames | QoL | All kept changes | Change |
|---|---:|---:|---:|
| CPU frame preparation, median (ms) | 39.96 | 29.08 | -10.88 |
| CPU frame preparation, mean (ms) | 40.01 | 29.04 | -10.97 |
| CPU frame preparation, p95 (ms) | 49.76 | 34.83 | -14.93 |
| CPU frame preparation, max (ms) | 64.03 | 45.23 | -18.80 |
| Graphics task latency, median (ms) | 43.69 | 33.37 | -10.32 |
| Graphics task latency, mean (ms) | 43.94 | 33.94 | -9.99 |
| Graphics task latency, p95 (ms) | 53.49 | 37.69 | -15.80 |
| Graphics task latency, max (ms) | 67.86 | 54.86 | -13.00 |
| Demo length (video fields) | 4685 | 3759 | -926 |

Whole-demo figures (including the level-start cutscene) are in each document. Both builds simulated the same 1,833 game frames.

## Per-change results

Δ values are after − before for normal-gameplay frames, in ms (negative = faster). The file-name number is the whole-demo mean CPU change (positive = faster). For the two graphics-dispatch changes, the benefit shows in the graphics column, not the file name.

| Commit | Change | CPU mean Δ | CPU median Δ | Gfx mean Δ | Gfx p95 Δ | Status | Document |
|---|---|---:|---:|---:|---:|---|---|
| `5347ea75b` | Reuse terrain lighting and point-visibility results | -0.29 | +0.09 | -0.33 | -1.67 | kept | [0.83-terrain-lighting-and-point-visibility-reuse.md](0.83-terrain-lighting-and-point-visibility-reuse.md) |
| `2411b1ce5` | Load ground palettes only when visible and changed, batch trail vertices, share limb trig | -1.04 | -1.12 | -0.66 | +0.02 | kept | [0.95-ground-palette-trail-batching-and-limb-trig.md](0.95-ground-palette-trail-batching-and-limb-trig.md) |
| `7691821db` | Emit ground quads directly from the terrain vertex grid | -0.39 | -0.78 | -0.32 | -0.80 | kept | [0.53-ground-quads-direct-from-vertex-grid.md](0.53-ground-quads-direct-from-vertex-grid.md) |
| `dc51e8914` | Inline sine and cosine as a full-cycle table lookup (rejected) | +1.20 | +1.55 | +0.80 | +0.50 | rejected | [-1.23-inline-sine-cosine-table.md](-1.23-inline-sine-cosine-table.md) |
| `ad89221fe` | Cache terrain rectangle visibility while the camera and grid are unchanged | -1.62 | -1.75 | -1.51 | -0.61 | kept | [1.39-terrain-rectangle-visibility-cache.md](1.39-terrain-rectangle-visibility-cache.md) |
| `9bf745bff` | Inline the last audited audio helper stubs (rejected) | +0.73 | +1.07 | +0.55 | +0.15 | rejected | [-0.66-audio-stub-inlining.md](-0.66-audio-stub-inlining.md) |
| `fd5344860` | Skip idle envelope pulls and repeated audio buffer address translation | -0.17 | -0.27 | +0.01 | +0.14 | kept | [0.16-audio-envelope-and-address-translation.md](0.16-audio-envelope-and-address-translation.md) |
| `d21c4a875` | Clip scanner markers, group-skip the alien collision scan, use a constant reflection LookAt | -0.34 | -0.42 | -0.27 | +0.46 | kept | [0.28-scanner-clip-collision-groups-fixed-reflection.md](0.28-scanner-clip-collision-groups-fixed-reflection.md) |
| `d5da140b3` | Reuse terrain base colours during fades and simplify exact water sampling | -0.33 | +0.09 | -0.35 | -0.89 | kept | [0.49-terrain-colour-cache-and-water-sampling.md](0.49-terrain-colour-cache-and-water-sampling.md) |
| `367a2c97c` | Reuse prebuilt ground and road display commands | +0.24 | +0.31 | +0.22 | -0.06 | kept | [-0.13-prebuilt-ground-display-commands.md](-0.13-prebuilt-ground-display-commands.md) |
| `1247ba455` | Cache building cell lookups and inline projectile target eligibility | -0.10 | -0.43 | +0.17 | +0.48 | kept | [0.10-building-cell-cache-and-projectile-eligibility.md](0.10-building-cell-cache-and-projectile-eligibility.md) |
| `276f91979` | Shorten terrain height queries on flat triangles | +0.24 | +0.65 | -0.07 | -0.29 | kept | [-0.29-flat-triangle-terrain-height.md](-0.29-flat-triangle-terrain-height.md) |
| `c45dccade` | Avoid writing the same reverb delay samples twice | -0.80 | -1.28 | -0.33 | -0.49 | kept | [0.74-reverb-single-delay-store.md](0.74-reverb-single-delay-store.md) |
| `d536c0b26` | Classify moving terrain points with conservative camera planes | -0.98 | -1.08 | -0.42 | +1.65 | kept | [0.87-cone-plane-point-classification.md](0.87-cone-plane-point-classification.md) |
| `1f4bba03b` | Skip unoccupied tails of the alien table during outdoor updates | +0.57 | +0.51 | +0.44 | -0.37 | kept | [-0.53-alien-table-tail-skipping.md](-0.53-alien-table-tail-skipping.md) |
| `e48fdec3b` | Bound the vehicle-vs-alien collision scan to occupied slots | +0.09 | +0.17 | -0.11 | -0.52 | kept | [-0.15-bounded-vehicle-alien-collision-scan.md](-0.15-bounded-vehicle-alien-collision-scan.md) |
| `2a774186f` | Share terrain mesh edge blending and projection across each axis | -2.81 | -2.73 | -1.58 | +0.18 | kept | [2.67-terrain-mesh-per-axis-precompute.md](2.67-terrain-mesh-per-axis-precompute.md) |
| `f1471e930` | Build only terrain vertex rows that visible patches can read (rejected) | +1.63 | +1.65 | +1.14 | +0.07 | rejected | [-1.49-visible-terrain-vertex-rows.md](-1.49-visible-terrain-vertex-rows.md) |
| `a7ceb875c` | Reuse an ordered list of tree collision candidates within each update | +0.21 | +0.16 | +0.07 | -0.33 | kept | [-0.15-tree-collision-candidate-index.md](-0.15-tree-collision-candidate-index.md) |
| `1b8676bd0` | Pad outdoor objects to separate competing code in the instruction cache | -0.57 | -0.43 | -0.14 | +0.72 | kept | [0.55-outdoor-icache-padding.md](0.55-outdoor-icache-padding.md) |
| `65745883e` | Share water distance and wave calculations across grid axes | -0.72 | -0.60 | -1.05 | -0.96 | kept | [0.69-water-grid-per-axis-precompute.md](0.69-water-grid-per-axis-precompute.md) |
| `46f98b0d0` | Move the gameplay stack away from hot data-cache conflicts | -0.32 | -0.21 | -0.59 | -0.30 | kept | [0.30-gameplay-stack-dcache-offset.md](0.30-gameplay-stack-dcache-offset.md) |
| `55ba69e2d` | Pack axis-aligned object transforms directly in RSP matrix format | +0.11 | +0.03 | +0.07 | +0.20 | kept | [-0.13-quarter-turn-matrix-fast-path.md](-0.13-quarter-turn-matrix-fast-path.md) |
| `33d484846` | Track the populated alien table across updates and avoid dirtying every alien each frame | -0.33 | -0.33 | -0.38 | -0.17 | kept | [0.30-persistent-alien-scan-limit-and-hitflash-clear.md](0.30-persistent-alien-scan-limit-and-hitflash-clear.md) |
| `e66fbe292` | Accumulate voice resampler phase in exact Q15 units | -0.23 | -0.13 | -0.22 | +0.00 | kept | [0.20-resampler-q15-phase.md](0.20-resampler-q15-phase.md) |
| `9db621338` | Prebuild recurring render state and simplify shield-wall height samples | +0.06 | +0.03 | -0.00 | -0.05 | kept | [-0.05-static-render-state-lists-and-shield-samples.md](-0.05-static-render-state-lists-and-shield-samples.md) |
| `e320da29a` | Skip dormant auxiliary audio voices until a control or start arrives | -0.14 | -0.17 | -0.42 | -0.60 | kept | [0.15-dormant-aux-voices.md](0.15-dormant-aux-voices.md) |
| `9d8d44d5e` | Share terrain rectangle corner tests in cardinal views | -0.52 | -0.47 | -0.29 | +0.13 | kept | [0.48-cardinal-view-rectangle-corners.md](0.48-cardinal-view-rectangle-corners.md) |
| `b87aed957` | Allocate terrain vertex cache lines without fetching, skip idle vehicle volumes, trim ADPCM setup | -0.40 | -0.33 | -0.29 | -0.58 | kept | [0.36-vertex-cacheline-allocate-and-idle-vehicle-volumes.md](0.36-vertex-cacheline-allocate-and-idle-vehicle-volumes.md) |
| `1b9712579` | Skip vehicle surface-effect checks when no reachable surface can do damage | -0.35 | -0.36 | -0.26 | -0.61 | kept | [0.28-skip-harmless-vehicle-surface-checks.md](0.28-skip-harmless-vehicle-surface-checks.md) |
| `2b2e02570` | Reuse unchanged ground patch display lists per graphics task (rejected) | +1.33 | +1.26 | +1.14 | +1.18 | rejected | [-1.16-cached-ground-patch-display-lists.md](-1.16-cached-ground-patch-display-lists.md) |
| `f309fe9fc` | Precompute default terrain lighting and simplify Greece water-effect vertices (rejected) | +1.00 | +1.04 | +1.17 | +1.46 | rejected | [-0.86-default-terrain-light-table-and-water-effect-vertices.md](-0.86-default-terrain-light-table-and-water-effect-vertices.md) |
| `2a43adbbd` | Pad core and libultra objects to reduce instruction-cache conflicts (not kept) | +0.12 | +0.17 | +0.11 | +0.43 | rejected | [-0.14-core-icache-padding.md](-0.14-core-icache-padding.md) |
| `935f926a6` | Start ready outdoor graphics tasks before the next retrace | -0.03 | +0.02 | -0.20 | -0.54 | kept | [-0.06-immediate-graphics-task-dispatch.md](-0.06-immediate-graphics-task-dispatch.md) |
| `087cb6397` | Limit the radar harvester search to occupied alien slots | -0.08 | -0.10 | +0.00 | -0.11 | kept | [0.07-radar-harvester-search-bound.md](0.07-radar-harvester-search-bound.md) |
| `30ce1841e` | Dispatch consecutive outdoor graphics tasks immediately and in submission order | +0.07 | +0.04 | -1.18 | -9.83 | kept | [-0.02-chained-immediate-graphics-dispatch.md](-0.02-chained-immediate-graphics-dispatch.md) |
| `8f9cb9c8e` | Reduce repeated building visibility and ambient sound checks (rejected) | +0.50 | +0.50 | +0.08 | +0.62 | rejected | [-0.42-building-ambience-and-visibility-order.md](-0.42-building-ambience-and-visibility-order.md) |
| `56800c345` | Remove unreferenced routines | – | – | – | – | not ported | [na-remove-unreferenced-routines-not-ported.md](na-remove-unreferenced-routines-not-ported.md) |

Commits that only changed `docs/outside-frame-time.md` have no document here: `9e87268af`, `3cb1b3868`, `3f41bd36d`, `961b02f20`, `5c422c729`, `e02e9b781`, `46c76f3d7`, `4afca6a67`, `20e4aae33`.

## Working-tree state

- All kept changes are uncommitted edits on `n64/quality-of-life`. The tree also has the temporary boot-to-demo edit in `src/overlay_gameplay/frontend/40720.c`, marked `PERF-MEASURE`, which should **not** be committed.
- New untracked files: `src/overlay_gameplay/outside/terrain_vertex_lines.s` (used by `b87aed957`) and `src/overlay_gameplay/outside/trig.h`. `trig.h` is left over from the rejected `dc51e8914`, nothing includes it, and it can be deleted.
- `bh.ld` (generated, gitignored) has the `1b8676bd0` padding lines (`/* PERF 1b8676bd0 */`). They are lost if the linker script is regenerated.
- `build/perf-shots/` holds a few comparison screenshots and can be deleted.

## Measurement

`measurement/` has the demo script, the stats script, a run wrapper and a small patch to `ares-hailtododongo`'s headless `ares-test` runner. The patch adds `ares.read8/16/32` (reads through the emulated data cache) and an `ARES_AL_SERIAL` switch for single-threaded Angrylion, which ran about 6× faster than the threaded default in a 4-core VM. Runs are deterministic: the same ROM gives identical samples. The demo itself isn't bit-identical between builds, because QoL's variable frame cap changes how many video fields each frame spans, and actor animation drifts later in the demo. See each document's Method section.

## Follow-up: Kaze's findings

[kaze-findings/](kaze-findings/README.md) applies the build, layout, maths and frame-pacing advice from Kaze Emanuar's N64 optimisation findings to outdoor gameplay, using the same demo measurement. Two build-flag changes and a switch from double to single precision in game code were kept (normal-gameplay CPU mean -2.4 ms in total, about 0.7 ms of it attributable to changed code, the rest instruction-cache layout). Link-order grouping and a polynomial sine were rejected, and the RDP findings can't be measured in ares.
