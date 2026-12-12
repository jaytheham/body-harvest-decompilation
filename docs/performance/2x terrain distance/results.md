# 2× terrain and 20 aliens in Greece

Each comparison covers 120 complete game updates. Trials are ordered by mean CPU frame preparation.

| Trial | CPU mean (ms) | CPU mean Δ (ms) | CPU p95 (ms) | Gfx mean (ms) | Gfx p95 (ms) | FPS | VI fields |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline | 73.614 | +0.000 | 79.047 | 74.786 | 81.142 | 13.42 | 535 |
| [Terrain vertex coverage](patches/vertex-spans.patch) | 70.514 | -3.100 | 76.308 | 72.065 | 78.366 | 13.91 | 516 |
| [Terrain point classification](patches/cone-planes.patch) | 72.188 | -1.425 | 78.193 | 73.704 | 79.926 | 13.62 | 527 |
| [Terrain rectangle dispatch](patches/rectangle-tests.patch) | 72.939 | -0.674 | 78.118 | 74.068 | 79.010 | 13.55 | 530 |
| [Water depth lookup](patches/water-height.patch) | 73.102 | -0.512 | 79.151 | 74.541 | 80.809 | 13.49 | 532 |
| [Terrain material lookup](patches/terrain-material.patch) | 73.111 | -0.503 | 79.225 | 74.198 | 80.168 | 13.52 | 531 |
| [Water opacity and waves](patches/water-axes.patch) | 73.133 | -0.481 | 78.932 | 74.283 | 80.719 | 13.52 | 531 |
| [Dynamic terrain light reset](patches/light-clear.patch) | 73.143 | -0.470 | 79.227 | 74.311 | 80.750 | 13.49 | 532 |
| [Ground palette commands](patches/palette-loads.patch) | 73.211 | -0.403 | 78.890 | 74.364 | 80.685 | 13.49 | 532 |
| [Terrain visibility reuse between frames](patches/visibility-cache.patch) | 73.520 | -0.093 | 79.169 | 74.667 | 81.189 | 13.42 | 535 |
| [Building-cell lookup for collision and terrain probes](patches/building-hash.patch) | 73.640 | +0.026 | 78.980 | 74.726 | 80.112 | 13.42 | 535 |
| Baseline repeat | 73.614 | +0.000 | 79.047 | 74.786 | 81.142 | 13.42 | 535 |
| [Combined](patches/combined.patch) | 67.856 | -5.757 | 73.794 | 69.395 | 76.816 | 14.47 | 496 |

The combined build uses the three highest-ranked isolated changes.
Compared with the baseline, its mean CPU preparation changed by **-7.8%** and its frame rate by **+7.9%**.

The two baseline runs had identical timer samples, workload snapshots and function totals.

## Workload checks and artifact IDs

All rows used 2× terrain and 20 living aliens on every sampled field. The active-object and in-view ranges below show how much gameplay and rendering work the fixed population generated.

| Artifact prefix | Game updates (start → end) | Swaps | CPU / graphics timer samples | Active aliens | Aliens in view | ROM SHA-256 |
|---|---:|---:|---:|---:|---:|---|
| `baseline` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `596093961c3b3a6b0786373240d49211838f5d87840d5fc72118d6726b93f698` |
| `vertex-spans` | 466 → 586 | 120 | 121 / 121 | 17–18 | 11–15 | `0bac99b2cab8e4a36b0a690b514ac29842d00a465dc3bb8dd710b07de0f01e9e` |
| `cone-planes` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `3b6df716fcdb88b12f7005275acc056f76a4c042c9bdfcf1796a5ce2b61c7f27` |
| `water-height` | 466 → 586 | 120 | 120 / 119 | 17–18 | 11–15 | `a8922fcd81a1b8cc8da68bb66024525d895028a411629e49ff8db8ab220c209e` |
| `water-axes` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `6b4f566cb81c9cfd0c9bc791b26c2b3a05112226e9317ad546c8267f7fb22de1` |
| `terrain-material` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `bdaf403e0f3d3a3612f6fef5ce4b98b1676b778dd04adc83125c965a5378833c` |
| `rectangle-tests` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `c8100728e464d33feaa004a900d6c627168bcf06ea0e7e4a07c5bfe1b1ccc15a` |
| `palette-loads` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `b4e312c03a285fbe47a89cf19684361bd121d7f26ab9458656c9e70a344c78d9` |
| `light-clear` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `409274f894eb400a08c6c323b4cff3b7c748bde3eda9508f8b7a78b90b6302f3` |
| `visibility-cache` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `06450e3da9fc67184716582e30b1916876e62807f1a42bfe6667764e6f265253` |
| `building-hash` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `0ca0e5a7d802bf0a20f65ddf3a9b1399fad34ee920c8b12528ca6bc6c5fee1f6` |
| `baseline-repeat` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `596093961c3b3a6b0786373240d49211838f5d87840d5fc72118d6726b93f698` |
| `combined` | 466 → 586 | 120 | 120 / 120 | 17–18 | 11–15 | `335fc485ab1d15008f873980c78902884deda5a8c92679007d88fa38de87941b` |

## Individual changes

A dash in the function table means the symbol is absent or its cost is recorded in a caller.

### 1. Terrain vertex coverage

Classify blocks before mesh generation and only fill the column spans that visible blocks can read. Reuse the block decisions during submission. CPU preparation mean changed by **-3.100 ms**. [Patch](patches/vertex-spans.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `DrawTileBuffer` | 1.0 → 1.0 | 8.3 → 10.5 | 496.4 → 471.5 |
| `func_800B5090_C4040` | 1.0 → 1.0 | 314.7 → 217.7 | 532.6 → 418.3 |
| `func_800056D0_62D0` | 1663.2 → 801.4 | 1235.0 → 589.6 | 1286.0 → 616.0 |
| `func_800B960C_C85BC` | 695.0 → 695.0 | 2351.6 → 2145.0 | 6522.4 → 6371.2 |

### 2. Terrain point classification

Use the existing cached camera planes at extended distance with a wider uncertainty margin. Keep the angle-table path near the cone boundary. CPU preparation mean changed by **-1.425 ms**. [Patch](patches/cone-planes.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `func_800B9228_C81D8` | 1525.9 → 1525.9 | 1549.7 → 2364.9 | 4204.4 → 2945.0 |
| `Atan2s` | 1792.5 → 560.8 | 905.9 → 364.4 | 3356.9 → 1238.0 |
| `func_80003740_4340` | 1773.7 → 542.0 | 2306.3 → 820.0 | 2400.0 → 856.0 |

### 3. Terrain rectangle dispatch

Replace the switch loop with five short-circuit point tests in the original order. Keep the near-camera shortcut. CPU preparation mean changed by **-0.674 ms**. [Patch](patches/rectangle-tests.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `func_800B960C_C85BC` | 695.0 → 694.9 | 2351.6 → 2093.0 | 6522.4 → 6203.8 |
| `func_800B9228_C81D8` | 1525.9 → 1525.4 | 1549.7 → 1503.2 | 4204.4 → 4151.1 |

### 4. Water depth lookup

Read the exact heightmap corner for each extended-water vertex. Both coordinates are multiples of 256, so interpolation contributes zero. CPU preparation mean changed by **-0.512 ms**. [Patch](patches/water-height.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `DrawExtendedWater` | — → — | — → — | — → — |
| `DrawVtxBufferWater` | 1.0 → 1.0 | 36.7 → 36.6 | 489.9 → 488.1 |
| `GetTerrainHeightFixed` | 1548.7 → 1129.8 | 1692.8 → 1233.4 | 1787.1 → 1314.0 |

### 5. Terrain material lookup

Use the same material table directly while generating extended vertices, with the map group row offset computed once per vertex row. CPU preparation mean changed by **-0.503 ms**. [Patch](patches/terrain-material.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `func_800B5090_C4040` | 1.0 → 1.0 | 314.7 → 323.5 | 532.6 → 476.4 |
| `func_800056D0_62D0` | 1663.2 → 152.3 | 1235.0 → 124.7 | 1286.0 → 132.8 |

### 6. Water opacity and waves

Calculate squared camera distance contributions once per column and row. Precompute the four wave phases shared by all water vertices. CPU preparation mean changed by **-0.481 ms**. [Patch](patches/water-axes.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `DrawExtendedWater` | — → — | — → — | — → — |
| `DrawVtxBufferWater` | 1.0 → 1.0 | 36.7 → 37.6 | 489.9 → 515.3 |
| `GetDistanceFadedAlpha` | 431.2 → 13.2 | 374.5 → 14.4 | 392.2 → 16.1 |
| `coss` | 1019.1 → 791.4 | 285.5 → 237.5 | 815.9 → 701.6 |

### 7. Dynamic terrain light reset

Clear only the row range belonging to the current terrain ring. Keep the full allocated row stride, and clear the newly active rows when the distance grows. CPU preparation mean changed by **-0.470 ms**. [Patch](patches/light-clear.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `ClearDynamicLightBuffer` | 1.0 → 1.0 | 0.7 → 2.0 | 522.9 → 405.5 |
| `bzero` | 2.0 → 2.0 | 505.0 → 421.5 | 573.5 → 452.9 |
| `DrawScene` | 1.0 → 1.0 | 4.9 → 4.9 | 480.3 → 466.5 |

### 8. Ground palette commands

Reuse the resident TLUT across consecutive visible blocks with the same palette. The CI8 ground texture loads occupy the lower half of TMEM. CPU preparation mean changed by **-0.403 ms**. [Patch](patches/palette-loads.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `DrawTileBuffer` | 1.0 → 1.0 | 8.3 → 9.1 | 496.4 → 482.8 |
| `func_800B604C_C4FFC` | 39.9 → 39.9 | 2292.8 → 2265.9 | 6805.3 → 6649.7 |
| `func_800B753C_C64EC` | 1.0 → 1.0 | 151.9 → 147.9 | 160.1 → 156.7 |

### 9. Terrain visibility reuse between frames

Size the rectangle cache for extended terrain and reuse it while the camera and terrain window keys agree. Include the ring size in the key. CPU preparation mean changed by **-0.093 ms**. [Patch](patches/visibility-cache.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `DrawTileBuffer` | 1.0 → 1.0 | 8.3 → 9.2 | 496.4 → 459.7 |
| `prepareTerrainVisibility` | — → — | — → — | — → — |
| `visibleTerrainRect` | — → — | — → — | — → — |
| `func_800B960C_C85BC` | 695.0 → 671.4 | 2351.6 → 2134.9 | 6522.4 → 6110.9 |

### 10. Building-cell lookup for collision and terrain probes

Replace the initial hash modulo with a 256-entry column-remainder table and a conditional subtraction. Keep the collision probe sequence and enabled check. CPU preparation mean changed by **+0.026 ms**. [Patch](patches/building-hash.patch)

| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |
|---|---:|---:|---:|
| `func_8011D260_12C210` | 356.9 → 357.2 | 597.7 → 435.8 | 628.7 → 460.5 |
| `func_8011E6FC_12D6AC` | 305.5 → 305.8 | 260.7 → 253.2 | 1471.1 → 1299.0 |
| `ResolveAlienCollisions` | 19.5 → 19.5 | 329.9 → 386.8 | 2265.2 → 2291.4 |

