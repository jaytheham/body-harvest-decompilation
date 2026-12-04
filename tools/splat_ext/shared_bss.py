"""BSS shared by several segments, generated as labelled storage.

Like gap_bss, but for memory that code in other segments (core, every
overlay) reaches by symbol, such as the gameplay buffers. spimdisasm only
labels the symbols of a BSS section's own RAM category, so this type writes
the file itself: a label for every data symbol that any segment references in
its range (several names at one address all get a label, plus the generated
name D_<vram>, or eu_D_<vram> outside US, that undefined_syms may use), `.space`
up to the next, and a `<path>_end` label. Those symbols are marked defined, so they stay
out of undefined_syms_auto.
"""
import re
from pathlib import Path

from src.splat.segtypes.common.bss import CommonSegBss
from src.splat.util import options, symbols


class N64SegShared_bss(CommonSegBss):
    def should_scan(self) -> bool:
        return False

    def disassemble_data(self, rom_bytes: bytes):
        pass

    @staticmethod
    def _generated_name(vram: int) -> str:
        parts = Path(str(options.opts.target_path)).name.split(".")
        version = parts[-2] if len(parts) >= 3 else "us"
        return ("D" if version == "us" else f"{version}_D") + f"_{vram:08X}"

    def _range(self):
        start = self.vram_start
        nxt = self.parent.get_next_subsegment_for_ram(start)
        end = nxt.vram_start if nxt is not None else self.get_most_parent().vram_end
        return start, end

    def split(self, rom_bytes: bytes):
        if not options.opts.is_mode_active("data"):
            return
        start, end = self._range()
        by_vram = {}
        for sym in symbols.all_symbols:
            if sym.type in ("func", "jtbl", "label", "jtbl_label"):
                continue
            if start <= sym.vram_start < end:
                by_vram.setdefault(sym.vram_start, []).append(sym)
        addrs = sorted(set(by_vram) | {start})
        path = self.asm_out_path()
        path.parent.mkdir(parents=True, exist_ok=True)
        cname = re.sub(r"[^0-9A-Za-z_]", "_", str(self.dir / self.name))
        with path.open("w", newline="\n") as f:
            f.write('.include "macro.inc"\n\n.section .bss\n\n')
            for i, addr in enumerate(addrs):
                names = {s.name for s in by_vram.get(addr, [])}
                if names or addr == start:
                    names.add(self._generated_name(addr))
                names = sorted(names)
                for name in names:
                    f.write(f"dlabel {name}\n")
                nxt = addrs[i + 1] if i + 1 < len(addrs) else end
                f.write(f"    /* {addr:08X} */ .space 0x{nxt - addr:X}\n\n")
            f.write(f"dlabel {cname}_end\n")
        for syms in by_vram.values():
            for sym in syms:
                sym.defined = True
