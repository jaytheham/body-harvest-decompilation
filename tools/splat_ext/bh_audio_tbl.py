"""libultra wave table (.tbl): linked as its original bytes, extracted as SoundFonts too.

    - [0x963A70, bh_audio_tbl, audio_samples, 0x955300, [sfx, music]]

The first argument is the ROM start of the bank file (.ctl) that describes the waves; it
ends where this segment starts. The optional second argument names the banks in it.
Writes audio_samples.bin (the build input) and one SoundFont per bank, here
audio_samples.sfx.sf2 and audio_samples.music.sf2 (see tools/n64audio.py). The music
bank's SoundFont plays the MIDI files that bh_audio_seq segments write.
"""
import sys

from src.splat.segtypes.common.bin import CommonSegBin
from src.splat.util import log, options

sys.path.append(str(options.opts.base_path / "tools"))

from n64audio import bank_count, bank_to_sf2  # noqa: E402


class N64SegBh_audio_tbl(CommonSegBin):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        if not self.args or not isinstance(self.args[0], int):
            log.error(f"{self.name}: bh_audio_tbl needs the ROM start of its bank file")
        self.ctl_start = self.args[0]
        self.bank_names = list(self.args[1]) if len(self.args) > 1 else []

    def should_split(self):
        return self.extract and (options.opts.is_mode_active("bin")
                                 or options.opts.is_mode_active(self.type))

    def split(self, rom_bytes):
        super().split(rom_bytes)
        ctl = rom_bytes[self.ctl_start:self.rom_start]
        tbl = rom_bytes[self.rom_start:self.rom_end]
        stem = self.out_path().with_suffix("")
        cache = {}
        for index in range(bank_count(ctl)):
            label = self.bank_names[index] if index < len(self.bank_names) else f"bank{index}"
            path = stem.with_name(f"{stem.name}.{label}.sf2")
            path.write_bytes(bank_to_sf2(ctl, tbl, index, name=f"Body Harvest {label}",
                                         wave_cache=cache))
            self.log(f"Wrote {self.name} bank {index} to {path}")
