## Overview

This is a matching decompilation project for Body Harvest (N64). The goal of the master branch is to create C code that compiles to the exact same assembly as the original game ROM. While also supporting the ability to modify that code to create custom builds without any special tooling - using the same pipelines that produce the matching builds.
C89 code, compiler IDO 5.3 -O2 -mips2 -32.

## Project Structure

- `asm/`: Readonly - original assembly of functions.
- `src/`: C source tree for all versions.
- `include/`: Headers for variables, functions, structs, library types, and macros.
- `build/`: Readonly - compiled object files and the built ROM image.

## Powershell Tools

- Extract the ROM: `.\tools\extract.ps1`, this extracts everything defined in the yaml, file which takes many minutes to build, avoid it. Use `.\tools\extract.ps1 -Fast` to extract only what is needed for building.
- Build the ROM: `.\tools\make.ps1`. Important: This is the only correct way to build your C code, it ensures all symbols are correctly linked.
- Compare target and your current assembly for a specific function after building:
 `.\tools\diff.ps1 <target function name> <next function name>"`.
 E.g. `.\tools\diff.ps1 func_80092ADC_A1A8C func_80092BBC_A1B6C`. Functions are named like `func_<RAM address>_<ROM address>`.
- You can get the full assembly of a function after building by adding param `--show=target` or `--show=current` to the above diff command.
- The workbench will help resolve any tricky compiler behaviour `https://github.com/akratch/n64-decomp-workbench/blob/main/docs/START_HERE.md`
- Compiler debug tools are available, read `DebugCompiler.md`
- Per-function CPU time and calls per frame (headless ares profiler, runs in the Linux shell): `bash tools/ares-cpu-profiler/run.sh build/bh.us.z64 build/bh.us.elf build/cpuprof/greece 10`, read `docs/performance/emulator-cpu-profiling.md`
- Frame timings on the real N64 (SummerCart64 over USB, bridge must be running): `tools/sc64-profile.sh -b 60 build.eu/sc64prof/<name>`, read `docs/performance/summercart64.md` first
- Run on the real N64 (PAL, SummerCart64 on COM5) from the Linux shell, with the bridge running (start it by double-clicking `tools\sc64-bridge.cmd`, see `docs/performance/summercart64.md`):
  - Build: `tools/sc64req.sh build eu SC64_PROFILE SC64_PC_INPUT`. `SC64_PROFILE` lets `upload --reboot` restart the console with no reset press; adding `SC64_PC_INPUT` skips the no controller screen and reads the pad from the PC.
  - Deploy: `TIMEOUT=60 tools/sc64req.sh deployer upload --reboot build.eu/bh.eu.z64 --save-type eeprom4k`. If it warns `no response for [Reboot]`, the running ROM wasn't an `SC64_PROFILE` build: ask the user to press reset once.
  - Xbox controller relay: double-click `tools\sc64-xbox.cmd` (runs `tools/sc64-xbox.ps1`, XInput pad 0 to the cart over USB). It can stay open: it gives up COM5 while the bridge runs a cart command, then reconnects.
- Record performance experiment results in `docs\performance\experiment-results.md`

C files are UTF-8
Line endings are LF

- Important: Replace all pointer math with struct/array access!
- Remove unnecessary casts.
- Prefer using existing gfx macros (gSP...) instead of manual gfx property setting (gfx->words.w0 = ...).
