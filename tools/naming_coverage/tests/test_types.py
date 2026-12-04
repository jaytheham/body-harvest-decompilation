"""Unit tests for tools/naming_coverage/types.py (struct, union, enum and typedef names, fields, enum members)."""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[3]
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from tools.naming_coverage import types as nc  # noqa: E402


def _write(root: Path, rel: str, text: str) -> None:
    """Write a fixture file under root, creating its directories."""
    path = root / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def _items(obj: dict) -> dict[str, dict]:
    """Map each item name to its item dict (fixtures use unique names)."""
    return {item["name"]: item for item in obj["items"]}


class TypesTest(unittest.TestCase):
    """Fixture-driven checks of the types, fields and enum_members objects."""

    def setUp(self) -> None:
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)

    def tearDown(self) -> None:
        self._tmp.cleanup()

    def test_struct_fields_placeholders_bitfields_and_nested(self) -> None:
        _write(self.root, "include/structs.h", (
            "#ifdef LIBULTRA_REFERENCE\n"
            "typedef struct { u32 ignored; } Ignored;\n"
            "#else\n"
            "#ifndef STRUCTS_H\n"
            "#define STRUCTS_H\n"
            "typedef struct Thing {\n"
            "\ts16 unk0; /* 0x00 */\n"
            "\tu8 pad2[2]; // (US unk2) (src: GUESS, high)\n"
            "\ts16 x, y;\n"
            "\tu32 flag : 3;\n"
            "\tu32 : 5;\n"
            "\tvoid (*callback)(void);\n"
            "\tstruct {\n"
            "\t\ts8 opcode;\n"
            "\t\tu8 args[7];\n"
            "\t} command;\n"
            "} Thing; // (US Unk80012345) (src: EXE, medium)\n"
            "#endif\n"
            "#endif\n"
        ))
        result = nc.collect(self.root)
        types = _items(result["types"])
        self.assertEqual(set(types), {"Thing"})
        self.assertEqual(types["Thing"]["old"], "Unk80012345")
        self.assertEqual(result["types"]["by_source"]["EXE"], 1)
        self.assertEqual(result["types"]["by_tier"]["medium"], 1)

        fields = [i for i in result["fields"]["items"] if i["group"] == "Thing"]
        names = [i["name"] for i in fields]
        expected = ["unk0", "pad2", "x", "y", "flag", "callback", "command", "opcode", "args"]
        self.assertEqual(sorted(names), sorted(expected))
        unnamed = {i["name"] for i in fields if not i["named"]}
        self.assertEqual(unnamed, {"unk0", "pad2"})
        pad2 = next(i for i in fields if i["name"] == "pad2")
        self.assertIsNone(pad2["src"])
        self.assertEqual(pad2["old"], "unk2")
        self.assertEqual(result["fields"]["total"], 9)

    def test_typedef_forms_and_non_types(self) -> None:
        _write(self.root, "include/types.h", (
            "typedef u32 Word;\n"
            "typedef void (*Handler)(void);\n"
            "typedef struct { s16 a; } Anon;\n"
            "struct Forward;\n"
            "struct Tagged { s8 v; };\n"
            "static struct { int a; } gVar = { 1 };\n"
        ))
        _write(self.root, "src/code.c", (
            "void Func(void) {\n"
            "\ttypedef struct { u8 q; } Local;\n"
            "}\n"
        ))
        names = {i["name"] for i in nc.collect(self.root)["types"]["items"]}
        self.assertEqual(names, {"Word", "Handler", "Anon", "Tagged", "Local"})

    def test_enum_members_and_markers(self) -> None:
        _write(self.root, "include/enums.h", (
            "typedef enum Mode {\n"
            "\tMODE_NONE = 0, // (US MODE_UNK0) (src: GUESS, low)\n"
            "\tMODE_UNK1 = 1,\n"
            "\tMODE_RUN = 2, // new (src: EXE, high)\n"
            "\tMODE_UNKNOWN = 3\n"
            "} Mode; // new (src: GUESS, high)\n"
        ))
        result = nc.collect(self.root)
        members = _items(result["enum_members"])
        self.assertEqual(set(members), {"MODE_NONE", "MODE_UNK1", "MODE_RUN", "MODE_UNKNOWN"})
        self.assertTrue(members["MODE_NONE"]["named"])
        self.assertEqual(members["MODE_NONE"]["src"], "GUESS")
        self.assertEqual(members["MODE_NONE"]["tier"], "low")
        self.assertEqual(members["MODE_NONE"]["old"], "MODE_UNK0")
        self.assertFalse(members["MODE_UNK1"]["named"])
        self.assertEqual(members["MODE_RUN"]["src"], "EXE")
        self.assertFalse(members["MODE_UNKNOWN"]["named"])
        self.assertEqual(result["enum_members"]["groups"]["Mode"],
                         {"total": 4, "named": 2, "unnamed": 2, "segment_address": 0})
        self.assertEqual(result["enum_members"]["segment_address"], 0)
        mode = _items(result["types"])["Mode"]
        self.assertEqual((mode["src"], mode["tier"], mode["old"]), ("GUESS", "high", None))

    def test_preprocessor_keeps_us_branch_only(self) -> None:
        _write(self.root, "include/cond.h", (
            "#if defined(VERSION_EU)\n"
            "typedef struct { u8 eu_only; } EuOnly;\n"
            "#else\n"
            "typedef struct { u8 us_only; } UsOnly;\n"
            "#endif\n"
            "#if VERSION_EU\n"
            "typedef struct { u8 x; } NeverUs;\n"
            "#elif defined(VERSION_US)\n"
            "typedef struct { u8 y; } UsElif;\n"
            "#endif\n"
        ))
        names = {i["name"] for i in nc.collect(self.root)["types"]["items"]}
        self.assertEqual(names, {"UsOnly", "UsElif"})

    def test_duplicate_name_counted_once_header_wins(self) -> None:
        _write(self.root, "include/dup.h", "typedef struct Dup { s16 unk0; s16 unk2; } Dup;\n")
        _write(self.root, "src/dup.c", "typedef struct Dup { s16 q; } Dup;\n")
        result = nc.collect(self.root)
        self.assertEqual([i["file"] for i in result["types"]["items"]], ["include/dup.h"])
        self.assertEqual([i["name"] for i in result["fields"]["items"]], ["unk0", "unk2"])
        self.assertEqual(nc.duplicate_definitions(self.root)["Dup"], ["include/dup.h:1", "src/dup.c:1"])

    def test_eu_variant_files_are_skipped(self) -> None:
        _write(self.root, "include/structs.eu.h", "typedef struct EuHeader { u8 a; } EuHeader;\n")
        _write(self.root, "include/structs.h", "typedef struct UsHeader { u8 a; } UsHeader;\n")
        names = {i["name"] for i in nc.collect(self.root)["types"]["items"]}
        self.assertEqual(names, {"UsHeader"})

    def test_eu_view_takes_the_eu_definition(self) -> None:
        _write(self.root, "shared_overlay_files.txt", "overlay_level/greece/shared.c\n")
        _write(self.root, "include/structs.h", (
            "typedef struct Both { s16 unk0; s16 usField; } Both;\n"
            "typedef struct UsHeader { u8 a; } UsHeader;\n"
            "#ifdef VERSION_EU\n"
            "typedef struct Branch { u8 palField; u8 unk1; } Branch;\n"
            "#else\n"
            "typedef struct Branch { u8 ntscField; } Branch;\n"
            "#endif\n"
        ))
        _write(self.root, "include/structs.eu.h", "typedef struct Both { s16 palA; s16 palB; s16 unk4; } Both;\n")
        _write(self.root, "include/common.us.h", "typedef struct UsVariant { u8 a; } UsVariant;\n")
        _write(self.root, "src/overlay_level/greece/shared.c", "typedef struct SharedLocal { u8 a; } SharedLocal;\n")
        _write(self.root, "src/overlay_level/greece/usonly.c", "typedef struct NtscLocal { u8 a; } NtscLocal;\n")
        us = nc.collect(self.root)
        eu = nc.collect(self.root, "eu")
        self.assertEqual({i["name"]: i["file"] for i in us["types"]["items"]}["Both"], "include/structs.h")
        eu_types = {i["name"]: i["file"] for i in eu["types"]["items"]}
        self.assertEqual(eu_types["Both"], "include/structs.eu.h")
        self.assertNotIn("UsVariant", eu_types)
        self.assertNotIn("NtscLocal", eu_types)
        self.assertIn("SharedLocal", eu_types)
        eu_fields = {(i["group"], i["name"]) for i in eu["fields"]["items"]}
        self.assertEqual({n for g, n in eu_fields if g == "Both"}, {"palA", "palB", "unk4"})
        self.assertEqual({n for g, n in eu_fields if g == "Branch"}, {"palField", "unk1"})
        us_fields = {(i["group"], i["name"]) for i in us["fields"]["items"]}
        self.assertEqual({n for g, n in us_fields if g == "Branch"}, {"ntscField"})
        self.assertEqual(eu["fields"]["total"], 7)
        self.assertEqual(eu["fields"]["named"], 5)
        self.assertEqual(set(us), set(eu))

    def test_libultra_is_grouped_and_excluded_from_game_totals(self) -> None:
        _write(self.root, "src/libultra/sdk.h", "typedef struct OsThing { u32 a; } OsThing;\n")
        _write(self.root, "include/game.h", "typedef struct G { s16 unk0; } G;\n")
        result = nc.collect(self.root)
        self.assertEqual(result["types"]["groups"]["libultra"]["total"], 1)
        self.assertEqual(result["types"]["excluding_libultra"],
                         {"total": 1, "named": 1, "unnamed": 0, "segment_address": 0})
        self.assertEqual(result["fields"]["total"], 2)
        self.assertEqual(result["fields"]["excluding_libultra"],
                         {"total": 1, "named": 0, "unnamed": 1, "segment_address": 0})

    def test_placeholder_patterns(self) -> None:
        self.assertIsNotNone(nc.TYPE_PLACEHOLDER.search("Unk_8013D91C"))
        self.assertIsNotNone(nc.TYPE_PLACEHOLDER.search("UnkFunc8013B5E4"))
        self.assertIsNone(nc.TYPE_PLACEHOLDER.search("UnkScatterEffectTail"))
        self.assertIsNone(nc.TYPE_PLACEHOLDER.search("Frontend52690Unk8Motion"))
        for name in ("unk0", "unkC", "unk0Unsigned", "unk10_word", "pad2C", "pad", "filler4", "padding"):
            self.assertIsNotNone(nc.FIELD_PLACEHOLDER.fullmatch(name), name)
        for name in ("padState", "unkValues", "x"):
            self.assertIsNone(nc.FIELD_PLACEHOLDER.fullmatch(name), name)
        self.assertIsNotNone(nc.ENUM_PLACEHOLDER.search("GAME_PHASE_UNKNOWN"))
        self.assertIsNotNone(nc.ENUM_PLACEHOLDER.search("GAMEPLAY_MODE_UNKB"))
        self.assertIsNone(nc.ENUM_PLACEHOLDER.search("GAME_PHASE_RUNNING"))


class RealRepoTest(unittest.TestCase):
    """Runs the collector on this repository. Totals must be positive and internally consistent."""

    def test_real_repo_totals_are_positive(self) -> None:
        result = nc.collect(REPO_ROOT)
        for key in ("types", "fields", "enum_members"):
            obj = result[key]
            self.assertGreater(obj["total"], 0, key)
            self.assertEqual(obj["named"] + obj["unnamed"], obj["total"], key)
            self.assertEqual(sum(obj["by_source"].values()), obj["named"], key)
            self.assertEqual(sum(obj["by_tier"].values()), obj["named"], key)
        self.assertGreater(result["types"]["groups"]["include/structs.h"]["total"], 300)

    def test_real_repo_eu_totals_are_positive(self) -> None:
        result = nc.collect(REPO_ROOT, "eu")
        for key in ("types", "fields", "enum_members"):
            obj = result[key]
            self.assertGreater(obj["total"], 0, key)
            self.assertEqual(obj["named"] + obj["unnamed"], obj["total"], key)
            self.assertEqual(sum(obj["by_source"].values()), obj["named"], key)


if __name__ == "__main__":
    unittest.main()
