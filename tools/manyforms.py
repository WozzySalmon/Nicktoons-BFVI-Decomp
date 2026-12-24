#!/usr/bin/env python3
"""Compile many spellings of one small function at once and rank them.

Use from a throwaway script (keep that one outside the repo):

    import sys; sys.path.insert(0, "tools")
    from manyforms import rank
    rank("fn_7F16E24C", {"name": "TFLOAT f = x * y; return f;", ...},
         sig="TFLOAT {f}(TFLOAT a_fScale)", includes=["toshi/TVector2.h"],
         base="TVector2")

Each form is a function body. They become the methods of one struct derived
from BASE (or free functions without it), a few hundred per file, so thousands
compile in seconds, many times faster than fncmp's --sweep. SIG has {f} where
the method's name goes; PRELUDE is code put before the struct (helpers).

The score is the number of words that differ from the original's, position by
position, with relocated fields (addresses, small data, calls) left out: 0 means "looks the same", so check it with fncmp in the real
file. Second number: instruction-count difference.
"""
import difflib
import os
import re
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import fncmp

ROOT = fncmp.ROOT
MASK = {"addr16_ha": 0xFFFF, "addr16_h": 0xFFFF, "addr16_l": 0xFFFF, "sda21": 0x1FFFFF, "rel24": 0x03FFFFFC,
        "rel14": 0xFFFC}


def _target(func):
    out = []
    for item in fncmp.target_words(func):
        word, kind = item[0], item[1]
        out.append(word & ~MASK.get(kind, 0) & 0xFFFFFFFF)
    return out


def _words(obj):
    """{index: [masked words]} of the functions zz<index> in an object."""
    od = str(ROOT / "build/binutils/powerpc-eabi-objdump")
    text = subprocess.run([od, "-dr", str(obj)], capture_output=True, text=True).stdout
    out, cur = {}, None
    for line in text.split("\n"):
        if m := re.match(r"^[0-9a-f]+ <(\S+)>:", line):
            n = re.match(r"zz(\d+)(?:__|$)", m[1])
            cur = out.setdefault(int(n[1]), []) if n else None
        elif cur is not None and (m := re.match(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){4})\s*(.*)", line)):
            cur.append(int(m[2].replace(" ", ""), 16))
            at = int(m[1], 16)
        elif cur and (m := re.search(r"R_PPC_REL(24|14)\s+\.(?:vm)?text(?:\+0x([0-9a-f]+))?$", line)):
            # A branch inside the object's own code: the original has its distance.
            mask = 0x03FFFFFC if m[1] == "24" else 0xFFFC
            cur[-1] = cur[-1] & ~mask | (int(m[2] or "0", 16) - at) & mask
        elif cur and (m := re.search(r"R_PPC_(\w+)", line)):
            kind = m[1].lower()
            kind = {"emb_sda21": "sda21"}.get(kind, kind)
            cur[-1] &= ~MASK.get(kind, 0xFFFF)
    return out


def distance(words, want):
    """Words that differ; with another count, those left without a partner when the two are lined up."""
    if len(words) == len(want):
        return sum(a != b for a, b in zip(words, want))
    near = lambda x: [w >> 16 if w >> 26 in (16, 18) else w for w in x]  # branch offsets shift
    m = difflib.SequenceMatcher(None, near(words), near(want), autojunk=False)
    return max(len(words), len(want)) - sum(b.size for b in m.get_matching_blocks())


def scores(func, forms, sig, includes=(), base=None, prelude="", jobs=10, chunk=200, flags=()):
    """[(differing words, count gap, name)] sorted; forms that don't compile are left out."""
    want = _target(func)
    items = list(forms.items())
    cc = ROOT / "build/compilers/ProDG" / fncmp.prodg_cc.game_version()
    env = dict(os.environ, SN_NGC_PATH=str(cc))
    head = "#include <new>\n" + "".join(f'#include "{i}"\n' for i in includes) + prelude + "\n"

    def build(tmp, part, tag):
        decl = [sig.format(f=f"zz{i}") for i, _ in part]
        src = head
        if base:
            # The constructor is only declared: the base may need arguments.
            src += f"struct ZZ : public {base} {{\nZZ();\n" + "".join(d + ";\n" for d in decl) + "};\n"
        for d, (_, (_, body)) in zip(decl, part):
            if base:
                d = re.sub(r"\bzz(\d+)\(", r"ZZ::zz\1(", d)
            src += f"{d}\n{{ {body} }}\n"
        cpp, obj = Path(tmp) / f"{tag}.cpp", Path(tmp) / f"{tag}.o"
        cpp.write_text(src)
        r = subprocess.run([str(ROOT / "build/tools/wibo"), str(cc / "ngccc.exe"), "-O2", "-ffast-math", "-fno-weak",
                            *flags, f"-I{ROOT}/include", f"-I{ROOT}/build/GU6E78/include", "-c", str(cpp), "-o", str(obj)],
                           env=env, capture_output=True, text=True, cwd=tmp)
        if obj.exists():
            return _words(obj)
        if len(part) == 1:
            scores.error = (r.stdout + r.stderr)[-400:]
            return {}
        half = len(part) // 2  # find the ones that don't compile
        return {**build(tmp, part[:half], tag + "a"), **build(tmp, part[half:], tag + "b")}

    scores.error = ""
    res = []
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="manyforms.") as tmp, ThreadPoolExecutor(jobs) as pool:
        # The code all forms share must compile, or every form would be tried alone.
        build(tmp, [(0, ("", "throw_away: goto throw_away;"))], "first")
        if not (Path(tmp) / "first.o").exists():
            raise SystemExit("manyforms: SIG, BASE, INCLUDES or PRELUDE doesn't compile:\n" + scores.error)
        numbered = list(enumerate(items))
        parts = [numbered[k:k + chunk] for k in range(0, len(numbered), chunk)]
        for got in pool.map(lambda p: build(tmp, p[1], f"m{p[0]}_"), enumerate(parts)):
            for i, words in got.items():
                diff = distance(words, want)
                res.append((diff, abs(len(words) - len(want)), items[i][0]))
    return sorted(res)


def rank(func, forms, sig, top=12, **kw):
    res = scores(func, forms, sig, **kw)
    print(f"{func}: {len(res)} of {len(forms)} forms compiled")
    for diff, gap, name in res[:top]:
        print(f"  {diff:3d} (count {gap:+d})  {name}: {' '.join(forms[name].split())[:150]}")
    if len(res) < len(forms) and scores.error:
        print("  last error:", scores.error.strip().split("\n")[-1][:200])
    return res
