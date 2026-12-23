#!/usr/bin/env python3
"""Check that the model banks each level loads end below the Z-buffer.

Usage: check_memory_limits.py [--verbose] <elf>

The loader (src/core/loader.c) places a level's model banks one after another at run time, starting right
after the level's code. The linker does not see them, so code or models that grow could push them into the
Z-buffer at the top of 4 MB RDRAM without any build error. This repeats the loader's arithmetic from the
linked ELF, reading the tables the loader itself uses, for each set of banks it loads:

- outdoors (func_80011D6C_1296C): detailed Adam, general gameplay models, then the level's or the boss's;
- in buildings (func_80011DBC_129BC): detailed Adam, misc interior, the level's interior, items;
- menus over the level (LoadFrontendModels): detailed Adam, items, intro models.

Outdoors, the last SCENE_POSES_SIZE bytes below the Z-buffer hold the poses that scenes are blended from
(src/overlay_gameplay/outside/7F220.c), so the outdoor sets have to end below those.

Fails if any set ends past its limit.
"""
import struct
import sys

LEVELS = ("greece", "java", "america", "siberia", "comet")
BOSS = 6
SCENE_POSES_SIZE = 0x2000  # also in 7F220.c


class Elf:
    def __init__(self, path):
        with open(path, "rb") as file:
            self.data = file.read()
        if self.data[:6] != b"\x7fELF\x01\x02":
            raise ValueError(f"{path} is not a 32-bit big-endian ELF file")
        start, = struct.unpack_from(">I", self.data, 32)
        count, = struct.unpack_from(">H", self.data, 48)
        self.sections = [struct.unpack_from(">10I", self.data, start + 40 * i) for i in range(count)]
        self.symbols = {}
        for section in self.sections:
            if section[1] != 2:  # SHT_SYMTAB
                continue
            strings = self.sections[section[6]][4]
            for offset in range(section[4], section[4] + section[5], 16):
                name, value, _, _, _, index = struct.unpack_from(">IIIBBH", self.data, offset)
                if name and index:
                    end = self.data.index(b"\0", strings + name)
                    self.symbols[self.data[strings + name:end].decode("latin-1")] = (value, index)

    def address(self, name):
        if name not in self.symbols:
            raise ValueError(f"{name} is not defined; keep this script in step with src/core/loader.c")
        return self.symbols[name][0]

    def words(self, name, count):
        address = self.address(name)
        section = self.sections[self.symbols[name][1]]
        return struct.unpack_from(f">{count}I", self.data, section[4] + address - section[3])


def loaded_sets(elf):
    """Yield (description, end address, bytes reserved below the Z-buffer) for every set of model banks the loader places."""
    def size(first, after):
        return elf.address(f"_{after}SegmentRomStart") - elf.address(f"_{first}SegmentRomStart")

    adam = size("detailed_adam_model", "general_gameplay_models")
    general = size("general_gameplay_models", "item_models")
    items = size("item_models", "greece_models")
    intro = size("intro_models", "detailed_adam_model")
    misc_interior = size("misc_interior_models", "greece_interior_models")
    # Indexed by level (1 to 5); entry 6 of the model tables is the boss bank.
    models = [end - start for start, end in zip(elf.words("D_80031B90_32790", 7), elf.words("D_80031BAC_327AC", 7))]
    interiors = [end - start for start, end in zip(elf.words("D_80031BDC_327DC", 5), elf.words("D_80031BF0_327F0", 5))]
    bases = elf.words("D_80031C50_32850", 6)
    for number, level in enumerate(LEVELS, 1):
        base = bases[number] + adam
        yield f"{level}, outdoors", base + general + models[number], SCENE_POSES_SIZE
        # The Comet's boss uses the level's own bank.
        if level != "comet":
            yield f"{level}, boss", base + general + models[BOSS], SCENE_POSES_SIZE
        yield f"{level}, in buildings", base + misc_interior + interiors[number - 1] + items, 0
        yield f"{level}, menus", base + items + intro, 0


def check(path, verbose=False):
    """Return the sets that end past the Z-buffer, as messages."""
    elf = Elf(path)
    z_buffer = elf.address("zBuffer")
    errors = []
    for description, end, reserved in loaded_sets(elf):
        limit = z_buffer - reserved
        name = "scene poses" if reserved else "Z-buffer"
        if verbose:
            print(f"{description:22} ends 0x{end:08x}, {limit - end:#8x} bytes below the {name}")
        if end > limit:
            errors.append(f"{description}: the models end at 0x{end:08x}, {end - limit:#x} bytes past the start of "
                          f"the {name} (0x{limit:08x})")
    return errors


def main(arguments):
    verbose = "--verbose" in arguments
    paths = [argument for argument in arguments if argument != "--verbose"]
    if len(paths) != 1:
        print(__doc__, file=sys.stderr)
        return 2
    errors = check(paths[0], verbose)
    for error in errors:
        print(f"error: {error}", file=sys.stderr)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
