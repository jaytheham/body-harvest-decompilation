"""Unit tests for tools/naming_coverage/functions.py: inline C fixtures plus one run on the real repo."""

import tempfile
import unittest
from pathlib import Path

from tools.naming_coverage.functions import collect

REPO_ROOT = Path(__file__).resolve().parents[3]

CORE_FIXTURE = """#include "ultra64.h"
// US func_80001000_1000 (src: EXE, high)
void ParseMissionFile(s32 arg0) {
    const char *text = "} { func_80002000_2000(";
    /* func_80003000_3000(void) { */
}
void func_80004000_4000(void);
s32 func_80005000_5000(void) { return 0; }
static void func_80005100_stub(void) {}
// US func_80006000_6000 (src: GUESS, medium)
void DrawHud(void)
{
}
#ifdef VERSION_EU
// US func_80007000_7000 (src: GUESS, high)
// EU func_80007100_7100
void EuOnly(void) {
}
#else
void UsOnly(void) {
}
#endif
struct Foo {
    int a;
};
s32 PlayerJump_Handler_80008000_8000(void) {
    return 1;
}
// EU func_80009000_9000
"""

LIBULTRA_FIXTURE = """void osAiFoo(void) {
}
"""


def _write(root: Path, rel: str, text: str) -> None:
    """Write `text` to `root/rel`, creating parent directories."""
    target = root / rel
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(text, encoding="utf-8")


class FunctionFixtureTest(unittest.TestCase):
    """Counts and tags on a small synthetic source tree."""

    @classmethod
    def setUpClass(cls) -> None:
        cls._tmp = tempfile.TemporaryDirectory()
        root = Path(cls._tmp.name)
        _write(root, "src/core/a.c", CORE_FIXTURE)
        _write(root, "src/libultra/ai.c", LIBULTRA_FIXTURE)
        cls.result = collect(root)
        cls.items = {item["name"]: item for item in cls.result["items"]}

    @classmethod
    def tearDownClass(cls) -> None:
        cls._tmp.cleanup()

    def test_totals(self) -> None:
        self.assertEqual(self.result["total"], 7)
        self.assertEqual(self.result["named"], 5)
        self.assertEqual(self.result["unnamed"], 2)

    def test_by_source_and_tier_over_named_only(self) -> None:
        self.assertEqual(self.result["by_source"], {"EXE": 1, "TRACE": 0, "GUESS": 1, "untagged": 3})
        self.assertEqual(self.result["by_tier"], {"high": 1, "medium": 1, "low": 0, "none": 3})

    def test_groups_and_libultra_exclusion(self) -> None:
        self.assertEqual(self.result["groups"]["core"], {"total": 6, "named": 4, "unnamed": 2, "segment_address": 0})
        self.assertEqual(self.result["groups"]["libultra"],
                         {"total": 1, "named": 1, "unnamed": 0, "segment_address": 0})
        self.assertEqual(self.result["excluding_libultra"],
                         {"total": 6, "named": 4, "unnamed": 2, "segment_address": 0})

    def test_marker_tag_and_old_name(self) -> None:
        parse = self.items["ParseMissionFile"]
        self.assertTrue(parse["named"])
        self.assertEqual((parse["src"], parse["tier"], parse["old"]), ("EXE", "high", "func_80001000_1000"))
        self.assertEqual(parse["file"], "src/core/a.c")
        self.assertEqual(parse["line"], 3)
        hud = self.items["DrawHud"]
        self.assertEqual((hud["src"], hud["tier"], hud["old"]), ("GUESS", "medium", "func_80006000_6000"))
        self.assertEqual(hud["line"], 11)

    def test_untagged_named_has_no_src_or_tier(self) -> None:
        usonly = self.items["UsOnly"]
        self.assertTrue(usonly["named"])
        self.assertIsNone(usonly["src"])
        self.assertIsNone(usonly["tier"])
        self.assertIsNone(usonly["old"])

    def test_placeholders_and_non_definitions(self) -> None:
        self.assertFalse(self.items["func_80005000_5000"]["named"])
        self.assertIsNone(self.items["func_80005000_5000"]["old"])
        self.assertFalse(self.items["func_80005100_stub"]["named"])
        self.assertNotIn("func_80004000_4000", self.items)
        self.assertNotIn("func_80002000_2000", self.items)
        self.assertNotIn("func_80003000_3000", self.items)
        self.assertNotIn("EuOnly", self.items)
        self.assertNotIn("Foo", self.items)

    def test_eu_marker_lines_and_auto_trace(self) -> None:
        self.assertEqual(self.result["eu_marker_lines"], 2)
        self.assertEqual(self.result["auto_trace_names"], 1)
        self.assertTrue(self.items["PlayerJump_Handler_80008000_8000"]["named"])

    def test_libultra_item_is_its_own_group(self) -> None:
        ai = self.items["osAiFoo"]
        self.assertEqual(ai["group"], "libultra")
        self.assertEqual(ai["file"], "src/libultra/ai.c")


EU_FIXTURE = """// US func_80001000_1000 (src: GUESS, high)
// EU func_80001040_1040
void SharedNamed(void) {
}
// US func_80002000_2000 (src: EXE, medium)
void NoEuLine(void) {
}
#ifdef VERSION_EU
// US func_80003000_3000 (src: TRACE, low)
// EU func_80003100_3100
s32 PalOnlyBody(void) {
    return 1;
}
#else
s32 PalOnlyBody(void) {
    return 0;
}
#endif
#if defined(VERSION_US)
void UsOnlyBody(void) {
}
#endif
#ifdef NON_MATCHING
void NonMatchingBody(void) {
}
#else
#pragma GLOBAL_ASM("asm/nonmatchings/core/eu/NonMatchingBody.s")
#endif
// EU func_80004000_4000
void func_80004000_4000(void) {
}
"""


class FunctionEuFixtureTest(unittest.TestCase):
    """The EU view on a synthetic tree: PAL source set, EU branches and `// EU` markers."""

    @classmethod
    def setUpClass(cls) -> None:
        cls._tmp = tempfile.TemporaryDirectory()
        root = Path(cls._tmp.name)
        _write(root, "shared_overlay_files.txt", "# shared files\noverlay_level/greece/shared.c\n")
        _write(root, "src/core/eu.c", EU_FIXTURE)
        _write(root, "src/overlay_level/greece/shared.c", "void GreeceShared(void) {\n}\n")
        _write(root, "src/overlay_level/greece/usonly.c", "void GreeceUsOnly(void) {\n}\n")
        _write(root, "src/libultra/ai.c", LIBULTRA_FIXTURE)
        cls.us = collect(root)
        cls.eu = collect(root, "eu")
        cls.us_items = {item["name"]: item for item in cls.us["items"]}
        cls.eu_items = {item["name"]: item for item in cls.eu["items"]}

    @classmethod
    def tearDownClass(cls) -> None:
        cls._tmp.cleanup()

    def test_eu_reads_the_pal_source_set(self) -> None:
        self.assertIn("GreeceShared", self.eu_items)
        self.assertNotIn("GreeceUsOnly", self.eu_items)
        self.assertIn("osAiFoo", self.eu_items)  # PAL compiles all of src/libultra
        self.assertIn("GreeceUsOnly", self.us_items)
        self.assertIn("osAiFoo", self.us_items)

    def test_eu_totals(self) -> None:
        self.assertEqual(self.eu["total"], 7)
        self.assertEqual(self.eu["named"], 6)
        self.assertEqual(self.eu["unnamed"], 1)

    def test_pal_only_body_is_eu_not_us(self) -> None:
        pal = self.eu_items["PalOnlyBody"]
        self.assertEqual(pal["line"], 11)
        self.assertEqual((pal["old"], pal["src"], pal["tier"]), ("func_80003100_3100", "TRACE", "low"))
        self.assertEqual(self.us_items["PalOnlyBody"]["line"], 15)
        self.assertIsNone(self.us_items["PalOnlyBody"]["src"])
        self.assertNotIn("UsOnlyBody", self.eu_items)
        self.assertIn("UsOnlyBody", self.us_items)

    def test_eu_marker_gives_old_and_us_line_gives_tag(self) -> None:
        shared = self.eu_items["SharedNamed"]
        self.assertEqual((shared["old"], shared["src"], shared["tier"]), ("func_80001040_1040", "GUESS", "high"))
        self.assertEqual(self.us_items["SharedNamed"]["old"], "func_80001000_1000")

    def test_missing_eu_line_falls_back_to_us_marker(self) -> None:
        item = self.eu_items["NoEuLine"]
        self.assertEqual((item["old"], item["src"], item["tier"]), ("func_80002000_2000", "EXE", "medium"))

    def test_non_matching_body_and_placeholder(self) -> None:
        self.assertIn("NonMatchingBody", self.eu_items)
        self.assertNotIn("GLOBAL_ASM", self.eu_items)
        self.assertFalse(self.eu_items["func_80004000_4000"]["named"])
        self.assertIsNone(self.eu_items["func_80004000_4000"]["old"])

    def test_same_keys_in_both_views(self) -> None:
        self.assertEqual(set(self.us), set(self.eu))

    def test_unknown_version_is_rejected(self) -> None:
        with self.assertRaises(ValueError):
            collect(Path(self._tmp.name), "jp")


class FunctionRealRepoTest(unittest.TestCase):
    """Smoke run on the real repository checkout."""

    def test_real_repo_eu_totals_are_positive(self) -> None:
        if not (REPO_ROOT / "shared_overlay_files.txt").is_file():
            self.skipTest("no shared_overlay_files.txt at repo root")
        result = collect(REPO_ROOT, "eu")
        self.assertGreater(result["total"], 0)
        self.assertGreater(result["named"], 0)
        self.assertEqual(result["total"], result["named"] + result["unnamed"])
        self.assertEqual(sum(result["by_source"].values()), result["named"])

    def test_real_repo_totals_are_positive(self) -> None:
        if not (REPO_ROOT / "src").is_dir():
            self.skipTest("no src directory at repo root")
        result = collect(REPO_ROOT)
        self.assertGreater(result["total"], 0)
        self.assertGreater(result["named"], 0)
        self.assertGreater(result["unnamed"], 0)
        self.assertEqual(result["total"], result["named"] + result["unnamed"])
        self.assertEqual(sum(result["by_source"].values()), result["named"])
        self.assertEqual(sum(result["by_tier"].values()), result["named"])


if __name__ == "__main__":
    unittest.main()
