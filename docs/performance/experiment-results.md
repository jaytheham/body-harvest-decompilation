# Performance experiment results

When you run a performance experiment, append an entry in this three-line format and update the status if the change is later reverted.

```text
Applied/Rejected - Name of experiment
One line describing what changed. Include the implementing commit or the commit that records the trial.
One line giving the measured CPU or GPU difference, the workload, and units. If timing is unavailable, say so.
```

Use **Applied** for changes that landed and **Rejected** for changes that were reverted or left out after testing. Include the platform and baseline where they matter. Keep graphics task latency, RSP time, RDP busy time and presentation rate distinct. Report isolated trials separately from combined timings.

## Branch history

Entries follow the history of `super-body-harvest-64` relative to `master`. The commit on each description line is the implementation or the historical report for a rejected trial. Where a change was measured on a different revision, the result line identifies the historical report. Most measurements are from Greece, with different demo windows, platforms and alien counts. The numbers describe their own runs and should not be added together.

### Rejected - Inline sine and cosine as a full-cycle table lookup
Inline sine and cosine as a full-cycle table lookup. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +1.20 ms/frame and mean graphics task latency by +0.80 ms/frame. Original trial `dc51e8914`.

### Rejected - Inline the last audited audio helper stubs
Inline the last audited audio helper stubs. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +0.73 ms/frame and mean graphics task latency by +0.55 ms/frame. Original trial `9bf745bff`.

### Rejected - Build only terrain vertex rows that visible patches can read
Build only terrain vertex rows that visible patches can read. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +1.63 ms/frame and mean graphics task latency by +1.14 ms/frame. Original trial `f1471e930`.

### Rejected - Reuse unchanged ground patch display lists per graphics task
Reuse unchanged ground patch display lists per graphics task. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +1.33 ms/frame and mean graphics task latency by +1.14 ms/frame. Original trial `2b2e02570`.

### Rejected - Precompute default terrain lighting and simplify Greece water-effect vertices
Precompute default terrain lighting and simplify Greece water-effect vertices. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +1.00 ms/frame and mean graphics task latency by +1.17 ms/frame. Original trial `f309fe9fc`.

### Rejected - Pad core and libultra objects to reduce instruction-cache conflicts
Pad core and libultra objects to reduce instruction-cache conflicts. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +0.12 ms/frame and mean graphics task latency by +0.11 ms/frame. Original trial `2a43adbbd`.

### Rejected - Reduce repeated building visibility and ambient sound checks
Reduce repeated building visibility and ambient sound checks. (`ee5d148d5`)\
In the ares Greece demo, mean CPU preparation changed by +0.50 ms/frame and mean graphics task latency by +0.08 ms/frame. Original trial `8f9cb9c8e`.

### Rejected - Contiguous audio pull chain
Link the audio pull chain as one 12.7 KB block. (`45818f21e`)\
In the ares Greece demo, mean CPU preparation changed by -0.02 ms/frame and mean graphics task latency by +0.11 ms/frame.

### Rejected - Hot outdoor objects grouped together
Link the eight hottest outdoor files together. (`45818f21e`)\
In the ares Greece demo, mean CPU preparation changed by +1.42 ms/frame and mean graphics task latency by +0.90 ms/frame.

### Rejected - Polynomial sine and cosine
Exact polynomial `sins`/`coss`. (`45818f21e`)\
In the ares Greece demo, mean CPU preparation changed by +0.26 ms/frame and mean graphics task latency by +0.25 ms/frame.

### Rejected - Fixed 20 FPS outdoor pacing
Lock outdoor gameplay to 20 fps. (`45818f21e`)\
In the ares Greece demo, mean CPU preparation changed by +0.38 ms/frame and mean graphics task latency by +7.21 ms/frame.

### Rejected - Single precision in libultra audio/gu and the HUD text renderer
Single precision in libultra audio/gu and the HUD text renderer. (`45818f21e`)\
In the ares Greece demo, mean CPU preparation changed by +1.20 ms/frame and mean graphics task latency by +1.02 ms/frame.

### Applied - Single reverb delay store
Remove an audio command that writes samples already written by the final store. (`567c9d0a8`)\
Mean CPU preparation fell from 40.024 to 39.803 ms in the Greece demo.

### Applied - Terrain vertex axis precomputation
Share position, edge blend, texture coordinates and wave phase across grid axes. (`0976bab00`)\
Mean CPU preparation fell from 39.803 to 38.501 ms in the Greece demo.

### Applied - Single-precision table arctangent
Use single precision for the reciprocal and comparisons while preserving the table index. (`4ad511d56`)\
Exclusive arctangent time fell from 1.429 to 1.287 ms/frame, while mean CPU preparation rose from 38.501 to 38.548 ms within layout variation.

### Applied - Water axis precomputation
Share distance and wave phase calculations across grid axes. (`5f5b4f914`)\
Mean CPU preparation fell from 38.548 to 38.004 ms and graphics task latency fell from 42.902 to 42.460 ms in the Greece demo.

### Applied - Libultra OS optimization level
Compile Libultra OS routines at -O2 in both build paths. (`2cfbb85b9`)\
Mean CPU preparation fell from 38.004 to 37.451 ms in the Greece demo.

### Applied - Direct ground quad emission
Load terrain grid rows into the RSP vertex cache and reuse texture tile state. (`368e8944b`)\
Mean CPU preparation fell from 37.451 to 36.760 ms and graphics task latency fell from 41.494 to 40.802 ms in the Greece demo.

### Applied - Terrain rectangle visibility reuse
Cache patch and tile visibility until the camera or vertex grid inputs change. (`d6c2d1820`)\
Mean CPU preparation fell from 36.760 to 36.290 ms while p95 rose 0.623 ms in the Greece demo.

### Applied - Early collision pair rejection
Reject distant entity pairs before taking a square root. (`ab57c7ac5`)\
Mean CPU preparation fell from 69.651 to 67.943 ms in the 80-alien Greece replay.

### Applied - Fused enabled-building lookup
Combine the enabled check and cell lookup in one hash probe. (`48a34be08`)\
Mean CPU preparation fell from 67.943 to 66.517 ms in the 80-alien replay.

### Applied - Fixed alien obstacle directions
Reuse the eight original sine and cosine samples for obstacle probes. (`4f478a924`)\
Mean CPU preparation fell from 66.517 to 66.032 ms in the 80-alien replay.

### Applied - Terrain radius rejection
Apply a squared-radius cutoff before angle calculations. (`520fbbf02`)\
Mean CPU preparation fell from 35.997 to 35.099 ms in the Greece demo.

### Applied - Terrain point camera planes
Classify points with cached cone edges and fall back near boundaries. (`406bc9190`)\
Mean CPU preparation fell from 35.099 to 33.855 ms in the Greece demo.

### Applied - Terrain lighting reuse within a rebuild
Share fade phase, normal and water-plane calculations across grid vertices. (`b53ded254`)\
Mean CPU preparation fell from 33.855 to 33.084 ms in the Greece demo.

### Applied - Direct water grid heights
Read terrain height data directly at water grid corners. (`3767e038b`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Direct audio buffer address translation
Translate directly mapped audio addresses inline. (`927119dfd`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Idle envelope pull skip
Skip auxiliary envelope pulls when they have no work. (`87c18c90b`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Pitch quantization on change
Move audio pitch quantization out of the repeated resampling path. (`1f88716cf`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Q15 voice resampling phase
Accumulate the phase in fixed-point Q15 units. (`5a32df46f`)\
An earlier ares QoL port lowered mean CPU preparation by 0.23 ms/frame and mean graphics task latency by 0.22 ms/frame (`ee5d148d5`).

### Applied - Dormant auxiliary voice skip
Leave dormant voices out of the auxiliary pull until the next control event. (`7cc7cd60e`)\
An earlier ares QoL port lowered mean CPU preparation by 0.14 ms/frame and mean graphics task latency by 0.42 ms/frame (`ee5d148d5`).

### Applied - ADPCM in-range read fast path
Skip overflow calculations for reads inside the available sample data. (`5d0f554e0`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Combat trail vertex batching
Submit combat trail vertices in batches. (`ddfc87881`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Constant walker reflection basis
Reuse a fixed reflection basis in walker rendering. (`d666986a3`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Scanner marker clipping
Skip drawing scanner markers whose full extent is clipped. (`3026da27a`)\
Scanner-exclusive data-cache line fills fell from 5.408 to 4.513 KB/frame in the Greece profile.

### Applied - Idle vehicle collision volumes
Skip callbacks when every vehicle collision volume is idle. (`caa965eb4`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Harmless vehicle terrain surfaces
Skip the vehicle surface damage pass when terrain cannot cause damage. (`3b2220681`)\
Mean CPU preparation fell by 0.406 ms/frame and the pass fell from 328 to 79 µs/frame inclusive in Greece.

### Applied - Bulk dynamic lighting clear
Use bzero to clear outdoor dynamic lighting. (`1284f25b2`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Decoded terrain color reuse
Cache decoded base colors during palette fades. (`88aa2dde3`)\
CPU preparation p95 fell from 40.411 to 39.578 ms in the Greece demo.

### Applied - Conditional alien hit-flash writes
Clear the hit-flash bit only when it is set. (`a05c3e8a4`)\
CPU preparation p95 fell by 0.558 ms and mean graphics task latency fell by 0.278 ms in Greece.

### Applied - Building cell reuse within obstacle probes
Reuse the last building index while successive probes remain in its cell. (`2d3c67ea6`)\
Mean CPU preparation fell from 59.531 to 58.762 ms in the updated 80-alien replay.

### Applied - Visible terrain vertex coverage
Build terrain vertices only for visible blocks. (`1672b35ea`)\
Mean CPU preparation fell 3.100 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Extended terrain point camera planes
Use a camera-plane fast path for 2× terrain point culling. (`60fda4e30`)\
Mean CPU preparation fell 1.425 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Terrain rectangle short-circuit
Stop rectangle visibility testing as soon as the result is known. (`5351a40a0`)\
Mean CPU preparation fell 0.674 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Extended water depth lookup
Read water depth at the terrain grid corners directly. (`8177bd754`)\
Mean CPU preparation fell 0.512 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Direct extended terrain material lookup
Resolve materials directly while building the extended mesh. (`252f53187`)\
Mean CPU preparation fell 0.503 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Extended water opacity and wave precomputation
Share opacity and wave inputs across the water grid. (`380e31640`)\
Mean CPU preparation fell 0.481 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Active terrain light row clear
Restrict the dynamic light clear to active terrain rows. (`412c1bed8`)\
Mean CPU preparation fell 0.470 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Extended ground palette reuse
Keep the palette loaded when adjacent ground blocks share it. (`bd28ff55b`)\
Mean CPU preparation fell 0.403 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Extended terrain visibility cache
Reuse valid extended terrain visibility across frames. (`3f8fcb005`)\
Mean CPU preparation fell 0.093 ms/update in the isolated ares 2× terrain trial with 20 aliens (`0d1d1b243`).

### Applied - Shared rectangle point setup
Reuse cone and coordinate checks for the center and corners. (`cbe0bf5ba`)\
Mean CPU preparation fell 1.126 ms/update in the isolated ares 2× terrain trial (`0d1d1b243`).

### Applied - ADPCM predictor book address cache
Cache the physical predictor address when choosing the wavetable. (`f11f1bdc9`)\
Mean CPU preparation fell 0.329 ms/update in the isolated ares 2× terrain trial (`0d1d1b243`).

### Applied - Rectangle cone plane extrema
Resolve fully inside or outside rectangles before testing points. (`6606fe775`)\
Mean CPU preparation fell 0.453 ms/update in isolation, while adding it to the point-setup and ADPCM pair reduced FPS from 15.472 to 15.307 (`0d1d1b243`).

### Applied - Walker texture and state reuse
Reuse walker textures and render state across draws. (`98b8692b6`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Object visibility camera planes
Classify objects against camera planes. (`8a57d24ad`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Zero-angle matrix packing
Pack zero-angle transforms directly into the RSP matrix format. (`fe4bd49b8`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Outdoor building cell cache
Cache building-cell lookups for outdoor gameplay. (`bad8f21ab`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Collision wrapper store removal
Remove redundant stores from the collision wrapper. (`e60a3083a`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Distant walker detail reduction
Simplify distant walker legs and shadows. (`6a1ed714b`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Original water renderer at 2× distance
Use the original water renderer with extended terrain enabled. (`520f4166f`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Restore the outdoor frame cap
Restore the outdoor cap to keep gameplay speed in range. (`849996341`)\
No isolated CPU or graphics timing was recorded for the committed cadence change.

### Applied - Terrain vertex span batching
Batch extended-terrain vertex spans by block row. (`d05be3da2`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Terrain draw batching by texture
Group terrain tiles by texture to reduce state changes. (`87b5429ff`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Debug logging call removal
Remove debug logging calls from the game. (`f3a26b331`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Extended terrain color and ring cache
Cache extended terrain colors and ring indices. (`ca6f2158b`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Terrain lighting reuse across ring updates
Keep reusable lighting across ring updates to reduce alien-arrival spikes. (`f23e646d7`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Building height lookup cache
Cache the last height map lookup and skip searches outside the footprint. (`1dc0b3b2e`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - F3DEX3 renderer port
Switch the renderer to F3DEX3 and adapt display lists. (`dda092517`)\
On US Greece in ares, median graphics task latency fell from 49.78 to 14.44 ms on land and 21.34 to 15.21 ms at the shoreline, while median CPU preparation rose 0.28 and 0.14 ms respectively (`0ebc6dd05`).

### Applied - Inline sample DMA address translation
Translate KSEG0 sample DMA buffer addresses inline. (`c55847cc0`)\
Mean CPU preparation fell from 57.82 to 57.10 ms in the 30-alien Greece fight.

### Applied - Walker leg shadow offset reuse
Compute heading offsets once per half and remove unused trigonometry calls. (`498dfb82e`)\
Mean CPU preparation fell from 57.10 to 56.60 ms in the 30-alien fight.

### Applied - Local walker limb vertex cursor
Write through a local vertex cursor and commit it after emitting the limb. (`65211876b`)\
Mean CPU preparation fell from 56.60 to 55.78 ms in the 30-alien fight.

### Applied - Power-of-two reciprocal multiplication
Replace constant power-of-two divisions with equivalent multiplications. (`b297655d8`)\
Mean CPU preparation fell 0.47 ms/frame over six layouts in the 30-alien fight.

### Rejected - One controller read per field
Replace continuous controller reads with a retrace-paced read and keep rumble on a timer. (`2cba766fc`)\
Mean CPU preparation fell 4.33 ms/frame in the 30-alien fight. Reverted in `5818b18db`.

### Applied - Terrain camera snapshot
Capture camera values once for terrain rectangle visibility. (`e92016e57`)\
Mean CPU preparation fell 0.54 ms/frame averaged over six layouts in the 30-alien fight.

### Applied - Shot-blocking scenery list
Build the list of scenery slots that can block shots once per outdoor frame. (`cbcfc06d4`)\
Mean CPU preparation fell 0.56 ms/frame averaged over six layouts in the Greece fight.

### Applied - Audio command cache-line allocation
Allocate audio command cache lines without fetching their old contents. (`af98722c3`)\
Mean CPU preparation fell 0.58 ms/frame averaged over six layouts in the Greece fight.

### Applied - Vertex cache-line allocation
Allocate terrain vertex cache lines without fetching their old contents. (`32336209d`)\
Mean CPU preparation fell 0.17 ms/frame across six layouts, with individual changes from −2.0 to +1.5 ms/frame.

### Applied - Inline retail terrain surface lookup
Resolve terrain vertex surface types inline. (`a13f58061`)\
Mean CPU preparation fell 0.66 ms/frame across six layouts in the Greece fight.

### Applied - Matrix cache-line allocation
Allocate matrix cache lines without reading them before writing. (`ebd320169`)\
Mean CPU preparation fell 0.69 ms/frame across six layouts in the Greece fight.

### Applied - Vehicle–alien collision slot filtering
Use an active-slot bitmap to skip irrelevant alien entries. (`352f89d41`)\
Collision scan self time fell 155 µs/frame in all six tested layouts.

### Applied - Targeted ROM and scanner cache maintenance
Invalidate ROM destinations and write back scanner data by range. (`26f6ee990`)\
Mean CPU time fell 0.38 ms/frame across six layouts and full cache flushes fell from 5.9 to 4.1/frame.

### Applied - Default cache and audio tuning paths
Remove build guards so targeted ROM cache maintenance and the existing audio tuning run by default. (`308fe62a9`)\
No separate timing was recorded for making these paths unconditional.

### Applied - US instruction-cache object order
Reorder code objects using direct-mapped instruction-cache trace replay. (`8ba990a28`)\
Ares CPU time fell 1.35 ms/frame on average across six layouts in the alien fight.

### Applied - EU F3DEX3 enablement
Enable the F3DEX3 build for EU while adapting the frontend and scheduler integration. (`0ebc6dd05`)\
The port report measured US Greece. No isolated EU CPU or graphics timing was recorded.

### Applied - EU F3DEX3 model banks and buffer alignment
Convert EU model display lists and keep shared buffers aligned to 64 bytes. (`397bcc25e`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Lower-resolution widescreen hi-res mode
Render widescreen hi-res at 480×270 and use the standard framebuffer swap path. (`bf6909b4c`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - 3× terrain distance with a coarse outer band

The pause menu's 3× option expands the terrain window to 57×57 tiles and reduces eligible 4×4 blocks in the outer quarter of the window radius from 32 to 16 triangles. Blocks that straddle the boundary, contain roads, are clipped by the window, or need per-tile visibility checks retain full detail. Each coarse quad stretches its representative tile's texture over the quad. A mesh check verified consistent winding and all 16 unit-length edges along the block perimeter. The larger terrain allocation fits its Expansion Pak region at compile time. Frame timing and visual quality have yet to be measured.

### Applied - Immediate outdoor graphics dispatch
Wake the scheduler as soon as a complete outdoor graphics submission is queued. (`d23d8bf58`)\
Presentation rose from 17.90 to 19.50–19.55 FPS in the PAL two-field test. No isolated CPU or GPU time was reported in the commit.

### Applied - Framebuffer RDRAM bank separation
Separate VI reads, RDP color writes and depth traffic across memory banks. (`4887279da`)\
Median RDP busy time fell from 40.32 to 38.15–38.22 ms in the PAL demo.

### Applied - Third outdoor framebuffer
Render into an available third buffer while the VI has a pending swap. (`7e09478e6`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Idle controller read pacing
Space outdoor controller reads five milliseconds apart when no Rumble Pak is attached. (`2be113f30`)\
No isolated CPU or graphics timing was found for this commit.

### Applied - Terrain vertex invariant hoisting
Hoist repeated material and coordinate work out of terrain vertex generation. (`d537b1e07`)\
Mean CPU preparation fell from 32.40 to 31.30 ms and terrain CPU time from 10.29 to 9.33 ms on PAL hardware.

### Applied - Initial terrain tile descriptor synchronization
Use the texture load pipe sync for the first render tile descriptor. (`d12d8332d`)\
Mean RDP busy time fell from 41.61 to 41.26 ms and mean CPU preparation from 31.30 to 30.87 ms on PAL hardware.

### Applied - Terrain rectangle corner projection reuse
Reuse cone projections across rectangle corners. (`5b021886d`)\
Mean CPU preparation fell from 33.45 to 32.89 ms in the uncapped PAL demo.

### Applied - Tighter conservative cone margins
Bound camera-plane error margins using coordinate ranges and lookup-table errors. (`160b50ea7`)\
Mean CPU preparation fell from 32.93 to 32.50–32.68 ms in two cold boots of the PAL demo.

### Applied - F3DEX3-only build
Make F3DEX3 unconditional and remove the old renderer selection. (`f3d13fa34`)\
US and EU ROMs were byte-identical to the preceding F3DEX3 builds.

### Applied - EU instruction-cache object order
Apply a tuned link order to the EU build. (`02611b8ec`)\
Mean CPU preparation fell from 34.08–34.11 to 32.11–32.12 ms on PAL hardware.

### Applied - Audio cache helper placement
Move the audio command cache helper away from the envelope mixer's instruction-cache index. (`4695fb194`)\
Mean CPU preparation fell from 32.11–32.12 to 31.84–31.85 ms on PAL hardware.

### Applied - Early distant blocker rejection
Reject distant blocking objects before looking up their terrain tile. (`6f690a494`)\
Mean CPU preparation fell from 31.84–31.85 to 31.63 ms on PAL hardware.

### Applied - Fully visible terrain block fast path
Skip tile checks for blocks wholly inside the camera cone. (`b8ab9e6d7`)\
Mean CPU preparation fell from 31.63 to 29.85–29.86 ms on PAL hardware.

### Applied - Inline extended terrain tile visibility
Resolve common visibility cases inline. (`b9343944a`)\
Mean CPU preparation fell from 29.85–29.86 to 29.72–29.73 ms on PAL hardware.

### Applied - Empty stub and dead routine removal
Remove unused routines and calls to empty stubs. (`793fa1c87`)\
Mean CPU preparation rose from 29.72 to 30.86–30.87 ms in the PAL demo after the layout shifted (`a1686aaae`).

### Applied - Audio DMA callback placement
Separate the sample DMA callback and resampler in the instruction cache. (`a1686aaae`)\
Mean CPU preparation fell from 30.86–30.87 to 30.01–30.03 ms on PAL hardware.

### Applied - Gameplay buffer data-cache placement
Fix the gameplay buffers at a chosen cache offset from core BSS. (`8cba3d2c1`)\
Mean CPU preparation fell from 30.01–30.03 to 29.65–29.67 ms at the chosen offset on PAL hardware.

### Applied - Outdoor data-cache placement
Pad the outdoor overlay so its data starts at a fixed cache offset from core BSS. (`7a9eed7e2`)\
Mean CPU preparation fell from 29.66 to 29.51 ms in the PAL profiling build.

### Applied - Integer terrain vertex wave offsets
Generate terrain vertices with integer wave offsets and hoisted invariants. (`d89d69636`)\
Mean CPU preparation fell from 29.51 to 28.95 ms and vertex generation fell from 3.21 to 2.56–2.63 ms/frame on PAL hardware.

### Applied - Idle terrain lighting fast path
Skip clearing and sampling the dynamic light buffer while it is already empty. (`fdac211c4`)\
Mean CPU preparation fell from 28.95 to 28.73 ms on PAL hardware.

### Applied - Function-level outdoor instruction-cache layout
Tune link order and move three functions within their source files. (`9e14364ee`)\
Mean CPU preparation fell from 28.74 to 27.15–27.16 ms on PAL hardware. Link order alone measured 27.62 ms.

### Applied - Alien obstacle span reuse
Compute the alien's vertical span once per obstacle test. (`62aef6903`)\
Mean CPU preparation fell from 53.79–53.81 to 53.41 ms in the 8× PAL alien demo.

### Applied - Single-precision walker knee placement
Place walker knees with the sine table and single-precision arithmetic. (`eb5bbd992`)\
Mean CPU preparation fell from 53.41 to 51.78 ms in the 8× PAL alien demo.

### Applied - Restore tuned outdoor layout
Restore downstream function and data placement and remove redundant obstacle-test work. (`9607c538c`)\
Normal PAL demo CPU preparation fell from 27.48 to 27.10 ms, compared with 27.17 ms before the alien changes.

### Applied - Nearest looping alien sound sources
Limit each looping sound to its three nearest sources with hysteresis for playing sounds. (`ace581ac0`)\
In the 8× PAL demo, CPU preparation fell from 52.01 to 51.04 ms and RSP audio from 15.91 to 13.89 ms/frame. Normal-demo CPU time was effectively unchanged.

### Rejected - Alien shadow removal
Disable alien shadows in a diagnostic PAL stress build. (`f35158a67`)\
CPU preparation fell 1.0 ms/frame and RDP busy time fell 0.9 ms/frame in the 8× demo.

### Rejected - Alien model removal
Omit most alien models in a diagnostic PAL stress build. (`f35158a67`)\
CPU preparation fell 2.3 ms/frame and RDP busy time fell 6.2 ms/frame in the 8× demo.

### Rejected - Positional alien sound removal
Disable positional alien sounds in a diagnostic PAL stress build. (`f35158a67`)\
CPU preparation fell 3.9 ms/frame and RSP audio time fell 6.3 ms/frame in the 8× demo.

### Rejected - Effects removal
Disable selected effects passes in a diagnostic PAL stress build. (`f35158a67`)\
CPU preparation fell 5.2 ms/frame and RDP busy time fell 5.9 ms/frame in the 8× demo.

### Rejected - One-cycle rendering for nearby aliens
Use one-cycle combine modes for aliens nearer than the start of fog. (`7135bffeb`)\
In the 8× PAL demo, RDP busy time rose from 55.3 to 55.7 ms and CPU time rose 1.4 ms/frame.

### Rejected - Integer walker foot anchors
Use exact integer anchor arithmetic and share trigonometry in walker foot placement. (`7135bffeb`)\
In the 8× PAL demo, alien stage time fell 0.15 ms/frame and whole-frame CPU time fell 0.04 ms/frame.

### Rejected - Deferred scenery height lookup
Delay scenery height sampling until the object is in range, on top of the walker anchor trial. (`7135bffeb`)\
The PAL stress report found no additional timing change.

### Rejected - Global one-cycle rendering
The trial converted two-cycle materials in the renderer and model banks, dropping distance fog and simplifying two-pass effects while retaining copy and fill modes.
Over matched 600-frame windows on a PAL N64 at 320×240, widescreen, and 2× terrain distance, mean RDP busy time fell from 26.03 to 25.42 ms in the standard Greece demo (16.6 presented FPS in both builds) and from 55.28 to 54.52 ms in the 8× alien demo (15.31 to 15.43 presented FPS).

### Rejected - Persistent terrain tile descriptors
Preloaded six terrain texture descriptors and selected them per tile instead of rewriting the active descriptor on most texture-state changes.\
In the 600-frame PAL Greece window, mean RDP busy time fell from 26.02 to 25.71 ms, CPU preparation rose from 27.05 to 27.27 ms, and presentation stayed at 16.6 FPS.

### Rejected - Shorter cache-line creation loops
Used the aligned end address to shorten the loop in the audio-command and general-purpose cache-line creation helpers.\
In the 600-frame PAL Greece window, mean CPU preparation moved from 27.05 to 27.02 ms and graphics task latency from 34.15 to 34.28 ms, with presentation at 16.6 FPS.

### Applied - Scanner row bounds and vehicle marker clipping
Skip off-scanner vehicle markers and use precomputed row limits for the circular pixel mask. (`1464def8f`)\
In the 600-frame PAL Greece window, mean CPU preparation fell from 27.05 to 26.73 ms, and in the 8× alien window it fell from 50.99 to 50.40 ms. In the ares gameplay sample, `SetScannerPixel` calls fell from 432.8 to 8.9 per frame and the sampled framebuffer matched the baseline.

### Applied - Reuse terrain frustum bounds
Compute square cone bounds once per size during terrain drawing and keep the general rectangle test at the boundaries. (`642984862`)\
In isolation, PAL Greece CPU preparation fell from 27.05 to 26.85–26.87 ms across two cold boots. With scanner clipping already enabled, adding frustum reuse raised standard-demo CPU preparation from 26.73 to 26.81 ms at 16.6 FPS. In the 8× alien demo it lowered CPU preparation from 50.40 to 48.56 ms and raised presentation from 15.36 to 15.62 FPS.

### Rejected - Fixed-point alien obstacle probes without layout padding
Replace the double-precision probe coordinate calculation with equivalent Q15 arithmetic. The shorter function shifted downstream code in the outdoor overlay.\
In ares, the probe's self time fell from 0.247 to 0.153 ms/frame, with identical sampled alien trajectories and framebuffer. On the PAL N64, mean CPU preparation rose from 48.56 to 50.02 ms and presentation fell from 15.62 to 15.39 FPS in the 8× alien demo.

### Rejected - Packed building cell cache entries
Store the cell key and cached building index in one word to avoid separate reads and writes on the lookup path.\
In the 600-frame 8× PAL alien window, mean CPU preparation rose from 48.56 to 50.33 ms and presentation fell from 15.62 to 15.34 FPS. The shorter lookup also shifted code later in the outdoor overlay.

### Rejected - Fixed-point alien obstacle probes with layout padding
Pad the shortened Q15 probe to keep downstream symbol addresses identical to the baseline.\
Two cold boots of the same 8× PAL stress ROM measured 46.38 and 49.93 ms of mean CPU preparation, against 48.56 ms in the control. The standard demo stayed at 26.81 ms. Alien positions also diverged late in the full-window ares check, so the first stress gain did not qualify as a repeatable improvement.

### Rejected - Branchless fixed-angle sine lookup
Fold the quarter-wave index and apply its sign with bit operations, keeping downstream symbol addresses fixed. All 65,536 angle inputs selected the original table index and sign.\
In ares, `sins` self time was 1.027 ms/frame at baseline and 1.039 ms/frame in the trial, with identical alien trajectories. The PAL 8× demo measured 50.01 ms of CPU preparation and 15.41 presented FPS, against 48.56 ms and 15.62 FPS in the original control.

### Control repeat - PAL 8× alien stress demo
Cold-boot the same unmodified control ROM used for the alien probe, building cache and sine trials.\
The two control runs measured 48.56 and 50.11 ms of mean CPU preparation and 15.62 and 15.37 presented FPS. The difference spans the packed cache and branchless sine timings, so neither trial demonstrated a repeatable hardware regression or gain.

### Rejected - Shared terrain height interpolation
Interpolate both terrain triangles from their shared diagonal, with padding to hold the baseline code and data addresses.\
In ares, height sampling fell from 0.927 to 0.883 ms/frame while the sampled alien trajectory and framebuffer matched. Mean CPU preparation stayed at 26.81 ms in the standard PAL demo. The 8× trial measured 50.17 ms against the 50.11 ms repeated control, with 15.37 presented FPS in both.

### Control repeat - Current-branch PAL Greece stress demo
Cold-booted `d9b868050` twice with `SC64_PROFILE`, `BOOT_TO_DEMO`, `DEMO_ALIEN_STRESS=8`, `SC64_TRACE_CPU_SPLIT`, and `SC64_TRACE_SIMULATION`. Both 600-update windows (651 through 1250) verified 320×240, widescreen, and 2× terrain distance.
Mean CPU preparation was 51.44–51.53 ms/frame, graphics task latency was 69.21–69.28 ms, RDP pipeline busy time was 55.60–55.71 ms/frame, and presentation was 15.22–15.25 FPS. Scene preparation and simulation consumed about 25.05 and 24.24 ms/frame respectively. The simulation stage containing walker, trigger, and alien updates took 15.30–15.32 ms/frame.

### Rejected - ROM page hints for audio sample DMA
Cache a starting point in the sorted DMA buffer list by ROM page. In ares, `func_80000B14_1714` self time fell from 1.160 to 0.906 ms per swap.
Across two 600-update PAL stress runs, CPU preparation rose to 53.14–53.29 ms/frame and presentation fell to 15.07–15.10 FPS. The trial also shifted linked code and data addresses.

### Applied - Reuse the RDP material across consecutive entity shadows
Reuse the shadow texture and combiner state until the texture changes, keeping draw order and synchronizing before the next material. Both endpoint screenshots matched pixel for pixel in ares.
In two 600-update PAL stress runs, RDP pipeline busy time fell to 55.52–55.54 ms/frame from 55.60–55.71 ms/frame in the controls. Graphics task latency was 69.12–69.20 ms, CPU preparation was 51.49 ms/frame, and presentation was 15.24–15.27 FPS.

### Applied - Pair walker limb and shadow triangles
Emit consecutive walker triangles as F3DEX3 two-triangle commands in the original order. Extend the existing tail padding to keep downstream addresses fixed. The ares start and end frames differed from the control by at most one color value per channel.
Against `e6a5ff1a9` in two cold-boot 600-update PAL Greece demos with 8× aliens, 2× terrain distance, and widescreen, mean CPU preparation fell from 51.49 to 51.29–51.30 ms/frame and graphics task latency from 69.12–69.20 to 68.74–68.97 ms. Presentation moved from 15.24–15.27 to 15.31–15.34 FPS.

### Rejected - Remove walker pipeline syncs around RSP state changes
Removed synchronization around look-at state and detached-limb drawing while retaining synchronization at RDP material changes and preserving downstream code addresses. The start and end frames matched pixel for pixel in ares.
Against `e6a5ff1a9` in two 600-update PAL Greece stress runs, CPU preparation rose from 51.49 to 51.58 ms/frame and RDP pipeline busy time rose from 55.52–55.54 to 55.59–55.63 ms/frame. Presentation was 15.24–15.26 FPS.

### Applied - Reuse ground heights for shadow rays
Reuse the ground height from the building check for alien and walker shadow rays. Skip ray-step divisions when the ray is too short to sample terrain. The ares start and end frames differed from the control by at most one color value per channel.
Against `1ae2079a4` in two 600-update PAL Greece demos with 8× aliens, 2× terrain distance, and widescreen, mean CPU preparation fell from 51.29–51.30 to 51.15–51.18 ms/frame and RDP pipeline busy time fell from 55.48–55.55 to 55.35–55.43 ms/frame. Presentation was 15.31–15.33 FPS.

### Rejected - Skip interpolation on flat terrain triangles
Use direct row and column indexing and return the vertex height when all three vertices have equal height. The height sampler fell from 1.13 to 1.10 µs per call in ares.
Against `1ae2079a4` in the 600-update PAL Greece stress window, the first and third boots measured 51.27 and 51.36 ms/frame of CPU preparation and 15.27 and 15.29 FPS. The second boot measured 47.62 ms/frame and 15.69 FPS on the same ROM. The result did not reproduce against the control's 51.29–51.30 ms/frame and 15.31–15.34 FPS.

### Rejected - Remove zero-scale alien bob writes
Remove two component-height writes that applied a zero scale and use an equivalent integer render offset. Existing symbol addresses and the two sampled ares images matched the control. Alien update self time fell from 37.3 to 29.5 µs per swap in ares.
Against `61d0312d2` in two 600-update PAL Greece stress runs, CPU preparation was 51.15–51.27 ms/frame versus 51.15–51.18, and presentation was 15.28–15.29 FPS versus 15.31–15.33.

### Rejected - Reuse alien activation distances
Calculate the radius once per activation or removal check and skip removal distance checks between eligible updates. Linked addresses and boundary decisions were preserved, but sampled alien types or positions diverged in 15 of 61 ares snapshots late in the demo.
Against `61d0312d2` in two 600-update PAL Greece stress runs, CPU preparation was 51.12 ms/frame versus 51.15–51.18, and presentation was 15.29–15.34 FPS versus 15.31–15.33.

### Control - PAL Greece boss benchmark
Cold-booted `c1d9d5339` twice with `SC64_PROFILE`, `BOOT_TO_BOSS=1`, `SC64_TRACE_CPU_SPLIT` and `SC64_TRACE_SIMULATION` over boss updates 100 through 700 at 320×240, widescreen and 2× terrain.
Presentation was 12.94–12.98 FPS (77 ms per frame), CPU preparation 46.5 ms/frame, RDP pipeline busy 60.6 ms/frame, RSP graphics 44.6 ms and RSP audio 18.7 ms/frame. Diagnostic builds that skipped each pass cut RDP busy time by 23.1 ms (terrain), 11.7 ms (aliens and boss), 7.3 ms (depth-tested effects), 3.4 ms (other effects) and 2.3 ms (shadows). Lighting the ring every frame took 10 ms of CPU.

### Applied - Expansion Pak RDP command FIFO
Give F3DEX3 a 128 KiB output FIFO between the third and second outdoor framebuffers. (`7071c9b41`)\
In the boss benchmark, presentation rose from 12.94 to 13.61 FPS and RSP graphics time fell from 44.6 to 29.2 ms/frame. 64 KiB and 256 KiB gave 13.61–13.62 FPS; 16 KiB at the same address matched the control. The standard PAL demo stayed at 16.6 FPS with RDP busy 25.97 → 24.91 ms and CPU 27.43 → 27.97 ms (combined with the next two changes).

### Applied - Boss-phase third framebuffer and immediate dispatch
Treat the boss phase like normal outdoor gameplay for the third framebuffer and scheduler wake-up. (`d818a40db`)\
Boss benchmark presentation rose from 13.67 to 15.38–15.39 FPS (73.0 to 64.9 ms per frame) over two boots. Immediate dispatch alone measured 13.69 FPS.

### Applied - Unchanged extended terrain ring colors
Stamp each 2× ring slot and relight only changed tiles during lighting fades; share the slope cache with the scroll edges. (`aed95732f`)\
Boss benchmark CPU preparation fell from 47.8 to 39.8 ms/frame; presentation moved from 13.61 to 13.67 FPS.

### Rejected - Coarse outer terrain band at 2× distance
Extend the 3× coarse outer band to 2× terrain distance.\
Boss benchmark RDP busy time fell only from 54.69 to 54.53 ms/frame (13.67 to 13.69 FPS).

### Rejected - Non-antialiased translucent effects
Replace the antialiased translucent render modes in the effects code with their non-AA equivalents.\
Boss benchmark RDP busy time was 54.82 ms/frame against 54.86 ms after `d818a40db`, at 15.38 FPS.

### Rejected - Non-antialiased alien and boss models
Draw complex objects with `G_RM_ZB_OPA_SURF2` instead of `G_RM_AA_ZB_OPA_SURF2`. Left out because model edges lose RDP coverage antialiasing; it remains an option if that is acceptable.\
Boss benchmark RDP busy time fell from 54.86 to 51.86 ms/frame and presentation rose from 15.39 to 15.84 FPS.

### Applied - Skip the water surface in boss fights
Skip `DrawVtxBufferWater` in the boss phase, where no arena shows water. (`7c0546d2f`)\
Over two boss-benchmark boots, presentation rose from 15.38–15.39 to 15.49 FPS, CPU preparation fell from 40.0 to 38.3 ms/frame and RDP busy time from 54.9 to 54.3 ms/frame.

### Rejected - LUT-free folded polynomial sine
Replace the `sins` table lookup with a quadrant fold and a three-term odd polynomial in single precision (maximum error 3.6 LSB against the true sine; `coss` still calls `sins`).\
In the PAL boss benchmark against `7c0546d2f`, CPU preparation was 38.52 ms/frame against 38.34–38.38 ms and presentation 15.46 FPS against 15.49. The changed values also altered the fight (RDP busy 53.1 against 54.3 ms/frame).

### Control - PAL Greece 8× alien demo, hardware stage split
Cold-booted `fda41daf9` twice with `SC64_PROFILE`, `BOOT_TO_DEMO`, `DEMO_ALIEN_STRESS=8`, `SC64_TRACE_CPU_SPLIT` and `SC64_TRACE_SIMULATION` at 320×240, widescreen and 2× terrain (updates 651 through 1250).
Mean CPU preparation was 51.49–51.64 ms/frame, graphics task latency 64.9–65.0 ms, RDP pipeline busy time 51.6–51.7 ms/frame and presentation 15.77–15.81 FPS. Temporary marker builds split the frame further. Scene: terrain 7.6, light clear and shadows 2.8, walker legs 1.5, trees, vehicles and buildings 2.0, alien models 1.3, forces, beacons and water 1.8, Z-buffered effects 2.5, `func_800E6A38_F59E8` 1.0 and the scanner and HUD 4.1. The HUD split into the scanner slot loop 1.08, scanner drawing 0.24, `DrawStatusBars` 1.47 and messages and weapons 1.17. Simulation stage 3: `func_8007AAEC_89A9C` 11.5 (`func_8007D690_8C640` 5.7, `func_8007FDD8_8ED88` 4.7, `ProcessAliens` 0.8), walkers 1.5 and `func_800FB504_10A4B4` 1.7 (all in ms/frame). An execution trace ([tools/ares-trace-profile](../../tools/ares-trace-profile)) counted 1.29 million instructions per update against about 4.8 million CPU cycles, so data-cache misses dominate this workload.

### Rejected - IDO -O3 for the terrain file
Compile `BF9C0.c` at -O3, which inlines the static terrain helpers.\
In ares, executed instructions fell only 0.45% and instruction-cache misses rose by 590 per update. On the PAL 8× alien demo, CPU preparation rose from 51.49–51.64 to 52.09 ms/frame.

### Applied - Allocated alien slot bitmap
Track allocated alien slots in a bitmap and skip free slots, whose `typeIndex` is `ALIEN_NULL`, in the scanner, `ProcessAliens`, the collision flag pass and the slot classifier. The classifier's second pass now reuses the first pass's results. (`16eddfa8d`)\
Alien and vehicle state matched the control at eight ares checkpoints. On the PAL 8× alien demo, CPU preparation fell from 51.49–51.64 to 51.01–51.02 ms/frame and presentation rose from 15.77–15.81 to 15.87–15.90 FPS over two cold boots.

### Rejected - Free slot skip in `func_800862B4_95264`
Apply the slot bitmap to the line-of-fire alien search.\
Over two PAL 8× cold boots, CPU preparation was 51.11–51.15 ms/frame against 51.01–51.02 ms. Simulation fell 0.05 ms, but scene time rose 0.2 ms after the code layout shifted.

### Applied - Free slot skip in the collision bookkeeping pass
Apply the slot bitmap to the first loop of `func_8007FDD8_8ED88`. (`5a49f5724`)\
Alien and vehicle state matched at eight ares checkpoints. Over two PAL 8× cold boots, simulation fell from 23.40–23.42 to 23.21–23.27 ms/frame and CPU preparation from 51.01–51.02 to 50.94–50.97 ms/frame.

### Control - PAL Greece 8× alien demo, simulation sub-splits
Temporary marker builds on top of `5a49f5724` split the 8× alien demo further over 600-update windows on the PAL console. In the collision pass `func_8007FDD8_8ED88`, the bookkeeping loop took 0.34 ms/frame and the active-alien `ResolveAlienCollisions` loop 3.87 ms. Of that loop, `func_800831A4_92154` (eight-direction obstacle probes) took 2.02 ms and `func_800836D0_92680` 0.49 ms. In `func_8007D690_8C640` (6.0 ms with markers), the type update callbacks took 3.5 ms and `func_800800E4_8F094` 0.8 ms. `func_80080510_8F4C0`, `func_8008199C_9094C`, `func_80081390_90340` and alien sound requests each took under 0.35 ms. The shadow block split into the light clear and setup 0.27, alien shadows 0.74, vehicle shadows 0.33, walker shadows 0.62 and non-Z-buffered effects 0.68 (ms/frame). An average of 10 sound effects play during the window, including 3.4 scout buzzes.

### Rejected - Building tile key bitmap
Record each tile key entered in the building hash table in an 8 KB bitmap, so `FindActiveBuildingAtTile` returns at once for tiles without an entry instead of probing.\
`FindActiveBuildingAtTile` executed 16.0k instructions per update in ares, up from 14.6k, because the existing cell cache already answers most calls. One PAL 8× boot measured 50.91 ms/frame of CPU preparation against 50.94–50.97 ms.

### Rejected - Dithering off
Force color and alpha dithering off in every render state (Kaze's optimization notes cite about 15% less frame time).\
The frame changed in 81,000 pixels in ares, but on the PAL 8× alien demo RDP pipeline busy time stayed at 51.48 ms/frame against 51.44–51.49 ms, and presentation stayed at 15.86 FPS. The console's RDP does not spend extra cycles on dithering here.

### Superseded - Antialiasing off build option
Replaced by the pause menu setting below. `BH_NO_AA` mapped the antialiased render modes used by the game's code to their plain equivalents (ROM model display lists keep their own modes). It is off by default because polygon edges become visibly stair-stepped.\
Over two PAL 8× alien cold boots, RDP pipeline busy time fell from 51.44–51.49 to 45.98–46.00 ms/frame, RSP graphics time from 31.0 to 27.7 ms, graphics task latency from 64.4–64.6 to 61.9–62.0 ms and CPU preparation from 50.94–50.97 to 49.80–49.81 ms. Presentation rose from 15.86–15.91 to 16.34–16.35 FPS. The faster frames change the demo replay's timing, so after update 651 the window covers a slightly different fight.

### Control - PAL 8× alien demo, HUD RDP cost
Diagnostic builds on top of `5a49f5724` removed parts of the HUD. Without `DisplayScanner`, RDP pipeline busy time fell from 51.44–51.49 to 48.70 ms/frame (the music also changed, because the scanner triggers it). Without the scanner disc's three 48×48 translucent quads, it fell to 50.03 ms, about 0.25–0.3 ms per quad. Skipping `DrawStatusBars` changed simulation time as well, so that run is not comparable.

### Rejected - Explicit 1-cycle mode for the scanner
Set `G_CYC_1CYCLE` before the scanner quads in case they inherited 2-cycle mode.\
ares frames were pixel-identical and RDP busy time was 51.39 ms/frame against 51.44–51.49 ms. The quads were already drawn in 1-cycle mode.

### Rejected - Obstacle probe fast path
Return "all clear" from `func_800831A4_92154` without probing when no tile within the probe radius has a building and the alien's vertical span covers the tile corner heights there.\
Alien and vehicle state matched at all eight ares checkpoints, but PAL simulation time rose from 23.21–23.27 to 23.91 ms/frame. The test rarely succeeds in the demo, so the extra building and corner lookups are overhead.

### Rejected - Uncached display list writes
Write the main and effect display lists through their KSEG1 alias (Kaze: write-only CPU buffers in uncached RAM). The legacy line pass's secondary-list scan needed the same alias, or it looped over 512 MB and hung.\
PAL CPU preparation was 51.03 ms/frame against 50.94–50.97 ms. Uncached stores cost about as much as the line fills they avoid.

### Rejected - Display list cache lines created ahead of the cursor
Before each `DrawScene` pass, create (Create Dirty Exclusive) the next 2 KB of display list lines beyond a per-frame high-water mark.\
PAL scene time rose from 25.3 to 26.2 ms/frame. Creating 128 lines at a time evicts data the passes still use from the 8 KB data cache.

### Applied - Pause menu antialiasing setting turns off RDP antialiasing
With the menu's antialiasing off, `SendOutdoorDisplayList` rewrites the frame's antialiased render modes to their plain equivalents before handing the outdoor frame to the scheduler, and keeps the shared static lists in step. Previously the setting switched only the VI filter. The function is last in the outdoor overlay, has no data, and replaces an `osSendMesg` call of the same size, so no symbol moves. `BOOT_TO_DEMO_AA_OFF` starts the demo benchmark with the setting off.\
On the PAL 8× alien demo with antialiasing on, CPU preparation was 51.00 ms/frame and presentation 15.91 FPS, against 50.94–50.97 ms and 15.86–15.91 FPS. With it off, RDP pipeline busy time fell to 39.32 ms/frame, RSP graphics time to 24.1 ms, graphics task latency to 60.3 ms and CPU preparation to 46.07 ms, and presentation rose to 16.62 FPS. The rewrite scans about 30 KB of display list per frame. A first version selected each render mode at run time through the `G_RM_AA_` macros, which grew code at every call site and raised CPU preparation to 51.9–52.6 ms with antialiasing on.

### Control - Frame rate limits in the PAL 8× alien demo
Outdoor presentation is capped at three fields per frame (`OUTDOOR_FRAME_INTERVAL`), or 16.67 FPS on PAL. With the pause menu's antialiasing off, the demo already runs at 16.62 FPS, so further savings add only headroom unless CPU preparation and RDP time both drop below about 40 ms (two fields). With antialiasing on (`31c3c57aa`, 15.91 FPS), 89 of the 600 window frames took more than 65 ms. RDP busy time averaged 55.6 ms in those frames, exceeded 58 ms in 109 frames and CPU preparation exceeded 58 ms in 39, so most four-field frames come from RDP peaks. Inclusive instruction counts from the execution trace put 1,600 `sins` calls, 839 `GetTerrainHeightFixed` calls and about 50k instructions of player-vehicle collision checks in each update.

### Applied - Alien-arrival darkening on the RDP
When an alien wave arrives, `func_800BED30_CDCE0` darkens the scene for 75 frames. Each step recolored the whole extended terrain ring in `UpdateTerrainRingColors`, about 1,600 slots and 274k instructions per update, at about 12 ms of CPU per frame on the console. The darkening scales every channel by one factor, so the ring colors no longer include it: `SetTerrainCombine` multiplies the terrain by a primitive color in the second combine cycle while a fade is active, and the fade steps only update that factor (`UpdateTerrainFade`). Outside a fade the terrain combine mode is unchanged. Pads after the three edited functions keep every code address fixed.\
In ares, mid-fade frames differ from the control by at most 11/255 per channel from rounding. On the PAL 8× alien demo, over gameplay frames 830–930 (the wave arrival), stage 5 fell from 10.70 to 1.24 ms/frame, CPU preparation from 53.6 to 43.8 ms, the mean frame period from 66.3 to 63.5 ms and frames over 65 ms from 38 to 17. Over the measured window, CPU preparation was 50.35 ms/frame against 51.00 ms.

### Applied - No full terrain recolor on alien deaths and building collapses
`func_800B8D80_C7D30` registers a scorch mark and is called for every alien death and building collapse. It then reloaded the whole terrain ring (`ReloadTerrainRing`), recoloring every slot: a single-frame spike of about 15 ms at 2× terrain distance. None of its callers change heights, so it now only calls `UpdateTerrainRingColors`, which recolors the slots whose stamps were cleared. Two fixes make that exact: the effect loop of `UpdateTerrainRingColors` now goes through the ring's scroll offsets (retail used the window position, correct only right after a reload), and `prepareTerrainBaseColors` updates only the cached base colors under changed landscape cells (`UpdateChangedTerrainBaseColors`). When the window scrolls over unchanged colors, `ShiftTerrainBaseColors` moves the cached base colors still covered and computes only the new rows and columns, instead of all about 1,600.\
In ares, the cached base colors match the control at every gameplay update from 600 to 1500, and the alien and vehicle state matches. On the PAL 8× alien demo (two runs), the longest CPU frame fell from 74.7 to 68.6 ms, frames over 65 ms from 160 to 154 and 153, and CPU preparation from 50.35 to 50.26–50.31 ms/frame (15.93 to 15.97–15.98 FPS). Outside data moved by 0x2000, keeping its phase.

### Control - What the remaining long frames wait on (PAL 8× alien demo, AA on)
With the RDP counters read for the frame itself (the earlier classifier read the next frame's), 131 of 154 frames over 65 ms have more than 57 ms of RDP pipe time, and only 3 are CPU-only. In the worst stretch (frames 1470–1600: large aliens near the camera), RDP pipe time averages 63.4 ms; texture loads are 1.7 ms of it.
- **Cycle mode is not the limit.** Terrain or aliens forced to one-cycle mode (no fog) changed RDP time by under 0.5 ms. The Z-buffer (0x3DA800) and both framebuffers (0x4C0000, 0x700000) are already in separate RDRAM banks.
- **Per-section cost** (one section dropped from the display list per frame, in rotation, against frames with none dropped; mean over the run): terrain 10.6 ms, player vehicle 2.3, gates and effects on water 2.3, legs 3.4, buildings 3.0, aliens 3.0, trees 2.0, shadows 1.3, water 1.1, scanner 1.1.
- **Rejected - near-to-far terrain order.** Four distance bands, drawn nearest first: RDP 40.2 → 40.0 ms, CPU +2.2 ms, long frames 154 → 172. Depth-test failures save little.
- **Far terrain.** Dropping terrain tiles over 10 tiles from the camera (a thin strip at the horizon in screenshots) cut RDP by 5.6 ms, RSP by 5.7 ms and CPU by 2.4 ms per frame, and long frames from 154 to 44. Drawing blocks beyond half the 2× radius with the 3× mode's coarse quads (half the triangles) gave only RDP −0.7 ms and 139 long frames, so the cost is not simply triangle count.

### Control - F3DEX3 features for terrain (PAL 8× alien demo, AA on)
`SC64_TRACE_F3DEX3` adds F3DEX3's default counters to each profile frame line, from the footer the microcode leaves at the end of the yield buffer (`D_80160B00`): vertices, triangles started on the RSP, triangles drawn, rectangles, and RSP cycles stalled on a full RDP FIFO. `tools/ares-trace-profile/f3dex3_counters.js` reads the same footer in ares. The profiling microcode variants (A/B/C) were not built: armips is not in the toolchain.
- **Counts.** A median frame processes 5,014 vertices and starts 3,301 triangles, of which 1,660 are drawn. The RSP stalls a median 6.1 ms per frame on a full RDP FIFO, so RSP-only savings (such as reusing vertex rows between strips) would not shorten frames.
- **Far terrain** (over 10 tiles from the camera) is about 1,360 vertices, 800 started and 520 drawn triangles per frame. Drawing it in a separate pass: as is, RDP 39.9 ms; with Z off, 38.2; vertices but no triangles, 35.7; not at all, 34.6. Its triangles cost about 4.2 ms of RDP time, roughly 500 RDP cycles each, though they cover little of the screen (2% visible at update 900), and only 1.7 ms of that is Z-buffer traffic.
- **Rejected - `SPAlphaCompareCull` for fully fogged terrain.** Removes about 48 drawn triangles: RDP −0.4 ms, frames over 65 ms 138 → 125. Not exact: the sky backdrop texture, not the fog color, is behind the horizon, so culled triangles would show it.
- **Control - triangle snakes.** Terrain with `SP2Triangles` instead of `SPTriSnake`: RDP 40.1 → 40.0 ms, no measurable difference.
- **Not applied - coarse terrain at 2×.** The 3× mode's coarse quads on whole blocks over 10 tiles from the camera (roads at full detail) remove 118 drawn triangles: RDP −0.8 ms, frames over 65 ms 138 → 119. Reaching most of the 4.2 ms needs partial blocks and mixed-texture tiles drawn coarse, which changes how distant terrain looks.

### Applied - EU link order and outdoor data phase on US
Use the EU object order in `link_order.us.txt` and the same outdoor data cache phase (0xA20, was 0x1680), so both builds share one layout. US code after `53F0.c` and all outdoor code and data sit 0x30 below EU's.\
In the ares US Greece walk (10 s, 200 frames, one run each), CPU work rose from 25.41 to 26.67 ms/frame: the order alone measured 26.62 ms and the phase alone 25.45 ms. Not measured on hardware. Most of the rise is `func_80000B14_1714` (the sample DMA callback) and the ADPCM loader in `load.c` that calls it now sharing instruction cache indexes (0x17C4-0x19EC). The EU build has the same overlap, because core code has grown since its order was tuned.

### Applied - Sample DMA callback moved away from the ADPCM loader
Move `func_80000B14_1714` to just before `func_800044D4_50D4` in `1050.c`, a position chosen by replaying US and EU execution traces with the callback in each slot of the file. Only code inside `1050.c` moves.\
In the ares Greece demo (600 updates, one run each), mean CPU preparation fell from 30.26 to 29.36 ms on EU and from 29.75 to 28.94 ms on US, and instruction cache fills over 100 updates fell 19% and 17%. US is back to about where it was before it took the EU order: 28.85 ms in the demo, and 25.41 then against 25.55 ms/frame now in the Greece walk. Not measured on hardware.

### Reverted - Reduced antialiasing modes for opaque outdoor surfaces
Reverted because edges inside models become jagged and very thin objects, such as aerials, break up. The results below that are measured "against the reduced antialiasing change", and the boss work after it, were taken with it in place.\
It used the `G_RM_RA_*` forms of the opaque antialiased render modes in the outdoor overlay, the core code it shares and the ROM model display lists (`tools/f3dex3_assets.py`). They write the same coverage for the VI's edge filter, but the RDP no longer reads the framebuffer back for every opaque pixel. Only constants change, so no code or data moves. In ares (Angrylion), eight matched demo frames differed by more than 16/255 in 0.6–2.9% of pixels, along polygon edges and seams.\
Two cold boots per build unless noted. On the PAL 8× alien demo, RDP pipeline busy time fell from 51.67 to 45.14–45.20 ms/frame, RSP graphics time from 31.0 to 27.7 ms, graphics task latency from 64.9–65.1 to 60.7–60.8 ms and CPU preparation from 51.46–51.50 to 50.51–50.64 ms. Frames over 65 ms fell from 94–97 to 7–10 of 600, and presentation rose from 15.77–15.82 to 16.56–16.58 FPS (the cap is 16.67). In the Greece boss benchmark (one control boot), RDP busy time fell from 54.34 to 47.83 ms, frames over 65 ms from 117 to 49–50, frames over 85 ms from 16 to 2–3, and presentation rose from 15.47 to 16.14–16.15 FPS. The code's modes alone gave 46.38 ms and 16.52 FPS in the demo; the model lists gave the rest. With the pause menu's antialiasing off, the demo ran at 16.61 FPS with 38.41 ms of RDP busy time and no frame over 65 ms.

### Rejected - Reduced antialiasing for alpha-edge models
Also drop the framebuffer read from the `G_RM_AA_ZB_TEX_EDGE` modes in the ROM model display lists. Left out because cut-out edges lose their blend with the background for little gain.\
On the PAL 8× alien demo (one boot), RDP busy time was 44.67 ms/frame against 45.20 ms and presentation 16.61 FPS against 16.58.

### Rejected - Terrain tiles drawn without the depth read
Terrain can only be hidden by other terrain past a slope that faces away from the camera, so tiles nearer than the closest such slope can drop `Z_CMP` in any draw order. A pass over the queued tiles found that distance each frame, and each texture batch drew its two groups with separate render modes.\
On PAL hardware (one boot each, against the reduced antialiasing change), terrain CPU time rose 1.6–1.7 ms/frame. RDP busy time fell from 45.20 to 44.43 ms in the 8× alien demo, where frames over 65 ms rose from 7–10 to 14, and from 47.83 to 46.30 ms in the boss benchmark (16.15 to 16.19 FPS). Dropping the depth read from all terrain, which is not correct, sets the upper bound: 41.63 ms in the demo and 42.64 ms and 16.30 FPS in the boss benchmark.

### Rejected - Alpha compare for particles and smoke
Drop fully transparent pixels (about half of each sprite) in `DrawZBufferedEffects`' particle and smoke passes with `G_AC_THRESHOLD` and a blend alpha of 1. No existing address moved.\
Over two boss-benchmark boots, RDP busy time was 47.87–47.88 ms/frame against 47.83–47.84 ms and presentation 16.14–16.15 FPS in both. One of two 8× alien demo boots measured 46.46 ms of CPU preparation, but the repeat gave 50.60 ms against 50.51–50.64 ms: this ROM occasionally boots into a faster replay, so repeat any single demo result that looks this good.

### Control - Effects in the PAL Greece boss benchmark
With reduced antialiasing, every frame over 65 ms in the window has more than 57 ms of RDP time. The fight repeats closely between boots, so 40-frame averages can be compared until a change alters it.
- **Removing `DisplayFXOnWater`** (all depth-tested effects) cut RDP busy time from 47.83 to 39.23 ms/frame, and from 50–64 to 33–40 ms in the worst early stretches. Frames over 65 ms fell from 49 to 5 and presentation rose to 16.58 FPS.
- **By pass:** without the flat particles, 42.89 ms and 26 long frames; without the smoke, 44.32 ms and 30. Skipping the effect loop that draws the spark lines changed the fight, so it is not comparable.
- **Cycle mode is not the limit.** Forcing the smoke and flare passes to one-cycle mode gave 47.74 ms.
- **Sprite shape.** The particle textures are 26–66% transparent, but the corners that could be clipped without changing a pixel are only about 7–19% of each quad. Fewer or smaller overlapping particles would help, but would change how the effects look.

### Applied - Skip terrain hidden behind a boss arena's rim
Boss arenas are craters, and up to half of the 2× terrain window lies outside the rim. `MapArena` (`CFE30.c`) finds the lowest way out of the arena once per fight; while the camera is inside and below it, 4×4 blocks that are wholly outside and below it are marked as not visible in the terrain visibility cache, so they are not lit, queued or drawn. The Comet's boss is not in a crater and is left out. The terrain needs 2× or 3× distance. No code address moved.\
Two PAL Greece boss-benchmark boots each: presentation rose from 16.14–16.15 to 16.24 FPS, frames over 65 ms fell from 49–50 to 40 and over 85 ms from 2–3 to 0, CPU preparation from 35.4 to 33.1–33.2 ms/frame and RDP busy time from 47.8 to 45.7–45.8 ms. Mapping caused no visible spike. One boot each of the other craters: Java 16.58 FPS in both (RDP 42.29 → 41.86 ms, CPU 36.93 → 36.42), America 16.62 in both (41.45 → 41.63, 36.42 → 36.75) and Siberia 16.46 → 16.48 (37.08 → 36.38, 36.25 → 35.37). In ares, 17 of 18 sampled Java, America and Siberia frames were pixel-identical and the other had been captured on a different update. Greece and the Comet matched apart from capture timing.

### Control - What else runs during boss fights
An ares execution trace of 60 updates of the Greece boss fight counts 1.09 million instructions per update. Trees, buildings (except on the Comet), beacons, shield walls, water and Greece's ambient effect are already skipped in the boss phase. The unguarded leftovers are small: `DisplayDeadVehicles` 2,400 instructions, `DisplaySignposts` 1,300. `DisplayFXOnWater` cannot be skipped, because it draws every depth-tested effect (explosions, smoke, sparks), and `DisplayFXUnderWater` only loads a matrix. `func_800C978C_D873C` also draws ground decals.

### Applied - Reuse the held sky palette fade in boss fights
`func_800BED30_CDCE0`'s fade is held at step 60 for a whole boss fight, and it recomputed the same 256 darkened sky colors every frame (about 36,000 instructions). `FadeSkyPalette` (`CFE30.c`) skips the loop while the fade step, the source palette and the last result are unchanged; the palettes are hashed because Java, Siberia and the screen flashes also write them. A pad keeps every other code address fixed.\
Over two PAL Greece boss-benchmark boots, CPU preparation fell from 33.1–33.2 to 32.2 ms/frame. Presentation was 16.25–16.26 FPS against 16.24 and frames over 65 ms 37–38 against 40, since the RDP limits these frames. The 8× alien demo was unchanged (16.58 FPS, 50.54 ms).

### Control - Building cost at 1×, 2× and 3× terrain distance
A temporary PAL hardware benchmark pinned the player at ten viewpoints in America stage 1 (the spawn point, five chosen for dense buildings, four random), at 320×240 widescreen with antialiasing on. Each was measured at every distance with the simulation frozen, with and without the `func_80118774_127724` call; the RSP and RDP costs are the difference. One boot per camera mode and about 14 frames per condition. Averaged over both cameras: 5.7, 15.7 and 23.1 buildings drawn at 1×, 2× and 3×, 5.9, 10.8 and 14.2 ms of RDP pipeline busy time (22%, 29% and 32% of it), 4.5, 8.4 and 11.7 ms of RSP graphics time, and 1.0, 2.4 and 4.0 ms of CPU time in the function.\
The worst view cost 19.9, 26.7 and 33.7 ms of RDP time. The near camera cost more than the far one at 3× (18.4 against 10.0 ms). Total CPU preparation rose by 1.3, 5.5 and 9.1 ms with buildings on, more than the function takes; memory contention with the longer graphics task is the likely cause, but was not isolated. With the simulation running, presentation averaged 16.6, 16.4 and 15.8 FPS, and the slowest view 16.6, 14.3 and 11.3 FPS. The busiest frame used 235 matrices at 3×, against the 277 at which the game starts to cut drawing short.

### Control - What makes buildings expensive
The same America stage 1 benchmark at 3×, with each variant applied to frozen frames on PAL hardware. Over the eight busier views with the near camera, buildings cost 22.9 ms of RDP pipeline busy time and 18.9 ms of RSP graphics time (one boot).\
- **Textures.** Every building texture load and palette load removed: RDP −1.1 ms (5%). This is the ceiling for batching by type, atlases and intensity textures. Each model already uses 2–9 textures, nearly all 32×32 CI4. Drawing in type order, with the loads kept, was 1.0 ms slower.
- **Render modes.** No antialiasing −0.6 ms, one-cycle without fog −0.4, no Z-buffer −1.4, `SURF` instead of `INTER` −0.2.
- **Order.** Nearest first ±0 (the test repeated the setup commands per building), farthest first +3.0, buildings before the terrain −1.2.
- **Geometry.** With almost no triangles filled, 10.1 ms of RDP and 11.4 ms of RSP time remain. The models have little to remove: 300 vertices are loaded for 284 distinct ones per building (weighted by the types in the stage), and no coplanar neighbors with the same material and continuous texture coordinates were found to merge. Ambient light only: −0.3 ms of RSP time.
- **Hidden buildings.** Flat-color ID frames in ares (20 views, near and far camera) show that 81% to 84% of the buildings drawn at 3×, and 76% to 77% at 2×, have no visible pixel. Of 464 drawn at 3×, 220 are outside the screen, which `IsRectangleVisibleFromCamera`'s wide cone lets through. Terrain alone hides few.

Ten views per camera, one boot each, using lists of buildings to skip made offline (milliseconds per frame for buildings, near / far camera):

| | Drawn | RDP | RSP | CPU preparation |
|---|---|---|---|---|
| All, as now | 21.4 / 25.1 | 17.6 / 9.9 | 15.0 / 8.1 | 9.0 / 8.9 |
| Skip off-screen | 17.4 / 7.0 | 17.1 / 8.1 | 14.4 / 5.4 | 8.5 / 6.2 |
| Also skip those behind buildings | 9.5 / 6.6 | 11.5 / 7.9 | 7.7 / 5.2 | 6.9 / 6.1 |
| Only visible (ideal) | 4.0 / 4.1 | 6.9 / 6.6 | 4.2 / 3.8 | 5.5 / 5.3 |

The occluders were each building's bounding box at 75% size. No visible building was skipped in the 20 views. An offline 64-column skyline (nearest first, highest occluder slope per column) finds 72 of the 78 that the ray test finds, in at most about 350 column steps per frame. The cost of the test on the console is not included or measured. Bounding boxes at 90% hid two visible buildings in the ray test, so occluder boxes should come from the models.

### Applied - Skip buildings that cannot be seen
`FindDrawnBuildings` (`CFE30.c`) decides which buildings `func_80118774_127724` draws. It drops the ones off the screen, then goes from near to far with a 64-column skyline of the solid boxes of nearer buildings and drops the ones wholly below it. `tools/building_bounds.py` makes the table of bounds and solid boxes from the models. Buildings with an action, bridges and the ones at the player's position are never dropped, and dropped ones in the original window still register their doors and ask for their heightmap. It is off in cutscenes and earthquakes. No code or data phase moved.\
Ten America stage 1 views per camera on PAL hardware, one boot each. Building cost on frozen frames, in ms per frame, before → after:

| Camera, distance | Drawn | RDP | RSP | CPU preparation | In the building draw |
|---|---|---|---|---|---|
| Near, 2× | 14.3 → 8.9 | 12.9 → 10.0 | 10.5 → 7.4 | 5.3 → 3.5 | 2.2 → 2.2 |
| Near, 3× | 21.4 → 12.5 | 17.8 → 13.6 | 15.5 → 10.0 | 9.0 → 7.5 | 3.7 → 3.3 |
| Far, 2× | 17.2 → 9.0 | 7.8 → 7.1 | 6.4 → 5.0 | 5.7 → 4.4 | 2.5 → 2.1 |
| Far, 3× | 25.1 → 10.8 | 10.1 → 8.7 | 8.0 → 6.0 | 8.9 → 6.9 | 4.2 → 3.2 |

With the simulation running, the near camera went from 16.10 to 16.64 FPS at 2× (no view below the cap, from three) and from 15.43 to 15.70 at 3×; the far camera from 16.41 to 16.65 and from 16.37 to 16.36. The Greece demo has few buildings to drop: CPU preparation rose from 28.29 to 28.80 ms, with the same 16.63 FPS and RDP time.\
In ares, flat-color ID frames of 110 random views over all five levels at 3× showed no visible building dropped (236 of 841 dropped), and the door triggers were the same in 16 states with it on and off. The first version tested every corner of every building in the window and interleaved the cone test, which cost 1 ms more at 3×.

### Control - GPU time per frame, and what it is made of
Builds now count the time from a graphics task's first RSP start to its RDP completion (see [summercart64.md](summercart64.md)). On `aa188e9df` it equals RDP pipeline busy time within 0.4 ms in every benchmark, so the RSP and the scheduler leave no gaps to recover. The logged graphics task latency is 11 to 17 ms longer only because its end is read late.

| PAL N64, 2× terrain, widescreen, AA on | CPU | GPU | FPS |
|---|---|---|---|
| Greece demo | 28.2 ms | 25.0 ms | 16.63 (cap) |
| 8× alien demo | 48.0 ms | 48.7 ms | 16.14 |
| Greece boss | 32.6 ms | 52.2 ms | 15.70 |

A temporary build then froze real frames (10 boss, 12 demo) and replayed their RDP commands with one change each, which repeats within about 0.5 ms. Mean change in RDP time, boss / demo:
- **Whole classes:** no terrain −8.8 / −8.2 ms, no antialiased opaque models −12.7 / −7.6, no depth-tested translucency −9.8 / −3.3, no other translucency −2.3 / −1.6, no rectangles −0.7 / −0.9.
- **Terrain:** without the depth compare −3.4 / −2.5, without the depth write −1.0 / −0.3, one-cycle −0.3 / −0.3. It covers almost exactly one screen of pixels, so it has next to no overdraw.
- **Not limits:** Z-buffer in its own RDRAM bank −0.2 / 0.0, every material one-cycle −0.5 / −0.5, and in one boss frame no dithering −0.1 and point sampling −0.2.
- **State:** leaving out every repeated render mode, tile, sync and texture load −0.7 (demo), the most that better batching can give. All texture loads together are −0.9 / −1.4. The color clear is 0.9 and a full-screen fill 0.87 whatever the image's shape or pixel size.

### Applied - RDP command FIFO in its own RDRAM bank
Move the 128 KiB FIFO from 0x806C0000, which shares a 1 MiB bank with the third framebuffer and the expanded terrain's vertices, to 0x80500000, where nothing else that the RDP uses is.\
One PAL boot each. RDP busy time fell from 48.39 to 48.03 ms/frame in the 8× alien demo and from 52.04 to 51.70 ms in the Greece boss benchmark (48.07 to 47.86 ms with the next change), and stayed at 24.8 ms in the standard demo. Moving the Z-buffer to a bank of its own as well, away from the level's models, gained nothing.

### Applied - Boss arena terrain without depth reads
Terrain can only be hidden by other terrain if a line of sight comes up through the back of a triangle on the way. `DrawUnhiddenArenaTerrain` (`CFE30.c`) finds the tiles with a triangle that faces away, notes how near the nearest one is in each of 64 columns of the view, and draws the tiles that none of them can hide first, writing depth but not comparing it. The rest are drawn as before. In an arena that leaves 89% of the terrain's scanline spans and 97% of its pixels without a depth read. It needs 2× terrain distance and is only used in boss fights: a simulation on the standard demo's hills would free 32% of the spans, for about as much CPU time as RDP time. No code address moved.\
One PAL boot per build and arena:

| Boss benchmark | RDP | CPU preparation | FPS |
|---|---|---|---|
| Greece | 52.04 → 48.07 ms | 32.6 → 35.3 ms | 15.70 → 15.98 |
| Java | 49.31 → 45.17 ms | 36.5 → 39.3 ms | 16.47 → 16.54 |
| America | 45.55 → 40.36 ms | 36.6 → 39.2 ms | 16.57 → 16.59 |
| Siberia | 40.56 → 36.67 ms | 35.4 → 38.5 ms | 16.33 → 16.39 |

These builds do not have the FIFO move. The RDP limits these fights, so the frame rate rises although the CPU does more.\
In ares, 64 frames over the four arenas matched the control: 107 pixels of one differed by 2/31 or less, and 5 of another by up to 12/31.

### Rejected - Cheaper tests for unhidden arena terrain
Three versions of the above that need less CPU time, measured by the share of spans they free in ares. Sixteen fixed sectors instead of view columns: 48%. The view columns with whole runs of tiles tested at once: 70%. A convex bowl of tiles found once per fight, used while the eye is over the floor: 24%, because most spans are on the walls. Keeping a result for as long as the eye stays within half a tile and 6.6 degrees freed 83%, but the camera left that range on most of 40 traced updates.

### Applied - Leaner terrain queueing and draw loops
`CollectTerrainTileRegion` and `DrawTerrainTextureBatches` (`BF9C0.c`) took about 72 and 110 instructions per tile, much of it reloading globals, recomputing map addresses and building nearly constant commands. Keep the cursor and the list pointers in locals, step the camera cone's two plane values along each row, and add the few bits that change to commands made once.\
In ares, the terrain display lists are identical in 150 demo updates at 2×, 90 at 3× and 90 of the Greece boss fight, frames match at 1×, 2× and 3×, and the demo executes 27,000 fewer instructions per update for them (121,000 to 94,000). One PAL boot each: CPU preparation fell from 27.90 to 27.09 ms/frame in the standard demo, from 47.93 to 47.32 ms in the 8× alien demo and from 35.29 to 34.55 ms in the Greece boss benchmark. The code after them moved by 0x290 bytes. Keeping it in place, with the draw loop at the end of the overlay, measured the same (27.06, 47.26 and 34.81 ms).

### Control - Where these changes leave the 30 FPS target
Mean milliseconds per frame on a PAL N64 at 2× terrain, widescreen and antialiasing on. 30 FPS needs both under 33.3.

| | CPU before → after | GPU before → after |
|---|---|---|
| Greece demo | 28.2 → 27.1 | 25.0 → 25.0 |
| 8× alien demo | 48.0 → 47.3 | 48.7 → 48.3 |
| Greece boss | 32.6 → 34.6 | 52.2 → 48.0 |

Only the standard demo is there, with both under 33.3 ms in 97% of its frames. The game's speed follows its frame rate, so the three-field cap stays and presentation is still at most 16.67 FPS on PAL. What is left of the exact savings found on the RDP is small: about 0.7 ms of repeated state, and part of the 0.9 ms color clear.

### Control - Resolution against render distance (PAL, six outdoor scenarios)
Temporary builds of `4cc8d2421` made the hi-res size a run-time value and cycled 320×240, 400×225, 480×270, 560×315 and 640×360 through 1×, 2× and 3× terrain distance, replaying the same scripted input for each. The ROMs played no sound, which leaves out 3 to 5 ms of CPU time per frame. Widescreen and antialiasing on, frame cap at 1 VI. Except in the "old layout" rows, hi-res used three framebuffers, with each color image and the Z-buffer in different RDRAM banks. CPU includes the hi-res display list rewrite, which `cpuFramePrepTime` leaves out (0.8 to 2.4 ms). Mean of the six scenarios, as FPS, CPU ms / GPU ms:

| | 1× | 2× | 3× |
|---|---|---|---|
| 320×240 | 30.4, 23.3 / 28.6 | 27.2, 28.3 / 33.0 | 24.4, 32.5 / 36.1 |
| 400×225 | 28.1, 25.7 / 32.6 | 24.9, 30.6 / 37.2 | 22.4, 34.8 / 40.6 |
| 480×270 | 23.5, 26.8 / 43.3 | 20.7, 31.8 / 48.5 | 19.1, 36.2 / 53.1 |
| 560×315 | 18.8, 27.7 / 56.8 | 16.6, 32.9 / 63.5 | 15.4, 37.6 / 68.9 |
| 640×360 | 14.9, 29.5 / 72.8 | 13.2, 34.8 / 80.7 | 12.2, 39.8 / 87.4 |
| 480×270 old layout | 18.2, 27.9 / 48.9 | 17.0, 32.5 / 48.3 (no boss) | 15.0, 37.4 / 58.9 |

GPU ms at 2× for 320×240 → 480×270 → 560×315 → 640×360: Greece field 25.5 → 37.4 → 48.8 → 61.8, Java 24.9 → 38.6 → 51.0 → 65.7, Siberia 22.9 → 34.8 → 47.0 → 60.7, America town 31.6 → 46.7 → 61.0 → 77.9, 8× alien demo 40.9 → 58.0 → 74.6 → 92.2, Greece boss 52.0 → 75.6 → 98.5 → 125.8. With the default 3 VI cap (16.7 FPS), America town ran at 15.8 FPS in 480×270 at 2×, 14.0 in 560×315 and 11.4 in 640×360.
- **Hi-res buffer layout.** The old mode kept both color images and the Z-buffer in bank 4 and had no third framebuffer. Over the five scenarios measured both ways at 2×, spreading them and adding the third buffer cut GPU time from 48.3 to 43.1 ms and raised uncapped presentation from 17.0 to 22.2 FPS.
- **Check that the VI is alive.** The first version of this table was wrong: in many runs the VI had stopped (next entry), which frees its RDRAM bandwidth and made the GPU look 7 to 34% faster. These runs time uncached reads in the middle of the picture against reads in vertical blanking before each scene change. The ratio is 1.16 or more with the VI running and 1.0 when it has stopped (2 of 189 readings came out at 1.0 with the next one normal, so those were misreadings); the registers read the same in both states.
- **First run after power-on.** In the Greece demo it took 3 to 5 ms less GPU time than later runs of the same frames, so it is left out. The other scenarios did not show this.

Patches, ROMs and raw captures: `build.eu/hiresbench` (not tracked).

### Applied - Blank the screen with a black line instead of a zero picture width
libultra blanks the screen by writing 0 to `VI_H_START_REG`. When `VI_WIDTH_REG` and the scales changed while that was in force, as when a scene started in another resolution, the VI could stop reading RDRAM. The TV then stayed black until a power cycle, while the game ran on. `__osViSwapContext` now keeps the picture's size and repeats one line of a small black picture (`GetBlackPictureOrigin`).\
The old code stopped the VI within 1 to 6 scene starts in each capture. With the change, 189 checked runs across all resolutions, each with a scene start and most with a mode change, left it running. Changing resolution without blanking, as the pause menu does, never stopped it in 29 switches. Writing each VI register on its own did not reproduce the fault, so the exact hardware condition is not known.

### Applied - Hi-res sizes with three framebuffers in separate RDRAM banks
The pause menu's hi-res option steps through 320 (retail), 480 and 640 pixels wide. The height gives one image row per TV line, the most a picture that isn't interlaced can show: 280 on PAL (271 lines shown) and 240 on NTSC (237 shown). 640 matches the VI's 640 dots, so at 640×280 and 640×240 `VI_X_SCALE_REG` and `VI_Y_SCALE_REG` are both exactly 0x400. This replaced 480×270, 560×315 and 640×360, whose rows the VI had to blend.\
Every hi-res size uses three framebuffers outdoors, with each color image and the Z-buffer in a different RDRAM bank. The VI mode changes in the same step as the framebuffer swap (`SwapToRenderedImage`), which removes one garbled field at a resolution change.\
PAL N64, same six scenarios as the control above, frame cap at 1 VI, VI checked alive. FPS, CPU ms / GPU ms:

| | 1× | 2× | 3× |
|---|---|---|---|
| 320×240 | 27.8, 26.4 / 29.9 | 24.6, 32.6 / 34.4 | 21.8, 37.6 / 38.0 |
| 480×280 | 22.9, 28.7 / 43.1 | 20.1, 34.5 / 48.4 | 18.5, 39.4 / 53.0 |
| 640×280 | 18.7, 31.0 / 56.1 | 16.6, 36.3 / 62.5 | 15.3, 41.7 / 67.9 |

CPU time is 3 to 5 ms higher than in the control, at 320×240 too, because these ROMs play sound and the control's did not (RSP audio time 0 there, 8 to 12 ms per frame here). In one harness, the previous sizes' code and this one took 47.2 and 47.0 ms of CPU time in America town at 320×240 and 3×. With the 3 VI cap, America town ran at 16.6, 16.6 and 15.9 FPS in 480×280 at 1×, 2× and 3×, and 16.5, 14.8 and 14.3 in 640×280.

### Applied - Build shadow models in the frame's own display list, fixing an RDP hang
On a real N64 the RDP sometimes hung 2 to 7 frames into a scene, while drawing the 32×32 texture of `GenerateVehicleShadow`. It hung in 7 of 11 boots of one benchmark ROM, 2 of 6 of another, and never in ares.\
`StripModelToBones` copied each model's vertex and triangle commands into a fixed buffer, and the next frame overwrote it. When the GPU is more than a frame's CPU work behind, the RSP is still reading the previous frame's copy. For the first 19 frames of a scene each frame draws another vehicle type, so the RSP read parts of two models. That drew garbled shadow textures and could hang the RDP. In a register dump of a hang, the first four shadow triangles matched ares and the rest matched nothing the game draws. The buildings' height maps used the same function with another fixed buffer.\
`AppendModelGeometry` now writes the commands straight into the frame's display list, which has 7200 entries. Frames used about 1600, and this adds at most about 325.\
Benchmark ROMs restarted a scene every 40 drawn frames at 480×280 and 640×280 and summed the 18 finished shadow textures, which should give the same value every time:

| | Scene starts with wrong textures | Hangs |
|---|---|---|
| Before, Siberia | 20 of 24 | 2 runs, at the 2nd and 24th start |
| Before, Greece demo | 25 of 58 | none in 127 starts |
| After, Siberia | 0 of 55 | none in 171 starts |
| After, Greece demo | 0 of 58 | none in 179 starts |

In ares the textures are the same, bit for bit, before and after.

### Control - NTSC Greece 8× alien demo at 3× terrain distance
The console is an NTSC one from here on: the cap is three fields of 16.7 ms, or 19.94 FPS, so a frame has 50.05 ms. `BOOT_TO_DEMO_3X` runs the demo benchmarks at 3×. US build with `SC64_PROFILE`, `BOOT_TO_DEMO`, `BOOT_TO_DEMO_3X`, `DEMO_ALIEN_STRESS=8`, `SC64_TRACE_CPU_SPLIT` and `SC64_TRACE_SIMULATION` at 320×240, widescreen, antialiasing on (updates 651 through 1250).\
Two cold boots: 15.82–15.86 FPS, CPU preparation 56.19–56.21 ms/frame, GPU time 53.4 ms, 119–123 of 600 frames over 69 ms. The CPU spent 6.9 ms/frame waiting to start the next frame.

### Applied - Start late outdoor frames without waiting for a retrace or a framebuffer
Once the CPU takes more than three fields, the next frame often could not start: all three framebuffers were on screen, waiting to be shown and being drawn, or the previous graphics task was still running, and after that the graphics thread only looked again at the next retrace. A retail framebuffer that nothing else uses with an Expansion Pak (`FrameBufferB`) now serves as a fourth in 320×240, and a finished graphics task also starts a frame that is due. The three-field cap is unchanged.\
On the NTSC 8× alien demo at 3×, presentation rose from 16.07 to 17.06–17.07 FPS (two boots), frames over 69 ms fell from 95 to 10–14 of 600 and the CPU's wait from 7.4 to 3.7 ms/frame. CPU preparation (54.8 → 54.9 ms) and GPU time (53.1 → 54.0 ms) did not improve. Each half alone gained nothing: 16.12 FPS with only the earlier start and 16.11 with only the fourth buffer. The buffer's RDRAM bank did not matter (0x80400000 17.01 FPS, 0x80730000 17.05). In ares, a build that always took the fourth buffer when it could looked the same as before through pausing, resuming and the warp into the map.

### Applied - Instruction cache layout searched for the crowded 3× scene, shared by all builds
The link order dated from before the gameplay changes of the last weeks, and the profiling builds it was tuned with had up to 0x1D80 bytes of extra code in front of most of core and the outside overlay, so normal builds had another cache layout. Now objects can be pinned to an instruction cache index (`@` in `link_order.*.txt`), the overlays start at a fixed index, and what profiling builds add comes last. Every object but the two or three that differ then has the same index in the normal US, normal EU and profiling builds. The 17 hand-made pads in the C files are gone. A new search over object order and padding replays traces from eight points of the 8× alien demo at 3× (`tools/icache-layout/README.md`).\
Simulated instruction cache misses fell 21%. On the NTSC 8× alien demo at 3×, with the next change in both builds, CPU preparation fell from 54.60 to 50.53–50.56 ms/frame (two boots) and presentation rose from 17.10 to 17.82–17.85 FPS. Without the new order, removing the pads alone cost 0.8 ms (54.91 → 55.73 ms).

### Applied - Separate vertex loop for the extended terrain
`GenerateTerrainVertexRing` divided by 10 for every vertex below the water to find how much the waves move it, though that depends only on the tile's height, of which there are 64. In the demo that was 1,460 of about 1,600 vertices. The extended terrain now has its own loop with those depths and the animated surface types in tables, without the retail window's edge blending, with the surface type from the terrain ring instead of the map, and with word-sized vertex writes.\
In ares, all 982 vertex buffers of the demo that were compared match bit for bit. On the NTSC 8× alien demo at 3× (both builds without the new layout above), CPU preparation fell from 55.73 to 54.60 ms/frame, terrain from 12.20 to 11.07 ms, and presentation rose from 16.91 to 17.10 FPS.

### Applied - Sine and cosine in one call, and matrices built in registers
`sinsCoss` reads both values from one place in the sine table, for the matrix builders, walker legs and terrain waves. The two builders of rotation matrices (`func_800039D0_45D0`, `func_8000C81C_D41C`) no longer go through a matrix in memory.\
Measured with the terrain changes below, NTSC 8× alien demo at 3×, layout not searched again: CPU preparation went from 50.55 to 52.05 ms/frame, because the code moved in the instruction cache. In ares, the vertex and matrix buffers match those from before. "Instruction cache layout searched again" below has the result with a layout for this code.

### Applied - Whole audio chunks
The synthesizer works in chunks of up to 160 samples, and a short chunk costs the CPU as much as a full one. A field needs 534 samples on NTSC, which made three full chunks and a short one. Each field now makes 480 or 640 samples, and never less than what keeps the sound that is ready as long as before.\
On the NTSC 8× alien demo at 3×, RSP audio time fell from 12.76 to 11.83 ms/frame. In ares, at least 129 samples were left when the next buffer was queued, against 131 before.

### Applied - Leaner extended terrain queueing, visibility and drawing
Wholly visible blocks queue their tiles in a loop without tests, block visibility steps the cone planes instead of multiplying them out, and tiles and blocks on the edge of the cone count as visible. Strips are drawn in one pass with their second row of vertices at a fixed place, whole cache lines are zeroed without reading them, water points use the terrain's cone planes, and the alien slot lists walk the slot bitmap.\
In ares, no triangle is missing in 84 frames and about 3% more are drawn, off the screen. With the sine and audio changes above, instructions per update fell from about 1.35 to 1.23 million. NTSC 8× alien demo at 3×, layout not searched again: CPU preparation 51.11 ms/frame against 50.55 ms, terrain 10.09 ms.

### Applied - Sky only down to the terrain's edge
The sky covered the whole screen before the terrain was drawn over it. The terrain has no holes, so with 2× and 3× distance the sky now stops two rows below the lowest place where the edge of the terrain window can be on the screen (`GetSkyBottom`). The whole sky is still drawn in cutscenes, during screen effects and when the camera is near the ground or the edge of the window.\
On the NTSC 8× alien demo at 3×, GPU time fell from 53.69 to 53.26 ms/frame. In ares, no pixel of a magenta sky showed below the horizon in 36 pictures of the demo. The sky routine also selects the color image, so it must always run: a trial that skipped it reached 18.41 FPS only because it drew to the wrong place. All of the sky costs about 0.7 ms.

### Applied - Terrain texture states in the eight tile descriptors
Each terrain texture is used in eight ways (two images, mirrored in s and t). All eight descriptors are now set once and a triangle strip selects one with `gSPTexture`, instead of waiting for the RDP to rewrite the active one. The last one also loads textures, so it is set again only for the textures that need it. This is the rejected "Persistent terrain tile descriptors" with eight states instead of six.\
On the NTSC 8× alien demo at 3×, GPU time fell from 53.62 to 53.30–53.35 ms/frame. In ares, all 88 terrain display lists that were compared draw the same triangles with the same texture state.

### Applied - Instruction cache layout searched again for the code above
Same method as the last search, on traces of the new code.\
NTSC 8× alien demo at 3×, with everything above, against the last layout (two boots each): presentation rose from 17.82–17.85 to 18.20–18.21 FPS, CPU preparation fell from 50.53–50.56 to 48.90–49.02 ms/frame and GPU time from 53.65–53.69 to 52.90–52.94 ms. 4–8 of 600 frames took over 69 ms. A layout with 3.9 KB of padding had 2.6% fewer simulated misses, but the profiling build did not fit in memory with it.

### Rejected - Coarse terrain from half the radius at 3× distance
The coarse outer band began at half of the terrain's radius instead of three quarters.\
On the NTSC 8× alien demo at 3×, GPU time fell from 53.69 to 52.99 ms/frame and presentation rose from 17.85 to 17.98 FPS, with CPU preparation unchanged. Left out because nearer hills visibly lose detail.

### Control - GPU time by class at 3× terrain distance (NTSC 8× alien demo)
One ROM for each class, which prepares everything but leaves the class's commands out of the display list. GPU time was 52.92 ms/frame with everything. Without the class it fell by: terrain 15.1 ms, walkers 7.3, other aliens 5.6, buildings 3.9, depth-tested effects 3.9, scanner 2.5, vehicles 2.4, water 1.5, shadows 1.1, trees 1.1, other effects 0.4.\
- **The RDP always has work.** A timer sampled the RDP 2,000 times per second. It had read all of its commands in about 1% of the samples during a graphics task, so starting the next task's RSP part early would gain nothing.
- **Hidden terrain.** In 40 dumped frames, 820 of the 1,089 terrain triangles drawn per frame had no visible pixel, with 53% of the scanline spans and 20% of the pixels.
- **Nothing else is hidden by terrain here.** None of the aliens, walkers or buildings that were drawn was behind a hill.

### Applied - Skip terrain and water behind hills
`FindHiddenTerrain` (`CFE30.c`) goes outwards from the camera's tile over square rings of map corners, 3 to 12 tiles away, and keeps a 32-column skyline of the terrain along them. Quarters of blocks (2×2 tiles) that start at a ring and are wholly below its skyline, or beside the screen, are not drawn, and rows of vertices that only they use are not made. Squares of the water surface are tested the same way (`IsSquareBehindTerrain`). It needs 2× distance or more and is off in cutscenes, during earthquakes and terrain effects, and near the edge of the window.\
On the NTSC 8× alien demo at 3×, GPU time fell from 52.92 to 49.05–49.06 ms/frame for the terrain (two boots) and by another 0.5 ms for the water. CPU time for terrain stayed the same (9.9 → 10.1 ms): the test costs about as much as the vertices and tiles it saves. Testing whole blocks finds about 60% as many triangles, single tiles about 15% more, and further rings little more.\
The compiled test was run on a PC for 17,000 random views over the Greece map and four artificial ones: no visible terrain or water was hidden.

### Applied - Draw terrain from near to far
Blocks are queued from the camera's side outwards and texture batches are drawn in the order of their first tile, with each palette's together, so hidden pixels are mostly rejected instead of drawn over.\
On the NTSC 8× alien demo at 3×, GPU time fell from 49.06 to 48.83 ms/frame with the block order and to 48.36–48.47 ms with the batch order as well. CPU time did not change.

### Applied - Instruction cache layout searched for the hidden terrain test
Same method as before, on traces of the new code.\
NTSC 8× alien demo at 3×, with the two changes above, against the last layout (two boots each): presentation rose from 18.20–18.21 to 18.89–18.94 FPS, GPU time fell from 52.90–52.94 to 47.79 ms/frame, CPU preparation stayed at 48.95–48.99 ms (50.9 ms before the search), and no frame took over 69 ms. Normal builds have 9.7 KB of memory left in the menus on the Comet, down from about 18 KB.

### Control - What outdoor frames wait for at 3× (NTSC 8× alien demo)
With CPU preparation at 49.0 ms/frame and GPU time at 47.8 ms, the demo still ran at 18.9 FPS instead of 19.94. Every wait of the CPU was for a graphics task, and in 15 to 25% of the frames the GPU had finished a frame 4 to 8 ms before the next one was ready, so the two took turns waiting. About 1 ms of GPU time per frame was lost this way.

### Applied - Send the scene to the GPU before the simulation runs
`DrawScene` hands the scene's display list to the scheduler as its own graphics task (`SubmitSceneTask`), and the rest of the frame (scanner, HUD and text) follows as a second task when the simulation is done. It needs a free framebuffer and 320×240.\
NTSC 8× alien demo at 3×, with the next change in both builds: presentation rose from 19.14 to 19.28–19.31 FPS, and CPU preparation from 49.7 to 50.1 ms/frame, because the RDP now shares RDRAM with the terrain code.\
A build that paused around the simulation compared all of the memory that the scene's list refers to (4,000–8,400 pieces) in 74 frames of the demo: nothing in it changes while the simulation runs. The state of the RDP and RSP at each command of the second task matches the old single list.

### Applied - Carry a late start over to the next frame
A frame that starts a retrace late now makes the next one due one retrace earlier, instead of both waiting for three fields from their own start. The average stays at or below the cap.\
NTSC 8× alien demo at 3×: 18.92 → 18.99 FPS alone, and 19.10 → 19.14 with the savings below.

### Applied - Do not draw the driver of a closed vehicle from behind
The vehicle that the player drives drew a driver of 302 triangles, even in the trucks that hide him from most sides. `tools/driver_visibility.py` finds the directions from which a vehicle's body covers him (`driver_visibility.inc.h`): two Greek trucks and one American vehicle have some.\
NTSC 8× alien demo at 3×: GPU time 47.79 → 47.25 ms/frame.

### Applied - Skip water squares under land
The squares of the water surface around the camera and the player were always drawn. Those whose nine corners are all above the water are now left out.\
NTSC 8× alien demo at 3×: GPU time 47.25 → 47.15 ms/frame.

### Applied - Back-face culling for walker limbs
Walker limbs were drawn from both sides. The closed knee parts now always cull their back faces, and the upper and lower parts, which are open underneath, do when the camera is above their bottom edges.\
NTSC 8× alien demo at 3×: GPU time 47.15 → 45.53 ms/frame. The change can be seen in at most a few pixels: about 250 of 153,600 in two crowded frames, mostly at the open ends of the feet.

### Applied - Game thread stack moved in the data cache
The game thread's stack starts 0xB50 bytes lower, where the outdoor code's stack frames share fewer data cache lines with the variables it uses. The offset comes from replaying traces through a model of the data cache.\
NTSC 8× alien demo at 3×: CPU preparation 51.48 → 50.17 ms/frame.

### Applied - Create cache lines for more vertices, skip free alien slots
`CacheCreateLines` before the vertices of ground splashes, flat effects, entity shadows and the water, and `ALIEN_SLOT_USED` in two loops over all 255 slots for shots.\
NTSC 8× alien demo at 3×: CPU preparation 50.17 → 49.68 ms/frame.

### Rejected - Smoke sprites without their empty border
Crop the empty outer texels of the smoke texture and skip sprites that are too faint to see.\
NTSC 8× alien demo at 3×: GPU time 47.15 ms/frame before and after.

### Rejected - Hints for the audio sample buffer lookup
Remember which buffer each 1 KB of sample ROM was last found in.\
NTSC 8× alien demo at 3×: CPU preparation 49.68 → 49.95 ms/frame.

### Rejected - Other data cache phases for the overlay's data and the gameplay buffers
`DATA_PHASE` 0xE40, `CACHE_PHASE` 0x1B20 and a stack offset of 0xBD0, the best set in the data cache model.\
NTSC 8× alien demo at 3×: CPU preparation 50.00–50.12 ms/frame against 50.09 ms.

### Applied - Instruction cache layout searched for the split frame and its savings
Same method as before. The gameplay overlays' code now starts at index 0x3F30 (`CODE_PHASE`), because core outgrew the old start in normal builds.\
NTSC 8× alien demo at 3×, with everything above, against the last layout (two boots each): presentation rose from 18.89–18.94 to 19.52–19.54 FPS, CPU preparation fell from 48.95–48.99 to 47.14–47.18 ms/frame and GPU time from 47.79 to 44.57–44.62 ms. Frames over 52 ms fell from 244–282 to 149–153 of 600. The Greece boss benchmark at 2× did not change (17.59 → 17.63 FPS, GPU time 52.9 ms), measured before the last search.

### Rejected - RDP command FIFO away from the terrain's RDRAM bank
Move the FIFO from 0x80500000 to 0x80400000, because the first extended terrain list shares its bank.\
NTSC 8× alien demo at 3×: GPU time 44.84 ms/frame against 44.57–44.62 ms.

### Applied - Create the terrain list's cache lines ahead of the cursor
`DrawTerrainTextureBatches` creates the lines of its display list 256 bytes at a time just ahead of the cursor. An earlier trial that created 2 KB before every scene pass evicted data that the passes used.\
NTSC 8× alien demo at 3×: CPU time for terrain 10.06 → 9.42 ms/frame.

### Applied - Visit only the scenery and aliens there are
`CheckVehicleCollision` walks the list of the scenery it can hit instead of 150 slots, and automatic aiming and the scanner's search for a Harvester only visit allocated alien slots.\
NTSC 8× alien demo at 3×: CPU preparation 47.09 → 46.53 ms/frame.

### Applied - Draw opaque aliens before walker legs and scenery
The nearest models are usually aliens, so what is behind them is now mostly rejected by the depth test instead of drawn and covered (`DrawPlainAliens`). Types with lit, reflective or translucent parts, humans and bosses are drawn where they were. Ten types of the other levels have such parts although their flags do not say so (`notPlainTypes`, found by reading all of the models' display lists).\
NTSC 8× alien demo at 3×: GPU time 44.29 → 43.86 ms/frame, and 52.6 → 51.6 ms in the most crowded 40 updates. 30 to 60 pixels on antialiased edges change in two crowded frames.

### Applied - Instruction cache layout searched again
NTSC 8× alien demo at 3×, with everything above, against the last layout (two boots each): presentation rose from 19.52–19.54 to 19.66 FPS, CPU preparation fell from 47.14–47.18 to 46.08–46.12 ms/frame and GPU time from 44.57–44.62 to 43.56–43.58 ms.

### Applied - Whole audio chunks counted from the retrace, fixing dropped audio buffers
"Whole audio chunks" above caused random chirps. The audio thread queues a buffer from 0 to 6 ms after the retrace, depending on when the RSP got to the last audio task, and the length did not allow for that. A late call made too much sound, so at an early one after it both AI slots could still be full. `osAiSetNextBuffer` then dropped the new buffer, and the sound ran out. The check that at least 129 samples were left missed this, because the problem is too much sound, not too little.\
The length now counts from the retrace (`lastRetraceCount`), with a lead of 9 ms. PAL can also make 480 samples: its shortest buffer was as long as a field, so the sound that was ready could slowly pile up.\
Buffers dropped in ares, with 0.5 ms added to each audio task to be nearer to the console, and the most samples ready when a buffer is queued (the shortest NTSC buffer is 480, or 528 with the old lengths):

| NTSC | Before whole chunks | Whole chunks | Counted from the retrace |
|---|---|---|---|
| 8x alien demo at 3x, 30 s | 0 (386) | 1 (522) | 0 (444) |
| Greece boss, 28 s | 0 (381) | 2 (562) | 0 (444) |

With 2 ms added there are still none in either. RSP audio time stays at 3.18 ms per field in the demo, against 3.37 ms before whole chunks. Not measured on the console, and the instruction cache layout was not searched again.

### Adaptive resolution and terrain distance (simulated timings)

A temporary host harness ran the controller from CFE30.c with synthetic CPU, graphics and frame times.
Eight cases passed at each of the NTSC and PAL frame budgets. The checks covered all four fixed/adaptive
combinations, pause, recovery after overload, independent retry delays in both directions, and 240,000
randomized frames per region checking bounds, fixed settings and at most one step per frame.

With 95 ms frames, 90 ms CPU and 25 ms graphics, adaptive width stayed at 640 with fixed terrain.
Reversing the CPU and graphics times took width down to 320. Terrain can reduce both CPU and graphics
work, so it can still step down under graphics load when width is fixed or at minimum.
The 3 ms CPU margin and proportional graphics cost for an extra 80 pixels are estimates.
These checks measure controller decisions only. Console frame rates and visual stability remain untested.

### Control - How many decorations fit (ares, NTSC, Greece)
A temporary build gave every 4x4-tile chunk the same number of decoration models, in Greece's own mix, and raised the 150 live slots to 25 times that number. The slots and the decorations' display list were in spare Expansion Pak memory. 320x240, 1x terrain, 155 updates of walking; no code landed.\
Each live decoration adds about 0.060 ms of graphics task time and 0.009 ms of CPU preparation. ares does not time the RDP, so the console's cost will be higher.

| Live decorations | FPS | CPU ms/frame | Graphics ms/frame |
|---|---|---|---|
| 0 | 20.0 | 23.0 | 5.8 |
| 150 | 20.0 | 23.0 | 13.2 |
| 300 | 20.0 | 23.8 | 23.3 |
| 600 | 20.0 | 25.7 | 41.4 |
| 700 | 20.0 | 26.3 | 46.1 |
| 800 | 18.4 | 26.7 | 54.4 |
| 1000 | 15.3 | 29.3 | 65.7 |
| 1600 | 10.0 | 36.9 | 100.8 |

Skipping tiles outside the view (`IsRectangleVisibleFromCamera`) at 800 cut graphics time to 42.0 ms and held 20 FPS, for 3.2 ms more CPU. With 1400 or more, `QueueVehicleCollisionEvent` overflowed its 8 entries (`D_80158F98`) and the game thread crashed; the figures for those counts are with the queue capped.

### Hi-res indoor frame scheduling (host checks)

Hi-res interiors now use the existing third framebuffer and wake the scheduler on submission.
With two buffers a pending swap blocks the next draw until retrace. The new path can draw into
a free image during that wait. The indoor interval remains two fields.

A temporary host harness exercised FindFreeFramebuffer and __scTaskReady with all 27 combinations
of current image, queued image and other task slot at each of the five widths. All 135 checks passed,
including waiting when no image was free. US and EU builds passed. The effect on indoor frame pacing
has not been measured on the console.
