# Frame profiling on real hardware (SummerCart64)

Measures frame time, CPU frame preparation time and graphics task latency on a real N64 through a SummerCart64 (SC64) connected over USB. It complements the per-function emulator profiler in [cpu-profiling.md](cpu-profiling.md): ares gives per-function detail, the cart gives ground truth from the console.

## Setup (once per session)

1. Plug the SC64 into the PC by USB and turn the console on.
2. Double-click `tools\sc64-bridge.cmd`. It opens a window titled *SC64 bridge* that runs the cart tool for the Linux dev shell, which cannot see USB devices. Leave it open.

The cart tool, `sc64deployer.exe` v2.20.2 from [SummerCart64 releases](https://github.com/Polprzewodnikowy/SummerCart64/releases), lives in `tools/windows/sc64/` (git-ignored). Firmware on the cart is v2.20.2.

## Profile in one command

From the repo root in the Linux shell:

```sh
tools/sc64-profile.sh -b 60 build.eu/sc64prof/greece   # build, upload, reboot, capture 60 s, report
tools/sc64-profile.sh -n 60 build.eu/sc64prof/greece2  # capture again without re-uploading
```

Options: `-b` rebuilds the profiling ROM, `-v us|eu` picks the version (default `eu`, which suits the PAL console), `-n` skips the upload. Captures are limited to about 140 s per command. Output:

- `<prefix>.log`: raw capture
- `<prefix>.csv`: one row per frame in ms
- `<prefix>.md`: median, p95 and max per game phase (`D_80052ACA`) and `gameplayMode`

Example, the EU *controller not connected* screen: 49.9 fps (20.03 ms per frame), CPU preparation 2.66 ms median, graphics task 23.4 ms median.

The console needs a controller to get past that screen into gameplay; there is no input injection.

## How it works

The profiling ROM is a non-matching build with `-DSC64_PROFILE` (`.\tools\make.ps1 -Version eu -Define SC64_PROFILE`, or `tools/sc64req.sh build eu nonmatching SC64_PROFILE`). The code is in [src/core/sc64_profile.h](../src/core/sc64_profile.h), included only by `src/core/FD80.c`. Without the define, two macros in the scheduler expand to nothing and the ROM still matches.

- **Frame lines.** After each frame's `cpuFramePrepTime` is measured, the scheduler thread appends `F <frame> <period> <cpu> <gfx> <phase> <mode> <dropped>` (hex, `osGetCount` ticks at 46.875 MHz) to a 2 KiB buffer. Every 16 frames, the buffer is DMAed to the SC64's buffer at PI `0x1FFE0000` and sent with the cart's `USB_WRITE` command as text, which `sc64deployer debug` prints. If no PC is reading, USB stays busy and lines are counted in `dropped`.
- **Hands-free reboot.** On every VI retrace, the scheduler polls the cart's AUX register and answers the deployer's Ping, Halt and Reboot messages. `sc64deployer upload --reboot` sends Halt (the game freezes with interrupts off), uploads the ROM, then sends Reboot. The game then stops the RSP, PI, VI and AI, copies IPL3 from cart ROM into DMEM, and jumps to it through a stub in IMEM, as the SC64 bootloader does (CIC seed 0x3F, reset type NMI). A ROM without this code (retail or matching builds) cannot answer, so after uploading one, press reset by hand.
- **Cost.** About 66 bytes of text per frame and one small DMA every 16 frames from the scheduler thread, outside the measured CPU window. Uncached register access waits for the PI with interrupts briefly disabled.

## Lower-level commands

`tools/sc64req.sh` sends one request to the bridge and prints the result:

```sh
tools/sc64req.sh deployer info                                  # cart state
TIMEOUT=60 tools/sc64req.sh deployer upload --reboot build.eu/bh.eu.sc64prof.z64 --save-type eeprom4k
TIMEOUT=30 tools/sc64req.sh deployer debug --no-writeback       # raw USB output for 30 s
tools/sc64req.sh build eu                                       # matching build on Windows
tools/sc64req.sh stop                                           # close the bridge
```

`WAIT` caps how long the script waits (150 s by default, under the device shell's 180 s limit). Longer requests keep running; fetch them with `tools/sc64req.sh result <id>`. Requests and output live in `tools/windows/sc64/bridge/`. The bridge refuses the deployer's `firmware` and `update` subcommands.
