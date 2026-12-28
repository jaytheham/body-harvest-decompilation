#!/usr/bin/env python3
"""Make the single-file web patcher that turns a player's own Body Harvest ROM into Super Body Harvest.

See README.md in this folder for the full release steps. In short, build both versions, then run this:

    .\\tools\\make.ps1
    .\\tools\\make.ps1 -Version eu
    python tools/patcher/make_patcher.py

It writes "Super Body Harvest Patcher (v1).html". Needs PyYAML and bsdiff4 (pip install bsdiff4==1.4.4).

The page must not contain original game data, so it holds only the difference from the original ROM:

- the model display lists that the build translates to F3DEX3 are listed as ranges, and the page translates them itself;
- the rest is a bsdiff: copies from the original ROM with a (mostly zero) number to add to each byte, which are
  meaningless without that ROM, plus "extra" bytes that aren't in it, which are the mod's compiled code;
- anything in "extra" that matches MIN_COPY or more bytes anywhere in the original is turned back into a copy, and
  the result is checked: the script stops if any is left.

Every patch is applied here and compared with the built ROM before the page is written.
"""
import argparse
import base64
import hashlib
import json
import re
import struct
import sys
import tempfile
import zlib
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import f3dex3_assets  # noqa: E402

try:
    import bsdiff4.core
except ImportError:
    sys.exit("This needs the bsdiff4 package: python -m pip install bsdiff4")

MIN_COPY = 12
REGIONS = {
    "us": {"label": "NTSC", "name": "US", "built": "build/bh.us.z64"},
    "eu": {"label": "PAL", "name": "EU", "built": "build.eu/bh.eu.z64"},
}


def translate_display_lists(base, version):
    """Return the original ROM with its display lists translated, and the ranges that were."""
    config = ROOT / f"bh.{version}.yaml"
    starts = {}
    for segment in yaml.safe_load(config.read_text(encoding="utf-8"))["segments"]:
        if isinstance(segment, dict) and "start" in segment:
            starts[segment["name"]] = segment["start"]
        elif isinstance(segment, list) and len(segment) > 2:
            starts[segment[2]] = segment[0]
    # The build's converter finds each bank through the link map; give it the original ROM's layout in that form.
    link_map = "\n".join(f" 0x{start:x}  _{name}SegmentRomStart = __romPos" for name, start in starts.items())
    ranges = []
    patch_range = f3dex3_assets.patch_range

    def record(rom, start, end):
        ranges.append((start, end))
        patch_range(rom, start, end)

    f3dex3_assets.patch_range = record
    try:
        with tempfile.TemporaryDirectory() as folder:
            rom = Path(folder) / "rom.z64"
            rom.write_bytes(base)
            f3dex3_assets.convert_rom_model_lists(rom, link_map, config)
            return rom.read_bytes(), sorted(ranges)
    finally:
        f3dex3_assets.patch_range = patch_range


def find_strings(data, wanted):
    """Offsets in data of the MIN_COPY-byte strings in wanted."""
    found = {}
    for offset in range(len(data) - MIN_COPY + 1):
        string = data[offset:offset + MIN_COPY]
        if string in wanted and string not in found:
            found[string] = offset
    return found


def strings(data):
    return {data[i:i + MIN_COPY] for i in range(len(data) - MIN_COPY + 1)}


def make_ops(source, target):
    """Return [(source offset, bytes to add to the source, extra bytes)], in target order."""
    control, diff, extra = bsdiff4.core.diff(source, target)
    if isinstance(control, bytes):
        # Sign and magnitude, not two's complement.
        values = [-(x & ((1 << 63) - 1)) if x >> 63 else x for x in struct.unpack(f"<{len(control) // 8}Q", control)]
        control = list(zip(values[::3], values[1::3], values[2::3]))
    pieces = []
    source_pos = diff_pos = extra_pos = 0
    for add, insert, seek in control:
        pieces.append((source_pos, diff[diff_pos:diff_pos + add], extra[extra_pos:extra_pos + insert]))
        source_pos += add + seek
        diff_pos += add
        extra_pos += insert

    wanted = set()
    for _, _, inserted in pieces:
        wanted |= strings(inserted)
    found = find_strings(source, wanted)
    ops = []
    for offset, added, inserted in pieces:
        start = i = 0
        while i + MIN_COPY <= len(inserted):
            match = found.get(inserted[i:i + MIN_COPY])
            if match is None:
                i += 1
                continue
            length = MIN_COPY
            while (i + length < len(inserted) and match + length < len(source)
                   and inserted[i + length] == source[match + length]):
                length += 1
            ops.append((offset, added, inserted[start:i]))
            offset, added = match, bytes(length)
            i += length
            start = i
        ops.append((offset, added, inserted[start:]))
    return ops


def apply_ops(source, ops):
    out = bytearray()
    for offset, added, inserted in ops:
        out += bytes((a + b) & 0xFF for a, b in zip(source[offset:offset + len(added)], added)) if any(added) \
            else source[offset:offset + len(added)]
        out += inserted
    return bytes(out)


def varint(value):
    out = bytearray()
    while value > 0x7F:
        out.append(value & 0x7F | 0x80)
        value >>= 7
    out.append(value)
    return bytes(out)


def signed_varint(value):
    return varint(value * 2 if value >= 0 else -value * 2 - 1)


def pack(size, ranges, ops):
    """The layout that applyPatch in template.html reads."""
    diff = b"".join(added for _, added, _ in ops)
    extra = b"".join(inserted for _, _, inserted in ops)
    out = bytearray()
    for value in (size, len(ranges), len(ops), len(diff), len(extra)):
        out += varint(value)
    end = 0
    for first, last in ranges:
        out += varint(first - end) + varint(last - first)
        end = last
    offset = 0
    for start, added, inserted in ops:
        out += signed_varint(start - offset) + varint(len(added)) + varint(len(inserted))
        offset = start + len(added)
    return bytes(out) + diff + extra


def make_region(version, built):
    region = REGIONS[version]
    base = (ROOT / f"baserom.{version}.z64").read_bytes()
    expected = yaml.safe_load((ROOT / f"bh.{version}.yaml").read_text(encoding="utf-8"))["sha1"].lower()
    if hashlib.sha1(base).hexdigest() != expected:
        sys.exit(f"baserom.{version}.z64 is not the original ROM.")
    target = built.read_bytes()
    source, ranges = translate_display_lists(base, version)
    ops = make_ops(source, target)
    if apply_ops(source, ops) != target:
        sys.exit(f"{version}: the patch does not reproduce {built}")

    # Translated display lists aren't in the source any more, so check against the untouched ROM.
    inserted = [piece for _, _, piece in ops]
    leaked = find_strings(base, set().union(*map(strings, inserted)))
    if leaked:
        sys.exit(f"{version}: {len(leaked)} strings of {MIN_COPY} bytes from the original ROM are left in the patch")
    data = zlib.compress(pack(len(target), ranges, ops), 9)
    print(f"{region['name']}: {len(target)} bytes, {sum(map(len, inserted))} of them new; patch is {len(data)} bytes; "
          f"none of the new bytes match {MIN_COPY} or more in a row in the original")
    return {"label": region["label"], "name": region["name"], "size": len(base), "sha1": expected,
            "patchedSha1": hashlib.sha1(target).hexdigest(), "patch": base64.b64encode(data).decode()}


def embed_files(page):
    """Put the pictures and fonts that the template links to into the page itself."""
    types = {"webp": "image/webp", "woff2": "font/woff2"}

    def data_url(match):
        data = Path(__file__).with_name(match[1]).joinpath(match[2]).read_bytes()
        return f"data:{types[match[3]]};base64,{base64.b64encode(data).decode()}"

    return re.sub(r"\b(images|fonts)/([\w-]+\.(webp|woff2))", data_url, page)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--us", type=Path, default=ROOT / REGIONS["us"]["built"], help="built US ROM")
    parser.add_argument("--eu", type=Path, default=ROOT / REGIONS["eu"]["built"], help="built EU ROM")
    parser.add_argument("--release", default="v1", help='the name in the file names, such as "v1"')
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    newest = max(path.stat().st_mtime for folder in ("src", "include") for path in (ROOT / folder).rglob("*.[ch]"))
    regions = []
    for version, built in (("us", args.us), ("eu", args.eu)):
        if not built.exists():
            sys.exit(f"{built} is missing: build the {version} version first.")
        if built.stat().st_mtime < newest:
            sys.exit(f"{built} is older than the source code: build the {version} version again first.")
        regions.append(make_region(version, built))
    page = (Path(__file__).with_name("template.html")).read_text(encoding="utf-8")
    page = embed_files(page)
    page = page.replace("/*REGIONS*/[]", json.dumps(regions)).replace("/*RELEASE*/", args.release)
    output = args.output or ROOT / f"Super Body Harvest Patcher ({args.release}).html"
    output.write_text(page, encoding="utf-8", newline="\n")
    print(f"Wrote {output} ({output.stat().st_size} bytes)")


if __name__ == "__main__":
    main()
