"""A compact libultra sequence: linked as its original bytes, extracted as a MIDI file too.

    - [0xBBBC6C, bh_audio_seq, audio/sequences/0x00_outside_01]

writes audio/sequences/0x00_outside_01.bin (the build input) and
audio/sequences/0x00_outside_01.mid (see tools/n64audio.py).
"""
import sys

from src.splat.segtypes.common.bin import CommonSegBin
from src.splat.util import options

sys.path.append(str(options.opts.base_path / "tools"))

from n64audio import cseq_to_midi  # noqa: E402


class N64SegBh_audio_seq(CommonSegBin):
    def should_split(self):
        return self.extract and (options.opts.is_mode_active("bin")
                                 or options.opts.is_mode_active(self.type))

    def split(self, rom_bytes):
        super().split(rom_bytes)
        path = self.out_path().with_suffix(".mid")
        title = path.stem
        path.write_bytes(cseq_to_midi(rom_bytes[self.rom_start:self.rom_end], title))
        self.log(f"Wrote {self.name} to {path}")
