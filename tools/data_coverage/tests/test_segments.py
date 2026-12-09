"""Tests for tools/data_coverage/segments.py and the history in tools/data_report.py."""

import unittest
from pathlib import Path

from tools import data_report
from tools.data_coverage import segments

ROOT = Path(__file__).resolve().parents[3]

# A ROM of 0x1000 bytes: a code segment (text, data, rodata), a tagged model bin, a MIO0 bank with one decoded member,
# a plain bin that game code reads, a list-form tagged audio bin, and an unknown splat type.
FIXTURE = """\
options:
  basename: bh
vram_classes:
  - {name: kernel, vram: 0x80000400}
segments:
  - name: core
    type: code
    start: 0x0
    subsegments:
      - [0x0, c, core/main]
      - [0x100, .data, core/main]
      - [0x180, .rodata, core/main]
  - name: models  # data: asset
    type: code
    start: 0x200
    subsegments:
      - [0x200, bin]
      - [0x300, rgba16, models/tex]
  - name: level_bank
    type: bh_mio0_bank
    start: 0x400
    decoded_members:
      - {name: tex, start: 0x480, end: 0x500, count: 1, stride: 0x80, format: ci8}
    subsegments:
      - [0x400, bin]
  - [0x600, bin, level_tables]
  - [0x800, bin, audio]  # data: asset
  - [0xC00, mystery, strange]
  - [0x1000]
"""


class ClassTests(unittest.TestCase):
    def test_every_known_type_has_its_class(self):
        for segment_type, expected in (("c", "code"), ("hasm", "code"), (".data", "c_data"), (".c_bss", "c_data"),
                                       ("rgba16", "asset"), ("bh_mio0_bank", "asset"), ("header", "asset"),
                                       ("bh_audio_tbl", "asset"), ("bh_audio_seq", "asset"),
                                       ("rodata", "asm_data"), ("data", "asm_data"), ("bin", "raw"),
                                       ("databin", "raw")):
            self.assertEqual(segments.class_of(segment_type), expected, segment_type)

    def test_an_unknown_type_is_other_and_is_reported(self):
        self.assertEqual(segments.class_of("mystery"), "other")
        record = segments.summarise(FIXTURE)
        self.assertEqual(record["other_types"], ["mystery"])
        self.assertEqual(record["whole_rom"]["bytes"]["other"], 0x400)


class TagTests(unittest.TestCase):
    def test_tags_on_dict_and_list_lines(self):
        self.assertEqual(segments.asset_tags(FIXTURE), frozenset({"models", "audio"}))

    def test_tags_keep_slashes_in_list_segment_names(self):
        text = FIXTURE.replace("[0x800, bin, audio]", "[0x800, bin, audio/bank_control]")
        self.assertIn("audio/bank_control", segments.asset_tags(text))
        self.assertIn((0x800, 0xC00), segments.asset_ranges(text))

    def test_no_tag_is_an_error(self):
        with self.assertRaises(ValueError):
            segments.asset_ranges(FIXTURE.replace("  # data: asset", ""))

    def test_a_tag_on_a_line_that_is_no_segment_is_an_error(self):
        text = FIXTURE.replace("vram_classes:\n  - {name: kernel, vram: 0x80000400}",
                               "vram_classes:\n  - name: kernel  # data: asset\n    vram: 0x80000400")
        with self.assertRaises(ValueError):
            segments.asset_ranges(text)

    def test_tags_change_nothing_splat_reads(self):
        import yaml

        self.assertEqual(yaml.safe_load(FIXTURE), yaml.safe_load(FIXTURE.replace("  # data: asset", "")))


class FigureTests(unittest.TestCase):
    def setUp(self):
        self.record = segments.summarise(FIXTURE)

    def test_whole_rom_bytes_per_class(self):
        self.assertEqual(self.record["whole_rom"]["bytes"], {
            "code": 0x100, "c_data": 0x100, "asset": 0x100 + 0x80, "asm_data": 0,
            "raw": 0x100 + 0x180 + 0x200 + 0x400, "other": 0x400,
        })
        self.assertEqual(sum(self.record["whole_rom"]["bytes"].values()), 0x1000)

    def test_only_the_decoded_members_of_a_bank_are_assets(self):
        bank = next(s for s in self.record["segments"] if s["name"] == "level_bank")
        self.assertEqual(bank["bytes"]["asset"], 0x80)
        self.assertEqual(bank["bytes"]["raw"], 0x180)

    def test_code_reachable_leaves_out_the_tagged_ranges(self):
        figure = self.record["code_reachable"]
        # core data 0x100 + bank 0x200 + tables 0x200 + mystery 0x400; defined = core data + decoded member
        self.assertEqual(figure["data"], 0x100 + 0x200 + 0x200 + 0x400)
        self.assertEqual(figure["defined"], 0x100 + 0x80)
        self.assertEqual(figure["defined_pct"], round(100.0 * 0x180 / 0x900, 2))

    def test_segment_rows_flag_the_assets(self):
        flagged = {s["name"]: s["asset"] for s in self.record["segments"]}
        self.assertEqual(flagged, {"core": False, "models": True, "level_bank": False, "level_tables": False,
                                   "audio": True, "strange": False})


class HistoryTests(unittest.TestCase):
    def test_todays_ranges_apply_to_an_old_config_split_differently(self):
        old = """\
segments:
  - name: core
    type: code
    start: 0x0
    subsegments:
      - [0x0, c, core/main]
      - [0x100, bin]
  - [0x200, bin, unknown]
  - [0x1000]
"""
        ranges = segments.asset_ranges(FIXTURE)
        point = data_report.history_point(old, ranges)
        self.assertEqual(point["whole_rom"]["data"], 0xF00)
        self.assertEqual(point["code_reachable"]["data"], 0xF00 - 0x200 - 0x400)
        self.assertEqual(point["code_reachable"]["defined"], 0)

    def test_an_unreadable_old_config_gives_no_point(self):
        ranges = segments.asset_ranges(FIXTURE)
        self.assertIsNone(data_report.history_point("segments: [", ranges))
        self.assertIsNone(data_report.history_point("", ranges))


class RealRepoTests(unittest.TestCase):
    def test_both_configs_cover_the_rom_with_known_types(self):
        for version in ("us", "eu"):
            record = segments.collect(ROOT, version)
            self.assertEqual(record["other_types"], [], version)
            self.assertEqual(sum(record["whole_rom"]["bytes"].values()), 0xC00000, version)
            reachable, whole = record["code_reachable"], record["whole_rom"]
            self.assertLess(reachable["data"], whole["data"], version)
            self.assertLessEqual(reachable["defined"], whole["defined"], version)
            self.assertTrue(any(s["asset"] for s in record["segments"]), version)


if __name__ == "__main__":
    unittest.main()
