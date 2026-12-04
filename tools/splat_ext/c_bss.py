"""A C file's BSS, linked in order with no fixed address.

Like .fixed_bss, the C file supplies the storage, so the range is not scanned for
symbols. Unlike .fixed_bss, no `. = ABSOLUTE()` is emitted: the preceding BSS
(C objects and gap_bss subsegments that fill the gaps between them) adds up to
this address, so the layout stays correct when anything before it grows.

Loading this type also:
- makes the linker script define `<path>_c_bss = .;` just before each C object's
  .bss (before the input section is aligned), so symbols inside a C file's BSS
  can be defined relative to it, e.g. `sym = ALIGN(core_53F0_c_bss, 0x10) + 0x8;`
- names BSS symbols from their vram alone (D_8014F800), never from a ROM
  address: one past the end of the segment's ROM means nothing, and these are
  the names C and the generated asm use for them. In a non-US extraction the
  prefix is <version>_D (eu_D_8014F830): shared C and undefined_syms.<ver>.txt
  use plain D_ names for the US addresses.
- defines `<path>_c_rodata = .;` before each C object's .rodata (splat already
  defines `<path>_c` before its .data)
- writes undefined_syms_auto entries that fall inside a .c_bss range, or inside
  a C file's .data or .rodata, relative to those labels instead of as absolute
  addresses (asm referencing a C file's statics, or into the middle of its data).
"""
from pathlib import Path

from src.splat.segtypes.common.bss import CommonSegBss
from src.splat.segtypes import linker_entry as _linker_entry
from src.splat.scripts import split as _split
from src.splat.util import options
from src.splat.util import symbols as _symbols

# splat executes an extension module afresh for every segment of its type, so the
# registry and the patches live on splat's own linker_entry module.
if not hasattr(_linker_entry, "_bh_c_bss_segments"):
    _linker_entry._bh_c_bss_segments = []
_c_bss_segments = _linker_entry._bh_c_bss_segments


class N64SegC_bss(CommonSegBss):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        _c_bss_segments.append(self)

    def should_scan(self):
        return False


def _cname(dir_and_name: str) -> str:
    return _linker_entry.regex_data_segment_normalizer.sub("_", dir_and_name)


def _emit_symbol_for_data(self, linker_writer):
    _original_emit_symbol_for_data(self, linker_writer)
    if (
        self.object_path
        and self.section_link_type == ".bss"
        and self.object_path.suffixes[-2:] == [".c", ".o"]
    ):
        path_cname = _cname(
            str(self.segment.dir / self.segment.name)
            + ".".join(self.object_path.suffixes[:-1])
        )
        linker_writer._write_symbol(f"{path_cname}_bss", ".")
    if (
        self.object_path
        and self.section_link_type == ".rodata"
        and self.object_path.suffixes[-2:] == [".c", ".o"]
    ):
        path_cname = _cname(
            str(self.segment.dir / self.segment.name)
            + ".".join(self.object_path.suffixes[:-1])
        )
        linker_writer._write_symbol(f"{path_cname}_rodata", ".")


def _c_bss_expression(symbol):
    vram = symbol.vram_start
    for seg in _c_bss_segments:
        start = seg.vram_start
        if not isinstance(start, int) or vram < start:
            continue
        nxt = seg.parent.get_next_subsegment_for_ram(start)
        end = nxt.vram_start if nxt is not None else seg.get_most_parent().vram_end
        if not isinstance(end, int) or vram >= end:
            continue
        top = seg.get_most_parent()
        if top.get_exclusive_ram_id() is not None:
            if symbol.segment is None or symbol.segment.get_most_parent() is not top:
                continue
        align = getattr(top, "subalign", None) or options.opts.subalign or 1
        label = _cname(f"{seg.dir / seg.name}.c") + "_bss"
        offset = vram - start
        expr = f"ALIGN({label}, 0x{align:X})"
        return expr if offset == 0 else f"{expr} + 0x{offset:X}"
    return None


def _c_data_expression(symbol):
    writer = getattr(_split, "linker_writer", None)
    if writer is None:
        return None
    vram = symbol.vram_start
    for entry in writer.entries:
        seg = entry.segment
        link = entry.section_link_type
        if (
            entry.object_path is None
            or entry.object_path.suffixes[-2:] != [".c", ".o"]
            or link not in (".data", ".rodata")
            or not all(isinstance(x, int) for x in (seg.vram_start, seg.rom_start, seg.rom_end))
        ):
            continue
        start = seg.vram_start
        if not start <= vram < start + (seg.rom_end - seg.rom_start):
            continue
        top = seg.get_most_parent()
        if top.get_exclusive_ram_id() is not None:
            if symbol.segment is None or symbol.segment.get_most_parent() is not top:
                continue
        align = getattr(top, "subalign", None) or options.opts.subalign or 1
        label = _cname(
            str(seg.dir / seg.name) + ".".join(entry.object_path.suffixes[:-1])
        ) + ("" if link == ".data" else "_rodata")
        offset = vram - start
        expr = f"ALIGN({label}, 0x{align:X})"
        return expr if offset == 0 else f"{expr} + 0x{offset:X}"
    return None


def _write_undefined_auto(to_write, file_path):
    file_path.parent.mkdir(parents=True, exist_ok=True)
    with file_path.open("w", newline="\n") as f:
        for symbol in to_write:
            value = (
                _c_bss_expression(symbol)
                or _c_data_expression(symbol)
                or f"0x{symbol.vram_start:X}"
            )
            f.write(f"{symbol.name} = {value};\n")


def bss_symbol_name(vram: int) -> str:
    """Name for a BSS symbol nobody has named: D_<vram>, or eu_D_<vram> etc. outside US."""
    parts = Path(str(options.opts.target_path)).name.split(".")
    version = parts[-2] if len(parts) >= 3 else "us"
    prefix = "D" if version == "us" else f"{version}_D"
    return f"{prefix}_{vram:08X}"


def _default_name(self):
    rom = self.rom
    seg = self.segment.get_most_parent() if self.segment is not None else None
    if (
        isinstance(rom, int)
        and seg is not None
        and isinstance(seg.rom_end, int)
        and rom >= seg.rom_end
        and self.type not in ("func", "jtbl", "label", "jtbl_label")
    ):
        return bss_symbol_name(self.vram_start)
    return _original_default_name.fget(self)


if not getattr(_linker_entry.LinkerEntry, "_bh_bss_labels", False):
    _original_default_name = _symbols.Symbol.default_name
    _symbols.Symbol.default_name = property(_default_name)
    _original_emit_symbol_for_data = _linker_entry.LinkerEntry.emit_symbol_for_data
    _linker_entry.LinkerEntry.emit_symbol_for_data = _emit_symbol_for_data
    _linker_entry.LinkerEntry._bh_bss_labels = True
    _split.write_undefined_auto = _write_undefined_auto
