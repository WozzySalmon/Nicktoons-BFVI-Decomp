"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import unstub
from nulib import STUB_ANCHOR

STUBS = "# comment\ngame/A.cpp\ngame/B.cpp\n"
DIFF = "--- a/src/game/{0}.cpp\n+++ b/src/game/{0}.cpp\n@@ -1 +1 @@\n{1}\n"


class UnstubTests(unittest.TestCase):
    def test_moves_a_unit_from_the_list_to_configure(self):
        configure, stubs = unstub.move("head\n" + STUB_ANCHOR + "tail\n", STUBS, ["game/A"])
        self.assertEqual(stubs, "# comment\ngame/B.cpp\n")
        self.assertEqual(configure, 'head\n            Object(NonMatching, "game/A.cpp"),\n' + STUB_ANCHOR + "tail\n")

    def test_replaces_only_the_stub_comment(self):
        stub = ("// Stub written by tools/gen_class_stubs.py: only the registration of\n"
                "// class AFoo: the TClass object, GetClass, the functions\n"
                "// the TClass is built from (a non-empty initialise function stays\n"
                "// the original's code). The class layout is a placeholder of the\n"
                "// right size, not the real one. The rest of the unit is still the\n"
                "// original's code.\n#include <new>\n")
        out = unstub.fix_header(stub)
        self.assertTrue(out.startswith("// Registers class AFoo.\n"))
        self.assertTrue(out.endswith("size.\n#include <new>\n"))
        self.assertEqual(unstub.fix_header(out), out)

    def test_new_code_in_a_listed_unit_is_found(self):
        self.assertEqual(unstub.edited(DIFF.format("A", "+void F() {}"), STUBS), ["game/A"])

    def test_includes_comments_and_other_units_are_not(self):
        for name, line in [("A", '+#include "x.h"'), ("A", "+// note"), ("A", "+"), ("A", "-void F() {}"), ("C", "+void F() {}")]:
            self.assertEqual(unstub.edited(DIFF.format(name, line), STUBS), [], (name, line))


if __name__ == "__main__":
    unittest.main()
