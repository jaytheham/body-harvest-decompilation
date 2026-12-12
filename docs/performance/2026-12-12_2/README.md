# Body Harvest 2× terrain performance with 20 aliens

[Trial timings, function costs, and build fingerprints](results.md)

## Fastest build

Sharing the point-cull setup across an extended terrain rectangle and caching the ADPCM book address lowered mean CPU frame preparation from **64.210 ms to 62.770 ms** (2.24%) and raised frame rate from **15.210 to 15.472 FPS** (1.72%). CPU p95 fell from 68.428 ms to 66.944 ms. [Tested patch](patches/point-and-adpcm.patch)

The 240-update confirmation lowered mean CPU preparation from **63.717 ms to 62.392 ms** (2.08%) and raised frame rate from **15.242 to 15.506 FPS** (1.73%). CPU p95 fell from 70.340 ms to 68.621 ms.

The point setup was the largest isolated gain at **1.126 ms per update**. Rectangle plane extrema and the ADPCM cache saved 0.453 ms and 0.329 ms in isolation. Adding plane extrema to the two-change build produced 63.432 ms mean CPU preparation and 15.307 FPS. The two ground trials increased mean CPU preparation by 0.410 ms and 1.959 ms. The controller request became cheaper, with an unchanged measured frame rate at 15.210 FPS.

The baseline and fastest build show the same terrain and encounter at the screenshot checkpoints. Animation and effects can vary with pacing. Audio timing comes from the profiler and graphics timing comes from the scheduler. The trials did not compare audio output samples or use physical N64 hardware.

## Benchmark

The US baseline was built from `n64/quality-of-life` at `3f8fcb005baf7` using `tools/make.ps1 -NonMatching`. It includes the nine earlier extended terrain optimizations. Each isolated candidate starts from that revision and the same [benchmark fixture](scenario.patch). The harness checks every file-backed ELF load segment against the paired ROM, allowing for the generated header CRC.

Headless ares enters Greece on Easy. Controller two C-Up enables player invincibility before spawning, sets the Terrain Distance 2× display option through the game's display settings, and places additional aliens near the player to bring the live population to 20. The fixture protects those aliens from death and despawn. After 40 game updates of warmup, the runner measures 120 more updates and checks 8 MiB of RDRAM, normal gameplay, the option bit, the effective multiplier, invincibility, and the live population at every NTSC video field. The script turns for the first 60 updates and leaves the stick neutral for the next 60.

All trials had exactly 20 living aliens throughout. The game's active-object list typically held 17–18 of those aliens, and 11–15 were in view. The repeat used the identical baseline ROM and reproduced its timer samples, CPU profile totals, and screenshots. Independent ROMs can move functions in cache and shift timing-dependent effects even at the same game update. The comparisons describe this Greece workload in ares. Graphics task latency includes scheduling and gives no hardware RDP fill-rate measurement.

Mean and p95 CPU preparation and graphics task latency use the game's timer values. FPS comes from completed game updates divided by elapsed video fields at 59.826 Hz. The profiler's function costs use completed framebuffer swaps. Timer sample counts can differ by one at the edges of the window. Profiles, runner logs, paired binaries, and three screenshots per run are under `build/terrain-2x-perf/2026-12-12_2/`.

## Ten baseline hotspots

The ranking uses exclusive time. The scheduler yield bucket accounted for 9.763 ms per swap and includes idle time. SI work stays in the ranking, since controller transactions are an actionable part of the interrupt workload. The compiler-local envelope subframe helper at `0x80024524` was identified in the linked disassembly.

| Rank | Path | Exclusive ms/swap | Candidate patches |
|---:|---|---:|---|
| 1 | Terrain cone point test | 2.316 | [Point cache](patches/terrain-point-cache.patch), [shared point setup](patches/terrain-point-setup.patch) |
| 2 | Ground command generation | 2.216 | [TMEM reuse](patches/ground-tmem-reuse.patch), [local display-list cursor](patches/ground-local-cursor.patch) |
| 3 | SI interrupt and controller read path | 1.577 | [Controller buffer writes](patches/si-controller-read.patch) |
| 4 | ADPCM command generation | 1.539 | [Cache ADPCM book address](patches/adpcm-book.patch) |
| 5 | Audio DMA cache lookup | 1.296 | [DMA cache hit path](patches/audio-dma-hit.patch) |
| 6 | Audio envelope subframe commands | 1.285 | [Pass envelope offset by value](patches/envelope-offset.patch) |
| 7 | Terrain rectangle culling | 1.204 | [Plane extrema](patches/terrain-rectangle-planes.patch) |
| 8 | Voice resampling | 1.193 | [Combine Q15 guards](patches/resample-guard.patch) |
| 9 | Terrain height interpolation | 1.141 | [Reuse shared corners](patches/height-shared-corners.patch) |
| 10 | Integer sine lookup | 1.084 | [Branchless quadrants](patches/sine-quadrants.patch) |

## Host verification

- The sine rewrite matched the original table at all 65,536 input angles.
- The shared-corner height formula matched the original at all 65,536 sub-tile positions on 32 generated tiles, for 2,097,152 equal results.
- The Q15 operand guard was checked against single-precision arithmetic for 100,000 in-range combinations.
- The rectangle extrema agreed with the point-plane inequalities whenever the early decision applied across 200,000 generated 256- and 1024-unit rectangles. The ROM falls back to the original decisions near the cone boundary and for unsupported or wrapped rectangles.

## Reproduce

Run from the repository root in PowerShell 7, with Windows Python and `pyelftools`, the native IDO toolchain, and Ubuntu on WSL. The runner uses the repo's prebuilt ares-test.

```powershell
$docs = 'docs/performance/2026-12-12_2'
$out = 'build/terrain-2x-perf/2026-12-12_2'
git apply -- "$docs/scenario.patch"
try {
    python "$docs/measure.py" baseline
    foreach ($ext in 'z64', 'elf', 'map') {
        Copy-Item "$out/baseline.$ext" "$out/baseline-repeat.$ext"
    }
    python "$docs/measure.py" --reuse-rom baseline-repeat
    python "$docs/measure.py" terrain-point-cache terrain-point-setup ground-tmem-reuse ground-local-cursor `
        si-controller-read adpcm-book audio-dma-hit envelope-offset terrain-rectangle-planes `
        resample-guard height-shared-corners sine-quadrants point-and-adpcm combined
    foreach ($name in 'baseline', 'terrain-point-setup', 'point-and-adpcm') {
        foreach ($ext in 'z64', 'elf', 'map') {
            Copy-Item "$out/$name.$ext" "$out/$name-long.$ext"
        }
    }
    python "$docs/measure.py" --reuse-rom --frames 240 baseline-long terrain-point-setup-long point-and-adpcm-long
    python "$docs/summarize.py" | Set-Content -Encoding utf8 "$docs/results.md"
} finally {
    git apply -R -- "$docs/scenario.patch"
}
```

To reproduce one candidate, pass its patch filename stem to `measure.py`. The harness applies the candidate while building, saves the ROM, ELF and map, and reverses the candidate before building the next one. The benchmark fixture is temporary. The trial patches can be applied separately to the source revision above.
