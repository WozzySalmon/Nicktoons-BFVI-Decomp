#!/usr/bin/env python3
"""Find out what an almost matching function is missing, and where.

Usage: tools/probe.py UNIT FUNC [--kinds K,K] [--from FILE] [-j N] [--top N] [--save DIR]
       (UNIT like toshi/TBufferedReader, FUNC the name in symbols.txt)

Each probe puts one small thing at every spot of the function, compiles all of
them and lists the ones that get closer. Most are a DIAGNOSIS, not code to keep:
they say what kind of thing the original has at that spot, and the real source is
still to be found. A few seconds per kind.

Kinds:
  hoist   a local of an inner block declared at the function's top, with `= 0`
          and without, alone, in pairs and all together. This one is real code
          (TUnk7F192BF0::Seek: a value copied once more before its uses).
  flag    a variable set to 0, 1, -1, 0.0f or 1.0f at one spot and to something
          else at a later one, and never read. A hit means: here is a variable
          with that value that is used again further down. Look for a literal
          that is a local in the original (TUnk7F090298::FindGround's flags
          argument), or a flag only an assert read (the entity system's bFound).
  use     a use of a literal, local, parameter or member that leaves no code: the
          value is still wanted at that spot.
  object  an object with an empty destructor, an empty loop, an inline that does
          nothing: something that ends a block or takes a stack slot there.

A hit that only repairs the instruction count can be a coincidence: look at the
diff (--save keeps the best files; tools/fncmp.py FILE FUNC FUNC).
"""
import argparse
import itertools
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import mutate

DECL = re.compile(r"(?P<pre>^[ \t]*|\bfor \()(?P<t>(?:const )?[A-Za-z_][\w:]*(?:<[^;=]*?>)?(?:::\w+)?(?: const)?) "
                  r"(?P<s>\**)(?P<n>\w+) = (?P<e>[^;{]*);", re.M)
VALUES = [("TINT", "0", "1"), ("TINT", "1", "0"), ("TINT", "-1", "0"), ("TFLOAT", "0.0f", "1.0f"),
          ("TFLOAT", "1.0f", "0.0f")]
OBJECTS = {
    "loop": " do {} while (0);",
    "break": " for (;;) break;",
    "dtor": " { ProbeEmpty oProbe; }",
    "dtor4": " { ProbeWord oProbe(0); }",
    "inline": " ProbeReturn(1);",
}
PRELUDE = """struct ProbeEmpty { ~ProbeEmpty() {} };
struct ProbeWord { TINT m; ProbeWord(TINT a) : m(a) {} ~ProbeWord() {} };
inline void ProbeReturn(TINT a) { if (a) return; }
template <class T> inline void ProbeUse(T) {}
"""


def spots(body):
    """Offsets right after each `;`, `{` and `}` outside parentheses."""
    out, depth = [], 0
    for i, c in enumerate(mutate.blank(body)):
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0 and c in ";{}":
            out.append(i + 1)
    return out[:-1] if out and out[-1] >= len(body) - 2 else out


def line(body, i):
    return body[:i].count("\n")


def hoist(body):
    ds = [m for m in DECL.finditer(body) if m["t"].split()[0] not in ("return", "else", "delete", "typedef", "static")]
    by = {}
    for m in ds:
        by.setdefault((m["t"], m["s"], m["n"]), []).append(m)
    groups = [(m,) for m in ds] + [tuple(v) for v in by.values() if len(v) > 1]
    groups += [tuple(a) + tuple(b) for a, b in itertools.combinations(by.values(), 2)] + [tuple(ds)]
    seen = set()
    for g in groups:
        key = tuple(sorted(m.start() for m in g))
        if not g or key in seen:
            continue
        seen.add(key)
        for init in (True, False):
            text, top, names = body, [], {}
            for m in sorted(g, key=lambda m: -m.start()):
                kind = (m["t"], m["s"])
                if names.setdefault(m["n"], kind) != kind:
                    break
                zero = "TNULL" if m["s"] else {"TFLOAT": "0.0f", "TBOOL": "TFALSE"}.get(m["t"], "0")
                d = f"    {m['t']} {m['s']}{m['n']}{' = ' + zero if init else ''};\n"
                if d not in top:
                    top.append(d)
                text = text[:m.start()] + f"{m['pre']}{m['n']} = {m['e']};" + text[m.end():]
            else:
                i = text.index("{\n") + 2
                name = "+".join(f"{m['n']}@{line(body, m.start())}" for m in g[:4])
                yield f"hoist {name}{' = 0' if init else ''}", text[:i] + "".join(reversed(top)) + text[i:]


def flag(body):
    sp, code = spots(body), mutate.blank(body)
    top = [i for i in sp if code[:i].count("{") - code[:i].count("}") == 1]
    ends = sorted({top[len(top) * n // 6] for n in range(6)} | {top[-1]}) if top else []
    for ty, v0, v1 in VALUES:
        if ty == "TFLOAT" and "TFLOAT" not in body and not re.search(r"\d\.\d*f", body):
            continue
        for i in sp:
            for k in ends:
                if k > i:
                    yield (f"flag {v0} at line {line(body, i)}, changed at {line(body, k)}",
                           "{ " + ty + " probe;" + body[1:i] + f" probe = {v0};" + body[i:k] + f" probe = {v1};" + body[k:])


def use(body):
    code = mutate.blank(body)
    values = set(re.findall(r"(?<![\w.])(\d+\.\d+f|\d+)(?![\w.])", body)) | {"0", "1", "this"}
    values |= set(re.findall(r"\b(?:a_|m_)\w+", code))
    values |= {v for v in re.findall(r"\w+\s+[*&]?([a-z]\w*)\s*(?:=|;|\()", code) if v not in ("return", "else", "if")}
    for v in sorted(values):
        for i in spots(body):
            yield f"use {v} at line {line(body, i)}", body[:i] + f" ProbeUse({v});" + body[i:]


def obj(body):
    for i in spots(body):
        for k, t in OBJECTS.items():
            yield f"object {k} at line {line(body, i)}", body[:i] + t + body[i:]


KINDS = {"hoist": hoist, "flag": flag, "use": use, "object": obj}


def score(unit, func, texts, jobs):
    """[(score, index)] of the texts that compile; score = differing + 30 per instruction too many or too few."""
    out = []
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="probe.") as tmp:
        files = []
        for n, t in enumerate(texts):
            f = f"{tmp}/p{n}.cpp"
            Path(f).write_text(t)
            files.append(f)
        for k in range(0, len(files), 200):
            r = subprocess.run([sys.executable, str(ROOT / "tools/fncmp.py"), f"src/{unit}.cpp", func, func, "--sweep",
                                *files[k:k + 200], "-q", "-j", str(jobs)], cwd=ROOT, capture_output=True, text=True)
            for m in re.finditer(r"\bp(\d+)\.cpp\s+(\S+)\s+(\d+) vs (\d+) insns, (\d+) differ", r.stdout):
                out.append((int(m[5]) + 30 * abs(int(m[3]) - int(m[4])), int(m[1])))
    return sorted(out)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("unit")
    p.add_argument("func")
    p.add_argument("--kinds", default="hoist,flag,object")
    p.add_argument("--from", dest="file", help="another version of the unit's .cpp to start from")
    p.add_argument("-j", type=int, default=12)
    p.add_argument("--top", type=int, default=8)
    p.add_argument("--save", help="directory for the best version of each kind")
    a = p.parse_args()
    source = (ROOT / f"src/{a.unit}.cpp").read_text()
    start = mutate.find_start(a.unit, a.func)
    if start is None:
        sys.exit(f"can't find {a.func} in src/{a.unit}.cpp")
    if a.file:
        first = source[start:source.index("\n", start)]
        source = Path(a.file).read_text()
        start = source.index(first)
    b = source.index("{", start)
    e = source.index("\n}\n", start) + 2
    base = score(a.unit, a.func, [source], a.j)
    if not base:
        sys.exit("the starting version doesn't compile")
    base = base[0][0]
    print(f"{a.func}: starts at {base} (differing instructions, 30 more for each one too many or too few)")
    for kind in a.kinds.split(","):
        names, texts = [], []
        for name, body in KINDS[kind](source[b:e]):
            names.append(name)
            texts.append(source[:start] + PRELUDE + source[start:b] + body + source[e:])
        got = score(a.unit, a.func, texts, a.j)
        better = [x for x in got if x[0] < base]
        print(f"{kind}: {len(got)} of {len(texts)} compiled, {len(better)} closer")
        for s, n in better[:a.top]:
            print(f"  {s:4}  {names[n]}")
        if a.save and better:
            os.makedirs(a.save, exist_ok=True)
            (Path(a.save) / f"{kind}.cpp").write_text(texts[better[0][1]])


if __name__ == "__main__":
    main()
