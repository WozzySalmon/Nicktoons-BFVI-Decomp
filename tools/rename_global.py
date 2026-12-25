#!/usr/bin/env python3
"""Rename global variables: lbl_80135214 -> g_pMenuFont, in the source and in symbols.txt.

Usage: tools/rename_global.py [--apply] [--auto] [--file LIST] [OLD=NEW ...]

LIST has one OLD=NEW per line (# starts a comment). OLD is an address label. NEW is
a plain name, or CLASS::member when a class declares the variable. The tool

  - replaces OLD where the source uses it as a name;
  - takes the label off declarations, `T *x __asm__("lbl_80135214");`, whose own name
    makes the new symbol, and changes the label where a file calls it something else;
  - renames the symbol in config/GU6E78/symbols.txt (static members get the mangled
    name, _7AFooBar.ms_pSingleton), in names made from it (_GLOBAL_.I.lbl_...) and in config.yml.

--auto adds every labelled declaration that already has a proper name: a static
member, or a variable of a file. With two names for one label it takes none and
says so; list that one yourself.

Everything is tried in a copy in RAM first: all files that change are compiled, and a
file where CLASS::member isn't visible keeps a named `extern` instead. --apply writes
the result into the repo. Then run `python3 configure.py && ninja`,
tools/check_link.py and tools/report_diff.py: they show a wrong name's effect on
the code (GCSE sorts by symbol text) or a clash.
"""
import argparse
import collections
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import rename
import unlabel

LABELLED = re.compile(r'(\b\w+)((?:\s*\[[^\]]*\])*(?:\s*\)\s*\([^()]*\))?)\s*__asm__\("(lbl_[0-9A-F]{8})"\)')
ADDRESS = re.compile(r"^(lbl_\w+|\w*Unk[0-9A-F]{2,}\w*|\w*[0-9A-F]{8}\w*)$")


def sources(root):
    return sorted(p for d in ("src", "include") for p in (root / d).rglob("*") if p.suffix in (".cpp", ".h"))


def mangled(name):
    """AFoo::ms_p -> _4AFoo.ms_p, AFoo::Bar::ms_p -> _Q24AFoo3Bar.ms_p, g_x -> g_x."""
    *classes, member = name.split("::")
    if not classes:
        return member
    if m := re.fullmatch(r"(\w+)<(\w+)>", classes[0]):  # TSingleton<AFoo>::ms_p -> _t10TSingleton1Z4AFoo.ms_p
        return f"_t{len(m[1])}{m[1]}1Z{len(m[2])}{m[2]}.{member}"
    parts = "".join(f"{len(c)}{c}" for c in classes)
    return f"_{'Q%d' % len(classes) if len(classes) > 1 else ''}{parts}.{member}"


def labelled(root):
    """[(path, full name, label, start of the label, end)] of all labelled declarations."""
    out = []
    for path in sources(root):
        text = path.read_text(errors="replace")
        if '__asm__("lbl_' not in text:
            continue
        code = unlabel.blank(text)
        bodies = unlabel.scopes(code)
        for m in LABELLED.finditer(text):
            if code[m.start()] == " ":
                continue  # in a comment
            around = sorted(b for b in bodies if b[0] < m.start() < b[1])
            heads = [re.search(r"template\s*<[^{};]*$", code[:b[0]]) for b in around]
            template = any(heads)
            name = "::".join([b[2] for b in around] + [m[1]])
            if len(around) == 1 and heads[0] and (t := re.match(r"template\s*<>\s*class\s+(\w+<\w+>)", heads[0][0])):
                template, name = False, f"{t[1]}::{m[1]}"
            label = text.index("__asm__", m.end(2))
            begin = label - (len(text[:label]) - len(text[:label].rstrip()))
            out.append((path, None if template else name, m[3], begin, m.end()))
    return out


def compiles(tree, unit):
    code = ("import sys; sys.path.insert(0, 'tools'); import fncmp; "
            f"ok, log = fncmp.compile_src('src/{unit}', fncmp.prodg_cc.game_version(), [], "
            f"'{tree}/obj/{re.sub(r'[^A-Za-z0-9]', '_', unit)}.o', unit_override='{unit}', allow_fail=True); print('' if ok else log)")
    r = subprocess.run([sys.executable, "-c", code], cwd=tree, capture_output=True, text=True)
    return (r.stdout + r.stderr).strip()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", metavar="OLD=NEW")
    ap.add_argument("--file", type=Path)
    ap.add_argument("--auto", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("-j", type=int, default=20)
    a = ap.parse_args()

    want = {}
    lines = a.names + (a.file.read_text().splitlines() if a.file else [])
    for line in lines:
        line = line.split("#")[0].strip()
        if line:
            old, new = (s.strip() for s in line.split("="))
            want[old] = new
    decls = labelled(ROOT)
    if a.auto:
        names = collections.defaultdict(set)
        for path, name, label, _, _ in decls:
            if name is None or not ADDRESS.match(name.split("::")[-1]):
                names[label].add(name)
        for label, ns in sorted(names.items()):
            if label in want:
                continue
            members = {n for n in ns if n and "::" in n}
            pick = members if len(members) == 1 else ns
            if len(pick) == 1 and None not in pick:
                want[label] = pick.pop()
            else:
                print(f"left alone: {label} {sorted(map(str, ns))}")

    symbols = rename.SYMBOLS.read_text()
    taken = {l.split(" = ")[0] for l in symbols.split("\n") if " = " in l}
    target = collections.Counter(mangled(n) for n in want.values())
    for old in sorted(want):
        new = mangled(want[old])
        why = ("no such symbol" if old not in taken else "the name exists" if new in taken else
               "the name is wanted twice" if target[new] > 1 else "")
        if why:
            print(f"left alone: {old} -> {new}: {why}")
            del want[old]
    if not want:
        sys.exit("nothing to rename")

    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="rename_global.") as tmp:
        tree = Path(tmp) / "t"
        unlabel.copy_tree(str(tree))
        (tree / "obj").mkdir()
        edits = collections.defaultdict(list)
        alias = collections.defaultdict(dict)  # file -> {its own name: the new plain name}
        for path, name, label, begin, end in decls:
            if label not in want:
                continue
            rel, new = path.relative_to(ROOT), want[label]
            own = (name or "?").split("::")[-1]
            if name == new or (own == label and "::" not in new):
                edits[rel].append((begin, end, ""))
            elif name and "::" not in name and "::" not in new and own != label:
                edits[rel].append((begin, end, ""))
                alias[rel][own] = new
            else:
                edits[rel].append((begin, end, f' __asm__("{mangled(new)}")'))
        unlabel.edit(tree, edits)

        def replace(path, plain_only):
            text = path.read_text(errors="replace")
            before = text
            for own, new in alias.get(path.relative_to(tree), {}).items():
                text = re.sub(rf"(?<![\w:.>]){own}\b", new, text)
            for old in set(re.findall(r"\blbl_[0-9A-F]{8}\b", text)) & set(want):
                new = want[old]
                if "::" in new:
                    if plain_only:  # the class isn't visible here
                        short = "g_p" + re.sub(r"^[AT](?=[A-Z])", "", re.sub(r"^\w+<|>", "", new.split("::")[0]))
                        text = re.sub(rf"(extern[^;\n]*?)\b{old}\b\s*(?:__asm__\(\"[^\"]*\"\))?;", rf'\1{short} __asm__("{mangled(new)}");', text)
                        new = short
                    else:
                        text = re.sub(rf"^extern[^;\n]*\b{old}\b[^;\n]*;[^\n]*\n", "", text, flags=re.M)
                text = re.sub(rf"\b{old}\b", new, text)
            if text != before:
                path.write_text(text)
            return text != before

        originals = {p: p.read_text(errors="replace") for p in sources(tree)}
        for p in originals:
            replace(p, False)
        units = [str(p.relative_to(tree / "src")) for p in sources(tree) if p.suffix == ".cpp"]
        with ThreadPoolExecutor(a.j) as pool:
            bad = {u: log for u, log in zip(units, pool.map(lambda u: compiles(tree, u), units)) if log}
            for u in bad:
                (tree / "src" / u).write_text(originals[tree / "src" / u])
                replace(tree / "src" / u, True)
            still = {u: log for u, log in zip(bad, pool.map(lambda u: compiles(tree, u), bad)) if log}
        print(f"{len(want)} variables, {len(bad)} files keep a named extern, {len(still)} files don't compile")
        for u, log in list(still.items())[:12]:
            print(f"--- {u}\n{log[:700]}")
        if still or not a.apply:
            sys.exit(1 if still else 0)
        for p in sources(tree):
            dst = ROOT / p.relative_to(tree)
            if p.read_bytes() != dst.read_bytes():
                shutil.copyfile(p, dst)
    # config.yml names some symbols as the targets of relocations.
    for path in (rename.SYMBOLS, rename.SYMBOLS.with_name("config.yml")):
        path.write_text(re.sub(r"\blbl_[0-9A-F]{8}\b", lambda m: mangled(want[m[0]]) if m[0] in want else m[0], path.read_text()))
    print("written; now build")


if __name__ == "__main__":
    main()
