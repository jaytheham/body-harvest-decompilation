#!/usr/bin/env python3
"""Summarise an SC64 hardware profile capture (see docs/sc64-hardware-profiling.md).

Usage: sc64_profile_report.py <capture.log> <output prefix>
Writes <prefix>.csv (one row per frame, ms) and <prefix>.md (per game phase/mode summary).
"""
import statistics
import sys

COUNT_HZ = 46_875_000  # osGetCount rate: 93.75 MHz CPU / 2, on NTSC and PAL consoles
RCP_HZ = 62_500_000  # RDP cycle counters
FIELDS = ("frame", "period", "cpu", "gfx", "phase", "mode", "dropped", "rdp_clock", "rdp_buffer", "rdp_pipe", "rdp_tmem")


def ms(ticks):
    return ticks * 1000.0 / COUNT_HZ


def rdp_ms(cycles):
    return cycles * 1000.0 / RCP_HZ


def pct(values, p):
    values = sorted(values)
    return values[min(len(values) - 1, int(round(p / 100 * (len(values) - 1))))]


def main():
    log, prefix = sys.argv[1], sys.argv[2]
    rows, boots = [], 0
    for line in open(log, encoding="utf-8", errors="replace"):
        parts = line.split()
        if parts[:1] == ["SC64PROF"]:
            boots += 1
        if len(parts) not in (8, 12) or parts[0] != "F":
            continue
        rows.append({"boot": boots, **dict(zip(FIELDS, (int(x, 16) for x in parts[1:])))})
    has_rdp = all("rdp_pipe" in r for r in rows)
    if not rows:
        sys.exit(f"no frame lines in {log}")

    with open(prefix + ".csv", "w") as f:
        f.write("boot,frame,period_ms,cpu_ms,gfx_ms,phase,mode,dropped,rdp_clock_ms,rdp_buffer_ms,rdp_pipe_ms,rdp_tmem_ms\n")
        for r in rows:
            rdp = ",".join(f"{rdp_ms(r[k]):.3f}" for k in ("rdp_clock", "rdp_buffer", "rdp_pipe", "rdp_tmem")) \
                if "rdp_pipe" in r else ",,,"
            f.write(f"{r['boot']},{r['frame']},{ms(r['period']):.3f},{ms(r['cpu']):.3f},{ms(r['gfx']):.3f},"
                    f"{r['phase']},{r['mode']},{r['dropped']},{rdp}\n")

    # The first frame after boot has no previous frame start, and a dropped line hides one period.
    usable = [r for r in rows if r["frame"] > 1]
    groups = {}
    for r in usable:
        groups.setdefault((r["phase"], r["mode"]), []).append(r)
    lost = sum(max(r["dropped"] for r in rows if r["boot"] == b) - min(r["dropped"] for r in rows if r["boot"] == b)
               for b in {r["boot"] for r in rows})

    out = [f"# SC64 hardware profile: {log}", "",
           f"{len(rows)} frames captured, {lost} lines dropped while USB was busy, {boots} boot header(s) seen.",
           "Times in ms. period = frame start to next frame start; cpu = CPU frame preparation "
           "(cpuFramePrepTime); gfx = graphics task submit to done (gfxTaskLatency, previous frame)."
           + (" rdp = RDP pipeline busy over the frame (DPC_PIPEBUSY), clock = RDP clock counter (DPC_CLOCK)." if has_rdp else ""),
           "",
           "| phase | mode | frames | fps | period med | period p95 | cpu med | cpu p95 | cpu max | gfx med | gfx p95 | gfx max |"
           + (" rdp med | rdp p95 | rdp max | clock med |" if has_rdp else ""),
           "|---|---|---|---|---|---|---|---|---|---|---|---|" + ("---|---|---|---|" if has_rdp else "")]
    for (phase, mode), rs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        per = [ms(r["period"]) for r in rs]
        cpu = [ms(r["cpu"]) for r in rs]
        gfx = [ms(r["gfx"]) for r in rs]
        med = statistics.median(per)
        out.append(f"| {phase} | {mode} | {len(rs)} | {1000 / med:.1f} | {med:.2f} | {pct(per, 95):.2f} | "
                   f"{statistics.median(cpu):.2f} | {pct(cpu, 95):.2f} | {max(cpu):.2f} | "
                   f"{statistics.median(gfx):.2f} | {pct(gfx, 95):.2f} | {max(gfx):.2f} |"
                   + (f" {statistics.median(rdp_ms(r['rdp_pipe']) for r in rs):.2f} | {pct([rdp_ms(r['rdp_pipe']) for r in rs], 95):.2f} |"
                      f" {max(rdp_ms(r['rdp_pipe']) for r in rs):.2f} | {statistics.median(rdp_ms(r['rdp_clock']) for r in rs):.2f} |"
                      if has_rdp else ""))
    if has_rdp:
        out += ["", "## Bottleneck per gameplay mode", "",
                "Frames over budget = period longer than the median period + 1 ms (a missed field). For each, the larger "
                "of CPU frame preparation and RDP pipeline busy time is counted as the limiter.", "",
                "| phase | mode | frames | over budget | CPU-limited | RDP-limited | cpu/period med | rdp/period med |",
                "|---|---|---|---|---|---|---|---|"]
        for (phase, mode), rs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
            if len(rs) < 20:
                continue
            budget = statistics.median(ms(r["period"]) for r in rs) + 1.0
            slow = [r for r in rs if ms(r["period"]) > budget]
            cpu_lim = sum(1 for r in slow if ms(r["cpu"]) >= rdp_ms(r["rdp_pipe"]))
            out.append(f"| {phase} | {mode} | {len(rs)} | {len(slow)} ({100 * len(slow) / len(rs):.0f}%) | {cpu_lim} | "
                       f"{len(slow) - cpu_lim} | {statistics.median(ms(r['cpu']) / ms(r['period']) for r in rs):.0%} | "
                       f"{statistics.median(rdp_ms(r['rdp_pipe']) / ms(r['period']) for r in rs):.0%} |")
    open(prefix + ".md", "w").write("\n".join(out) + "\n")
    print("\n".join(out))


if __name__ == "__main__":
    main()
