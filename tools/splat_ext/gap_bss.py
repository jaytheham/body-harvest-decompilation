"""BSS that no source file declares yet, generated as labelled storage.

A splat `bss` subsegment, except that its symbols are named from their vram
alone (D_8003FCE8, or eu_D_8003FD18 outside US; see c_bss.py): BSS has no ROM
address, and these are the names that undefined_syms_auto.txt gave the same
symbols while they were absolute, which C and the nonmatching asm already use. Filling each gap this way lets the BSS that
follows (.c_bss) reach its original address by itself instead of being pinned.

Each generated file ends with a global label `<path>_end` at the end of the
storage (before any padding the assembler adds to the section), so something
that must start exactly where the gap ends can be placed relative to it.
"""
from src.splat.segtypes.common.bss import CommonSegBss
import re
from pathlib import Path

from src.splat.util import options, symbols


def end_label(segment) -> str:
    return re.sub(r"[^0-9A-Za-z_]", "_", str(segment.dir / segment.name)) + "_end"


class N64SegGap_bss(CommonSegBss):
    def split(self, rom_bytes: bytes):
        super().split(rom_bytes)
        if self.spim_section is None or not self.should_self_split():
            return
        with self.asm_out_path().open("a", newline="\n") as f:
            f.write(f"\ndlabel {end_label(self)}\n")

    def disassemble_data(self, rom_bytes: bytes):
        super().disassemble_data(rom_bytes)
        if self.spim_section is None:
            return
        for spim_sym in self.spim_section.get_section().symbolList:
            sym = symbols.create_symbol_from_spim_symbol(
                self.get_most_parent(), spim_sym.contextSym
            )
            sym.rom = None
            if not sym.user_declared:
                parts = Path(str(options.opts.target_path)).name.split(".")
                version = parts[-2] if len(parts) >= 3 else "us"
                prefix = "D" if version == "us" else f"{version}_D"
                sym.given_name = f"{prefix}_{sym.vram_start:08X}"
