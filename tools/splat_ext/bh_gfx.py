"""F3DEX display list (Gfx[]) that compiles on its own.

splat's gfx type writes the list as `<name>.gfx.inc.c` but leaves every symbol
the list references (vertices, textures, palettes, lights, other lists)
undeclared, so the file only compiles when #included by hand-written C. This
type adds an `extern` for each of them, typed from how the list uses it, so
the build can compile the generated file as its own object.

IDO pads an object's .data to 16 bytes; the model banks pack lists at 8-byte
granularity, so the build trims that padding for asset objects
(tools/trim_ido_data.py).
"""
import re

from src.splat.segtypes.n64.gfx import N64SegGfx
from src.splat.util import options

# gfxd prints the lights of gsSPSetLightsN as a cast literal (see splat's gfx.py).
LIGHTS_LITERAL_RE = re.compile(r"\*\(Lightsn \*\)(0x[0-9A-Fa-f]{8})")
SET_LIGHTS_RE = re.compile(r"gsSPSetLights(\d)\(\s*([A-Za-z_]\w*)\s*\)")


class N64SegBh_gfx(N64SegGfx):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.referenced = {}

    def _ref(self, name, ctype):
        self.referenced.setdefault(name, ctype)

    def tlut_handler(self, addr, idx, count):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "u16 {}[]")
        return super().tlut_handler(addr, idx, count)

    def timg_handler(self, addr, fmt, size, width, height, pal):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "u8 {}[]")
        return super().timg_handler(addr, fmt, size, width, height, pal)

    def cimg_handler(self, addr, fmt, size, width):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "u8 {}[]")
        return super().cimg_handler(addr, fmt, size, width)

    def zimg_handler(self, addr):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "u8 {}[]")
        return super().zimg_handler(addr)

    def mtx_handler(self, addr):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "Mtx {}")
        return super().mtx_handler(addr)

    def vp_handler(self, addr):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "Vp {}")
        return super().vp_handler(addr)

    def lookat_handler(self, addr, count):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "LookAt {}")
        return super().lookat_handler(addr, count)

    def light_handler(self, addr, count):
        self._ref(self.create_symbol(addr=addr, in_segment=self.in_segment, type="data", reference=True).name, "Light {}")
        return super().light_handler(addr, count)

    def dl_handler(self, addr):
        start = len(self.referenced)
        ret = super().dl_handler(addr)
        # the name is whatever the parent printed; resolve it the same way
        from src.splat.util import symbols
        sym = self.retrieve_sym_type(symbols.all_symbols_dict, addr, "Gfx") or self.create_symbol(
            addr=addr, in_segment=self.in_segment, type="data", reference=True)
        self._ref(sym.name, "Gfx {}[]")
        return ret

    def vtx_handler(self, addr, count):
        from src.splat.util import symbols
        sym = self.retrieve_sym_type(symbols.all_symbols_dict, addr, "Vtx")
        if not sym:
            sym = self.create_symbol(addr=addr, in_segment=self.in_segment, type="Vtx", reference=True, search_ranges=True)
        self._ref(sym.name, "Vtx {}[]")
        return super().vtx_handler(addr, count)

    def disassemble_data(self, rom_bytes):
        self.referenced = {}
        text = super().disassemble_data(rom_bytes)
        own = self.create_symbol(addr=self.vram_start, in_segment=True, type="data", define=True).name
        # Lights used through gsSPSetLightsN are a LightsN struct, not a bare Light.
        for count, name in SET_LIGHTS_RE.findall(text):
            self.referenced[name] = f"Lights{count} {{}}"
        externs = [f"extern {ctype.format(name)};" for name, ctype in sorted(self.referenced.items()) if name != own]
        if not externs or self.data_only:
            return text
        preamble = options.opts.generated_c_preamble
        head, sep, body = text.partition(preamble)
        if not sep:
            return "\n".join(externs) + "\n\n" + text
        return head + preamble + "\n" + "\n".join(externs) + "\n" + body
