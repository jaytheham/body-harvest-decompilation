"""The naming tools read version branches through tools/progress.py without its tree-sitter parser."""

import unittest
from unittest import mock

from tools import progress
from tools.naming_coverage import versions

SOURCE = (
    "s16 a;\n#ifdef NON_MATCHING\ns32 b;\n#else\n/* linked elsewhere */\n#endif\n"
    "#ifdef NON_MATCHING\nvoid f(void) { }\n#else\n#pragma GLOBAL_ASM(\"asm/f.s\")\n#endif\n"
    "#ifdef VERSION_EU\nvoid g(void) { }\n#else\nvoid h(void) { }\n#endif\n"
)


def no_parser():
    raise AssertionError("the tree-sitter parser was used")


class StdlibOnlyTests(unittest.TestCase):
    def test_version_branches_never_parse(self):
        with mock.patch.object(progress, "get_c_parser", no_parser):
            for version in ("us", "eu"):
                text = versions.version_branches(SOURCE, version)
                self.assertEqual(len(text.split("\n")), len(SOURCE.split("\n")), version)

    def test_ntsc_definitions_never_parse(self):
        with mock.patch.object(progress, "get_c_parser", no_parser):
            self.assertIn("void h(void)", progress.ntsc_definitions(SOURCE))


if __name__ == "__main__":
    unittest.main()
