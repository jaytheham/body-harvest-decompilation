"""Unit tests for tools/naming_coverage/variables.py: inline C and symbol-file fixtures, plus one real-repo check."""

import shutil
import sys
import tempfile
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[3]
if str(REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(REPO_ROOT))

from tools.naming_coverage.variables import (  # noqa: E402
    bucket_of,
    collect,
    is_placeholder,
    is_section_label,
    is_segment_address,
)


def counts(total: int, named: int, unnamed: int, segment_address: int = 0) -> dict:
    """A count block as the collector writes it."""
    return {"total": total, "named": named, "unnamed": unnamed, "segment_address": segment_address}


class FixtureCase(unittest.TestCase):
    """Base class: each test gets an empty temp repo root that is removed afterwards."""

    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix="globals_fixture_"))

    def tearDown(self):
        shutil.rmtree(self.root, ignore_errors=True)

    def build(self, files: dict, symbols: dict | None = None) -> Path:
        """Write fixture files (relative path -> text) and symbol files under the temp root; return the root."""
        for rel, text in {**files, **(symbols or {})}.items():
            path = self.root / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")
        return self.root


def items_by_name(record: dict) -> dict:
    """Index the record's items by name."""
    return {item["name"]: item for item in record["items"]}


class PlaceholderTests(unittest.TestCase):
    """The placeholder (unnamed) name patterns and the section-label drop."""

    def test_splat_placeholders_are_unnamed(self):
        for name in ("D_800431A4", "D_8013E45C_14D40C", "jtbl_80036C8C_3788C"):
            self.assertTrue(is_placeholder(name), name)

    def test_segment_address_placeholders_have_their_own_bucket(self):
        for name in ("D_1010C80", "D_502D390", "D_8031D0", "D_963A70_2", "D_186998_unk"):
            self.assertTrue(is_segment_address(name), name)
            self.assertFalse(is_placeholder(name), name)
            self.assertEqual(bucket_of(name), "segment_address", name)
        for name in ("D_800431A4", "D_8013E45C_14D40C", "eu_D_800311D0", "jtbl_80036C8C_3788C"):
            self.assertFalse(is_segment_address(name), name)
            self.assertEqual(bucket_of(name), "unnamed", name)
        for name in ("D_12345", "D_1010C80X", "audioBufferCursor"):
            self.assertFalse(is_segment_address(name), name)
            self.assertEqual(bucket_of(name), "named", name)

    def test_real_names_are_named(self):
        for name in ("audioBufferCursor", "D_800431A4X", "D_pad", "saveFileBuffer", "P", "func_80070270x"):
            self.assertFalse(is_placeholder(name), name)

    def test_section_labels_are_recognised(self):
        for name in ("cseq_rodata_0000", "drvrNew_data_0068", "pimgr_bss_01B0", "sins_data_07FE",
                     "conteepread_text_01F0", "foo_sdata_0010", "foo_sbss_0004"):
            self.assertTrue(is_section_label(name), name)
        for name in ("D_800431A4", "audioBufferCursor", "dataGlobal"):
            self.assertFalse(is_section_label(name), name)


class SectionLabelRuleTests(FixtureCase):
    """Rule 1: section-relative labels are dropped entirely, from every source."""

    def test_section_labels_are_absent_from_items_and_totals(self):
        symbols = {
            "symbol_addrs.us.txt": (
                "cseq_rodata_0000 = 0x80001000;\n"
                "drvrNew_data_0068 = 0x80002000;\n"
                "pimgr_bss_01B0 = 0x80003000;\n"
                "conteepread_text_01F0 = 0x80001234;\n"
                "foo_sdata_0010 = 0x80004000;\n"
                "foo_sbss_0004 = 0x80005000;\n"
                "dataGlobal = 0x80050000;\n"
            ),
        }
        record = collect(self.build({}, symbols))
        self.assertEqual(sorted(items_by_name(record)), ["dataGlobal"])
        self.assertEqual(record["symbol_file_only"], counts(1, 1, 0))
        self.assertEqual(record["total"], 1)

    def test_section_label_named_in_c_is_still_dropped(self):
        files = {"src/core/sec.c": "u8 drvrNew_data_0068[4];\ns32 realOne;\n"}
        record = collect(self.build(files))
        self.assertEqual(sorted(items_by_name(record)), ["realOne"])
        self.assertEqual(record["total"], 1)


class CDeclarationTests(FixtureCase):
    """C file-scope declarations, read from inline fixtures."""

    def test_definition_extern_static_and_arrays(self):
        src = (
            "s32 gameTime;\n"
            "static u8 D_800431A4;\n"
            "extern u16 talkyState;\n"
            "u8 saveFileBuffer[0x1BD];\n"
            "s32 a = 1, b = 2;\n"
        )
        record = collect(self.build({"src/core/a.c": src}))
        names = items_by_name(record)
        for name in ("gameTime", "D_800431A4", "talkyState", "saveFileBuffer", "a", "b"):
            self.assertIn(name, names)
        self.assertFalse(names["D_800431A4"]["named"])
        self.assertTrue(names["gameTime"]["named"])
        self.assertEqual(record["total"], 6)
        self.assertEqual(record["unnamed"], 1)

    def test_function_bodies_locals_prototypes_typedefs_are_excluded(self):
        src = (
            "typedef struct { s32 field; } Pair;\n"
            "struct Hidden { s32 member; };\n"
            "void Proto(s32 arg);\n"
            "s32 Body(void) {\n"
            "    static s32 localStatic;\n"
            "    s32 localAuto = 0;\n"
            "    return localAuto;\n"
            "}\n"
            "s32 realGlobal;\n"
        )
        names = items_by_name(collect(self.build({"src/core/b.c": src})))
        self.assertEqual(sorted(names), ["realGlobal"])

    def test_string_and_comment_text_is_not_a_declaration(self):
        src = (
            'char *banner = "s32 fakeInString;";\n'
            "// s32 fakeInComment;\n"
            "/* s32 fakeInBlock; */\n"
            "s32 realOne;\n"
        )
        names = items_by_name(collect(self.build({"src/core/c.c": src})))
        self.assertEqual(sorted(names), ["banner", "realOne"])

    def test_extern_c_block_is_transparent(self):
        src = 'extern "C" {\nextern s32 insideBlock;\n}\nextern s32 afterBlock;\n'
        names = items_by_name(collect(self.build({"src/libultra/include/os.h": src})))
        self.assertIn("insideBlock", names)
        self.assertIn("afterBlock", names)
        self.assertEqual(names["insideBlock"]["group"], "libultra")

    def test_aligned_attribute_and_function_pointer_variable(self):
        src = "u8 _motorstartbuf[32] ALIGNED(0x8);\nvoid (*handler)(void);\nvoid Proto(void);\n"
        names = items_by_name(collect(self.build({"src/libultra/motor.c": src})))
        self.assertEqual(sorted(names), ["_motorstartbuf", "handler"])

    def test_header_extern_and_c_definition_counted_once_with_marker_from_header(self):
        header = "extern u16 queuedDialogueId; // (US D_80034480_35080) (src: GUESS, high)\n"
        source = "u16 queuedDialogueId;\n"
        record = collect(self.build({"src/core/x.h": header, "src/core/x.c": source}))
        self.assertEqual(record["total"], 1)
        item = items_by_name(record)["queuedDialogueId"]
        self.assertEqual(item["file"], "src/core/x.c")
        self.assertEqual(item["old"], "D_80034480_35080")
        self.assertEqual(item["src"], "GUESS")
        self.assertEqual(item["tier"], "high")
        self.assertEqual(record["by_source"]["GUESS"], 1)
        self.assertEqual(record["by_tier"]["high"], 1)

    def test_marker_forms_and_untagged_and_new(self):
        src = (
            "extern s32 bare; // (US D_80040000)\n"
            "extern s32 tagged; /* (US D_80040004) (src: TRACE, low) */\n"
            "extern s32 plain;\n"
            "extern s32 newName; // new (src: EXE, high)\n"
        )
        names = items_by_name(collect(self.build({"src/core/m.h": src})))
        self.assertEqual(names["bare"]["old"], "D_80040000")
        self.assertIsNone(names["bare"]["src"])
        self.assertEqual((names["tagged"]["src"], names["tagged"]["tier"]), ("TRACE", "low"))
        self.assertIsNone(names["plain"]["src"])
        self.assertIsNone(names["newName"]["old"])
        self.assertEqual((names["newName"]["src"], names["newName"]["tier"]), ("EXE", "high"))

    def test_groups_and_libultra_exclusion(self):
        files = {
            "src/core/g.c": "s32 coreOne;\nu8 D_80031120;\n",
            "src/libultra/l.c": "s32 libOne;\n",
            "src/overlay_level/greece/o.c": "s32 overlayOne;\n",
        }
        record = collect(self.build(files))
        self.assertEqual(record["groups"]["core"], counts(2, 1, 1))
        self.assertEqual(record["groups"]["libultra"], counts(1, 1, 0))
        self.assertEqual(record["groups"]["overlay_level"], counts(1, 1, 0))
        self.assertEqual(record["excluding_libultra"], counts(3, 2, 1))
        self.assertEqual(record["kind"], "globals")


class SegmentAddressRuleTests(FixtureCase):
    """Rule 1: D_ with 6 or 7 hex digits is a segment-address placeholder, counted in its own bucket."""

    def test_segment_addresses_are_a_third_bucket_everywhere(self):
        files = {
            "src/core/seg.c": "u8 D_1010C80[4];\nu8 D_8031D0;\nu8 D_80031120;\ns32 coreNamed;\n",
            "src/libultra/l.c": "u8 D_502D390;\n",
        }
        symbols = {"symbol_addrs.us.txt": "D_963A70_2 = 0x80100000;\n"}
        record = collect(self.build(files, symbols))
        self.assertEqual(
            {key: record[key] for key in ("total", "named", "unnamed", "segment_address")}, counts(6, 1, 1, 4)
        )
        self.assertEqual(record["groups"]["core"], counts(4, 1, 1, 2))
        self.assertEqual(record["groups"]["libultra"], counts(1, 0, 0, 1))
        self.assertEqual(record["groups"]["symbol_only"], counts(1, 0, 0, 1))
        self.assertEqual(record["excluding_libultra"], counts(5, 1, 1, 3))
        self.assertEqual(record["symbol_file_only"], counts(1, 0, 0, 1))
        names = items_by_name(record)
        self.assertEqual(names["D_1010C80"]["bucket"], "segment_address")
        self.assertFalse(names["D_1010C80"]["named"])
        self.assertEqual(names["D_80031120"]["bucket"], "unnamed")
        self.assertEqual(names["coreNamed"]["bucket"], "named")
        self.assertEqual(sum(record["by_source"].values()), record["named"])

    def test_segment_address_key_is_zero_when_none_exist(self):
        record = collect(self.build({"src/core/n.c": "s32 plainOne;\n"}))
        self.assertEqual(record["segment_address"], 0)
        self.assertEqual(record["groups"]["core"], counts(1, 1, 0))


class SymbolFileOnlyRuleTests(FixtureCase):
    """Rule 2: symbol-file-only entries count in the headline whether or not C mentions them."""

    def test_unmentioned_symbols_count_in_headline_and_libultra_view(self):
        symbols = {
            "symbol_addrs.us.txt": (
                "cameraViewYaw = 0x80047950; // (US D_80047950)\n"
                "D_8004D1B2 = 0x8004D1B2;\n"
            ),
        }
        files = {"src/core/s.c": "u16 queuedDialogueId;\n"}
        record = collect(self.build(files, symbols))
        self.assertEqual(record["total"], 3)
        self.assertEqual(record["named"], 2)
        self.assertEqual(record["unnamed"], 1)
        self.assertEqual(record["by_source"]["untagged"], 2)
        self.assertEqual(record["excluding_libultra"], counts(3, 2, 1))
        self.assertEqual(record["groups"]["symbol_only"], counts(2, 1, 1))
        self.assertEqual(record["symbol_file_only"], counts(2, 1, 1))
        names = items_by_name(record)
        self.assertEqual(names["cameraViewYaw"]["group"], "symbol_only")
        self.assertEqual(names["cameraViewYaw"]["old"], "D_80047950")
        self.assertEqual(names["D_8004D1B2"]["group"], "symbol_only")

    def test_unmentioned_symbol_in_undefined_syms_counts(self):
        symbols = {"undefined_syms.us.txt": "armourTable = 0x80147090; /* (US D_80147090_156040) */\n"}
        record = collect(self.build({}, symbols))
        self.assertEqual(record["total"], 1)
        self.assertEqual(record["named"], 1)
        self.assertEqual(record["symbol_file_only"], counts(1, 1, 0))
        item = items_by_name(record)["armourTable"]
        self.assertEqual(item["file"], "undefined_syms.us.txt")
        self.assertEqual(item["old"], "D_80147090_156040")

    def test_mentioned_symbol_counts_in_headline(self):
        symbols = {"symbol_addrs.us.txt": "cameraViewYaw = 0x80047950; // (US D_80047950)\n"}
        # Mentioned only in a comment: the mention rule matches any identifier in the C or header text.
        files = {"src/core/cam.c": "// cameraViewYaw is read by the terrain cull\ns32 unrelated;\n"}
        record = collect(self.build(files, symbols))
        self.assertEqual(record["total"], 2)
        self.assertEqual(record["named"], 2)
        self.assertEqual(record["groups"]["symbol_only"], counts(1, 1, 0))
        self.assertEqual(record["symbol_file_only"], counts(0, 0, 0))
        self.assertEqual(record["excluding_libultra"], counts(2, 2, 0))

    def test_c_defined_symbol_is_not_double_counted(self):
        symbols = {"symbol_addrs.us.txt": "queuedDialogueId = 0x80034480;\n"}
        record = collect(self.build({"src/core/s.c": "u16 queuedDialogueId;\n"}, symbols))
        self.assertEqual(record["total"], 1)
        self.assertEqual(record["symbol_file_only"]["total"], 0)
        self.assertEqual(items_by_name(record)["queuedDialogueId"]["group"], "core")


class SymbolFileTests(FixtureCase):
    """Symbol-file entries that are functions or hardware registers are skipped, not counted anywhere."""

    def test_function_hardware_and_func_placeholders_are_skipped(self):
        symbols = {
            "symbol_addrs.us.txt": (
                "doIntroMovie = 0x800768C4;\n"
                "typedFunc = 0x80000000; // type:func\n"
                "func_80070270 = 0x80070270;\n"
                "D_A4400024 = 0xA4400024;\n"
                "dataGlobal = 0x80050000;\n"
            ),
        }
        files = {"src/core/f.c": "s32 cheat(void) { return doIntroMovie(); }\n"}
        names = items_by_name(collect(self.build(files, symbols)))
        self.assertEqual(sorted(names), ["dataGlobal"])


class EuViewTests(FixtureCase):
    """The EU view: PAL source set, VERSION_EU branches and the *.eu.txt symbol files."""

    def build_eu(self) -> Path:
        """A tree with a shared core file, a US-only overlay file, a header and both symbol-file sets."""
        files = {
            "shared_overlay_files.txt": "overlay_level/greece/shared.c\n",
            "src/core/v.c": (
                "#ifdef VERSION_EU\n"
                "s32 palOnlyFlag; // new (src: EXE, high)\n"
                "#else\n"
                "s32 ntscOnlyFlag;\n"
                "#endif\n"
                "u8 D_80031B58_32758;\n"
            ),
            "src/overlay_level/greece/shared.c": "s32 greeceShared;\n",
            "src/overlay_level/greece/usonly.c": "s32 greeceUsOnly;\n",
            "src/core/v.h": "extern s32 headerGlobal; // (US D_80040000)\n",
        }
        symbols = {
            "symbol_addrs.us.txt": "usSymbol = 0x80050000;\n",
            "symbol_addrs.eu.txt": "eu_D_80050030 = 0x80050030;\npalSymbol = 0x80050040;\n",
        }
        return self.build(files, symbols)

    def test_eu_reads_pal_sources_branches_and_symbols(self):
        root = self.build_eu()
        eu = items_by_name(collect(root, "eu"))
        us = items_by_name(collect(root))
        self.assertEqual(sorted(eu), sorted([
            "palOnlyFlag", "D_80031B58_32758", "greeceShared", "headerGlobal", "eu_D_80050030", "palSymbol",
        ]))
        self.assertEqual((eu["palOnlyFlag"]["src"], eu["palOnlyFlag"]["tier"]), ("EXE", "high"))
        self.assertFalse(eu["eu_D_80050030"]["named"])
        self.assertIn("ntscOnlyFlag", us)
        self.assertIn("greeceUsOnly", us)
        self.assertIn("usSymbol", us)
        self.assertNotIn("palOnlyFlag", us)
        self.assertNotIn("palSymbol", us)

    def test_eu_totals_and_shape(self):
        root = self.build_eu()
        eu = collect(root, "eu")
        self.assertEqual((eu["total"], eu["named"], eu["unnamed"], eu["segment_address"]), (6, 4, 2, 0))
        self.assertEqual(eu["symbol_file_only"], counts(2, 1, 1))
        self.assertEqual(set(eu), set(collect(root)))

    def test_eu_placeholder_prefix(self):
        self.assertTrue(is_placeholder("eu_D_800313F4_31FF4"))
        self.assertFalse(is_placeholder("eu_D_pad"))


class RealRepoTests(unittest.TestCase):
    """Runs the collector on the real repository; checks invariants, not exact totals."""

    def test_real_repo_eu_totals_are_positive_and_consistent(self):
        record = collect(REPO_ROOT, "eu")
        self.assertGreater(record["total"], 0)
        self.assertGreater(record["named"], 0)
        self.assertEqual(record["total"], record["named"] + record["unnamed"] + record["segment_address"])
        self.assertEqual(record["total"], len(record["items"]))
        self.assertEqual(sum(record["by_source"].values()), record["named"])
        self.assertEqual(sum(g["total"] for g in record["groups"].values()), record["total"])

    def test_real_repo_totals_are_positive_and_consistent(self):
        record = collect(REPO_ROOT)
        self.assertGreater(record["total"], 0)
        self.assertGreater(record["named"], 0)
        self.assertGreater(record["unnamed"], 0)
        self.assertGreater(record["segment_address"], 0)
        self.assertEqual(record["total"], record["named"] + record["unnamed"] + record["segment_address"])
        self.assertEqual(record["total"], len(record["items"]))
        self.assertEqual(sum(record["by_source"].values()), record["named"])
        self.assertEqual(sum(record["by_tier"].values()), record["named"])
        self.assertEqual(sum(g["total"] for g in record["groups"].values()), record["total"])
        sfo = record["symbol_file_only"]
        self.assertEqual(sfo["total"], sfo["named"] + sfo["unnamed"] + sfo["segment_address"])
        self.assertFalse(any(is_section_label(i["name"]) for i in record["items"]))


if __name__ == "__main__":
    unittest.main()
