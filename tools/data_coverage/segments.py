"""
segments.py - how many ROM bytes of each kind the splat config (bh.<version>.yaml) lays out, and how much of the data
among them is defined.

Every leaf segment covers the bytes from its start to the next segment's start (the last top-level entry,
`[0xC00000]`, is the ROM end). Each leaf gets one class from its splat type (class_of):

  code       c, asm, hasm, lib: functions; counted by progress.py, not here
  c_data     .data, .rodata, .bss and the BSS extension types: data defined in a C file
  asset      image and palette types (rgba16, ci8, palette, ...), the ROM header, and the decoded members of a
             bh_mio0_bank (their packed bytes; the rest of the bank is raw, as tools/splat_ext/bh_mio0_bank.py links
             it): data extracted to a known format
  asm_data   data, rodata (no dot): data splat disassembles to a .s file; split into labels, but not defined in C
  raw        bin, databin: bytes copied into the ROM as they are
  other      any type not listed above, so a new splat type is visible instead of silently joining a class

Defined data is c_data + asset. Data is every class but code.

Asset tags: a top-level segment whose opening line (`- name: x` or `- [0x..., bin, x]`) ends in the comment
`# data: asset` is a pure asset (audio, models, textures, layouts, animation). Its ROM range is an asset range; every
byte outside the asset ranges is code-reachable, data the game code reads. Two figures come out of that:

  code_reachable   defined / data bytes outside the asset ranges (the headline)
  whole_rom        defined / data bytes over the whole ROM

The ranges are ROM offsets, so today's ranges also apply to an old config whose segments were named or split
differently (the history). Tags are read from the raw text, because a YAML parser drops comments; splat ignores them,
so a tag changes no build.
"""

from __future__ import annotations

import re
from pathlib import Path

import yaml

CODE_TYPES = frozenset({"c", "asm", "hasm", "lib"})
C_DATA_TYPES = frozenset({".data", ".rodata", ".bss", ".c_bss", ".fixed_bss", "shared_bss", "gap_bss", "bss"})
ASSET_TYPES = frozenset({
    "rgba16", "rgba32", "ci4", "ci8", "ia4", "ia8", "ia16", "i4", "i8", "palette", "bh_mio0_bank", "header", "rnc",
    "sssv_vtx", "vtx", "bh_gfx", "bh_audio_tbl", "bh_audio_seq",
})
ASM_DATA_TYPES = frozenset({"data", "rodata"})
RAW_TYPES = frozenset({"bin", "databin"})
CLASSES = ("code", "c_data", "asset", "asm_data", "raw", "other")
DEFINED_CLASSES = ("c_data", "asset")
DATA_CLASSES = tuple(c for c in CLASSES if c != "code")

MIO0_BANK_TYPE = "bh_mio0_bank"
ASSET_TAG = "# data: asset"
RE_TOP_LEVEL = re.compile(r"^  - (?:name:\s*([A-Za-z_]\w*)|\[\s*0x[0-9A-Fa-f]+\s*,\s*\w+\s*,\s*([A-Za-z_][\w/]*))")


def class_of(segment_type: str) -> str:
    """The class (one of CLASSES) of a splat segment type."""
    for name, types in (("code", CODE_TYPES), ("c_data", C_DATA_TYPES), ("asset", ASSET_TYPES),
                        ("asm_data", ASM_DATA_TYPES), ("raw", RAW_TYPES)):
        if segment_type in types:
            return name
    return "other"


def asset_tags(text: str) -> frozenset:
    """Names of the top-level segments whose opening line carries the `# data: asset` tag."""
    tagged = set()
    for line in text.splitlines():
        match = RE_TOP_LEVEL.match(line)
        if match and line.rstrip().endswith(ASSET_TAG):
            tagged.add(match.group(1) or match.group(2))
    return frozenset(tagged)


def _entry(segment) -> tuple:
    """(start, type, name) of a list or dict segment; type and name are None for a bare `[end]` marker."""
    if isinstance(segment, list):
        return (segment[0] if segment else None, segment[1] if len(segment) > 1 else None,
                segment[2] if len(segment) > 2 else None)
    if isinstance(segment, dict):
        return segment.get("start"), segment.get("type"), segment.get("name")
    return None, None, None


def _bank_leaves(segment: dict, start: int, end: int):
    """Yield (type, start, end) for a bh_mio0_bank: each decoded member's packed bytes, and the gaps between them as
    bin, whatever the bank's subsegments say."""
    position = start
    for member in sorted(segment.get("decoded_members", ()), key=lambda m: m["start"]):
        lo, hi = max(member["start"], position), min(member["end"], end)
        if hi <= lo:
            continue
        if lo > position:
            yield "bin", position, lo
        yield MIO0_BANK_TYPE, lo, hi
        position = hi
    if position < end:
        yield "bin", position, end


def _leaves(segments: list, end: int):
    """Yield (type, start, end) for every leaf under `segments`, which ends at `end`."""
    entries = [_entry(s) for s in segments]
    for i, (start, segment_type, _) in enumerate(entries):
        if segment_type is None or not isinstance(start, int):
            continue
        following = next((e[0] for e in entries[i + 1:] if isinstance(e[0], int)), end)
        if following <= start:
            continue
        segment = segments[i]
        if segment_type == MIO0_BANK_TYPE:
            yield from _bank_leaves(segment, start, following)
        elif isinstance(segment, dict) and segment.get("subsegments"):
            yield from _leaves(segment["subsegments"], following)
        else:
            yield segment_type, start, following


def top_level(config: dict) -> list:
    """[(name, start, end, [(type, start, end) leaves])] for each top-level segment, in ROM order."""
    segments = config["segments"]
    starts = [_entry(s)[0] for s in segments]
    rom_end = next((s for s in reversed(starts) if isinstance(s, int)), 0)
    out = []
    for i, segment in enumerate(segments):
        start, segment_type, name = _entry(segment)
        if segment_type is None or not isinstance(start, int):
            continue
        following = next((s for s in starts[i + 1:] if isinstance(s, int)), rom_end)
        out.append((name or f"0x{start:X}", start, following, list(_leaves([segment], following))))
    return out


def _overlap(lo: int, hi: int, ranges: list) -> int:
    """How many bytes of [lo, hi) fall inside the (start, end) ranges, which do not overlap each other."""
    return sum(max(0, min(hi, end) - max(lo, start)) for start, end in ranges)


def _figure(by_class: dict) -> dict:
    """Class bytes, data bytes, defined bytes and the defined percentage."""
    data = sum(by_class[c] for c in DATA_CLASSES)
    defined = sum(by_class[c] for c in DEFINED_CLASSES)
    return {"bytes": dict(by_class), "data": data, "defined": defined,
            "defined_pct": round(100.0 * defined / data, 2) if data else 0.0}


def asset_ranges(text: str) -> list:
    """The (start, end) ROM ranges of the tagged top-level segments of one config text.

    Raises ValueError when no segment is tagged, or a tag names no segment, so a lost tag cannot pass unnoticed.
    """
    tags = asset_tags(text)
    if not tags:
        raise ValueError("no top-level segment carries the `# data: asset` tag")
    rows = top_level(yaml.safe_load(text))
    unknown = sorted(tags - {r[0] for r in rows})
    if unknown:
        raise ValueError("asset tags name no segment: " + ", ".join(unknown))
    return [(start, end) for name, start, end, _ in rows if name in tags]


def summarise(text: str, ranges: list | None = None) -> dict:
    """The coverage record of one config text: code_reachable, whole_rom, the segment list and the unknown types.

    `ranges` are the asset ranges to apply; by default they are read from the text's own tags (asset_ranges).
    """
    if ranges is None:
        ranges = asset_ranges(text)
    rows = top_level(yaml.safe_load(text))
    whole = {c: 0 for c in CLASSES}
    reachable = {c: 0 for c in CLASSES}
    other_types = set()
    segments_out = []
    for name, start, end, leaves in rows:
        own = {c: 0 for c in CLASSES}
        for leaf_type, lo, hi in leaves:
            cls = class_of(leaf_type)
            if cls == "other":
                other_types.add(leaf_type)
            own[cls] += hi - lo
            whole[cls] += hi - lo
            reachable[cls] += (hi - lo) - _overlap(lo, hi, ranges)
        segments_out.append({
            "name": name,
            "asset": _overlap(start, end, ranges) == end - start > 0,
            "bytes": own,
            "data": sum(own[c] for c in DATA_CLASSES),
            "defined": sum(own[c] for c in DEFINED_CLASSES),
        })
    return {
        "code_reachable": _figure(reachable),
        "whole_rom": _figure(whole),
        "segments": segments_out,
        "other_types": sorted(other_types),
    }


def collect(root: Path, version: str = "us") -> dict:
    """summarise() of the repository's bh.<version>.yaml."""
    return summarise((Path(root) / f"bh.{version}.yaml").read_text(encoding="utf-8"))
