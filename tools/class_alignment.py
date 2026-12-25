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

The outside gameplay overlay's data, rodata and BSS follow its code, so every change in the size of that
code moved all of them to new data cache indexes. Outdoor gameplay reads them together with core's data
and the gameplay buffers, and a 0x50-byte change in code size alone changed CPU time per frame by 0.3 ms.
Padding the end of the code keeps the data at DATA_PHASE from core's BSS start modulo the data cache.

The outside overlay's code also starts at a fixed instruction cache index (CODE_PHASE), like the objects with one
in link_order.<version>.txt, so that both versions and the profiling builds, whose core is larger, share the layout
that the order was searched for. The other gameplay overlays move with it: core calls all three at one address.

Usage: class_alignment.py <in.ld> <bh.<version>.yaml> <out.ld>
"""
import re
import sys

ALIGN = 0x40
DCACHE_SIZE = 0x2000
CACHE_PHASE = {"gameplay_buffers": ("_coreSegmentBssStart", 0x670)}

# Where a class starts in the 16 KiB instruction cache, a little after where its code would start by itself. When core
# outgrows that, the padding would be most of a cache, so the class just follows on (see tools/link_order.py).
ICACHE_SIZE = 0x4000
MAX_CODE_PAD = 0x2800
CODE_PHASE = dict.fromkeys(("gameplay_frontend", "gameplay_outside", "gameplay_inside"), 0x3BF0) # one entry address

# Offset of the outside gameplay overlay's data from the start of core's BSS, modulo the 8 KiB data
# cache. Chosen by measuring the Greece demo of the EU build on hardware; both builds use it, since
# their code and data have the same layout.
DATA_PHASE = 0xA20


def keep_data_phase(lines, phase):
    """Pad the end of the outside overlay's code so that its data starts at phase from core's BSS."""
    end = "_overlay_gameplay_outsideSegmentTextEnd"
    for i, line in enumerate(lines):
        if re.match(rf"\s*{end} = \.;", line):
            indent = re.match(r"\s*", line).group(0)
            lines.insert(i + 1, f"{indent}. += ({phase:#x} - (ABSOLUTE({end}) - ABSOLUTE(_coreSegmentBssStart))) & "
                                f"{DCACHE_SIZE - 1:#x};")
            return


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
        if name in CODE_PHASE:
            pad = f"(({CODE_PHASE[name]:#x} - {start}) & {ICACHE_SIZE - 1:#x})"
            lines.insert(last + 2, f"{indent}{start} = {start} == {vram} || {pad} >= {MAX_CODE_PAD:#x} ? {start} : "
                                   f"{start} + {pad};")
    keep_data_phase(lines, DATA_PHASE)
    return "\n".join(lines)


def main(source, yaml_path, target):
    with open(source, encoding="utf-8") as script, open(yaml_path, encoding="utf-8") as yaml:
        text = keep_class_alignment(script.read(), yaml.read())
    with open(target, "w", encoding="utf-8", newline="\n") as file:
        file.write(text)


if __name__ == "__main__":
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
