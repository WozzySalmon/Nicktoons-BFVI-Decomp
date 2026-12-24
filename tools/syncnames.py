#!/usr/bin/env python3
"""Give functions the names their compiled objects have, after a build.

Usage: tools/syncnames.py [--apply]     (after ninja)

Lines up each unit's functions in symbols.txt with those of its compiled
object, in order, and lists the ones the object calls something else: a name
the source has and the symbol list doesn't, or one with other arguments
(`Unk7F042DC0__12TUnk7F043D8Ci -> PlayMovie__12TUnk7F043D8Ci`). objdiff and the
linker can miss these: a linked unit is right either way. --apply renames them
in symbols.txt, the attempts log and the source's __asm__ labels; then run
ninja, tools/check_link.py and tools/report_diff.py.

A function whose declaration still has an __asm__("fn_...") label compiles to
that label, so it isn't listed: tools/unlabel.py is for those. A line with `?`
has no function of the same size at that place (a changed or missing one).
"""
import difflib
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/GU6E78"
SYMBOLS = ROOT / "config/GU6E78/symbols.txt"
ATTEMPTS = ROOT / "config/GU6E78/attempts.tsv"
ADDRESS = re.compile(r"^(fn_|Unk|Func)[0-9A-F]{8}")
GENERATED = ("_GLOBAL_", "__static_")  # their names follow from the unit's first symbol


def compiled(source):
    """[(name, size)] of the functions of a unit's object, in order."""
    obj = BUILD / (source[:-len(".cpp")] + ".o")
    if not obj.exists():
        return []
    table = subprocess.run([str(ROOT / "build/binutils/powerpc-eabi-objdump"), "-t", str(obj)], capture_output=True,
                           text=True, check=True).stdout
    rows = re.findall(r"^([0-9a-f]{8}) .*? F \.vmtext\s+([0-9a-f]+)\s+(\S+)$", table, re.M)
    return [(name, int(size, 16)) for _, size, name in sorted(rows, key=lambda r: int(r[0], 16))]


def pairs(ours, theirs):
    """(old, new or None) for the functions of `ours` that the object lacks."""
    ours = [x for x in ours if not x[0].startswith(GENERATED)]
    theirs = [x for x in theirs if not x[0].startswith(GENERATED)]
    have, want = {n for n, _ in ours}, {n for n, _ in theirs}
    match = difflib.SequenceMatcher(None, [n for n, _ in ours], [n for n, _ in theirs], autojunk=False)
    for tag, i1, i2, j1, j2 in match.get_opcodes():
        if tag == "equal":
            continue
        for name, size in ours[i1:i2]:
            if name in want:
                continue
            new = [n for n, s in theirs[j1:j2] if n not in have and s == size and not ADDRESS.match(n)]
            yield name, new[0] if len(new) == 1 else None


def main():
    apply = "--apply" in sys.argv[1:]
    if set(sys.argv[1:]) - {"--apply"}:
        sys.exit(__doc__)
    at = {m[1]: (int(m[2], 16), int(m[3], 16)) for m in re.finditer(
        r"^(\S+) = \.vmtext:0x([0-9A-F]{8}); // type:function size:0x([0-9A-F]+)", SYMBOLS.read_text(), re.M)}
    units = []
    for unit in json.loads((BUILD / "report.json").read_text())["units"]:
        source = (unit.get("metadata") or {}).get("source_path")
        names = sorted((f["name"] for f in unit.get("functions", []) if f["name"] in at), key=lambda n: at[n][0])
        if source and names:
            units.append((source, [(n, at[n][1]) for n in names]))
    with ThreadPoolExecutor(8) as pool:
        objects = list(pool.map(compiled, (s for s, _ in units)))
    found = {}
    for (source, ours), theirs in zip(units, objects):
        for old, new in pairs(ours, theirs) if theirs else ():
            print(f"{old} -> {new}  {source}" if new else f"? {old}  {source}")
            if new:
                found[old] = new
    print(f"{len(found)} names differ")
    if not apply or not found:
        return
    for old, new in list(found.items()):
        r = subprocess.run([sys.executable, str(ROOT / "tools/rename.py"), old, new], capture_output=True, text=True)
        if r.returncode:
            print(f"  not renamed: {old}: {r.stderr.strip()}")
            del found[old]
    label = re.compile(r'(__asm__\(")([^"]+)("\))')
    for path in [p for d in ("src", "include") for p in (ROOT / d).rglob("*") if p.suffix in (".cpp", ".h")]:
        text = path.read_text(errors="surrogateescape")
        new = label.sub(lambda m: m[1] + found.get(m[2], m[2]) + m[3], text)
        if new != text:
            path.write_text(new, errors="surrogateescape")
    text = ATTEMPTS.read_text(errors="surrogateescape")
    new = re.sub(r"^[^\t\n]+", lambda m: found.get(m[0], m[0]), text, flags=re.M)
    if new != text:
        ATTEMPTS.write_text(new, errors="surrogateescape")


if __name__ == "__main__":
    main()
