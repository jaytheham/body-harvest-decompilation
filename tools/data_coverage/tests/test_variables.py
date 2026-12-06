"""Tests for tools/data_coverage/variables.py and tools/symbol_sizes.py."""

import struct
import tempfile
import unittest
from pathlib import Path

from tools import data_report, symbol_sizes
from tools.data_coverage import variables

ROOT = Path(__file__).resolve().parents[3]


class ClassifyTests(unittest.TestCase):
    def test_the_typing_rule(self):
        for declaration, name, expected in (
            ("Mtx D_80031120", "D_80031120", ("typed", None)),
            ("static Vec3f positions[4]", "positions", ("typed", None)),
            ("f32 scale[3]", "scale", ("typed", 12)),
            ("u8 *buffer", "buffer", ("typed", 4)),
            ("ALCSeq *seqs[2]", "seqs", ("typed", 8)),
            ("void (*callback)(void)", "callback", ("typed", 4)),
            ("s32 counter", "counter", ("scalar", 4)),
            ("static unsigned short flags", "flags", ("scalar", 2)),
            ("u8 D_x[0x40]", "D_x", ("raw", 0x40)),
            ("s16 table[4][8]", "table", ("raw", 64)),
            ("extern u32 D_y[]", "D_y", ("raw", None)),
            ("u8 D_z[SIZE]", "D_z", ("raw", None)),
            ("s32 D_w[20] = {}", "D_w", ("raw", 80)),
            ("u8 buf[32] ALIGNED(0x8)", "buf", ("raw", 32)),
            ("static Mtx stack[4] ALIGNED(16)", "stack", ("typed", None)),
        ):
            self.assertEqual(variables.classify(declaration, name), expected, declaration)

    def test_each_name_of_a_shared_declaration_gets_the_type(self):
        pieces = variables._declarators("u8 a[4], b, *c", ("a", "b", "c"))
        self.assertEqual([variables.classify(text, name)[0] for name, text in pieces], ["raw", "scalar", "typed"])


class SummaryTests(unittest.TestCase):
    ITEMS = [
        {"name": "m", "class": "typed", "size": None, "defined": True},
        {"name": "n", "class": "scalar", "size": 4, "defined": True},
        {"name": "blob", "class": "raw", "size": 0x40, "defined": True},
        {"name": "ext", "class": "raw", "size": None, "defined": False},
    ]

    def test_without_build_sizes_unsized_variables_are_counted_not_guessed(self):
        out = variables.summarise(self.ITEMS)
        self.assertEqual(out["unsized"], 2)
        self.assertEqual(out["typed"], {"count": 1, "bytes": 0})
        self.assertEqual(out["sizes_from"], "declarations")

    def test_build_sizes_take_precedence(self):
        out = variables.summarise(self.ITEMS, {"m": 64, "blob": 0x80, "ext": 16})
        self.assertEqual(out["typed"], {"count": 1, "bytes": 64})
        self.assertEqual(out["raw"], {"count": 2, "bytes": 0x80 + 16})
        self.assertEqual(out["unsized"], 0)
        self.assertEqual(out["sizes_from"], "build")


def elf32_be(symbols: list) -> bytes:
    """A minimal big-endian ELF32 relocatable with a .symtab of (name, size, type, shndx) entries."""
    strtab = b"\0"
    entries = [b"\0" * 16]
    for name, size, sym_type, shndx in symbols:
        entries.append(struct.pack(">IIIBBH", len(strtab), 0, size, (1 << 4) | sym_type, 0, shndx))
        strtab += name.encode() + b"\0"
    symtab = b"".join(entries)
    header_size = 52
    symtab_offset = header_size
    strtab_offset = symtab_offset + len(symtab)
    shoff = strtab_offset + len(strtab)
    shoff += (-shoff) % 4
    sections = [
        struct.pack(">10I", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        struct.pack(">10I", 0, 2, 0, 0, symtab_offset, len(symtab), 2, 1, 4, 16),
        struct.pack(">10I", 0, 3, 0, 0, strtab_offset, len(strtab), 0, 0, 1, 0),
    ]
    header = b"\x7fELF" + bytes([1, 2, 1]) + b"\0" * 9
    header += struct.pack(">HHIIIIIHHHHHH", 1, 8, 1, 0, 0, shoff, 0, header_size, 0, 0, 40, len(sections), 0)
    body = header + symtab + strtab
    return body + b"\0" * (shoff - len(body)) + b"".join(sections)


class SymbolSizeTests(unittest.TestCase):
    def test_defined_and_common_objects_are_kept_functions_and_size_0_are_not(self):
        elf = elf32_be([
            ("matrix", 64, 1, 3),        # STT_OBJECT in a section
            ("sndPlayer", 0x48, 1, 0),   # IDO's uninitialised global: undefined STT_OBJECT with its size
            ("main", 0x40, 2, 1),        # STT_FUNC
            ("alias", 0, 1, 0xFFF1),     # absolute, no size
        ])
        self.assertEqual(symbol_sizes.object_sizes(elf), {"matrix": 64, "sndPlayer": 0x48})

    def test_a_build_directory_keeps_each_names_largest_size(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "a").mkdir()
            (Path(tmp) / "a" / "x.o").write_bytes(elf32_be([("buf", 8, 1, 0)]))
            (Path(tmp) / "y.o").write_bytes(elf32_be([("buf", 32, 1, 3), ("other", 4, 1, 3)]))
            self.assertEqual(symbol_sizes.build_sizes(Path(tmp)), {"buf": 32, "other": 4})

    def test_not_an_elf_is_an_error(self):
        with self.assertRaises(ValueError):
            symbol_sizes.object_sizes(b"not an elf")

    def test_an_unreadable_object_is_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "bad.o").write_bytes(b"\x7fELF\x01\x02truncated")
            (Path(tmp) / "good.o").write_bytes(elf32_be([("buf", 8, 1, 0)]))
            self.assertEqual(symbol_sizes.build_sizes(Path(tmp)), {"buf": 8})


class ReportTests(unittest.TestCase):
    def test_missing_or_bad_sizes_fall_back_to_declarations(self):
        with tempfile.TemporaryDirectory() as tmp:
            bad = Path(tmp) / "sizes.json"
            bad.write_text("{not json", encoding="utf-8")
            self.assertIsNone(data_report.load_sizes(bad))
            self.assertIsNone(data_report.load_sizes(Path(tmp) / "missing.json"))
            self.assertIsNone(data_report.load_sizes(None))


class RealRepoTests(unittest.TestCase):
    def test_every_variable_has_one_class_and_the_groups_add_up(self):
        from tools.naming_coverage import variables as naming_variables

        for version in ("us", "eu"):
            out = variables.collect(ROOT, version)
            for group in out.values():
                self.assertEqual(sum(group[c]["count"] for c in variables.CLASSES), group["total"], version)
            parts = ("defined_in_c", "extern_only", "symbol_only")
            self.assertEqual(out["all"]["total"], sum(out[p]["total"] for p in parts), version)
            self.assertEqual(out["all"]["total"], naming_variables.collect(ROOT, version)["total"], version)
            self.assertGreater(out["all"]["typed"]["count"], 0, version)
            self.assertGreater(out["all"]["raw"]["count"], 0, version)

    def test_symbol_file_annotations_size_what_no_declaration_can(self):
        sizes = variables.annotated_sizes(ROOT, "us")
        self.assertEqual(sizes.get("alienInstances"), 0x4FB0)


if __name__ == "__main__":
    unittest.main()
