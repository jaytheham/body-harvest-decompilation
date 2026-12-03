# Body Harvest performance profile — Greece outdoor gameplay

The harvester encounter increased median CPU frame preparation from **32.79 ms to 41.36 ms** and triangle count from **549 to 846 per frame** compared with the same road after the harvester died. The largest CPU spike occurred earlier, during the arrival effect: median preparation reached **49.74 ms**, essentially the entire 50 ms outdoor frame budget. Triangle count was lower during arrival than during combat. The two phases have different optimization targets.

## Measurements

The US retail-matching ROM ran on Easy using the CPU profiler and Angrylion RDP command capture from the supplied `ares-hailtododongo` build. The route starts in the first save slot and follows the road toward the buildings. The game’s instance table confirmed the arrival of a harvester (type `0x19`) and its escorts. The seven windows below exclude menus, dialogue and loading. The [profile archive](profiles/greece-outside.zip) contains the controller route, actor observations, screenshots, per-function totals, per-field game timers and RDP command counts.

| Capture window | Game frames | Median CPU preparation (ms/frame) | RDP triangles/frame | RDP pipe syncs/frame |
|---|---:|---:|---:|---:|
| Landing area | 40 | 31.95 | 671 | 553 |
| Harvester arrival | 30 | **49.74** | 666 | 641 |
| Road fight, first window | 40 | 39.53 | 821 | 676 |
| Road fight, second window | 40 | **41.36** | **846** | 682 |
| Electrical effects during combat | 60 | 40.44 | 811 | 724 |
| Harvester destruction effects | 40 | 39.71 | 809 | 748 |
| Same road after destruction effects subsided | 60 | **32.79** | **549** | 539 |

The second fight window and the final window are the closest comparison. The player’s X and Z coordinates each differed by only two world units. One nearby escort remained in the final window. The **8.57 ms/frame increase (26%)** and **297 extra triangles/frame (54%)** therefore describe the encounter as a whole, including changes in actors, shadows, effects and audio.

All seven windows averaged **19.94 game frames/s** in ares. Ordinary outdoor gameplay schedules a frame every three NTSC video fields when the graphics queue has capacity. The observed performance hit was a loss of headroom at that cadence. A sustained FPS drop on original hardware remains unverified. CPU preparation measures elapsed time from the frame coordinator starting a frame until gameplay signals completion. Function costs below are exclusive emulated CPU times per game frame. RDP command counts measure submitted work; hardware raster and stall durations remain unmeasured. [Frame coordinator and timers](../src.us/core/FD80.c#L289)

## Optimization priorities

### 1. Cache terrain lighting inputs during harvester arrival

The harvester trigger starts a 75-tick palette fade. During the arrival capture, the fade path rebuilt the entire **19 × 19** terrain-color grid each frame. `func_800B1814_C07C4` ran 361 times/frame and spent **0.99 ms/frame** interpolating map colors. `func_800B2CF0_C1CA0` also ran 361 times/frame and spent **2.02 ms/frame** deriving normals from neighboring heights, normalizing with a square root and applying lighting and tint. Both routines recorded zero calls in the stationary landing and post-destruction windows. [Harvester trigger](../src.us/overlay_gameplay/outside/trigger.c#L761) · [Color sampling](../src.us/overlay_gameplay/outside/BF9C0.c#L559) · [Normal calculation](../src.us/overlay_gameplay/outside/BF9C0.c#L935) · [Rebuild during fade](../src.us/overlay_gameplay/outside/BF9C0.c#L4474)

Cache the base color and height-derived lighting term for each resident grid cell. Refresh them when the terrain or lighting inputs change, or when a new cell enters the grid. Apply the changing fade to the cached values. The two helpers account for **3.01 ms/frame** of measured work to target. The achievable saving depends on the cost of updating and reading the cache.

### 2. Reduce terrain visibility work throughout outdoor gameplay

At landing, `func_800B960C_C85BC` performed **261 rectangle tests/frame** and `func_800B9228_C81D8` performed about **699 point tests/frame**. The rectangle path can check its center and four corners. Each point test computes a camera-relative angle using a division and an arctangent lookup, and accepted angles can lead to a square root for distance. The two tests consumed **1.54 ms/frame** in their own code, in addition to the math helpers. The ground-quad emitter itself took **1.29 ms/frame**. [Point test](../src.us/overlay_gameplay/outside/BF9C0.c#L2594) · [Rectangle test](../src.us/overlay_gameplay/outside/BF9C0.c#L2693) · [Ground-quad emitter](../src.us/overlay_gameplay/outside/BF9C0.c#L1866)

Benchmark precomputed camera-plane tests and squared-distance rejection, checking visibility at the edge of the view. The tile loop also emits a palette load before testing visibility. Moving that load into the visible path is a separate opportunity to remove commands for rejected tiles. [Tile loop and palette load](../src.us/overlay_gameplay/outside/BF9C0.c#L2934)

### 3. Reduce harvester limb and shadow detail at distance

During the second road fight window, `func_800F554C_1044FC` built limb geometry **12 times/frame** at **0.61 ms/frame**. It calculates an angle, performs four trigonometric lookups and writes dynamic vertices. The limb-shadow routine consumed another **0.19 ms/frame**, compared with **0.01 ms/frame** later on the same road. The harvester model’s share of the scene-wide increase of 297 triangles/frame was not measured separately. [Limb geometry](../src.us/overlay_gameplay/outside/101840.c#L1250) · [Limb shadows](../src.us/overlay_gameplay/outside/101840.c#L2388)

Test a simpler leg mesh and shadow at distance. Compare CPU preparation and triangle counts at a fixed camera position. Sharing joint-angle calculations between passes is a second opportunity where the inputs agree.

### 4. Batch combat trail geometry

In the electrical-effects window, `func_800C5894_D4844` spent **0.39 ms/frame** updating trail particles and `func_800C5D14_D4CC4` spent **0.59 ms/frame** drawing them. The draw loop uploads two vertices, emits one line and issues a pipe sync for each segment. The whole scene issued **724 pipe syncs/frame**, compared with **539** later on the same road. [Trail update](../src.us/overlay_gameplay/outside/CFE30.c#L1909) · [Trail draw loop](../src.us/overlay_gameplay/outside/CFE30.c#L1995)

Test batching consecutive segments that share render state. Compare command counts and captured images to check ordering and blending, then measure frame time before assigning a saving to the removed syncs.

## Other recurring outdoor costs

The following figures use exclusive CPU time averaged per game frame in each of the seven captures. They measure the work available to optimize. Actual savings require an implementation and a replay of the same route.

| Candidate | Observed CPU cost | First experiment |
|---|---:|---|
| Vehicle collision queries against aliens, vehicles and buildings | About 0.9–1.1 ms/frame combined | Count candidates scanned and candidates reaching a detailed collision test. Start with the alien query, which can walk all 255 instance slots in reverse order. Test an occupied-slot bitmap traversed in the same order so early returns still pick the same collision. [Collision queries](../src.us/overlay_gameplay/outside/108BF0.c#L7178) |
| Ground material and height sampling | 977–1,233 combined calls/frame, 1.33–1.67 ms/frame | Count repeated tiles and exact coordinates by caller. Material lookup uses tile coordinates. Height interpolation also uses the position within the tile. Reuse the decoded tile corners for nearby probes and preserve sub-tile interpolation and terrain edits. [Material lookup](../src.us/core/53F0.c#L320) · [Height interpolation](../src.us/overlay_gameplay/outside/BF9C0.c#L2291) |
| Audio command generation | 1.40–1.91 ms/game frame across three libultra routines | Trace active voices and sound starts around combat. Check whether inaudible or duplicate effects reach the mixer before considering changes to audio quality. The three routines consumed 1.89 ms in the second road fight and 1.40 ms later on the same road. Audio runs on its own retrace-driven thread. [ADPCM](../src.us/libultra/load.c#L44) · [Resampling](../src.us/libultra/resample.c#L40) · [Envelope mixing](../src.us/libultra/env.c#L78) |

The collision cost was already present at landing, making it a candidate for improving ordinary outdoor play. The audio difference was about 0.49 ms/frame across the three measured routines, a smaller contribution to the fight than the 8.57 ms change in median frame preparation. The captures contain timing and call counts. Candidate rejection rates, repeated-coordinate hit rates and inaudible voice counts still need instrumentation.
