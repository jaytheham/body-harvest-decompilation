# Trial results

The baseline repeat matched the timer samples, profiler totals and all three screenshots byte for byte.

| Trial | CPU mean (ms) | CPU Δ (ms) | CPU p95 (ms) | Graphics mean (ms) | Graphics p95 (ms) | FPS | VI fields |
|---|---:|---:|---:|---:|---:|---:|---:|
| baseline | 64.210 | +0.000 | 68.428 | 66.304 | 73.446 | 15.210 | 472 |
| [point-and-adpcm](patches/point-and-adpcm.patch) | 62.770 | -1.440 | 66.944 | 65.159 | 73.400 | 15.472 | 464 |
| [terrain-point-setup](patches/terrain-point-setup.patch) | 63.084 | -1.126 | 68.006 | 65.755 | 77.456 | 15.373 | 467 |
| [combined](patches/combined.patch) | 63.432 | -0.778 | 68.238 | 65.880 | 72.991 | 15.307 | 469 |
| [terrain-rectangle-planes](patches/terrain-rectangle-planes.patch) | 63.757 | -0.453 | 68.078 | 65.888 | 73.524 | 15.275 | 470 |
| [adpcm-book](patches/adpcm-book.patch) | 63.881 | -0.329 | 68.269 | 66.296 | 74.052 | 15.242 | 471 |
| [sine-quadrants](patches/sine-quadrants.patch) | 64.056 | -0.154 | 68.452 | 66.323 | 73.679 | 15.210 | 472 |
| [si-controller-read](patches/si-controller-read.patch) | 64.098 | -0.112 | 69.086 | 66.343 | 73.862 | 15.210 | 472 |
| [audio-dma-hit](patches/audio-dma-hit.patch) | 64.145 | -0.065 | 68.232 | 66.330 | 73.669 | 15.210 | 472 |
| [resample-guard](patches/resample-guard.patch) | 64.230 | +0.021 | 68.283 | 66.294 | 73.080 | 15.210 | 472 |
| [envelope-offset](patches/envelope-offset.patch) | 64.283 | +0.073 | 68.580 | 66.436 | 74.620 | 15.146 | 474 |
| [ground-local-cursor](patches/ground-local-cursor.patch) | 64.620 | +0.410 | 68.391 | 66.613 | 74.534 | 15.146 | 474 |
| [height-shared-corners](patches/height-shared-corners.patch) | 64.809 | +0.599 | 68.886 | 66.729 | 72.895 | 15.114 | 475 |
| [ground-tmem-reuse](patches/ground-tmem-reuse.patch) | 66.169 | +1.959 | 72.026 | 68.042 | 76.756 | 14.802 | 485 |
| [terrain-point-cache](patches/terrain-point-cache.patch) | 66.371 | +2.161 | 71.685 | 68.632 | 78.329 | 14.711 | 488 |
| baseline-repeat | 64.210 | +0.000 | 68.428 | 66.304 | 73.446 | 15.210 | 472 |

## 240-update confirmation

The script continues by turning in the opposite direction for 60 updates, then returning to neutral. The same per-field checks passed in each run.

| Trial | CPU mean (ms) | CPU Δ (ms) | CPU p95 (ms) | Graphics mean (ms) | Graphics p95 (ms) | FPS | VI fields |
|---|---:|---:|---:|---:|---:|---:|---:|
| baseline-long | 63.717 | +0.000 | 70.340 | 66.261 | 75.103 | 15.242 | 942 |
| terrain-point-setup-long | 62.729 | -0.988 | 69.191 | 65.476 | 76.287 | 15.439 | 930 |
| point-and-adpcm-long | 62.392 | -1.326 | 68.621 | 65.196 | 74.167 | 15.506 | 926 |

## Changes and function costs

Ranks are from the baseline. Target costs are exclusive and inclusive microseconds per framebuffer swap.
The point setup records its combined effect in the rectangle caller. SI interrupt time is listed alongside the controller start routine.

### 1. terrain-point-cache

Cache extended grid point results so adjacent tiles can share a classification.

- `func_800B9228_C81D8` averaged 1463.3 → 1461.7 calls/swap, 2316.1 → 1560.6 µs exclusive, and 2916.3 → 3683.6 µs inclusive.
- `func_800B960C_C85BC` averaged 668.5 → 667.6 calls/swap, 1204.1 → 1190.7 µs exclusive, and 4077.4 → 4817.2 µs inclusive.

### 1. terrain-point-setup

Move common cone and coordinate checks out of the five point tests on the eligible extended rectangle path. The named rectangle includes the new point helper.

- `func_800B960C_C85BC` averaged 668.5 → 671.4 calls/swap, 1204.1 → 1384.8 µs exclusive, and 4077.4 → 3059.8 µs inclusive.

### 2. ground-tmem-reuse

Skip consecutive CI8 texture uploads when the texture is still in lower TMEM. Keep the tile setup for each block.

- `func_800B604C_C4FFC` averaged 39.8 → 39.7 calls/swap, 2216.4 → 2214.9 µs exclusive, and 5584.1 → 6649.1 µs inclusive.

### 2. ground-local-cursor

Generate ground geometry through a local display-list cursor and store the final cursor once per block.

- `func_800B604C_C4FFC` averaged 39.8 → 39.7 calls/swap, 2216.4 → 2160.2 µs exclusive, and 5584.1 → 5524.8 µs inclusive.

### 3. si-controller-read

Skip dirtying the 64-byte controller response buffer before SI DMA replaces it. The same transactions and interrupts still run.

- `osContStartReadData` averaged 50.9 → 50.8 calls/swap, 193.2 → 51.1 µs exclusive, and 808.1 → 682.2 µs inclusive.
- `[IRQ: SI]` averaged 50.8 → 50.7 calls/swap, 1577.4 → 1565.6 µs exclusive, and 1966.0 → 1921.7 µs inclusive.

### 4. adpcm-book

Cache the physical predictor-book address when the wavetable is selected, alongside the cached book size.

- `alAdpcmPull` averaged 309.8 → 310.2 calls/swap, 1539.2 → 1352.5 µs exclusive, and 4359.2 → 4176.1 µs inclusive.

### 5. audio-dma-hit

Hoist the DMA request end and use the direct KSEG0 address conversion on cache hits.

- `func_80000B14_1714` averaged 306.4 → 306.5 calls/swap, 1295.8 → 1277.6 µs exclusive, and 1813.0 → 1738.4 µs inclusive.

### 6. envelope-offset

Pass the output offset to `_pullSubFrame` as a scalar instead of reading it through a pointer for each command.

- `0x80024524` averaged 328.6 → 330.2 calls/swap, 1285.3 → 1318.2 µs exclusive, and 7152.5 → 7303.1 µs inclusive.

### 7. terrain-rectangle-planes

Use the extrema of the existing cone planes across each eligible extended rectangle. Keep the five-point test for ambiguous and wrapped bounds.

- `func_800B960C_C85BC` averaged 668.5 → 671.4 calls/swap, 1204.1 → 2139.3 µs exclusive, and 4077.4 → 3569.4 µs inclusive.
- `func_800B9228_C81D8` averaged 1463.3 → 494.1 calls/swap, 2316.1 → 903.2 µs exclusive, and 2916.3 → 1424.8 µs inclusive.

### 8. resample-guard

Check both Q15 values using one unsigned guard and reuse the loaded accumulator.

- `alResamplePull` averaged 309.8 → 309.9 calls/swap, 1193.0 → 1199.6 µs exclusive, and 5589.0 → 5601.9 µs inclusive.

### 9. height-shared-corners

Read the two corners common to both triangles once, then choose the base corner and weights.

- `GetTerrainHeightFixed` averaged 1132.5 → 1130.9 calls/swap, 1141.3 → 1107.5 µs exclusive, and 1222.2 → 1178.0 µs inclusive.

### 10. sine-quadrants

Fold and sign the original sine table with masks in place of quadrant branches.

- `sins` averaged 1751.9 → 1752.0 calls/swap, 1083.9 → 1038.3 µs exclusive, and 1188.0 → 1143.1 µs inclusive.

## Combined changes

- `point-and-adpcm` combines the per-rectangle point setup and cached ADPCM book address.
- `combined` adds the plane extrema checks to the shared setup, before its point fallback.

## Workload and build fingerprints

Every row used 2× terrain, invincibility and 20 living aliens verified at every field.

| Artifact | Updates | Swaps | Active list | In view | CPU / graphics samples | ROM SHA-256 |
|---|---:|---:|---:|---:|---:|---|
| `baseline` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `62f73cfe6a0adc891865088f9b4198aec0a17682b99c413ce3797de774200111` |
| `terrain-point-cache` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `6e7c9f5f05396f10b1871ee3dc9fab4b2e383a4933df570d315943cb526f7f9d` |
| `terrain-point-setup` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `3121979d1d23fe1ec820858b4b084ab0448452a25abbbd29ba594bdc9a79b83c` |
| `ground-tmem-reuse` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `29151896f39f3f4082837913bf53b6eb3e585ce8c5deb677105bf66627dd9dcc` |
| `ground-local-cursor` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `69258e20e3e61116a089f9f1d3ec3dbda981fbef2a71bb4553db99c64fcf5c55` |
| `si-controller-read` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `642fb2372337667a1199cb479a926aad6163b74b7d004595dda3dd1a10f4f810` |
| `adpcm-book` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `33988544c85df9f2b96095bfc638ee7dbcc83a1440e2b9c37ae2af97f7ec393a` |
| `audio-dma-hit` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `679f1e93ac6bee08c7ac8e636aa6f0fc29cc21f5c692b46280f3033daa747a04` |
| `envelope-offset` | 466–586 | 120 | 17–18 | 11–15 | 121 / 121 | `a328fbe84e9a5e4b8a52458db44b664e8365757bc792fcca3c127323fd9ccc7a` |
| `terrain-rectangle-planes` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `0481dfa94fb470c5da9e5d6f39fb67409d8fbc3d9ceb950dbf98533b4f6d1440` |
| `resample-guard` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `520c72b6d606643a7d0179849666370f8ab8b63c69686217e7570a563880a206` |
| `height-shared-corners` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `72949c8ce47f0980958b5439755538e548dbc5ec55d651c2eb9f27694d08977e` |
| `sine-quadrants` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `573652de6db198f693ee53ee7924aae58112e04160e78c88e8e0a3cfcc937d5b` |
| `point-and-adpcm` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `54b18b0f081ee525626cb35ad473be9a06fb1632935a85c9d509eac00d8f63ef` |
| `combined` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `86fbc1879afcd9fb972eb79f27d27b6c7a7fe8581f7e285b972daba4a2d06033` |
| `baseline-repeat` | 466–586 | 120 | 17–18 | 11–15 | 120 / 120 | `62f73cfe6a0adc891865088f9b4198aec0a17682b99c413ce3797de774200111` |
| `baseline-long` | 466–706 | 240 | 17–18 | 11–16 | 240 / 240 | `62f73cfe6a0adc891865088f9b4198aec0a17682b99c413ce3797de774200111` |
| `terrain-point-setup-long` | 466–706 | 240 | 17–18 | 11–16 | 240 / 240 | `3121979d1d23fe1ec820858b4b084ab0448452a25abbbd29ba594bdc9a79b83c` |
| `point-and-adpcm-long` | 466–706 | 240 | 17–18 | 11–16 | 240 / 240 | `54b18b0f081ee525626cb35ad473be9a06fb1632935a85c9d509eac00d8f63ef` |
