#!/usr/bin/env python3
"""Score many versions of a whole source file by one function, lined up.

Use from a throwaway script (keep that one outside the repo):

    import sys; sys.path.insert(0, "tools")
    from alignscore import score, diff
    text = open("src/game/UNIT.cpp").read()
    score("game/UNIT", "Mangled__3Foo", {"name": text.replace(a, b), ...})
    diff("game/UNIT", "Mangled__3Foo", text)

    tools/alignscore.py UNIT FUNC [FILE.cpp ...]     # score files, or the source

fncmp --sweep compares instruction by instruction, so one missing instruction
early on makes everything after it differ. Here each result is (instructions
without a partner when both are lined up, differences position by position,
count gap, name), sorted, so a version that is right but for one place comes
first. (0, 0, 0) means "looks the same": check it with fncmp in the real file.
FUNC may be COMPILED=NAME when the source gives it another name than
symbols.txt. noreg=True leaves the registers out of the first number (and of
diff): use it while the instructions themselves are still wrong. About 100
versions a second.
"""
import difflib
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import fncmp
import manyforms

ROOT = fncmp.ROOT
OBJDUMP = str(ROOT / "build/binutils/powerpc-eabi-objdump")


def words(obj, symbol):
    """([masked words], [disassembly]) of a function in an object."""
    text = subprocess.run([OBJDUMP, "-dr", str(obj)], capture_output=True, text=True).stdout
    out, asm, on, at = [], [], False, 0
    for line in text.split("\n"):
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            on = m[1] == symbol
        elif not on:
            continue
        elif m := re.match(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(.*)", line):
            at = int(m[1], 16)
            out.append(int(m[2].replace(" ", ""), 16))
            asm.append(re.sub(r"\s+", " ", m[3]))
        elif out and (m := re.search(r"R_PPC_REL(24|14)\s+\.(?:vm)?text(?:\+0x([0-9a-f]+))?$", line)):
            mask = 0x03FFFFFC if m[1] == "24" else 0xFFFC
            out[-1] = out[-1] & ~mask | (int(m[2] or "0", 16) - at) & mask
        elif out and (m := re.search(r"R_PPC_(\w+)\s+(\S+)", line)):
            kind = m[1].lower()
            out[-1] &= ~manyforms.MASK.get({"emb_sda21": "sda21"}.get(kind, kind), 0xFFFF)
            asm[-1] += "  " + m[2][:44]
    return out, asm


def _calls(ws):  # the offset of a call inside the file means nothing here
    return [0x48000001 if w >> 26 == 18 and w & 1 else w for w in ws]


def _near(ws):  # branch offsets shift with every instruction added
    return [w >> 16 if w >> 26 in (16, 18) else w for w in _calls(ws)]


def _shape(ws):
    """The words without their register fields."""
    out = []
    for w in _calls(ws):
        op = w >> 26
        out.append(w >> 16 if op in (16, 18) else (op, w & 0x7FF) if op == 31 else (op, w & 0x3F) if op in (59, 63) else (op, w & 0xFFFF))
    return out


def distance(ours, want, noreg=False):
    ours, want = _calls(ours), _calls(want)
    if noreg:
        a, b = _shape(ours), _shape(want)
        m = difflib.SequenceMatcher(None, a, b, autojunk=False)
        return (max(len(a), len(b)) - sum(x.size for x in m.get_matching_blocks()), sum(x != y for x, y in zip(ours, want)) + abs(len(a) - len(b)))
    m = difflib.SequenceMatcher(None, _near(ours), _near(want), autojunk=False)
    alone = max(len(ours), len(want)) - sum(b.size for b in m.get_matching_blocks())
    return alone, sum(a != b for a, b in zip(ours, want)) + abs(len(ours) - len(want))


def _split(func):
    return func.split("=", 1) if "=" in func else (func, func)


def _compile(unit, symbol, text, tmp, n):
    cpp, obj = Path(tmp) / f"v{n}.cpp", Path(tmp) / f"v{n}.o"
    cpp.write_text(text, errors="surrogateescape")
    ok, log = fncmp.compile_src(str(cpp), fncmp.prodg_cc.game_version(), [], str(obj), symbol=symbol,
                                unit_override=unit + ".cpp", allow_fail=True)
    if not ok or not obj.exists():
        return None, str(log)[-300:]
    got = words(obj, symbol)
    obj.unlink()
    cpp.unlink()
    return got, ""


def score(unit, func, forms, show=10, jobs=22, noreg=False):
    symbol, name = _split(func)
    want = manyforms._target(name)
    tmp, res, bad, err = tempfile.mkdtemp(dir="/dev/shm", prefix="alignscore."), [], 0, ""
    try:
        with ThreadPoolExecutor(jobs) as pool:
            todo = enumerate(forms.values())
            for key, (got, log) in zip(forms, pool.map(lambda x: _compile(unit, symbol, x[1], tmp, x[0]), todo)):
                if got and got[0]:
                    res.append((*distance(got[0], want, noreg), len(got[0]) - len(want), key))
                else:
                    bad, err = bad + 1, f"{key}: {log}"
    finally:
        shutil.rmtree(tmp)
    res.sort(key=lambda r: r[:3])
    for r in res[:show]:
        print(" ", r)
    if bad:
        print(f"  {bad} didn't compile, last: {err}")
    return res


def diff(unit, func, text, context=2, limit=300, noreg=False):
    symbol, name = _split(func)
    want = manyforms._target(name)
    tmp = tempfile.mkdtemp(dir="/dev/shm", prefix="alignscore.")
    got, log = _compile(unit, symbol, text, tmp, 0)
    shutil.rmtree(tmp)
    if not got:
        return print(log)
    theirs = fncmp.target_words(name)
    label = [str(x[-1]) if isinstance(x[-1], str) else "" for x in theirs]
    asm = _original(name, len(want))
    n = 0
    key = _shape if noreg else _near
    m = difflib.SequenceMatcher(None, key(got[0]), key(want), autojunk=False)
    for op, i, j, k, l in m.get_opcodes():
        if op == "equal":
            continue
        print(f"-- {op}: ours {i}-{j}, original {k}-{l}")
        a, b = got[1][max(0, i - context):j + context], (asm or label)[max(0, k - context):l + context]
        for z in range(max(len(a), len(b))):
            print(f"   {a[z] if z < len(a) else '':<62.62} {b[z] if z < len(b) else ''}")
            n += 1
            if n > limit:
                return


def _original(name, count):
    """The function's lines in dtk's assembly, without labels and directives."""
    r = subprocess.run(["grep", "-rlE", rf"^\.fn {re.escape(name)},", str(ROOT / "build/GU6E78/asm")],
                       capture_output=True, text=True)
    for f in r.stdout.split():
        out, on = [], False
        for line in Path(f).read_text(errors="replace").split("\n"):
            if line.startswith(f".fn {name},"):
                on = True
            elif on and line.startswith(".endfn"):
                break
            elif on and line.startswith("/*"):
                out.append(re.sub(r"\s+", " ", line.split("*/", 1)[1]).strip())
        if len(out) == count:
            return out
    return []


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    unit, func, files = sys.argv[1], sys.argv[2], sys.argv[3:]
    src = ROOT / f"src/{unit}.cpp"
    score(unit, func, {f: Path(f).read_text(errors="surrogateescape") for f in files} or {"source": src.read_text()})
    if not files:
        diff(unit, func, src.read_text())


if __name__ == "__main__":
    main()
