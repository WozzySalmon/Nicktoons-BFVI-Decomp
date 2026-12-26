"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
from pathlib import Path
import re
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import autoorder

SRC = '''class A {
    void One() __asm__("fn_7F000010");
};

A::A()
    : m_i(0)
{
}

// about Two
void A::Two() {}

void A::One()
{
    Two();
}
'''


class AutoOrderTests(unittest.TestCase):
    def test_definitions_take_their_comments_along(self):
        self.assertEqual([SRC[s:e].splitlines()[0] for s, e in autoorder.definitions(SRC)],
                         ["A::A()", "// about Two", "void A::One()"])

    def test_patterns(self):
        for symbol, line in [("__1A", "A::A()"), ("_._1A", "A::~A()"), ("Two__C1Ai", "int A::Two(int) const"),
                             ("fn_7F000010", "void A::One()")]:
            self.assertTrue(re.search(autoorder.pattern(symbol, SRC), line), symbol)

    def test_sorts_by_address_and_inlines_what_follows_the_static_initialiser(self):
        ctor, two, one = autoorder.definitions(SRC)
        out = autoorder.reorder(SRC, [(30, *ctor), (99, *two), (10, *one)], 50)
        self.assertLess(out.index("void A::One()\n{"), out.index("A::A()"))
        self.assertIn("// about Two\ninline void A::Two() {}", out)


if __name__ == "__main__":
    unittest.main()
