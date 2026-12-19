# CPU function profiling with ares (headless)

This guide shows how to get **per-function CPU time and calls per game frame** for any Body Harvest ROM built from this repo, without a window or GPU. It uses the CPU profiler in `ares-hailtododongo`, the same one behind its desktop *Tools → CPU Profiler* window, driven from the headless `ares-test` runner. Everything you need is in [tools/ares-cpu-profiler](../tools/ares-cpu-profiler).

| File | Purpose |
|---|---|
| [run.sh](../tools/ares-cpu-profiler/run.sh) | One command: runs the emulator, then writes the report |
| [profile_greece.js](../tools/ares-cpu-profiler/profile_greece.js) | Scenario: cold boot → menus → Greece → profiles N seconds of walking in the open field |
| [analyze_profile.py](../tools/ares-cpu-profiler/analyze_profile.py) | JSON dump → Markdown/CSV tables, with overlay-correct function names |
| `prebuilt/ares-test` | Static Linux x86-64 build of the patched runner (`-march=x86-64-v3`, i.e. AVX2). No install needed |
| `prebuilt/Firmware/` | PIF ROMs the runner loads from beside its binary (copy from the ares repo) |
| [ares-test-cpu-profiler.patch](../tools/ares-cpu-profiler/ares-test-cpu-profiler.patch) | Source changes behind the prebuilt binary, against `ares-hailtododongo` commit `b4ead632f` |

## Quick start

From the repo root, in a Linux shell. The Cowork device shell (Ubuntu 22.04 VM on the Ryzen dev PC) works and is where the prebuilt binary was tested:

```sh
pip install pyelftools                      # once, for the report
bash tools/ares-cpu-profiler/run.sh build/bh.us.z64 build/bh.us.elf build/cpuprof/greece 10
```

Arguments: `<rom> <elf the rom was linked from> <output prefix> [seconds of gameplay to profile] [scenario.js]`. Output goes to `build/` (gitignored):

- `greece_report.md`: top 40 functions by exclusive time, inclusive time and calls per frame
- `greece_functions.csv`: every function seen, sorted by exclusive time
- `greece_swaps.json` / `greece_total.json`: raw profiler output (see *Raw data* below)
- `greece_{start,mid,end}.png`: screenshots. **Look at them.** If the menu route breaks (e.g. a frontend change), the profile window may cover a menu or dialogue instead of gameplay, and nothing else will tell you

A full run (about 45 s of emulated boot and menus, then the 10 s profile window) takes about **65 s of wall time in the device shell** (about 95 s in a 2-core cloud container). The device shell kills background processes when a command returns, so run it in the foreground with a long timeout (e.g. `timeout_ms` 180000), not with `nohup … &`. Profiling slows emulation; the results are in emulated time and are unaffected.

## The ELF must match the ROM

Names come from the ELF placed beside the ROM (`run.sh` symlinks both into a temporary directory as `game.z64`/`game.elf`). A stale ELF produces plausible but wrong names. Use the pair produced by the same `.\tools\make.ps1` build: `build/bh.us.z64` with `build/bh.us.elf`. For the retail ROM (`baserom.us.z64`), you need an ELF from a fully matching build. To check a pair, compare the ELF's load segments with the ROM:

```python
from elftools.elf.elffile import ELFFile
rom = open("baserom.us.z64", "rb").read(); f = ELFFile(open("bh.us.elf", "rb"))
segs = [s for s in f.iter_segments() if s["p_type"] == "PT_LOAD" and s["p_filesz"]]
print(all(rom[s["p_paddr"]:s["p_paddr"] + s["p_filesz"]] == s.data() for s in segs))
```

## Reading the numbers

- **Frame = framebuffer swap** (the VI origin moving to a new buffer), not a VI field. Outdoor gameplay runs at 20 frames/s, 3 NTSC fields per frame, so the budget is **50 ms/frame**. The report prints the measured fps and fields/frame.
- **Exclusive (Excl)** is time with the function on top of the call stack. Exclusive time over all rows adds up to the full wall time of the window (about 50.1 ms/frame), across every thread, interrupt handlers included.
- **Inclusive (Incl)** includes callees. For anything that blocks (`osRecvMesg`, `__osEnqueueAndYield`), inclusive time includes the time other threads ran while it waited, and can exceed the frame time. Ignore inclusive time for blocking calls.
- **`__osEnqueueAndYield` exclusive time is effectively idle time**: when every game thread is blocked, the CPU runs the idle thread's empty loop, and the profiler bills that time to the yield the blocked thread is sitting in. Subtract it to get real work. In retail Greece, **50.1 − 18.7 = 31.4 ms/frame** of work, which agrees with the ~32 ms median *CPU frame preparation* that the game's own timers showed in [greece-outside-performance.md](greece-outside-performance.md).
- **`[IRQ: …]` / `[exception N]` rows** are interrupt handlers, timed separately rather than added to the interrupted function.
- **Calls/frame** counts entries (JAL/JALR). A call that spans a frame boundary counts in the frame where it started.
- **ICache/DCache KB/f** are the bytes that cache line fills and write-backs moved while the function was on top of the stack. High ICache fill on a small function suggests instruction-cache conflicts, the problem the existing padding experiments targeted.
- Units: the profiler counts master-clock ticks at 187.5 MHz, i.e. two per CPU cycle. `analyze_profile.py` converts these to µs.

### Overlay names

In the retail layout, the gameplay overlays (`frontend`, `outside`, `inside`) all link at `0x80070270`, and the level overlays all link at `0x802D4CD0`. Both bases move in non-matching builds (the current tree uses `0x8006D760`/`0x802CF500`), so `run.sh` reads them from the ELF (`analyze_profile.py <elf> --overlay-bases`) and passes them to the scenario. A bare address therefore matches up to five ELF symbols, and the emulator's built-in resolver (including the desktop window) can show a name from the wrong overlay. The scenario script dumps RDRAM at those bases at the end of the window. `analyze_profile.py` matches those bytes against each overlay's code to find the resident overlays, then names addresses from `core` plus those overlays only. The *Ovl* column shows the result. Addresses missing from the ELF (e.g. libultra asm labels such as `env_text_03C4`) fall back to `symbol_addrs.us.txt`, for core addresses only.

## Baseline: retail US, Greece open field

A 10 s window of walking in the open field after landing on Easy (200 frames, 20.0 fps), from [greece-us-retail](profiles/greece-us-retail/report.md):

| | ms/frame |
|---|---:|
| All exclusive time (= wall time) | 50.10 |
| `__osEnqueueAndYield` (idle) | 18.69 |
| **Work** | **31.41** |
| … in `overlay_gameplay_outside` | 14.91 |
| … in audio library routines (`al*`, buffer load/save, env/resample/ADPCM) | about 5.4 |
| … in interrupt handlers | 1.29 |

## Writing another scenario

Copy `profile_greece.js` and change the route, then pass it as the fifth argument to `run.sh`. The pattern: drive input with emulated-time waits, take a screenshot, call `ares.cpuProfileStart()`, play through the window, read with `ares.cpuProfile()`, and dump the overlay bases for the analyzer. Inputs are latched: `hold` → `wait` → `release`. Stick axes run from −1 to +1. Runs are deterministic for a given ROM, so two builds can be compared over the same input. If their frame rates differ, though, the same stick input covers a different distance, so compare per-frame figures and check the screenshots. For strict A/B comparisons between builds, the attract-demo route in [performance/measurement](performance/measurement) is fixed in game frames. The general scripting API is in `README_JS.md` in the ares repo. The patch adds:

| Call | Returns / effect |
|---|---|
| `ares.cpuProfileStart()` | Enables the profiler hook and clears all totals. The JIT slows down while it is on |
| `ares.cpuProfile({source})` | `{frames, symbolsLoaded, ticksPerUs, totalExcl, rows:[{addr, name, isException, isSpin, calls, excl, incl, wait, bytesIn, bytesOut, inclBytesIn, inclBytesOut, icacheFillBytes, dcacheFillBytes, dcacheWriteBytes}]}`. `source`: `"swaps"` (default, sums over completed frames; divide by `frames`), `"total"` (continuous, includes partial frames), `"lastFrame"` |
| `ares.cpuProfileStop()` | Disables the hook |
| `ares.readRdram(addr, len)` | `ArrayBuffer` of raw RDRAM (no cache, no side effects) |
| `ares.read8/16/32(addr)` | Reads through the emulated CPU/data cache. The same calls used by [performance/measurement](performance/measurement) for the game's own frame timers |

The swaps total stops accumulating after 1000 frames (the profiler's cap), so keep windows under about 50 s at 20 fps, or read and restart in chunks.

The patch also includes `ARES_AL_SERIAL=1` (single-threaded Angrylion), which `run.sh` sets. It halved wall time in a 2-core container and does not change results. With `ARES_TEST=<path>` you can point `run.sh` at another `ares-test` build.

## Rebuilding ares-test

Only needed if the prebuilt binary won't run (e.g. "Illegal instruction" on a CPU without AVX2) or you change the patch. Clang 18+ or GCC 13+ (C++23) and CMake 3.28+ are required. Ubuntu 22.04's GCC 11 is too old.

```sh
git clone https://github.com/HailToDodongo/ares-64.git ares && cd ares
git checkout b4ead632f && git submodule update --init --depth 1
git apply <this repo>/tools/ares-cpu-profiler/ares-test-cpu-profiler.patch
cmake --preset linux-headless-debug -B build_static -DENABLE_CCACHE=OFF \
  -DSDL_X11=OFF -DSDL_WAYLAND=OFF -DSDL_UNIX_CONSOLE_BUILD=ON \
  -DARES_BUILD_LOCAL=OFF -DCMAKE_C_FLAGS=-march=x86-64-v3 -DCMAKE_CXX_FLAGS=-march=x86-64-v3 \
  -DCMAKE_EXE_LINKER_FLAGS=-static
cmake --build build_static --target ares-test -j4     # -> build_static/test-runner/ares-test
```

`ARES_BUILD_LOCAL=OFF` plus an explicit `-march` matters. Otherwise the build uses `-march=native`, and a binary built on a newer cloud CPU fails with "Illegal instruction" elsewhere. `-static` avoids glibc version mismatches between build and run machines. The SDL flags avoid needing X11/Wayland development headers. On Windows, the repo's `windows-headless` preset (MSYS2 clang64) should also work with the patch applied, but this was not tried.

## Interactive alternative (Windows desktop build)

Put the matching ELF beside the ROM with the same base name (`foo.z64` + `foo.elf`) and run `ares.exe foo.z64`. Open *Tools → CPU Profiler* and choose *Framebuffer Swap* (last frame) or *Continuous → Avg/swap*. *Function Marker* times one function from entry to return. The *Flame Chart* window shows the same data as a timeline. The overlay-naming caveat above applies there too.
