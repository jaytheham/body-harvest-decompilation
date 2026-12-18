# Function-level instruction cache layout, measured on a PAL N64

**Result: mean CPU frame preparation in the Greece demo window fell from 28.74 ms to 27.15 ms (−1.59 ms, −5.5 %) on real hardware**, from a new EU `.text` link order plus three function moves inside outdoor C files. No code changed, and every segment start and end stayed at the same address, so data and data-cache placement are unchanged.

Tree: `super-body-harvest-64` at `fdac211c4` plus the uncommitted SC64 tracing edits. Nothing committed.

## Where the misses were

The hardware demo ROM (`SC64_PROFILE BOOT_TO_DEMO SC64_TRACE_CPU_SPLIT SC64_TRACE_SIMULATION`, EU) was traced in headless ares for the same 600 demo updates the hardware window covers (`tools/icache-layout/trace.js`). It was then replayed through a 16 KB direct-mapped model and a fully associative LRU cache of the same size (`icx.c`):

| per game frame | before | after |
|---|---:|---:|
| instructions | 970 K | 972 K |
| simulated line fills | 14.5 K | 12.5 K |
| … conflict (would hit in a fully associative cache) | 3.4 K | 1.6 K |
| … capacity | 11.0 K | 10.9 K |
| fills counted by ares itself | 11.9 K | 10.6 K |

Conflict misses were concentrated in a few ping-pong pairs, such as `coss` ↔ `Atan2s`, `func_800092B8_9EB8` ↔ `func_8009C6CC_AB67C` and three overlapping routines in `buildings.c` (`func_8011A604`, `func_80117464`, `func_8011694C`). Capacity misses are most of what is left. Layout can't remove those; only less hot code can.

## The change

`lay.c` searched object order (core and outside) and the order of hot functions within their C files. Each candidate was scored by exact replay of frames 0–120, averaged over the real layout and two shifted copies of the outside overlay (+0x160, +0x1A80), so the result does not depend on exact addresses. A penalty per moved function kept source edits to the ones that pay. Frames 300–600 were held out for checking.

- `link_order.eu.txt`: new core and outdoor orders (`1050.c` stays first).
- `108BF0.c`: `func_80113310_1222C0` and its four static helpers move after `HasVehicleCornerGroundRisen` (forward declarations added).
- `F9230.c`: `func_800ED55C_FC50C` moves after `func_800ED78C_FC73C`. Its data arrays stay where they were.
- `buildings.c`: `func_80118670_127620` moves after `func_8011B454_12A404`.

Held-out simulated misses: 4.48 M → 3.84 M at the real layout, and lower at every outside shift tried (0x20 to 0x2E00, −9 % to −16 %). A further exact-layout search on the new build found only −1.6 % more, so the layout is close to what the model can reach.

## Hardware measurements

PAL N64, SummerCart64, power-cycled for every run, 600 updates between the `DEMO_WINDOW` markers (all runs `1 2 0 1 8`). Times in ms per frame.

| Build | CPU mean | CPU median | CPU p95 | Gfx mean | Scene (terrain) | Simulation |
|---|---:|---:|---:|---:|---:|---:|
| Before | 28.74 | 28.24 | 34.87 | 36.63 | 16.19 (7.99) | 10.82 |
| Link order only | 27.62 | 27.39 | 33.47 | 34.98 | 15.82 (7.93) | 10.11 |
| **Link order + 3 function moves** (2 runs) | **27.15** (27.152, 27.157) | 26.97 | 33.19 | 34.39 | 15.81 (7.92) | 9.65 |

The link order is worth 1.12 ms and the three moves another 0.47 ms, both well above the ~0.2 ms layout noise seen in earlier experiments. Simulation (vehicle physics, aliens, buildings) gains the most, at −1.17 ms.

## Notes

- Tuned on the EU Greece demo only. Core and the outside overlay are shared with every outdoor level, but other levels and indoor play were not measured.
- `link_order.us.txt` was not changed. The function moves also apply to US; it builds, but was not measured, since the console is PAL. Generating a US order would need a US trace.
- The tuning holds while each segment keeps its internal layout. Adding or removing code in a hot object shifts everything after it; rerun `icx` to check, and `lay` (from the saved state) to retune.
