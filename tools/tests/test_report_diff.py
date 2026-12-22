"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from report_diff import compare


def report(a, b=(100, {"x": 100.0})):
    return {"main_vm/game/A": (a[0], 999, a[1]), "main_vm/game/B": (b[0], 999, b[1])}


class CompareTests(unittest.TestCase):
    before = report((200, {"f": 100.0, "g": 50.0}))

    def test_a_lost_function_is_worse_even_with_a_net_gain(self):
        after = report((700, {"f": 99.0, "g": 100.0}))
        self.assertEqual(compare(self.before, after)[0], 1)

    def test_moved_ok_accepts_a_net_gain_in_that_unit_only(self):
        after = report((700, {"f": 99.0, "g": 100.0}))
        self.assertEqual(compare(self.before, after, "game/A")[0], 0)
        self.assertEqual(compare(self.before, after, "game/B")[0], 1)

    def test_moved_ok_still_rejects_a_net_loss(self):
        self.assertEqual(compare(self.before, report((150, {"f": 99.0, "g": 100.0})), "game/A")[0], 1)

    def test_a_rename_alone_is_not_worse(self):
        self.assertEqual(compare(self.before, report((200, {"h": 100.0, "g": 50.0})))[0], 0)


if __name__ == "__main__":
    unittest.main()
