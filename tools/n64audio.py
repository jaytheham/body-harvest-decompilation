#!/usr/bin/env python3
"""Convert libultra audio data to standard formats.

Compact sequences (the format alCSeqNew reads, src/libultra/cseq.c) become Standard
MIDI Files, and bank files (.ctl, read by alBnkfNew) with their wave tables (.tbl)
become SoundFont 2 files, one per bank, so the MIDI files can be played with the
game's instruments.

usage:
  n64audio.py seq <sequence.bin> <out.mid>
  n64audio.py sf2 <bank_control.bin> <samples.bin> <out_prefix> [rate]
    writes <out_prefix>.bank<N>.sf2 for every bank in the control file
"""
import math
import struct
import sys
from operator import mul

# Body Harvest calls osAiSetFrequency(0x7D00) (src/core/12C80.c). libultra plays a wave
# one sample per output sample at the key map's keyBase (ALBank.sampleRate is unused),
# so the output rate is the rate the samples are recorded at.
DEFAULT_OUTPUT_RATE = 32000


# ---------------------------------------------------------------------------------
# Compact sequence -> MIDI

CMIDI_BLOCK_CODE = 0xFE
META_TEMPO, META_EOT, LOOP_START, LOOP_END = 0x51, 0x2F, 0x2E, 0x2D
MAX_EVENTS_PER_TRACK = 200000


class _Track:
    """Reads one track the way __getTrackByte and __alCSeqGetTrackEvent do."""

    def __init__(self, data, pos):
        self.d, self.pos, self.bu_pos, self.bu_len = data, pos, 0, 0

    def byte(self):
        if self.bu_len:
            b = self.d[self.bu_pos]
            self.bu_pos += 1
            self.bu_len -= 1
            return b
        b = self.d[self.pos]
        self.pos += 1
        if b == CMIDI_BLOCK_CODE:
            nxt = self.d[self.pos]
            self.pos += 1
            if nxt != CMIDI_BLOCK_CODE:  # FE hi lo len: repeat len earlier bytes
                lo, length = self.d[self.pos], self.d[self.pos + 1]
                self.pos += 2
                self.bu_pos = self.pos - (((nxt << 8) | lo) + 4)
                self.bu_len = length
                b = self.d[self.bu_pos]
                self.bu_pos += 1
                self.bu_len -= 1
        return b

    def varlen(self):
        value = 0
        while True:
            b = self.byte()
            value = (value << 7) | (b & 0x7F)
            if not b & 0x80:
                return value


def _varlen_bytes(value):
    out = [value & 0x7F]
    value >>= 7
    while value:
        out.append(0x80 | (value & 0x7F))
        value >>= 7
    return bytes(reversed(out))


def _smf_track(events):
    """events: (tick, order, bytes); returns an MTrk chunk ending with End of Track."""
    events.sort(key=lambda e: (e[0], e[1]))
    body, last = bytearray(), 0
    for tick, _, data in events:
        body += _varlen_bytes(tick - last) + data
        last = tick
    body += b"\x00\xFF\x2F\x00"
    return b"MTrk" + struct.pack(">I", len(body)) + bytes(body)


def _meta(kind, payload):
    return bytes([0xFF, kind]) + _varlen_bytes(len(payload)) + payload


def cseq_to_midi(seq, name=None):
    """Convert a compact sequence to a format 1 Standard MIDI File.

    Finite loops are unrolled. A loop that repeats forever is played once and marked
    with "loopStart" and "loopEnd" marker events, which many MIDI players loop on.
    Notes, which carry a duration in the compact format, get Note Off events.
    """
    data = bytearray(seq)  # loop counters are written back while playing, as in-game
    offsets = struct.unpack_from(">16I", data, 0)
    division = struct.unpack_from(">I", data, 0x40)[0]
    conductor = []  # tempo and loop markers
    loop_marks = set()
    tracks = []
    for index, offset in enumerate(offsets):
        if not offset:
            continue
        trk = _Track(data, offset)
        events, tick, status, order = [], trk.varlen(), 0, 0
        loop_starts = {}  # sequence position after a loop start -> tick
        count = 0
        while True:
            count += 1
            if count > MAX_EVENTS_PER_TRACK:
                raise ValueError(f"track {index} does not end")
            order += 1
            b = trk.byte()
            if b == 0xFF:
                kind = trk.byte()
                if kind == META_TEMPO:
                    conductor.append((tick, order, bytes([0xFF, 0x51, 3, trk.byte(), trk.byte(), trk.byte()])))
                elif kind == META_EOT:
                    break
                elif kind == LOOP_START:
                    trk.byte()
                    trk.byte()
                    if not trk.bu_len:
                        loop_starts[trk.pos] = tick
                elif kind == LOOP_END:
                    p = trk.pos
                    loop_count, current = data[p], data[p + 1]
                    end = p + 6
                    if current == 0:  # done looping
                        data[p + 1] = loop_count
                        trk.pos = end
                    elif current == 0xFF:  # forever: play once, mark the loop
                        target = end - struct.unpack_from(">I", data, p + 2)[0]
                        start = loop_starts.get(target)
                        if start is None:
                            before = [t for pos, t in loop_starts.items() if pos <= target]
                            start = max(before) if before else 0
                        loop_marks.add((start, tick))
                        trk.pos = end
                    else:
                        data[p + 1] = current - 1
                        trk.pos = end - struct.unpack_from(">I", data, p + 2)[0]
                else:
                    raise ValueError(f"unknown meta event {kind:#x} in track {index}")
                status = 0
            else:
                if b & 0x80:
                    status, byte1 = b, trk.byte()
                else:
                    if not status:
                        raise ValueError(f"running status without status in track {index}")
                    byte1 = b
                kind = status & 0xF0
                if kind in (0xC0, 0xD0):
                    events.append((tick, order, bytes([status, byte1])))
                else:
                    byte2 = trk.byte()
                    if kind == 0x90:
                        duration = trk.varlen()
                        events.append((tick, order, bytes([status, byte1, byte2])))
                        # order 0 puts a Note Off before a Note On at the same tick
                        events.append((tick + duration, 0, bytes([0x80 | (status & 0x0F), byte1, 0x40])))
                    else:
                        events.append((tick, order, bytes([status, byte1, byte2])))
            tick += trk.varlen()
        tracks.append(events)

    for start, end in sorted(loop_marks)[:1]:
        conductor.append((start, -2, _meta(0x06, b"loopStart")))
        conductor.append((end, 1 << 30, _meta(0x06, b"loopEnd")))
    if name:
        conductor.append((0, -3, _meta(0x03, name.encode("ascii", "replace"))))
    chunks = [_smf_track(conductor)] + [_smf_track(t) for t in tracks]
    header = b"MThd" + struct.pack(">IHHH", 6, 1, len(chunks), division)
    return header + b"".join(chunks)


# ---------------------------------------------------------------------------------
# Bank file + wave table -> SoundFont 2

def _ptr(ctl, offset):
    return struct.unpack_from(">I", ctl, offset)[0]


def _adpcm_tables(book, order, npredictors):
    """Expand a codebook the way the SGI vadpcm decoder does."""
    tables = []
    for p in range(npredictors):
        t = [[0] * (order + 8) for _ in range(8)]
        for j in range(order):
            for k in range(8):
                t[k][j] = book[(p * order + j) * 8 + k]
        for k in range(1, 8):
            t[k][order] = t[k - 1][order - 1]
        t[0][order] = 1 << 11
        for k in range(1, 8):
            for j in range(k, 8):
                t[j][k + order] = t[j - k][order]
        tables.append(t)
    return tables


def decode_adpcm(data, tables, order):
    out = []
    prev = [0] * order
    nib = [n - 16 if n > 7 else n for n in range(16)]
    for f in range(0, len(data) - 8, 9):
        header = data[f]
        scale = 1 << (header >> 4)
        rows = tables[header & 0x0F]
        ix = []
        for b in data[f + 1:f + 9]:
            ix.append(nib[b >> 4] * scale)
            ix.append(nib[b & 0x0F] * scale)
        for j in (0, 8):
            vec = prev + ix[j:j + 8]
            for row in rows:
                s = sum(map(mul, row, vec)) >> 11
                out.append(32767 if s > 32767 else -32768 if s < -32768 else s)
            prev = out[-order:]
    return out


def _wave(ctl, tbl, offset):
    """Returns (samples, loop_start, loop_end) for the ALWaveTable at offset."""
    base, length, kind = struct.unpack_from(">IiB", ctl, offset)
    raw = tbl[base:base + length]
    loop = None
    if kind == 0:  # AL_ADPCM_WAVE
        loop_off, book_off = struct.unpack_from(">II", ctl, offset + 12)
        order, npredictors = struct.unpack_from(">ii", ctl, book_off)
        book = struct.unpack_from(f">{order * npredictors * 8}h", ctl, book_off + 8)
        samples = decode_adpcm(raw, _adpcm_tables(book, order, npredictors), order)
    elif kind == 1:  # AL_RAW16_WAVE
        loop_off = struct.unpack_from(">I", ctl, offset + 12)[0]
        samples = list(struct.unpack(f">{len(raw) // 2}h", raw[:len(raw) & ~1]))
    else:
        raise ValueError(f"unknown wave type {kind} at ctl {offset:#x}")
    if loop_off:
        start, end, count = struct.unpack_from(">III", ctl, loop_off)
        if count and start < end <= len(samples):
            loop = (start, end)
    return samples, loop


def _timecents(micros):
    if micros <= 0:
        return -12000
    return max(-12000, min(8000, round(1200 * math.log2(micros / 1e6))))


def _centibels(amplitude):
    if amplitude <= 0:
        return 1440
    return max(0, min(1440, round(-200 * math.log10(amplitude))))


def _chunk(cid, payload):
    if len(payload) & 1:
        payload += b"\0"
    return cid + struct.pack("<I", len(payload)) + payload


def _list(kind, chunks):
    body = kind + b"".join(chunks)
    return b"LIST" + struct.pack("<I", len(body)) + body


def _name20(text):
    return text.encode("ascii", "replace")[:19].ljust(20, b"\0")


def bank_to_sf2(ctl, tbl, bank_index, rate=DEFAULT_OUTPUT_RATE, name=None, wave_cache=None):
    """Build a SoundFont from one bank: instrument N becomes preset N of bank 0 and the
    percussion instrument, if there is one, preset 0 of bank 128 (otherwise bank 128
    repeats bank 0, so MIDI channel 10 plays the game's instruments)."""
    ctl, tbl = bytes(ctl), bytes(tbl)
    wave_cache = {} if wave_cache is None else wave_cache
    revision, bank_count = struct.unpack_from(">hh", ctl, 0)
    if revision != 0x4231 or not 0 <= bank_index < bank_count:
        raise ValueError("not a B1 bank file or no such bank")
    bank = _ptr(ctl, 4 + 4 * bank_index)
    inst_count = struct.unpack_from(">h", ctl, bank)[0]
    percussion = _ptr(ctl, bank + 8)
    instruments = [(0, i, _ptr(ctl, bank + 12 + 4 * i)) for i in range(inst_count)]
    if percussion:
        instruments.append((128, 0, percussion))

    smpl = bytearray()
    shdr, sample_ids = [], {}

    def sample_id(wave_offset):
        if wave_offset not in sample_ids:
            if wave_offset not in wave_cache:
                wave_cache[wave_offset] = _wave(ctl, tbl, wave_offset)
            samples, loop = wave_cache[wave_offset]
            start = len(smpl) // 2
            smpl.extend(struct.pack(f"<{len(samples)}h", *samples))
            smpl.extend(bytes(46 * 2))
            ls, le = (start + loop[0], start + loop[1]) if loop else (start, start)
            base = struct.unpack_from(">I", ctl, wave_offset)[0]
            shdr.append(struct.pack("<20sIIIIIBbHH", _name20(f"wave_{base:06X}"), start,
                                    start + len(samples), ls, le, rate, 60, 0, 0, 1))
            sample_ids[wave_offset] = (len(shdr) - 1, loop is not None)
        return sample_ids[wave_offset]

    phdr, pbag, pgen = [], [], []
    inst, ibag, igen = [], [], []
    for preset_bank, program, offset in instruments:
        if not offset:
            continue
        (inst_volume, _inst_pan, _priority, _flags, *_lfo, _bend,
         sound_count) = struct.unpack_from(">BBBBBBBBBBBBhh", ctl, offset)
        label = f"{'Perc' if preset_bank == 128 else 'Inst'} {program:03}"
        inst.append(struct.pack("<20sH", _name20(label), len(ibag)))
        for s in range(sound_count):
            sound = _ptr(ctl, offset + 16 + 4 * s)
            env, keymap, wave = struct.unpack_from(">III", ctl, sound)
            sample_pan, sample_volume = struct.unpack_from(">BB", ctl, sound + 12)
            attack, decay, release, attack_vol, decay_vol = struct.unpack_from(">iiiBB", ctl, env)
            vel_min, vel_max, key_min, key_max, key_base, detune = struct.unpack_from(">BBBBBb", ctl, keymap)
            sid, looped = sample_id(wave)
            ibag.append(struct.pack("<HH", len(igen), 0))
            amplitude = inst_volume / 127 * sample_volume / 127 * attack_vol / 127
            if decay < 0 or attack_vol == 0:  # decayTime -1: holds the attack volume
                sustain = 0
            else:
                sustain = _centibels(decay_vol / attack_vol)
            gens = [
                (43, key_min | (key_max << 8)),
                (44, vel_min | (vel_max << 8)),
                (48, _centibels(amplitude)),
                (17, round((sample_pan - 64) * 500 / 64)),
                (34, _timecents(attack)),
                (36, _timecents(decay) if decay >= 0 else 8000),
                (37, sustain),
                (38, _timecents(release)),
                (58, key_base),
                (52, detune),
                (54, 1 if looped else 0),
                (53, sid),
            ]
            igen.extend(struct.pack("<HH", op, amount & 0xFFFF) for op, amount in gens)
        # libultra has no drum channel: channel 10 plays the program it is given. GM players
        # take channel 10 presets from bank 128, so without a percussion instrument every
        # instrument is also listed there.
        banks = [preset_bank] if percussion else [0, 128]
        for b in banks:
            phdr.append(struct.pack("<20sHHHIII", _name20(label), program, b, len(pbag), 0, 0, 0))
            pbag.append(struct.pack("<HH", len(pgen), 0))
            pgen.append(struct.pack("<HH", 41, len(inst) - 1))

    phdr.append(struct.pack("<20sHHHIII", _name20("EOP"), 0, 0, len(pbag), 0, 0, 0))
    pbag.append(struct.pack("<HH", len(pgen), 0))
    pgen.append(bytes(4))
    inst.append(struct.pack("<20sH", _name20("EOI"), len(ibag)))
    ibag.append(struct.pack("<HH", len(igen), 0))
    igen.append(bytes(4))
    shdr.append(struct.pack("<20sIIIIIBbHH", _name20("EOS"), 0, 0, 0, 0, 0, 0, 0, 0, 0))

    title = (name or f"bank {bank_index}").encode("ascii", "replace") + b"\0"
    info = _list(b"INFO", [_chunk(b"ifil", struct.pack("<HH", 2, 1)),
                           _chunk(b"isng", b"EMU8000\0"),
                           _chunk(b"INAM", title)])
    sdta = _list(b"sdta", [_chunk(b"smpl", bytes(smpl))])
    pdta = _list(b"pdta", [_chunk(b"phdr", b"".join(phdr)), _chunk(b"pbag", b"".join(pbag)),
                           _chunk(b"pmod", bytes(10)), _chunk(b"pgen", b"".join(pgen)),
                           _chunk(b"inst", b"".join(inst)), _chunk(b"ibag", b"".join(ibag)),
                           _chunk(b"imod", bytes(10)), _chunk(b"igen", b"".join(igen)),
                           _chunk(b"shdr", b"".join(shdr))])
    body = b"sfbk" + info + sdta + pdta
    return b"RIFF" + struct.pack("<I", len(body)) + body


def bank_count(ctl):
    return struct.unpack_from(">h", ctl, 2)[0]


def main(argv):
    if len(argv) == 4 and argv[1] == "seq":
        with open(argv[2], "rb") as f:
            midi = cseq_to_midi(f.read())
        with open(argv[3], "wb") as f:
            f.write(midi)
    elif len(argv) in (5, 6) and argv[1] == "sf2":
        ctl = open(argv[2], "rb").read()
        tbl = open(argv[3], "rb").read()
        rate = int(argv[5]) if len(argv) == 6 else DEFAULT_OUTPUT_RATE
        cache = {}
        for b in range(bank_count(ctl)):
            with open(f"{argv[4]}.bank{b}.sf2", "wb") as f:
                f.write(bank_to_sf2(ctl, tbl, b, rate, wave_cache=cache))
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
