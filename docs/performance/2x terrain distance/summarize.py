"""Summarize valid 2× terrain, 20-alien profiles produced by measure.ps1."""

import csv
import hashlib
import json
import math
import statistics
import sys
from pathlib import Path


RUNS = Path(sys.argv[1] if len(sys.argv) > 1 else "build/terrain-2x-perf/final")
TRIALS = {
    "vertex-spans": (
        "Terrain vertex coverage",
        "Classify blocks before mesh generation and only fill the column spans that visible blocks can read. Reuse the block decisions during submission.",
        ("DrawTileBuffer", "func_800B5090_C4040", "func_800056D0_62D0", "func_800B960C_C85BC"),
    ),
    "cone-planes": (
        "Terrain point classification",
        "Use the existing cached camera planes at extended distance with a wider uncertainty margin. Keep the angle-table path near the cone boundary.",
        ("func_800B9228_C81D8", "Atan2s", "func_80003740_4340"),
    ),
    "water-height": (
        "Water depth lookup",
        "Read the exact heightmap corner for each extended-water vertex. Both coordinates are multiples of 256, so interpolation contributes zero.",
        ("DrawExtendedWater", "DrawVtxBufferWater", "GetTerrainHeightFixed"),
    ),
    "water-axes": (
        "Water opacity and waves",
        "Calculate squared camera distance contributions once per column and row. Precompute the four wave phases shared by all water vertices.",
        ("DrawExtendedWater", "DrawVtxBufferWater", "GetDistanceFadedAlpha", "coss"),
    ),
    "terrain-material": (
        "Terrain material lookup",
        "Use the same material table directly while generating extended vertices, with the map group row offset computed once per vertex row.",
        ("func_800B5090_C4040", "func_800056D0_62D0"),
    ),
    "rectangle-tests": (
        "Terrain rectangle dispatch",
        "Replace the switch loop with five short-circuit point tests in the original order. Keep the near-camera shortcut.",
        ("func_800B960C_C85BC", "func_800B9228_C81D8"),
    ),
    "palette-loads": (
        "Ground palette commands",
        "Reuse the resident TLUT across consecutive visible blocks with the same palette. The CI8 ground texture loads occupy the lower half of TMEM.",
        ("DrawTileBuffer", "func_800B604C_C4FFC", "func_800B753C_C64EC"),
    ),
    "light-clear": (
        "Dynamic terrain light reset",
        "Clear only the row range belonging to the current terrain ring. Keep the full allocated row stride, and clear the newly active rows when the distance grows.",
        ("ClearDynamicLightBuffer", "bzero", "DrawScene"),
    ),
    "visibility-cache": (
        "Terrain visibility reuse between frames",
        "Size the rectangle cache for extended terrain and reuse it while the camera and terrain window keys agree. Include the ring size in the key.",
        ("DrawTileBuffer", "prepareTerrainVisibility", "visibleTerrainRect", "func_800B960C_C85BC"),
    ),
    "building-hash": (
        "Building-cell lookup for collision and terrain probes",
        "Replace the initial hash modulo with a 256-entry column-remainder table and a conditional subtraction. Keep the collision probe sequence and enabled check.",
        ("func_8011D260_12C210", "func_8011E6FC_12D6AC", "ResolveAlienCollisions"),
    ),
}


def timer_stats(timers, index):
    values = sorted(row[index] / 46875 for row in timers["rows"] if row[1] == 1 and row[index] > 0)
    if not values:
        raise ValueError(f"Missing timer samples at column {index}")
    return statistics.mean(values), values[math.ceil(len(values) * 0.95) - 1], len(values)


def read_run(name):
    prefix = RUNS / name
    timers = json.loads(Path(f"{prefix}_timers.json").read_text(encoding="utf-8"))
    profile = json.loads(Path(f"{prefix}_swaps.json").read_text(encoding="utf-8"))
    if (timers["distance"], timers["aliveEveryField"]) != (2, 20):
        raise ValueError(f"{name} had the wrong terrain or alien count")
    if timers["fields"] != len(timers["rows"]) or any(row[1] != 1 for row in timers["rows"]):
        raise ValueError(f"{name} has incomplete gameplay coverage")
    if any(timers["stats"][phase]["alive"] != 20 for phase in ("start", "mid", "end")):
        raise ValueError(f"{name} had an invalid alien checkpoint")
    if profile["frames"] < timers["gameFrames"] - 2:
        raise ValueError(f"{name} had too few framebuffer swaps")
    with Path(f"{prefix}_functions.csv").open(encoding="utf-8", newline="") as handle:
        functions = {row["name"]: row for row in csv.DictReader(handle)}
    if timers["gameFrames"] != 120:
        raise ValueError(f"{name} measured {timers['gameFrames']} game frames instead of 120")
    return {
        "timers": timers, "functions": functions, "fields": timers["fields"], "swaps": profile["frames"],
        "cpu": timer_stats(timers, 3), "gfx": timer_stats(timers, 4),
        "fps": timers["gameFrames"] * 59.826 / timers["fields"],
        "sha256": hashlib.sha256(Path(f"{prefix}.z64").read_bytes()).hexdigest(),
    }


def summary_row(description, run, baseline):
    cpu, cpu95, _ = run["cpu"]
    gfx, gfx95, _ = run["gfx"]
    return (
        f"| {description} | {cpu:.3f} | {cpu - baseline['cpu'][0]:+.3f} | {cpu95:.3f} | "
        f"{gfx:.3f} | {gfx95:.3f} | {run['fps']:.2f} | {run['fields']} |"
    )


def functions_table(baseline, run, names):
    print("| Function | Calls/swap, baseline → trial | Exclusive µs/swap | Inclusive µs/swap |")
    print("|---|---:|---:|---:|")
    for name in names:
        columns = []
        for field in ("calls", "excl_us", "incl_us"):
            values = [data["functions"].get(name, {}).get(field) for data in (baseline, run)]
            columns.append(" → ".join("—" if value is None else f"{float(value):.1f}" for value in values))
        print(f"| `{name}` | {' | '.join(columns)} |")
    print()


baseline = read_run("baseline")
trials = {name: read_run(name) for name in TRIALS}
ranked = sorted(trials, key=lambda name: trials[name]["cpu"][0])
optional = {}
for name in ("baseline-repeat", "combined"):
    if (RUNS / f"{name}_functions.csv").exists():
        optional[name] = read_run(name)

print("# 2× terrain and 20 aliens in Greece")
print()
print("Each comparison covers 120 complete game updates. Trials are ordered by mean CPU frame preparation.")
print()
print("| Trial | CPU mean (ms) | CPU mean Δ (ms) | CPU p95 (ms) | Gfx mean (ms) | Gfx p95 (ms) | FPS | VI fields |")
print("|---|---:|---:|---:|---:|---:|---:|---:|")
print(summary_row("Baseline", baseline, baseline))
for name in ranked:
    print(summary_row(f"[{TRIALS[name][0]}](patches/{name}.patch)", trials[name], baseline))
for name, run in optional.items():
    title = "[Combined](patches/combined.patch)" if name == "combined" else "Baseline repeat"
    print(summary_row(title, run, baseline))
print()

if "combined" in optional:
    run = optional["combined"]
    cpu_delta = (run["cpu"][0] / baseline["cpu"][0] - 1) * 100
    fps_delta = (run["fps"] / baseline["fps"] - 1) * 100
    print("The combined build uses the three highest-ranked isolated changes.")
    print(f"Compared with the baseline, its mean CPU preparation changed by **{cpu_delta:+.1f}%** and its frame rate by **{fps_delta:+.1f}%**.")
    print()

if "baseline-repeat" in optional:
    first = baseline["timers"]
    repeat = optional["baseline-repeat"]["timers"]
    timer_keys = first.keys() - {"rom"}
    same_timers = all(first[key] == repeat[key] for key in timer_keys)
    same_profile = (RUNS / "baseline_swaps.json").read_bytes() == (RUNS / "baseline-repeat_swaps.json").read_bytes()
    if same_timers and same_profile:
        print("The two baseline runs had identical timer samples, workload snapshots and function totals.")
        print()

print("## Workload checks and artifact IDs")
print()
print("All rows used 2× terrain and 20 living aliens on every sampled field. The active-object and in-view ranges below show how much gameplay and rendering work the fixed population generated.")
print()
print("| Artifact prefix | Game updates (start → end) | Swaps | CPU / graphics timer samples | Active aliens | Aliens in view | ROM SHA-256 |")
print("|---|---:|---:|---:|---:|---:|---|")
for name, run in {"baseline": baseline, **trials, **optional}.items():
    t = run["timers"]
    bounds = f"{t['stats']['start']['gameFrame']} → {t['stats']['end']['gameFrame']}"
    print(
        f"| `{name}` | {bounds} | {run['swaps']} | {run['cpu'][2]} / {run['gfx'][2]} | "
        f"{t['minActive']}–{t['maxActive']} | {t['minInView']}–{t['maxInView']} | `{run['sha256']}` |"
    )
print()

print("## Individual changes")
print()
print("A dash in the function table means the symbol is absent or its cost is recorded in a caller.")
print()
for rank, name in enumerate(ranked, start=1):
    title, detail, targets = TRIALS[name]
    run = trials[name]
    print(f"### {rank}. {title}")
    print()
    delta = run["cpu"][0] - baseline["cpu"][0]
    print(f"{detail} CPU preparation mean changed by **{delta:+.3f} ms**. [Patch](patches/{name}.patch)")
    print()
    functions_table(baseline, run, targets)
