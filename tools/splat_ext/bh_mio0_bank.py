"""Extract decoded assets from Body Harvest banks while linking their packed bytes."""
import struct

import crunch64
from n64img.image import CI4, CI8, RGBA16
from src.splat.segtypes.common.bin import CommonSegBin
from src.splat.segtypes.n64.palette import N64SegPalette
from src.splat.util import options


def decode_member(rom, start, bank_end, expected_end=None):
    magic, packed, size, tokens, literals = struct.unpack_from(">4s4I", rom, start)
    end = start + packed
    if (magic != b"MIO0" or not 20 <= tokens <= literals <= packed
            or end > bank_end or (expected_end is not None and end != expected_end)):
        raise ValueError(f"Invalid Body Harvest MIO0 member at {start:#x}")
    # The game's extra packed-size word shifts both stream offsets by four.
    header = struct.pack(">4s3I", magic, size, tokens - 4, literals - 4)
    return crunch64.mio0.decompress(header + rom[start + 20:end])


class N64SegBh_mio0_bank(CommonSegBin):
    def should_split(self):
        return self.extract and (options.opts.is_mode_active("bin")
                                 or options.opts.is_mode_active(self.type))

    def split(self, rom_bytes):
        super().split(rom_bytes)
        directory = self.out_path().with_suffix(".decoded")
        for member in self.yaml["decoded_members"]:
            start = member["start"]
            if start < self.rom_start:
                raise ValueError(f"Member at {start:#x} precedes {self.name}")
            data = decode_member(rom_bytes, start, self.rom_end, member["end"])
            target = directory / member["name"]
            target.mkdir(parents=True, exist_ok=True)

            if "ranges" in member:
                if member["format"] != "rgba16":
                    raise ValueError(f"Unsupported room texture format for {target}")
                offset = 0
                for begin, end, name, widths in member["ranges"]:
                    if begin != offset or not begin < end <= len(data):
                        raise ValueError(f"Invalid decoded range for {target / name}")
                    if sum(width * width * 2 for width in widths) != end - begin:
                        raise ValueError(f"Incorrect texture sizes for {target / name}")
                    group = target / name
                    group.mkdir(exist_ok=True)
                    for width in widths:
                        size = width * width * 2
                        image = RGBA16(data[offset:offset + size], width, width)
                        image.write(group / f"{offset - begin:04X}.rgba16.png")
                        offset += size
                if offset != len(data):
                    raise ValueError(f"Incomplete decoded ranges for {target}")
                continue

            count, stride = member["count"], member["stride"]
            if count * stride != len(data):
                raise ValueError(f"Incorrect decoded array size for {target}")
            fmt = member["format"]
            if fmt == "pal256":
                if stride != 512:
                    raise ValueError(f"Invalid palette size for {target}")
                for index in range(count):
                    (target / f"{index:03}.rgba16").write_bytes(data[index*stride:(index+1)*stride])
                continue

            image_type = {"ci4": CI4, "ci8": CI8}[fmt]
            colors = 16 if fmt == "ci4" else 256
            palette_data = decode_member(rom_bytes, member["palette_rom"], self.rom_end)
            palette = N64SegPalette.parse_palette_bytes(palette_data[:colors * 2])
            for index in range(count):
                pixels = data[index*stride:(index+1)*stride]
                if "tile_size" in member:
                    tile_width, tile_height = member["tile_size"]
                    width, height = member["width"], member["height"]
                    if fmt != "ci8" or width % tile_width or height % tile_height:
                        raise ValueError(f"Invalid tiled CI8 layout for {target}")
                    raster = bytearray(len(pixels))
                    source = 0
                    for top in range(0, height, tile_height):
                        for left in range(0, width, tile_width):
                            for row in range(top, top + tile_height):
                                dest = row * width + left
                                raster[dest:dest + tile_width] = pixels[source:source + tile_width]
                                source += tile_width
                    pixels = bytes(raster)
                image = image_type(pixels, member["width"], member["height"])
                if image.size() != stride or len(palette) != colors:
                    raise ValueError(f"Incorrect image or palette dimensions for {target}")
                image.palette = palette
                image.write(target / f"{index:03}.{fmt}.png")
