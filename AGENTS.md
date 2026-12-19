## Overview

This is a matching decompilation project for Body Harvest (N64). The goal is to create C code that compiles to the exact same assembly as the original game ROM. While also supporting the ability to modify that code to create custom builds without any special tooling - using the same pipelines that produce the matching builds.
C89 code, compiler IDO 5.3 -O2 -mips2 -32.

## Project Structure

- `asm/nonmatchings`: Readonly - target assembly of unmatched functions.
- `asm/matchings`: Readonly - target assembly of matched functions.
- `src/`: C source tree for all versions.
- `src/core/`: C source files in this directory are also compiled into the EU build, so an edit there changes both ROMs.
- `src/libultra/`: also compiled into the EU build (PAL's libultra is the same code and data as NTSC's, 0x30 bytes later), so an edit there changes both ROMs.
- The files in `shared_overlay_files.txt` (every file of the frontend, inside and outside overlays, the data-only ones included, and the C file of each level overlay) are also compiled into the EU build, so an edit to one changes both ROMs.
- `include/`: Headers for variables, functions, structs, library types, and macros.
- `build/`: Readonly - compiled object files and the built ROM image.

## Powershell Tools

- Extract the ROM: `.\tools\extract.ps1`, this extracts everything defined in the yaml, file which takes minutes to build. Use `.\tools\extract.ps1 -Fast` to skip extracting most non-code assets.
- Build the ROM: `.\tools\make.ps1`. Important: This is the only correct way to build your C code, it ensures all symbols are correctly linked and produces a true comparison of the current vs the target.
- Compare target and your current assembly for a specific function after building:
 `.\tools\diff.ps1 <target function name> <next function name>"`.
 E.g. `.\tools\diff.ps1 func_80092ADC_A1A8C func_80092BBC_A1B6C`. Functions are named like `func_<RAM address>_<ROM address>`.
 Diff output skips matching instructions except for 3 either side of differences.
- You can get the full assembly of a function after building by adding param `--show=target` or `--show=current` to the above diff command.
- You can see structural-only differences (skip register & stack-only differences) in the diff output by adding param `--structural` to the above diff command.
- The workbench will help resolve any tricky compiler behaviour `https://github.com/akratch/n64-decomp-workbench/blob/main/docs/START_HERE.md`
- Compiler debug tools are available, read `DebugCompiler.md`
- Per-function CPU time and calls per frame (headless ares profiler, runs in the Linux shell): `bash tools/ares-cpu-profiler/run.sh build/bh.us.z64 build/bh.us.elf build/cpuprof/greece 10`, read `docs/cpu-profiling.md`
- Frame timings on the real N64 (SummerCart64 over USB, bridge must be running): `tools/sc64-profile.sh -b 60 build.eu/sc64prof/<name>`, read `docs/summercart64.md` first

`#ifdef NON_MATCHING` wrapped code is not included in the normal build.

C files are UTF-8
Line endings are LF

- Important: Replace all pointer math with struct/array access!
- Remove unnecessary casts.
- Prefer using existing gfx macros (gSP...) instead of manual gfx property setting (gfx->words.w0 = ...) where they produce the same, matching output.

If build returns `build/bh.us.z64: OK` all code is matching the original. If you see `FAILED` the current assembly does not match the target.
