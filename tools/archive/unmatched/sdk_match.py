#!/usr/bin/env python3
"""Find the names of Nintendo's library functions with Dolphin's signature database.

Usage: tools/sdk_match.py [--all] [--db PATH]

Dolphin's Data/Sys/totaldb.dsy has the names of about 10,500 GameCube functions
with their size and a checksum of their code (the opcodes, without what changes
between games). This works out the same checksum for each function of main.dol and
prints those that still have an address as a name and are in the database, as
FN=NAME lines for tools/rename_lib.py. Names that several functions of main.dol get are
left out: short functions look alike (--all lists them with a # in front).

The database has mistakes for short functions of other games, so look at the
neighbours: the library's files are in one piece (OS, EXI, SI, MTX, DVD, VI, PAD,
AI, AR, DSP, CARD, GX, VM).
"""
import argparse
import collections
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOL = re.compile(r"(\S+) = \.(?:text|init):0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)")


def checksum(words):
    """HashSignatureDB::ComputeCodeChecksum of Dolphin."""
    total = 0
    for w in words:
        op, op2, op3 = w >> 26, 0, 0
        if op == 4:
            op2 = w & 0x3F
            if op2 in (0, 8, 16, 21, 22):
                op3 = w & 0x7C0
        elif op in (7, 8, 10, 11, 12, 13, 14, 15) or 32 <= op < 56:
            op2 = w & 0x03FF0000
        elif op in (19, 31, 63):
            op2 = w & 0x7FF
        elif op == 59:
            op2 = w & 0x3F
            if op2 < 16:
                op3 = w & 0x7C0
        total = ((total << 17) & 0xFFFE0000) | ((total >> 15) & 0x1FFFF)
        total ^= (w & 0xFC000000) | op2 | op3
    return total


def database(path):
    data = Path(path).read_bytes()
    count = struct.unpack_from("<I", data)[0]
    out = {}
    for i in range(count):
        total, size, name = struct.unpack_from("<II128s", data, 4 + i * 136)
        out[total] = size, name.split(b"\0")[0].decode("latin1").split("\t")[0].split(" ")[0]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--db", default="/root/tools/dolphin-src/Data/Sys/totaldb.dsy")
    a = ap.parse_args()
    known = database(a.db)
    dol = (ROOT / "orig/GU6E78/main_vm.dol").read_bytes()
    head = struct.unpack_from(">54I", dol)
    parts = list(zip(head[0:18], head[18:36], head[36:54]))
    hits = []
    for line in (ROOT / "config/GU6E78/symbols.txt").read_text().splitlines():
        if not (m := SYMBOL.match(line)):
            continue
        address, size = int(m[2], 16), int(m[3], 16)
        start = next(o + address - b for o, b, n in parts if b <= address < b + n)
        found = known.get(checksum(struct.unpack_from(f">{size // 4}I", dol, start)))
        if found and found[0] == size:
            hits.append((m[1], found[1]))
    count = collections.Counter(name for _, name in hits)
    for symbol, name in hits:
        if symbol.startswith("fn_"):
            good = count[name] == 1 and re.fullmatch(r"\w+", name)
            if good or a.all:
                print(f"{'' if good else '# '}{symbol}={name}")


if __name__ == "__main__":
    main()
