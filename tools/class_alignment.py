"""Keep each VRAM class that follows other classes at its retail address alignment.

A class with follows_classes (bh.<version>.yaml) starts where the classes it follows end, so code-size
changes before it move it. Its contents keep their retail offsets from the class start, and some must
stay 64-byte aligned for the RDP (EU's frame buffers in gameplay_buffers, for one); a misaligned color
image hangs the RDP on hardware, though emulators draw it. Rounding each such class start up to its
retail address modulo 0x40 keeps every offset's alignment. In a matching build the classes sit at
their retail addresses already, so nothing moves.

gameplay_buffers also keeps a fixed data cache index relative to the start of core's BSS. It holds the
audio heap, whose voice states and command lists the audio thread reads alongside core's synthesizer
globals, DMA buffer list and audio stack, and every change in the size of the gameplay overlays used
to move it to a new set of data cache conflicts with them. CACHE_PHASE gives its offset from core's
BSS modulo the 8 KiB data cache, chosen by measuring the Greece demo on hardware.
"""
import re

ALIGN = 0x40
DCACHE_SIZE = 0x2000
CACHE_PHASE = {"gameplay_buffers": ("_coreSegmentBssStart", 0x670)}


def keep_class_alignment(ld_text, yaml_text):
    classes = re.findall(r"-\s*\{name:\s*(\w+),\s*vram:\s*(0x[0-9A-Fa-f]+),\s*follows_classes:", yaml_text)
    lines = ld_text.split("\n")
    for name, vram in classes:
        offset = int(vram, 16) % ALIGN
        assigned = [i for i, line in enumerate(lines) if re.match(rf"\s*{name}_CLASS_VRAM = ", line)]
        if not assigned:
            continue
        last = assigned[-1]
        indent = re.match(r"\s*", lines[last]).group(0)
        start = f"{name}_CLASS_VRAM"
        if name in CACHE_PHASE:
            base, phase = CACHE_PHASE[name]
            # A class already at its retail address (a matching build) stays there.
            lines.insert(last + 1, f"{indent}{start} = {start} == {vram} ? {start} : "
                                   f"ALIGN({start} - {base} - {phase:#x}, {DCACHE_SIZE:#x}) + {base} + {phase:#x};")
            last += 1
        expr = f"ALIGN({start}, {ALIGN:#x})" if offset == 0 else f"ALIGN({start} - {offset:#x}, {ALIGN:#x}) + {offset:#x}"
        lines.insert(last + 1, f"{indent}{start} = {expr};")
    return "\n".join(lines)
