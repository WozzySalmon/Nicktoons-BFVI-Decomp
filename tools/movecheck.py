#!/usr/bin/env python3
"""Find addresses that would break the game if its code or data grew.

  tools/movecheck.py          after a matching `ninja`; exit code 1 if something stays behind

It links the game again with every section moved by its own distance, then compares that with the
normal game: each address, each distance from r13 and each jump must have moved as far as the thing
it points at. What didn't is a plain number that should be a symbol: name it in the source, or add
it to add_relocations in config.yml when it is in the code that is still the original's bytes.

A matching build can't show this, and booting a changed game may not either: characters without
light were the only sign of the SDK's 178 (2026-12-26).
"""
import bisect
import re
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/GU6E78"
TOOLS = ROOT / "build/compilers/ProDG/3.9.3"
# More than 64 KB each, so that both halves of an address change; the small-data sections have to
# stay within 32 KB of r13.
MOVES = {"vmtext": 0x21040, "ctors": 0x10020, "dtors": 0x10040, "init": 0x20100, "text": 0x11240, "rodata": 0x12480,
         "data": 0x13900, "bss": 0x15200, "sdata": 0x60, "sbss": 0xA0, "sdata2": 0xC0}
# Not addresses: a bit of the machine state register in __start, and a word in a table of
# random-looking numbers. And InitVM and LoadVMCode: the start of the virtual memory stays.
KNOWN = {0x8000321C, 0x8007DE90, 0x80041BB4, 0x80041BF8}


def moved_script(text):
    for name, by in MOVES.items():
        m = re.search(r"\t\." + name + r" : \{ (.*?)\}", text)
        if name in ("ctors", "dtors"):  # their start has a symbol
            new = f"\t. = . + {by:#x};\n{m[0]}"
        elif name == "init":  # the console starts there
            new = f"\t.{name} : {{ {m[1]}. = . + {by:#x}; }}"
        else:
            new = f"\t.{name} : {{ . = . + {by:#x}; {m[1]}}}"
        text = text[:m.start()] + new + text[m.end():]
    return text


def sections(path):
    b = path.read_bytes()
    table = struct.unpack(">I", b[32:36])[0]
    count, names = struct.unpack(">HH", b[48:52])
    heads = [struct.unpack(">10I", b[table + 40 * i:table + 40 * i + 40]) for i in range(count)]
    out = {}
    for h in heads:
        at = heads[names][4] + h[0]
        if h[1] in (1, 8) and h[3]:
            data = b[h[4]:h[4] + h[5]] if h[1] == 1 else b""
            out[b[at:b.index(b"\0", at)].decode()] = (h[3], h[5], data, bool(h[2] & 4))
    return out


def signed(x, bits=16):
    return x - (1 << bits) if x >> (bits - 1) & 1 else x


class Check:
    def __init__(self, old, new):
        self.old, self.new, self.found = old, new, []
        # How far each section's contents went. __start's code stays.
        self.by = {n: 0 if n == ".init" else new[n][0] + new[n][1] - old[n][1] - old[n][0] for n in old}
        r13 = old[".sdata"][0] + 0x8000
        self.bases = {13: r13, 2: r13 + 0x10000}
        # The borders that no section has: the end of the code in virtual memory, r13, r2, and the
        # stack and the free memory after the last section.
        end = sum(old[".sdata2"][:2]) + 31 & ~31
        self.borders = {sum(old[".dtors"][:2]) + 31 & ~31: ".dtors", r13: ".sdata", r13 + 0x10000: ".sdata",
                        end: ".sdata2", end + 0x10000: ".sdata2", end + 0x10020: ".sdata2"}
        self.names = []
        for line in (ROOT / "config/GU6E78/symbols.txt").open():
            m = re.match(r"(\S+) = \.?\w+:0x([0-9A-F]+)", line)
            if m:
                self.names.append((int(m[2], 16), m[1]))
        self.names.sort()

    def move_of(self, address):
        for end in (0, 1):  # a border belongs to the section that starts there
            for name, (start, size, _, _) in self.old.items():
                if start <= address < start + size + end and address != start - 1:
                    if not end or address == start + size:
                        return self.by[name]
        return self.by.get(self.borders.get(address))

    def name(self, address):
        i = bisect.bisect_right(self.names, (address, "~")) - 1
        return f"{self.names[i][1]}+{address - self.names[i][0]:#x}" if i >= 0 else hex(address)

    def report(self, kind, at, target):
        if at not in KNOWN:
            self.found.append((kind, at, target))

    def run(self):
        for name, (start, size, data, is_code) in self.old.items():
            if not data:
                continue
            skip = 0 if name == ".init" else self.new[name][1] - size
            count = len(data) // 4
            old = struct.unpack(f">{count}I", data[:count * 4])
            new = struct.unpack(f">{count}I", self.new[name][2][skip:skip + count * 4])
            (self.code if is_code else self.data)(start, self.by[name], old, new)
        return self.found

    def data(self, start, _, old, new):
        for i, (a, b) in enumerate(zip(old, new)):
            if a == b and a % 4 == 0 and self.move_of(a):
                self.report("data", start + 4 * i, a)

    def code(self, start, by, old, new):
        high = {}
        for i, (a, b) in enumerate(zip(old, new)):
            at, op = start + 4 * i, a >> 26
            rd, ra, low = a >> 21 & 31, a >> 16 & 31, a & 0xFFFF
            if op in (16, 18) and not a & 2:  # a jump
                bits, mask = (26, 0x3FFFFFC) if op == 18 else (16, 0xFFFC)
                target = at + signed(a & mask, bits)
                move = self.move_of(target)
                if move is not None and at + by + signed(b & mask, bits) != target + move:
                    self.report("jump", at, target)
                continue
            if ra in self.bases and (op == 14 or 32 <= op <= 55):
                if a == b:
                    self.report("r13", at, self.bases[ra] + signed(low))
                continue
            if op == 15 and ra == 0:  # lis
                high[rd] = (low << 16, i, a == b)
                continue
            source, target = (rd, ra) if op == 24 else (ra, rd)  # ori has them the other way round
            if (op in (14, 24) or 32 <= op <= 55) and source in high and i - high[source][1] < 60:
                address = high[source][0] + (low if op == 24 else signed(low))
                if high[source][2] and a == b and self.move_of(address):
                    self.report("code", at, address)
            if op in (14, 24) or op < 36 or op in (40, 42):
                high.pop(target, None)


def main():
    normal = BUILD / "main_vm.elf"
    if not normal.is_file():
        sys.exit("Run ninja first")
    with tempfile.TemporaryDirectory(dir=BUILD) as tmp:
        script, moved = Path(tmp) / "moved.ld", Path(tmp) / "moved.elf"
        script.write_text(moved_script((BUILD / "main_vm.elf.ld").read_text()))
        r = subprocess.run(["env", f"SN_NGC_PATH={TOOLS}", f"TMP={tmp}", f"TEMP={tmp}", f"TMPDIR={tmp}", "build/tools/wibo",
                            str(TOOLS.relative_to(ROOT) / "ngcld.exe"), "-T", str(script), "-o", str(moved)],
                           cwd=ROOT, capture_output=True, text=True)
        if not moved.is_file():
            sys.exit("The moved game doesn't link:\n" + "\n".join((r.stdout + r.stderr).splitlines()[-5:]))
        check = Check(sections(normal), sections(moved))
        found = check.run()
    kinds = defaultdict(int)
    for kind, at, target in found:
        kinds[kind] += 1
        if kinds[kind] <= 20:
            print(f"{kind}: {at:08X} {check.name(at)} -> {target:08X} {check.name(target)}")
    print(f"{len(found)} addresses stay behind" + (f" ({', '.join(f'{k} {n}' for k, n in kinds.items())})" if found else ""))
    sys.exit(bool(found))


if __name__ == "__main__":
    main()
