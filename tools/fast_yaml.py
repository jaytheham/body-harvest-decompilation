#!/usr/bin/env python3
"""Write a splat config that extracts the model and texture segments as one bin each.

The asset segments from intro_models onwards are split into thousands of textures,
vertex arrays and display lists. Extracting, converting, compiling and linking those
takes most of the time of a full extract + build. This writes a copy of the config in
which every one of those segments (groups of model assets and MIO0 texture banks) is a
single bin of the same ROM range, so an extract makes one file per segment and the
link has one input per segment. Segment names, VRAM and alignment are unchanged, so
the segment symbols (_intro_modelsSegmentRomStart, ...) are the same and the ROM
still matches. Symbols that code uses inside those segments become absolute
addresses in undefined_syms_auto, which is right while the assets are not edited.

Segments with code or C data (cutscene_camera_records) and groups of plain bins are
kept as they are. Audio segments (bh_audio_seq, bh_audio_tbl) stay separate bins but
are not converted to MIDI files and SoundFonts.

usage: fast_yaml.py <config.yaml> <output.yaml> [--from intro_models]
The output's base_path is set so that it can be written to another directory.
"""
import argparse
import os
from pathlib import Path

import yaml

# Types that link as their ROM bytes and only add converted copies on extract.
AS_BIN_TYPES = {"bh_audio_seq", "bh_audio_tbl"}
KEEP_TYPES = {"code", "c", "asm", "hasm", "data", ".data", "rodata", ".rodata", "bss", ".bss",
              "c_bss", "fixed_bss", "gap_bss", "shared_bss", "textbin", "databin", "rodatabin"}


def sub_type(sub):
    if isinstance(sub, list):
        return sub[1] if len(sub) > 1 else None
    if isinstance(sub, dict):
        return sub.get("type")
    return None


def as_bin(seg):
    """[start, bh_audio_seq, name, ...] -> [start, bin, name]; None if not such a segment."""
    if isinstance(seg, list) and len(seg) > 2 and seg[1] in AS_BIN_TYPES:
        return [seg[0], "bin", seg[2]]
    return None


def plain_audio(config):
    for i, seg in enumerate(config["segments"]):
        if as_bin(seg):
            config["segments"][i] = as_bin(seg)
        elif isinstance(seg, dict):
            subs = seg.get("subsegments", [])
            for j, sub in enumerate(subs):
                if as_bin(sub):
                    subs[j] = as_bin(sub)


def collapsible(seg):
    if not isinstance(seg, dict):
        return False  # [start, bin, name] or [end]: already one file
    kind = seg.get("type")
    if kind == "bh_mio0_bank":
        return True
    if kind != "group":
        return False
    types = {sub_type(s) for s in seg.get("subsegments", [])} - {None}
    if types & KEEP_TYPES:
        return False
    return bool(types - {"bin"})  # something to convert, not only bins


def make_fast(config, first):
    segments = config["segments"]
    names = [s.get("name") if isinstance(s, dict) else (s[2] if isinstance(s, list) and len(s) > 2 else None)
             for s in segments]
    if first not in names:
        raise SystemExit(f"fast_yaml: no segment named {first}")
    collapsed = []
    for i in range(names.index(first), len(segments)):
        seg = segments[i]
        if not collapsible(seg):
            continue
        name, start = seg["name"], seg["start"]
        if seg["type"] == "bh_mio0_bank":
            segments[i] = [start, "bin", name]
        else:
            seg["subsegments"] = [[start, "bin", name]]
        collapsed.append(name)
    return collapsed


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("config")
    parser.add_argument("output")
    parser.add_argument("--from", dest="first", default="intro_models")
    args = parser.parse_args()
    source, output = Path(args.config).resolve(), Path(args.output).resolve()
    config = yaml.safe_load(source.read_text(encoding="utf-8"))
    plain_audio(config)
    collapsed = make_fast(config, args.first)
    # base_path is relative to the config's directory.
    base = config["options"].get("base_path", ".")
    config["options"]["base_path"] = Path(os.path.relpath(source.parent / base, output.parent)).as_posix()
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(yaml.safe_dump(config, sort_keys=False, default_flow_style=None, width=200),
                      encoding="utf-8", newline="\n")
    print(f"fast_yaml: {len(collapsed)} segments as single bins: {', '.join(collapsed)}")


if __name__ == "__main__":
    main()
