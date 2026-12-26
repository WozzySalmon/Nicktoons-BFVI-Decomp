#!/usr/bin/env python3
"""Replace a unit's own strings and floats, declared as extern labels, with literals.

Usage: tools/inline_literals.py [--apply] [UNIT ...]     (UNIT like game/AFoo; run ninja first)

For finishing a unit, not for bulk use. A draft that says
`extern const TCHAR lbl_8004D1D0[];` for a string its own .rodata range holds
counts in objdiff, but the unit can't link: its object has no such string.
This looks up the value in the original file and writes it where the label was
used ("text", TS16_LITERAL("...") for TWCHAR, 0.5f for a TFLOAT or for element
0 of a TFLOAT array), and removes the declaration (also one that nothing uses).
Labels used any other way (tables, structs, an array indexed by a variable)
are listed as `left` and need a real definition.

The changed functions stop counting until the unit's whole .rodata is in the
original's order (tools/secdiff.py), so run it when the unit is about to link.

With --apply each changed unit is checked with `tools/fncmp.py --all -q`: when
a function that was VERIFIED no longer is, or the unit doesn't compile, its
source is restored. Without UNITs it lists every unit; --apply needs UNITs.
"""
import argparse
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config/GU6E78"
DECL = re.compile(r"^extern[ \t]+(?:const[ \t]+)?(TCHAR|char|TWCHAR|TFLOAT|float)[ \t]+(\w+)[ \t]*(\[\d*\])?"
                  r"(?:[ \t]*__asm__\(\"(lbl_[0-9A-F]{8})\"\))?[ \t]*;[ \t]*(?://.*)?\n", re.M)


def load_dol():
    d = (ROOT / "orig/GU6E78/main_vm.dol").read_bytes()
    words = struct.unpack(">54I", d[:216])
    segs = [(words[18 + i], words[36 + i], words[i]) for i in range(18) if words[36 + i]]

    def read(addr, size):
        for start, length, off in segs:
            if start <= addr < start + length:
                return d[off + addr - start:off + min(addr - start + size, length)]
        return b""
    return read


def rodata_ranges():
    out, unit = {}, None
    for line in (CONFIG / "splits.txt").read_text().splitlines():
        m = re.match(r"(\S+)\.cpp:$", line)
        if m:
            unit = m.group(1)
        m = re.match(r"\s+\.rodata\s+start:0x(\w+) end:0x(\w+)", line)
        if m and unit:
            out[unit] = (int(m.group(1), 16), int(m.group(2), 16))
    return out


def float_literal(raw):
    value = struct.unpack(">f", raw)[0]
    if value != value or value in (float("inf"), float("-inf")):
        return None
    for digits in range(1, 10):
        text = f"{value:.{digits}g}"
        if struct.pack(">f", float(text)) == raw:
            break
    if "e" in text and 1e-5 <= abs(value) < 1e9:
        text = f"{float(text):f}".rstrip("0")
        text += "0" if text.endswith(".") else ""
    if "e" not in text and "." not in text:
        text += ".0"
    if struct.pack(">f", float(text)) != raw:
        return None
    return text + "f"


ESCAPES = {10: "\\n", 13: "\\r", 9: "\\t", 34: '\\"', 92: "\\\\"}


def string_literal(read, addr, end):
    raw = read(addr, end - addr)
    n = raw.find(b"\0")
    if n < 0 or any(c not in ESCAPES and not 32 <= c < 127 for c in raw[:n]):
        return None
    return '"' + "".join(ESCAPES.get(c) or chr(c) for c in raw[:n]) + '"'


def wide_literal(read, addr, end):
    raw, out = read(addr, end - addr), []
    for i in range(0, len(raw) - 1, 2):
        if raw[i:i + 2] == b"\0\0":
            return 'TS16_LITERAL("' + "".join(out) + '\\000")'
        if raw[i] or (raw[i + 1] not in ESCAPES and not 32 <= raw[i + 1] < 127):
            return None
        out.append("\\000" + (ESCAPES.get(raw[i + 1]) or chr(raw[i + 1])))
    return None


def rewrite(source, bounds, read):
    """(new source, [replaced], [left])"""
    done, left = [], []
    for m in list(DECL.finditer(source)):
        ctype, name, array, label = m.groups()
        label = label or name
        if not re.fullmatch(r"lbl_[0-9A-F]{8}", label):
            continue
        addr = int(label[4:], 16)
        if not bounds[0] <= addr < bounds[1]:
            continue
        body = source.replace(m.group(0), "", 1)
        uses = list(re.finditer(rf"\b{name}\b(\s*\[\s*0\s*\]|\s*\[)?", body))
        if not uses:
            source = body
            done.append(f"{label} unused")
            continue
        if ctype in ("TFLOAT", "float"):
            text = float_literal(read(addr, 4))
            ok = all(u.group(1) and u.group(1).strip().endswith("]") for u in uses) if array else \
                all(not u.group(1) and body[:u.start()].rstrip()[-1:] != "&" for u in uses)
        else:
            text = (wide_literal if ctype == "TWCHAR" else string_literal)(read, addr, bounds[1])
            ok = all(not u.group(1) for u in uses)
        if text is None or not ok:
            left.append(f"{label} ({ctype}{array or ''})")
            continue
        source = re.sub(rf"\b{name}\b(\s*\[\s*0\s*\])?", lambda _: text, body)
        done.append(f"{label} = {text}")
    return source, done, left


def verified(unit):
    r = subprocess.run([sys.executable, "tools/fncmp.py", f"src/{unit}.cpp", "--all", "-q"],
                       cwd=ROOT, capture_output=True, text=True)
    if "summary" not in r.stdout:
        return None
    return set(re.findall(r"^  (\S+)\s+(?:VERIFIED|UNVERIFIED)\b", r.stdout, re.M))


def process(unit, bounds, read, apply):
    path = ROOT / f"src/{unit}.cpp"
    old = path.read_text()
    new, done, left = rewrite(old, bounds, read)
    if not done:
        return unit, None, done, left
    if not apply:
        return unit, "would replace", done, left
    before = verified(unit)
    path.write_text(new)
    after = verified(unit)
    if after is None or before is None or before - after:
        path.write_text(old)
        lost = "it doesn't compile" if after is None else "lost " + ", ".join(sorted((before or set()) - after)[:4])
        return unit, f"restored ({lost})", done, left
    return unit, "replaced", done, left


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    if a.apply and not a.units:
        ap.error("--apply needs the units to finish (see above)")
    read, ranges = load_dol(), rodata_ranges()
    units = a.units or sorted(u for u in ranges if (ROOT / f"src/{u}.cpp").exists())
    with ThreadPoolExecutor(max_workers=8) as pool:
        for unit, state, done, left in pool.map(lambda u: process(u, ranges[u], read, a.apply),
                                                [u for u in units if u in ranges]):
            if state:
                print(f"{unit}: {state} {len(done)}: " + "; ".join(done)[:200])
            if left:
                print(f"{unit}: left {', '.join(left)}")


if __name__ == "__main__":
    main()
