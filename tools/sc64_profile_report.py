#!/usr/bin/env python3
"""Summarise an SC64 hardware profile capture (see docs/sc64-hardware-profiling.md).

Usage: sc64_profile_report.py <capture.log> <output prefix>
Writes <prefix>.csv (one row per frame, ms) and <prefix>.md (per game phase/mode summary).
"""
import statistics
import sys

COUNT_HZ = 46_875_000  # osGetCount rate: 93.75 MHz CPU / 2, on NTSC and PAL consoles
RCP_HZ = 62_500_000  # RDP cycle counters
FIELDS = ("frame", "period", "cpu", "gfx", "phase", "mode", "dropped", "rdp_clock", "rdp_buffer", "rdp_pipe", "rdp_tmem",
          "vi_fields", "presented", "late_presented", "rsp_graphics", "rsp_audio", "cpu_terrain", "cpu_scene", "cpu_simulation")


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
    field_ms = None
    for line in open(log, encoding="utf-8", errors="replace"):
        parts = line.split()
        if parts[:1] == ["SC64PROF"]:
            boots += 1
            if len(parts) >= 3:
                field_ms = 1000 / (49.92 if int(parts[2], 16) == 0 else 59.83)
        if len(parts) not in (8, 12, 15, 17, 20, 26, 27) or parts[0] != "F":
            continue
        rows.append({"boot": boots, **dict(zip(FIELDS, (int(x, 16) for x in parts[1:])))})
    has_rdp = all("rdp_pipe" in r for r in rows)
    has_vi = all("vi_fields" in r for r in rows)
    has_rsp = all("rsp_graphics" in r for r in rows)
    has_cpu_split = all("cpu_terrain" in r for r in rows)
    if not rows:
        sys.exit(f"no frame lines in {log}")

    with open(prefix + ".csv", "w") as f:
        f.write("boot,frame,period_ms,cpu_ms,gfx_ms,phase,mode,dropped,rdp_clock_ms,rdp_buffer_ms,rdp_pipe_ms,rdp_tmem_ms")
        if has_vi:
            f.write(",vi_fields,presented,late_presented")
        if has_rsp:
            f.write(",rsp_graphics_ticks,rsp_audio_ticks")
        if has_cpu_split:
            f.write(",cpu_terrain_ms,cpu_scene_ms,cpu_simulation_ms")
        f.write("\n")
        for r in rows:
            rdp = ",".join(f"{rdp_ms(r[k]):.3f}" for k in ("rdp_clock", "rdp_buffer", "rdp_pipe", "rdp_tmem")) \
                if "rdp_pipe" in r else ",,,"
            vi = f",{r['vi_fields']},{r['presented']},{r['late_presented']}" if has_vi else ""
            rsp = f",{r['rsp_graphics']},{r['rsp_audio']}" if has_rsp else ""
            split = "," + ",".join(f"{ms(r[k]):.3f}" for k in ("cpu_terrain", "cpu_scene", "cpu_simulation")) if has_cpu_split else ""
            f.write(f"{r['boot']},{r['frame']},{ms(r['period']):.3f},{ms(r['cpu']):.3f},{ms(r['gfx']):.3f},"
                    f"{r['phase']},{r['mode']},{r['dropped']},{rdp}{vi}{rsp}{split}\n")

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
    if has_vi:
        out += ["", "## Framebuffer presentation", "",
                "Late swaps had more than two VI fields between framebuffer changes.", "",
                "| phase | mode | fields | swaps | late swaps | swaps per 100 fields |",
                "|---|---|---:|---:|---:|---:|"]
        for (phase, mode), rs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
            pairs = [(a, b) for a, b in zip(rs, rs[1:]) if b["boot"] == a["boot"] and b["frame"] == a["frame"] + 1]
            fields, swaps, late = (sum(b[key] - a[key] for a, b in pairs)
                                  for key in ("vi_fields", "presented", "late_presented"))
            if fields:
                out.append(f"| {phase} | {mode} | {fields} | {swaps} | {late} | {100 * swaps / fields:.2f} |")
    if has_rsp:
        out += ["", "## RSP occupancy", "",
                "Mean time per sampled frame in completed RSP task segments, including time spent waiting on the RDP.",
                "", "| phase | mode | graphics ms | audio ms |", "|---|---|---:|---:|"]
        for (phase, mode), rs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
            pairs = [(a, b) for a, b in zip(rs, rs[1:]) if b["boot"] == a["boot"] and b["frame"] == a["frame"] + 1]
            if pairs:
                gfx, audio = (ms(sum((b[key] - a[key]) & 0xFFFFFFFF for a, b in pairs)) / len(pairs)
                              for key in ("rsp_graphics", "rsp_audio"))
                out.append(f"| {phase} | {mode} | {gfx:.2f} | {audio:.2f} |")
    if has_rdp and field_ms:
        budget = 2 * field_ms
        out += ["", f"## CPU and RDP against the two-field budget ({budget:.2f} ms)", "",
                "CPU preparation and RDP pipeline busy time overlap. Counts show how often each measurement "
                "exceeded the budget.", "",
                "| phase | mode | frames | CPU over budget | RDP over budget | both over budget |",
                "|---|---|---:|---:|---:|---:|"]
        for (phase, mode), rs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
            if len(rs) < 20:
                continue
            slow = [(ms(r["cpu"]) > budget, rdp_ms(r["rdp_pipe"]) > budget) for r in rs]
            cpu = sum(a for a, _ in slow)
            rdp = sum(b for _, b in slow)
            both = sum(a and b for a, b in slow)
            out.append(f"| {phase} | {mode} | {len(rs)} | {cpu} | {rdp} | {both} |")
    open(prefix + ".md", "w").write("\n".join(out) + "\n")
    print("\n".join(out))


if __name__ == "__main__":
    main()
