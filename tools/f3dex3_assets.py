"""Translate model-bank commands (US and EU) to F3DEX3 in place, preserving segmented addresses.

Usage: f3dex3_assets.py <rom.z64> <link map> <bh.<version>.yaml>
"""

import re
import sys
from pathlib import Path
from struct import Struct

import yaml

GFX = Struct(">II")
GEOMETRY_MODES = {0x200: 0x200000, 0x1000: 0x200, 0x2000: 0x400}
UNUSED_GEOMETRY_MODES = 0x2 | 0x100000 | 0x800000
# Opaque antialiased surfaces become G_RM_RA_ZB_OPA_SURF, as in the outdoor code: same coverage, but
# the RDP no longer reads the framebuffer back for every pixel.
AA_ZB_OPA_SURF = 0x2078
IM_RD = 0x40
INTERIOR_MODELS = {
    "greece_interior_models": (9, 273),
    "java_interior_models": (10, 265),
    "america_interior_models": (11, 320),
    "siberia_interior_models": (12, 309),
    "comet_interior_models": (13, 60),
}


def geometry_mode(flags):
    new = flags & ~UNUSED_GEOMETRY_MODES
    new &= ~sum(GEOMETRY_MODES)
    for old_bit, new_bit in GEOMETRY_MODES.items():
        if flags & old_bit:
            new |= new_bit
    return new


def convert_command(w0, w1):
    op = w0 >> 24
    param = w0 & 0xFFFFFF
    if op == 0x01 and param & 0xFFFF == 64 and param >> 16 <= 7:
        flags = param >> 16
        return 0xDA380000 | ((flags & 1) << 2) | ((flags & 2) ^ 2) | ((flags >> 2) ^ 1), w1
    if op == 0x03:
        index = param >> 16
        if 0x86 <= index <= 0x94 and index % 2 == 0 and param & 0xFFFF == 16:
            light = (index - 0x86) // 2
            return 0xDC08000A | ((2 + light * 2) << 8), w1
    if op == 0x04:
        count = (param >> 10) & 0x3F
        first = param >> 17
        if count and first + count <= 56 and (param & 0x3FF) == count * 16 - 1:
            return 0x01000000 | (count << 12) | ((first + count) << 1), w1
    if op == 0x06 and param in (0, 0x10000):
        return 0xDE000000 | param, w1
    if op == 0xB1 and (param | w1) & ~0x3E3E3E == 0:
        return 0x06000000 | param, w1
    if op in (0xB6, 0xB7) and param == 0:
        # RSP geometry mode commands carry the keep mask in the low 24 bits.
        flags = geometry_mode(w1)
        return (0xD9000000 | (0xFFFFFF ^ flags), 0) if op == 0xB6 else (0xD9FFFFFF, flags)
    if op == 0xB8 and param == 0 and w1 == 0:
        return 0xDF000000, 0
    if op in (0xB9, 0xBA):
        shift, bits = param >> 8, param & 0xFF
        if bits and shift + bits <= 32:
            if op == 0xB9 and (shift, bits) == (3, 29) and w1 & 0xFFFF == AA_ZB_OPA_SURF:
                w1 &= ~IM_RD
            return ((op + 0x29) << 24) | ((32 - shift - bits) << 8) | (bits - 1), w1
    if op == 0xBB and (param & 0xFF) <= 1 and param < 0x4000:
        return 0xD7000000 | (param & ~0xFF) | ((param & 1) << 1), w1
    if op == 0xBC:
        index, offset = param & 0xFF, param >> 8
        if index == 2 and offset == 0 and 0x80000020 <= w1 <= 0x80000100:
            return 0xDB020000, (w1 - 0x80000020) // 2
        if index == 0x0A and offset % 32 in (0, 4):
            return 0xDB0A0000 | (offset // 32 * 16 + offset % 32), w1 & ~0xFF
        if index in (6, 8) and offset <= 0x3C:
            return 0xDB000000 | (index << 16) | offset, w1
        if index == 4:
            return 0xE0000000, 0  # Clip-ratio commands are no-ops in F3DEX3.
        if index == 14 and offset == 0:
            return 0xDB008006, w1 & 0xFFFF
    if op == 0xBD and param == 0 and w1 == 0:
        return 0xD8380000, 64
    if op == 0xBE and (param | w1) & ~0x7E == 0:
        return 0x03000000 | param, w1
    if op == 0xBF and param == 0 and w1 & ~0x3E3E3E == 0:
        return 0x05000000 | w1, 0
    if op in (0x00, 0xE6, 0xE7, 0xE8) and param == 0 and w1 == 0:
        return w0, w1
    if op in (0xF0, 0xF2, 0xF3, 0xF4, 0xF5, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD):
        return w0, w1
    raise ValueError(f"Unsupported F3DEX command {w0:08X} {w1:08X}")


def patch_range(rom, start, end):
    for offset in range(start, end, GFX.size):
        w0, w1 = GFX.unpack_from(rom, offset)
        try:
            GFX.pack_into(rom, offset, *convert_command(w0, w1))
        except ValueError as error:
            raise ValueError(f"ROM offset {offset:#x}: {error}") from error


def interior_display_lists(bank, segment, list_count):
    # Interior banks interleave textures, vertices, and terminated display lists.
    # Walk backward from each terminator and validate the complete set of call targets
    # before editing. Lists and texture/vertex data must retain their bank offsets.
    commands = list(GFX.iter_unpack(bank))
    terminator = (0xB8000000, 0)
    ranges = []
    for last, command in enumerate(commands):
        if command != terminator:
            continue
        first = last
        while first > 0 and commands[first - 1] != terminator:
            w0, w1 = commands[first - 1]
            opcode = w0 >> 24
            if opcode in (0x01, 0x03, 0x04, 0x06, 0xFD) and (w1 & 3 or not 1 <= w1 >> 24 <= 15):
                break
            try:
                convert_command(w0, w1)
            except ValueError:
                break
            first -= 1
        if not any(w0 >> 24 in (0x04, 0x06) for w0, _ in commands[first:last]):
            raise ValueError(f"Unexpected interior list at bank offset {last * GFX.size:#x}")
        ranges.append((first, last + 1))

    if len(ranges) != list_count:
        raise ValueError(f"Interior segment {segment:#x} has {len(ranges)} lists, expected {list_count}")

    for first, last in ranges:
        for w0, w1 in commands[first:last]:
            if w0 >> 24 != 0x06:
                continue
            index = (w1 & 0xFFFFFF) // GFX.size
            if w1 >> 24 != segment or w1 % GFX.size or not any(lo <= index < hi for lo, hi in ranges):
                raise ValueError(f"Invalid display-list call target {w1:#x} in interior segment {segment:#x}")

    return ranges


def gfx_chunks(segments):
    """Display-list ranges of each model bank that names them, as offsets from the bank start."""
    banks = {}
    for segment, following_segment in zip(segments, segments[1:]):
        if not isinstance(segment, dict) or "subsegments" not in segment:
            continue
        chunks = segment["subsegments"]
        if not any(isinstance(chunk, list) and chunk[1:2] == ["bh_gfx"] for chunk in chunks):
            continue
        # The next bank bounds the final child of this bank.
        bank_end = following_segment["start"] if isinstance(following_segment, dict) else following_segment[0]
        chunks = [*chunks, [bank_end]]
        banks[segment["name"]] = [(chunk[0] - segment["start"], following[0] - segment["start"])
                                  for chunk, following in zip(chunks, chunks[1:])
                                  if isinstance(chunk, list) and chunk[1:2] == ["bh_gfx"]]
    return banks


def us_gfx_chunks(config, linked_starts, data, known):
    """Borrow the US display-list layout for banks this version's config extracts as one blob.

    The EU config extracts every model bank as a single bin. The banks hold the same display lists
    at the same offsets as US (all are byte-identical except the end of intro_models, past its last
    list), so the US layout applies once each borrowed range is checked against the US baserom.
    """
    us_config = config.with_name("bh.us.yaml")
    us_baserom = config.with_name("baserom.us.z64")
    if us_config == config:
        return {}
    if not us_baserom.exists():
        raise FileNotFoundError(f"{us_baserom} is needed to find the display lists of this version's model banks")
    us_segments = yaml.safe_load(us_config.read_text(encoding="utf-8"))["segments"]
    us_starts = {segment["name"]: segment["start"] for segment in us_segments if isinstance(segment, dict) and "start" in segment}
    us_rom = us_baserom.read_bytes()
    borrowed = {}
    for name, ranges in gfx_chunks(us_segments).items():
        if name in known or name not in linked_starts:
            continue
        start, us_start = linked_starts[name], us_starts[name]
        for first, last in ranges:
            if data[start + first:start + last] != us_rom[us_start + first:us_start + last]:
                raise ValueError(f"{name}: bytes at bank offset {first:#x} differ from US; its display lists are unknown")
        borrowed[name] = ranges
    return borrowed


def convert_rom_model_lists(rom, link_map, config):
    segments = yaml.safe_load(config.read_text(encoding="utf-8"))["segments"]
    linked_starts = {
        name: int(address, 16) for address, name in
        re.findall(r"(?m)^\s+(0x[0-9a-f]+)\s+_(\w+)SegmentRomStart = __romPos", link_map)
    }
    data = bytearray(rom.read_bytes())
    for segment in segments:
        if isinstance(segment, list) and len(segment) > 2 and segment[2] in INTERIOR_MODELS:
            name = segment[2]
            start = linked_starts[name]
            end = linked_starts[name.replace("_models", "_textures")]
            segment_number, list_count = INTERIOR_MODELS[name]
            for first, last in interior_display_lists(data[start:end], segment_number, list_count):
                patch_range(data, start + first * GFX.size, start + last * GFX.size)
    banks = gfx_chunks(segments)
    banks.update(us_gfx_chunks(config, linked_starts, data, banks))
    for name, ranges in banks.items():
        start = linked_starts[name]
        for first, last in ranges:
            patch_range(data, start + first, start + last)
    rom.write_bytes(data)


if __name__ == "__main__":
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    rom, link_map, config = (Path(arg) for arg in sys.argv[1:])
    convert_rom_model_lists(rom, link_map.read_text(encoding="utf-8"), config)
