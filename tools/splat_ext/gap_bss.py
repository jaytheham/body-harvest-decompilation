"""BSS that no source file declares yet, generated as labelled storage.

A splat `bss` subsegment, except that its symbols are named from their vram
alone (D_8003FCE8): BSS has no ROM address, and these are the names that
undefined_syms_auto.txt gave the same symbols while they were absolute, which C
and the nonmatching asm already use. Filling each gap this way lets the BSS that
follows (.c_bss) reach its original address by itself instead of being pinned.
"""
from src.splat.segtypes.common.bss import CommonSegBss
from src.splat.util import symbols


class N64SegGap_bss(CommonSegBss):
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
                sym.given_name = f"D_{sym.vram_start:08X}"
