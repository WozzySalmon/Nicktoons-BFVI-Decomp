"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import dataranges
from nulib import split_labels


class SplitLabelTests(unittest.TestCase):
    LINE = "lbl_80050000 = .rodata:0x80050000; // type:object size:0x20 data:string\n"

    def test_cuts_a_label_at_each_address_inside_it(self):
        out = split_labels(self.LINE, {0x80050008, 0x80050010})
        self.assertEqual(out, "lbl_80050000 = .rodata:0x80050000; // type:object size:0x8 data:string\n"
                              "lbl_80050008 = .rodata:0x80050008; // type:object size:0x8\n"
                              "lbl_80050010 = .rodata:0x80050010; // type:object size:0x10\n")

    def test_leaves_a_label_that_starts_or_ends_there(self):
        self.assertEqual(split_labels(self.LINE, {0x80050000, 0x80050020}), self.LINE)


class RangeTests(unittest.TestCase):
    def test_borrowed_and_shared_blocks_are_dropped(self):
        units = [(f"game/{n}.cpp", {}) for n in "ABCD"]
        read = {"game/A": {1}, "game/B": {0, 2, 9}, "game/C": {2, 3}, "game/D": {5}}
        dataranges.keep_own_blocks(units, read)
        # B keeps 2 (0 and 9 lie outside A..D); C has a block of its own, so it gives up the shared 2
        self.assertEqual(read, {"game/A": {1}, "game/B": {2}, "game/C": {3}, "game/D": {5}})

    def test_a_stray_range_loses_to_the_ones_in_order(self):
        units = [(f"game/{n}.cpp", {}) for n in "ABC"]
        new = {"game/A": {".bss": (90, 99)}, "game/B": {".bss": (10, 20)}, "game/C": {".bss": (20, 30)}}
        notes = []
        dataranges.drop_conflicts(units, new, notes)
        self.assertEqual(new, {"game/A": {}, "game/B": {".bss": (10, 20)}, "game/C": {".bss": (20, 30)}})
        self.assertEqual(len(notes), 1)

    def test_an_existing_range_always_stays(self):
        units = [("game/A.cpp", {".bss": (15, 40)}), ("game/B.cpp", {}), ("game/C.cpp", {})]
        new = {"game/B": {".bss": (10, 20)}, "game/C": {".bss": (20, 30)}}
        dataranges.drop_conflicts(units, new, [])
        self.assertEqual(new, {"game/B": {}, "game/C": {}})


if __name__ == "__main__":
    unittest.main()
