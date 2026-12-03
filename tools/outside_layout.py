"""Keep the retail US binary interfaces used by the outdoor performance build."""
import re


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
    marker = "_overlay_gameplay_outsideSegmentTextEnd = .;"
    cache = "build/src/overlay_gameplay/outside/terrain_cache.c.o(.bss);"
    script = script.replace(marker, f"{cache}\n        {marker}")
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
    for marker, offset in anchors.items():
        script = script.replace(marker, f". = 0x{offset:X};\n        {marker}")
    return script
