#!/usr/bin/env python3
"""Rename functions of the libraries: fn_8003E718 -> GXSetZMode, in the source and in symbols.txt.

Usage: tools/rename_lib.py [--apply] LIST...

LIST has lines FN=NAME (# starts a comment). FN is replaced wherever it stands in src/ and
include/ (as a name and in __asm__ labels), in symbols.txt and in config.yml.
`~FN=NAME` is for a name that is only ours: the source uses it, but the symbol keeps its address
and the declarations get the label for it.

For Nintendo's library, FMOD, Bink and the C library only; game functions have
tools/rename_method.py. Where names come from: docs/toshi_engine.md, "Library
functions". Then run ninja, tools/check_link.py and tools/report_diff.py.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config/GU6E78"


def main():
    args = [a for a in sys.argv[1:] if a != "--apply"]
    if not args:
        sys.exit(__doc__)
    names, ours = {}, {}
    for path in args:
        for line in Path(path).read_text().splitlines():
            if m := re.match(r"(~?)(fn_[0-9A-F]{8})=(\w+)", line.strip()):
                (ours if m[1] else names)[m[2]] = m[3]
    symbols = (CONFIG / "symbols.txt").read_text()
    taken = {l.split(" = ")[0] for l in symbols.split("\n") if " = " in l}
    wanted = list(names.values())
    for fn, new in list(names.items()):
        why = ("no such symbol" if fn not in taken else "the name exists" if new in taken else
               "wanted twice" if wanted.count(new) > 1 else "")
        if why:
            print(f"left alone: {fn} {new}: {why}")
            del names[fn]
    changed = 0
    for d in ("src", "include"):
        for path in sorted((ROOT / d).rglob("*")):
            if path.suffix not in (".cpp", ".h"):
                continue
            old = text = path.read_text(errors="replace")
            text = re.sub(r"\bfn_[0-9A-F]{8}\b", lambda m: names.get(m[0], m[0]), text)
            for fn, new in ours.items():
                if fn in text:
                    # a declaration without a label gets one
                    text = re.sub(rf"^((?!return\b)(?:extern\s+)?(?:\"C\"\s+)?[A-Za-z_][\w \t*]*[ \t*]){fn}(\((?:(?!__asm__)[^;{{])*\))(\s*;)",
                                  rf'\1{new}\2 __asm__("{fn}")\3', text, flags=re.M)
                    text = re.sub(rf'(?<!"){fn}\b', new, text)
            if text != old:
                changed += 1
                if "--apply" in sys.argv:
                    path.write_text(text)
    print(f"{len(names)} library names, {len(ours)} of ours, {changed} source files")
    if "--apply" in sys.argv:
        for path in (CONFIG / "symbols.txt", CONFIG / "config.yml"):
            path.write_text(re.sub(r"\bfn_[0-9A-F]{8}\b", lambda m: names.get(m[0], m[0]), path.read_text()))


if __name__ == "__main__":
    main()
