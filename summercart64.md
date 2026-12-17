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
tools/sc64req.sh build eu nonmatching SC64_PROFILE   # build with profiling + remote reboot support
TIMEOUT=60 tools/sc64req.sh deployer upload --reboot build.eu/bh.eu.z64 --save-type eeprom4k
TIMEOUT=30 tools/sc64req.sh deployer debug --no-writeback   # read the game's USB output for 30 s
tools/sc64req.sh stop                             # close the bridge (it must be restarted by double-click)
```

- **Use the EU build** (`build.eu/`). The console is PAL. Exception: F3DEX3 (`f3dex3` build token, `tools/sc64-profile.sh -f`) is US-only; the US ROM boots fine on the PAL console and runs its PAL video path (`osTvType` 0, 50 Hz), so its timings compare with EU, not with a US console.
- **Always pass `--save-type eeprom4k`.**
- `TIMEOUT` = seconds the command may run on Windows. Long-running commands like `debug` are killed at the timeout and their output so far is kept.
- `WAIT` = seconds the script waits (default 150; the device shell's limit is 180). If it says `still running`, fetch later with `tools/sc64req.sh result <id>`.
- The bridge refuses `firmware` and `update`. Don't update the cart's firmware.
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
