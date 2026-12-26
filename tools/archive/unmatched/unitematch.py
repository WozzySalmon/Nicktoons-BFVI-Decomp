#!/usr/bin/env python3
"""Find this game's unwritten functions that Nicktoons Unite! already has source for.

Usage: tools/unitematch.py [UNIT...] [--min 0.7] [--minsize 32] [--all] [--summary]

Compares the shape of the original code (instructions without registers,
addresses or branch targets; member offsets are only a second key) of every
function here that doesn't match yet with every function of Unite, and prints
the best one: similarity (0-1), Unite's unit, function name and whether
Unite's own source matches. --summary gives one line per unit with the bytes
that have a counterpart. --all looks at matched functions too. Reads
build/*/asm and report.json of both repos (run `ninja` in both first).
"""
import argparse
import collections
import difflib
import json
import multiprocessing
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent
UNITE = Path("/root/projects/Nicktoons_Unite_Decomp")
FN = re.compile(r"^\.fn (.+?), (?:global|local|weak)")
INSN = re.compile(r"^/\* \S+ \S+  .*? \*/\t(\S+)(?: (.*))?$")


def functions(asm):
    """{unit: [(name, loose, strict)]} of every asm file under ASM."""
    out = {}
    for path in sorted(asm.rglob("*.s")):
        unit = str(path.relative_to(asm))[:-2]
        if unit.startswith("auto_") or "lib/" in unit or "sdk" in unit.lower():
            continue
        funcs, name = [], None
        for line in path.open():
            m = FN.match(line)
            if m:
                name, loose, strict = m[1].strip('"'), [], []
                continue
            if name is None:
                continue
            if line.startswith(".endfn"):
                funcs.append((name, tuple(loose), tuple(strict)))
                name = None
                continue
            m = INSN.match(line)
            if not m:
                continue
            op, args = m[1], m[2] or ""
            args = re.sub(r"\br\d+\b", "r", re.sub(r"\bf\d+\b", "f", args))
            args = re.sub(r"\bcr\d\b, ", "", args)
            args = re.sub(r"\.L_\w+", "L", args)
            if op == "bl":
                args = "F"
            elif "@" in args or "lbl_" in args:
                args = re.sub(r'[^\s,(]+@\w+|"[^"]*"', "S", args)
            loose.append(op)
            strict.append(f"{op} {args}")
        if funcs:
            out[unit] = funcs
    return out


def report(path):
    done = {}
    for unit in json.load(path.open())["units"]:
        for fn in unit.get("functions", []):
            done[fn["name"]] = fn.get("fuzzy_match_percent", 0)
    return done


def grams(seq, n=4):
    if len(seq) < n:
        return {seq}
    return {seq[i:i + n] for i in range(len(seq) - n + 1)}


THEIRS = []
INDEX = {}


def best(job):
    unit, name, loose, strict = job
    votes = collections.Counter()
    mine = grams(loose)
    for g in mine:
        hits = INDEX.get(g, ())
        if len(hits) < 3000:
            for i in hits:
                votes[i] += 1
    cands = sorted(votes, key=lambda i: -votes[i] / (len(mine) + THEIRS[i][4] - votes[i]))[:12]
    top = (0, None)
    for i in cands:
        t = THEIRS[i]
        a = difflib.SequenceMatcher(None, loose, t[2], False).ratio()
        b = difflib.SequenceMatcher(None, strict, t[3], False).ratio()
        top = max(top, (0.5 * a + 0.5 * b, i))
    return unit, name, len(loose) * 4, top


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--min", type=float, default=0.7)
    ap.add_argument("--minsize", type=int, default=32)
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--summary", action="store_true")
    args = ap.parse_args()

    done = report(HERE / "build/GU6E78/report.json")
    udone = report(UNITE / "build/GNOE78/report.json")
    for unit, funcs in functions(UNITE / "build/GNOE78/asm").items():
        for name, loose, strict in funcs:
            if len(loose) * 4 >= args.minsize:
                THEIRS.append((unit, name, loose, strict, len(grams(loose))))
    for i, t in enumerate(THEIRS):
        for g in grams(t[2]):
            INDEX.setdefault(g, []).append(i)
    jobs = []
    for unit, funcs in functions(HERE / "build/GU6E78/asm").items():
        if args.units and not any(u.split("/")[-1] == unit.split("/")[-1] for u in args.units):
            continue
        for name, loose, strict in funcs:
            if len(loose) * 4 >= args.minsize and (args.all or done.get(name, 0) < 100):
                jobs.append((unit, name, loose, strict))
    with multiprocessing.Pool() as pool:
        results = pool.map(best, jobs, chunksize=8)

    if args.summary:
        units = collections.defaultdict(lambda: [0, 0, collections.Counter()])
        for unit, _name, size, (ratio, i) in results:
            units[unit][1] += size
            if i is not None and ratio >= args.min:
                units[unit][0] += size
                units[unit][2][THEIRS[i][0]] += size
        for unit, (hit, total, src) in sorted(units.items(), key=lambda x: -x[1][0]):
            print(f"{unit:24} {hit:6} / {total:6}  " + ", ".join(f"{u} {n}" for u, n in src.most_common(3)))
        print("total", sum(u[0] for u in units.values()), "/", sum(u[1] for u in units.values()))
        return
    for unit, name, size, (ratio, i) in results:
        if i is None or ratio < args.min:
            if args.units:
                print(f"{unit} {name} {size:5}  -")
            continue
        t = THEIRS[i]
        print(f"{unit} {name} {size:5}  {ratio:.2f} {t[0]} {t[1]} {len(t[2]) * 4} {udone.get(t[1], 0):.0f}%")


if __name__ == "__main__":
    main()
