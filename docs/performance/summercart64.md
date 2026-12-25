# Using the SummerCart64 (for agents)

A SummerCart64 (SC64) sits in a **PAL** N64 and is connected to the dev PC by USB (COM5). Use it to run builds on real hardware.

## The one thing to know

The Linux device shell **cannot see USB**. All cart access goes through a bridge on Windows:

- The user starts it by double-clicking `tools\sc64-bridge.cmd` (window titled *SC64 bridge*). If requests print `bridge not picking up requests`, ask the user to start it. You can also start it yourself by double-clicking that file in File Explorer with computer use; terminals are click-only for agents, so you can't type the command.
- From the Linux shell, send requests with `tools/sc64req.sh`. It writes a JSON request into `tools/windows/sc64/bridge/`, waits, and prints the output plus `{"exitCode": ...}`.

## Common commands (from the repo root)

```sh
tools/sc64req.sh deployer list                    # is the cart there?
tools/sc64req.sh deployer info                    # boot mode, save type, firmware
tools/sc64req.sh build eu                         # matching build, run on Windows
tools/sc64req.sh build eu SC64_PROFILE   # build with profiling + remote reboot support
TIMEOUT=60 tools/sc64req.sh deployer upload --reboot build.eu/bh.eu.z64 --save-type eeprom4k
TIMEOUT=30 tools/sc64req.sh deployer debug --no-writeback   # read the game's USB output for 30 s
tools/sc64req.sh stop                             # close the bridge (it must be restarted by double-click)
```

- **Use the EU build** (`build.eu/`). The console is PAL. A US ROM boots fine on the PAL console and runs its PAL video path (`osTvType` 0, 50 Hz), so its timings compare with EU, not with a US console.
- **Always pass `--save-type eeprom4k`.**
- `TIMEOUT` = seconds the command may run on Windows. Long-running commands like `debug` are killed at the timeout and their output so far is kept.
- `WAIT` = seconds the script waits (default 150; the device shell's limit is 180). If it says `still running`, fetch later with `tools/sc64req.sh result <id>`.
- The bridge refuses `firmware` and `update`. Don't update the cart's firmware.
- The Xbox controller relay (`tools\sc64-xbox.cmd`) can stay open. It lets go of the port while a `deployer` command runs and then reconnects, so the controller does nothing during a long `debug` capture.
- After editing `tools/sc64-bridge.ps1`, restart the bridge (`stop`, then double-click again). It loads the script once at startup.

## Rebooting into a new upload

The cart can't press reset. `upload --reboot` asks the **currently running ROM** to halt and restart itself. Only ROMs built with `SC64_PROFILE` can answer.

- If the running ROM was built with `SC64_PROFILE`: the upload reboots the console by itself, and the deployer prints no warnings.
- If it's a matching, retail or other ROM: the deployer warns `no response for [Halt]/[Reboot] AUX message`. Ask the user to press reset once. After that, uploads of `SC64_PROFILE` builds reboot hands-free.

To confirm a new build booted, run `debug` for a few seconds. An `SC64_PROFILE` build prints `SC64PROF 1 ...` at boot, followed by `F ...` frame lines with the frame counter restarting at 0.

## Power and hangs

The N64 is on a smart plug: `tools/sc64req.sh power status|on|off` (runs `tools/tuya_plug.py` on Windows). A hung RDP (the boot line `SC64PROF 1 <tv> <DPC status> <RAM size>` shows DPC status `...760`, or frames stop and `R` lines show the RDP busy) survives `upload --reboot`; only a power cycle clears it: `power off`, wait 2 s, `power on`. The cart then boots the last uploaded ROM. A soft reboot also leaves the video output stuck in some cases: after running in hi-res mode the TV stayed black (with signal) through later soft reboots, even into low-res builds, until a power cycle. `tools/sc64-profile.sh -P` uploads and power-cycles instead of soft-rebooting.

## Profiling

`tools/sc64-profile.sh -b 60 build.eu/sc64prof/<name>` builds, uploads, reboots, captures 60 s and writes a `.md`/`.csv` report. See [sc64-hardware-profiling.md](sc64-hardware-profiling.md) for the format and how the in-game code works.

## Limits

- No controller input from the PC. Anything past the *controller not connected* screen needs the user to plug in a controller and play.
- The deployer tool is `tools/windows/sc64/sc64deployer.exe` (v2.20.2; git-ignored, re-download from the SummerCart64 GitHub releases if missing).
- `SC64_PROFILE` builds are non-matching and rebuild every object when you switch to or from a matching build (~10 s). Rebuild a matching ROM (`build eu`) before diffing functions.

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

### Built-in Greece demo

On a PAL console with an Expansion Pak, build with `SC64_PROFILE` and `BOOT_TO_DEMO` to run the game's Greece attract demo at 320×240 with widescreen and 2× terrain distance. The benchmark uses the game's recorded controller input. Capture from a cold boot to include both `DEMO_WINDOW` markers.

```sh
tools/sc64-profile.sh -b -P -d -D SC64_TRACE_CPU_SPLIT -D SC64_TRACE_SIMULATION 85 build.eu/sc64prof/greece-demo
```

Add `-D BOOT_TO_DEMO_3X` for 3× terrain distance and `-D DEMO_ALIEN_STRESS=8` for eight times the aliens.

Each `DEMO_WINDOW` marker gives the normal-gameplay update, capture frame index, widescreen state, terrain distance multiplier, hi-res state, demo state and playback bit in hexadecimal. Verify `1 2 0 1 8` on both markers. Compare CPU preparation from the first marker up to the second and graphics latency and RDP counters over the following rows, since they include work from the preceding frame.

### CPU time by function

Add `-D SC64_TRACE_PC` to sample the CPU on the console during the demo window. A timer interrupts the game about 2000 times per second and counts the address it was at, and the counts follow the second `DEMO_WINDOW` marker. Capture about 15 s longer, then:

```sh
python3 tools/sc64_pc_report.py build/<name>.log build/bh.us.map 60
```

The sampling itself slows the game by about 25%, so use the shares, not the times, and don't compare such a build's frame times with others.

### Boss fight benchmark

Build with `SC64_PROFILE` and `BOOT_TO_BOSS=<level>` (1 Greece … 5 Comet) to boot straight into that level's boss replay at 320×240 with widescreen and 2× terrain distance. The outdoor loop scripts the input once per game frame (hold fire, steer in a slow circle, page through dialogue with A) and keeps the player at full hit points, so every boot replays the same fight. No controller is needed.

```sh
tools/sc64-profile.sh -b -P -B 1 -D SC64_TRACE_CPU_SPLIT -D SC64_TRACE_SIMULATION 135 build.eu/sc64prof/greece-boss
```

Two `BOSS_WINDOW` markers bracket 600 boss-phase updates in normal mode, starting at the 100th. Each gives the boss update, capture frame index, widescreen state, terrain distance multiplier, hi-res state and level in hexadecimal; verify `1 2 0 1` for Greece. On the PAL console the Greece window ends well inside a 135 s capture from a cold boot.

## How it works

The profiling ROM is a build with `-DSC64_PROFILE` (`.\tools\make.ps1 -Version eu -Define SC64_PROFILE`, or `tools/sc64req.sh build eu SC64_PROFILE`). The code is in [src/core/sc64_profile.h](../src/core/sc64_profile.h), included only by `src/core/FD80.c`. Without the define, two macros in the scheduler expand to nothing and the ROM is unchanged.

- **Frame lines.** After each frame's `cpuFramePrepTime` is measured, the scheduler thread appends `F <frame> <period> <cpu> <gfx> <phase> <mode> <dropped>` (hex, `osGetCount` ticks at 46.875 MHz) to a 2 KiB buffer. Every 16 frames, the buffer is DMAed to the SC64's buffer at PI `0x1FFE0000` and sent with the cart's `USB_WRITE` command as text, which `sc64deployer debug` prints. If no PC is reading, USB stays busy and lines are counted in `dropped`.
- **GPU time.** `SC64_TRACE_SIMULATION` builds end each frame line with a running count of ticks from a graphics task's first RSP start to its RDP completion (`sc64GpuTicks` in `src/libultra/sched.c`), so differences between lines give the time that the GPU needs per frame. Use it rather than `gfx` for that: the scheduler client only reads `gfx`'s end time once it stops waiting for the next frame's CPU preparation, which makes it 11 to 17 ms too long.
- **Hands-free reboot.** On every VI retrace, the scheduler polls the cart's AUX register and answers the deployer's Ping, Halt and Reboot messages. `sc64deployer upload --reboot` sends Halt (the game freezes with interrupts off), uploads the ROM, then sends Reboot. The game then stops the RSP, PI, VI and AI, copies IPL3 from cart ROM into DMEM, and jumps to it through a stub in IMEM, as the SC64 bootloader does (CIC seed 0x3F, reset type NMI). A ROM without this code (retail or matching builds) cannot answer, so after uploading one, press reset by hand.
- **Cost.** About 66 bytes of text per frame and one small DMA every 16 frames from the scheduler thread, outside the measured CPU window. Uncached register access waits for the PI with interrupts briefly disabled.
