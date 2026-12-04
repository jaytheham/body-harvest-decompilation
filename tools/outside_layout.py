"""Keep the retail US binary interfaces used by the outdoor performance build."""
import math
import re
import struct
from pathlib import Path


def sine_table():
    """Expand the SDK quarter-wave samples into one cycle in the US overlay."""
    source = Path(__file__).resolve().parents[1] / "src/libultra/sintable.h"
    values = source.read_text(encoding="utf-8").split("{", 1)[1].split("}", 1)[0]
    quarter = [int(word, 16) for word in re.findall(r"0x[0-9a-fA-F]+", values)]
    if len(quarter) != 1024:
        raise ValueError("Expected 1024 signed sine samples")
    half = quarter + quarter[::-1]
    wave = half + [-value for value in half]
    return "outsideSine = .;\n" + "\n".join(
        "SHORT(0x%04X);" % (value & 0xFFFF) for value in wave
    )


def default_terrain_light():
    """Encode the normal and dot product with the original R4300 rounding."""
    def single(value):
        return struct.unpack(">f", struct.pack(">f", value))[0]

    sun = tuple(map(single, (0.39, 0.89, -0.3)))
    values = []
    for dx in range(-16, 16):
        for dz in range(-16, 16):
            x, y, z = dx * 32, 512, dz * 32
            scale = single(127.5 / single(math.sqrt(x*x + y*y + z*z)))
            nx, ny, nz = (int(single(scale * v)) for v in (x, y, z))
            dot = single(single(single(nx * sun[0]) + single(ny * sun[1])) + single(nz * sun[2]))
            values.append(max(1, min(127, int(dot))))
    return "groundDefaultLight = .;\n" + "\n".join("BYTE(%d);" % v for v in values)


def preserve_layout(script):
    # Packed level data contains absolute addresses. Keep the original data
    # and BSS bases when shrinking the code on this performance branch.
    # Sizes are relative to the beginning of each output section.
    limits = {
        "core": (0x2DA10, 0x3F720),
        "overlay_gameplay_frontend": (0x20740, 0x3EB00),
        "overlay_gameplay_outside": (0xCB680, 0xD9110),
        "overlay_gameplay_inside": (0x1DB80, 0x354B0),
        "overlay_level_greece": (0x84A0, 0x9790),
        "overlay_level_java": (0xB7D0, 0xC2E0),
        "overlay_level_america": (0xA680, 0xC160),
        "overlay_level_siberia": (0xC120, 0xE3C0),
        "overlay_level_comet": (0x101B0, 0x12F60),
    }
    # Spread frequently alternating code across the VR4300's direct-mapped
    # instruction cache. Sizes are from the Greece instruction fetch trace.
    for unit, padding in (("BF9C0", 768), ("F9230", 192), ("1312D0", 32), ("145D70", 800)):
        marker = f"build/src/overlay_gameplay/outside/{unit}.c.o(.text);"
        script = script.replace(marker, f". += {padding};\n        {marker}")
    # These shifts reduce instruction conflicts between game, audio and OS
    # routines while preserving the exception-table and core-data addresses.
    for unit, padding in (("core/53F0", 224), ("core/12C80", 320),
                          ("libultra/sndplayer", 32), ("libultra/load", 32),
                          ("libultra/contram", 384)):
        marker = f"build/src/{unit}.c.o(.text);"
        script = script.replace(marker, f". += {padding};\n        {marker}")
    marker = "_overlay_gameplay_outsideSegmentTextEnd = .;"
    cache = "\n".join(
        f"build/src/overlay_gameplay/outside/{name}.c.o(.bss);"
        for name in ("terrain_cache", "entity_cache")
    )
    script = script.replace(marker, f"{cache}\n        {sine_table()}\n        {default_terrain_light()}\n        {marker}")
    for segment, (text_end, rodata_end) in limits.items():
        for section, offset in (("Text", text_end), ("RoData", rodata_end)):
            marker = f"_{segment}Segment{section}End = .;"
            script = script.replace(marker, f". = 0x{offset:X};\n        {marker}")
    # These two assembly files each contain one unreferenced routine.
    script = re.sub(r"^.*build/asm/(29870|29960)\.s\.o\(.*$", "", script, flags=re.M)
    # The SDK interrupt table contains raw handler addresses. Game data
    # tables also have fixed-address aliases in undefined_syms.us.txt.
    anchors = {
        "build/asm/libultra/exceptasm.s.o(.text);": 0x22CA0,
        "overlay_gameplay_outside_weaponData_c = .;": 0xD5970,
        "build/src/core/alien_parts.c.o(.rodata);": 0x39C40,
    }
    # Separate command storage for the two graphics tasks. Both regions are
    # padding left by removed core code, before fixed retail entry points.
    pools = {
        "build/asm/libultra/exceptasm.s.o(.text);": "groundPatchLists0",
        ". = 0x2DA10;\n        _coreSegmentTextEnd = .;": "groundPatchLists1",
    }
    for marker, name in pools.items():
        script = script.replace(marker, f"{name} = .;\n        . += 6400;\n        {marker}")
    for marker, offset in anchors.items():
        script = script.replace(marker, f". = 0x{offset:X};\n        {marker}")
    return script
