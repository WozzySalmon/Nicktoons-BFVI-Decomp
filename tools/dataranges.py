#!/usr/bin/env python3
"""Work out which data belongs to each unit, and write it to splits.txt.

Usage: tools/dataranges.py [UNIT ...] [--apply] [-v]   (UNIT like game/AFoo; run ninja first)

A unit's strings and constants only count as matching once splits.txt gives
the unit its data ranges, and it can't link before that. This finds them from
two kinds of evidence, and prints what it found (--apply writes it):

- Votes, for every data section. Where a compiled function has the same bytes
  as the original, each of its data references pairs up with the original's
  reference at the same instruction. The original's address minus the compiled
  object's offset is the address the object's section must start at. A variable
  or vtable the object defines under its symbols.txt name votes too. A range is
  only used when every vote of the section agrees.
- Blocks, for .rodata. Every source file that includes <new> starts its
  .rodata with "bad_alloc", and the files' blocks are in the same order as
  their code. A unit's range is the blocks its original code reads; a block no
  unit reads is left alone.

A range that overlaps another unit's, or breaks the order of the units, is
reported and never written. Labels crossing a range's ends are split there.
-v also prints the votes that disagree (usually a definition order that
differs from the original's).
"""
import argparse
import bisect
import re
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from link_unit import SECTIONS  # noqa: E402
from nulib import (CONFIG, ROOT, all_units_ranges, bad_alloc_blocks, function_index,  # noqa: E402
                   original_section, resolve_address, split_labels, symbols, RODATA_START)

DATA = (".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2")
CODE = ".vmtext"
# Right by the votes, but ngcld exits 99 without a message when both this and
# game/AShadowModel's .sbss are split out (each links fine alone).
SKIP = {("game/AGndMotorComponent", ".sbss")}


class Elf:
    """The sections, symbols and relocations of a 32-bit big-endian object."""

    def __init__(self, path):
        d = self.data = Path(path).read_bytes()
        shoff, = struct.unpack_from(">I", d, 0x20)
        num, strndx = struct.unpack_from(">HH", d, 0x30)
        heads = [struct.unpack_from(">10I", d, shoff + i * 40) for i in range(num)]
        name = lambda tab, off: d[tab + off:d.index(b"\0", tab + off)].decode()
        self.names = [name(heads[strndx][4], h[0]) for h in heads]
        self.size = {n: h[5] for n, h in zip(self.names, heads)}
        self.align = {n: h[8] for n, h in zip(self.names, heads)}
        self.body = {n: d[h[4]:h[4] + h[5]] for n, h in zip(self.names, heads) if h[1] != 8}
        self.syms, self.relocs = [], {}
        for h in heads:
            if h[1] == 2:  # SHT_SYMTAB
                strs = heads[h[6]][4]
                for o in range(h[4], h[4] + h[5], 16):
                    n, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", d, o)
                    sec = self.names[shndx] if 0 < shndx < num else None
                    self.syms.append((name(strs, n), sec, value, size, info & 15))
        for h in heads:
            if h[1] == 4:  # SHT_RELA
                self.relocs[self.names[h[7]]] = {
                    off: (self.syms[info >> 8], add) for off, info, add in
                    (struct.unpack_from(">IIi", d, o) for o in range(h[4], h[4] + h[5], 12))}


def masked(code, relocs, base):
    """`code` (at offset `base` of its section) without the parts a linker fills in:
    every branch's distance (the compiled object relocates branches that the
    original's object has as plain numbers) and every relocated word's low bits."""
    out = bytearray(code)
    moved = {(off & ~3) - base for off in relocs}
    for o in range(0, len(out) - 3, 4):
        word, = struct.unpack_from(">I", out, o)
        op = word >> 26
        keep = 0xFFFF0003 if op == 16 else 0xFC000003 if op == 18 else 0xFFE00000 if o in moved else None
        if keep:
            struct.pack_into(">I", out, o, word & keep)
    return bytes(out)


def votes(unit, start, fn_index, addr_of):
    """{section: Counter of section start addresses} from the unit's matching functions,
    and the compiled object."""
    mine = Elf(ROOT / "build/GU6E78/src" / f"{unit}.o")
    orig = Elf(ROOT / "build/GU6E78/obj" / f"{unit}.o")
    found = {}
    mine_rel, orig_rel = mine.relocs.get(CODE, {}), orig.relocs.get(CODE, {})
    orig_at = {off & ~3: r for off, r in orig_rel.items()}
    end = start + orig.size[CODE]
    funcs = sorted((v, n) for n, sec, v, _, kind in mine.syms if sec == CODE and kind == 2)
    for i, (off, name) in enumerate(funcs):
        size = (funcs[i + 1][0] if i + 1 < len(funcs) else mine.size[CODE]) - off
        addr = resolve_address(fn_index, (start, end), name)
        if addr is None or not start <= addr < end:
            continue
        o = addr - start
        a = masked(mine.body[CODE][off:off + size], mine_rel, off)
        if a != masked(orig.body[CODE][o:o + size], orig_rel, o):
            continue
        for r, ((_, sec, value, _, _), add) in mine_rel.items():
            other = orig_at.get((r & ~3) - off + o)
            if off <= r < off + size and sec in DATA and other:
                (oname, _, _, _, _), oadd = other
                if oname in addr_of:
                    found.setdefault(sec, Counter())[addr_of[oname] + oadd - value - add] += 1
    for name, sec, value, _, kind in mine.syms:
        if sec in DATA and kind in (0, 1) and name in addr_of:
            found.setdefault(sec, Counter())[addr_of[name] - value] += 1
    return found, mine


def blocks_read(unit, blocks, end):
    """Indexes of the .rodata blocks the unit's original code refers to."""
    asm = ROOT / "build/GU6E78/asm" / f"{unit}.s"
    code = re.split(r"(?m)^\.section \.(?:rodata|data|bss|sdata|sbss|sdata2)|^\.(?:rodata|data|bss)\b", asm.read_text())[0]
    addrs = {int(a, 16) for a in re.findall(r"\blbl_(8[0-9A-F]{7})\b", code)}
    return {bisect.bisect_right(blocks, a) - 1 for a in addrs if blocks[0] <= a < end}


def keep_own_blocks(units, read):
    """Drop the blocks a unit only borrows from: a constant another file owns.
    Units that read a single block are in order, so they fix where the blocks
    of the units between them can be."""
    order = [read[f[:-4]] for f, _ in units if f[:-4] in read]
    for i, ks in enumerate(order):
        if len(ks) > 1:
            lo = max((min(k) for k in order[:i] if len(k) == 1), default=-1)
            hi = min((min(k) for k in order[i + 1:] if len(k) == 1), default=1 << 30)
            ks.intersection_update(range(lo + 1, hi))
    readers = Counter(k for ks in order for k in ks)
    for ks in order:
        mine = {k for k in ks if readers[k] == 1}
        if mine:
            ks.intersection_update(mine)


def find(units, wanted, verbose=False):
    """{unit: {section: (start, end)}} of new ranges, and printable notes."""
    syms = symbols()
    addr_of = {n: a for n, _, a, _, _ in syms}
    fn_index = function_index((CONFIG / "symbols.txt").read_text())
    blocks = bad_alloc_blocks()
    ro_end = RODATA_START + len(original_section(RODATA_START)[1])
    edges = blocks + [ro_end]
    read = {n[:-4]: blocks_read(n[:-4], blocks, ro_end) for n, _ in units
            if n.startswith(("game/", "toshi/"))}
    keep_own_blocks(units, read)
    new, notes = {}, []
    for file, have in units:
        unit = file.rsplit(".", 1)[0]
        if unit not in read or (wanted and unit not in wanted) or CODE not in have:
            continue
        if not (ROOT / "build/GU6E78/src" / f"{unit}.o").exists():
            continue  # no source file yet
        got, obj = votes(unit, have[CODE][0], fn_index, addr_of)
        for sec in DATA:
            if sec in have or (unit, sec) in SKIP:
                continue
            size = obj.size.get(sec, 0)
            vote = got.get(sec, Counter())
            if len(vote) > 1:
                notes.append(f"{unit} {sec}: votes disagree"
                             + (": " + ", ".join(f"{a:#x} x{n}" for a, n in vote.most_common(6)) if verbose else ""))
            rng = None
            if sec == ".rodata":
                ks = read[unit]
                if ks:
                    rng = (blocks[min(ks)], edges[max(ks) + 1])
                elif len(vote) == 1 and next(iter(vote)) in blocks:
                    k = blocks.index(next(iter(vote)))
                    rng = (blocks[k], edges[k + 1])
            elif len(vote) == 1 and size:
                a = next(iter(vote))
                rng = (a, a + size)
                lo, hi = SECTIONS[sec]
                if not lo <= a < a + size <= hi or a % max(obj.align[sec], 1):
                    notes.append(f"{unit} {sec}: {a:#x} is in another section or not aligned; skipped")
                    rng = None
            if rng:
                new.setdefault(unit, {})[sec] = rng
    return new, notes


def drop_conflicts(units, new, notes):
    """Remove new ranges that overlap a range or sit out of the units' order:
    keeps the longest run of ranges that is in order (ranges already in
    splits.txt always stay)."""
    for sec in DATA:
        rows = []
        for file, have in units:
            unit = file.rsplit(".", 1)[0]
            rng = have.get(sec) or new.get(unit, {}).get(sec)
            if rng:
                rows.append((unit, rng, 1 if sec not in have else len(units)))
        best = []  # (weight of the best run ending here, previous row)
        for i, (_, (s, _), w) in enumerate(rows):
            prev = max((j for j in range(i) if rows[j][1][1] <= s), key=lambda j: best[j][0], default=None)
            best.append((w + (best[prev][0] if prev is not None else 0), prev))
        keep = set()
        i = max(range(len(rows)), key=lambda j: best[j][0], default=None)
        while i is not None:
            keep.add(rows[i][0])
            i = best[i][1]
        for unit, (s, e), _ in rows:
            if unit not in keep and new.get(unit, {}).pop(sec, None):
                notes.append(f"{unit} {sec}: {s:#x}-{e:#x} overlaps a neighbour or is out of order; skipped")


def write(new):
    path = CONFIG / "splits.txt"
    text = path.read_text()
    cuts = set()
    for unit, ranges in new.items():
        if not ranges:
            continue
        m = re.search(rf"^{re.escape(unit)}\.(?:cpp|c):\n(?:\t.*\n)*", text, re.M)
        # dtk expects 8-byte alignment unless the range says otherwise
        lines = "".join(f"\t{sec:<11} start:0x{s:08X} end:0x{e:08X}{' align:4' if s % 8 else ''}\n"
                        for sec, (s, e) in ranges.items())
        text = text[:m.end()] + lines + text[m.end():]
        cuts.update(x for r in ranges.values() for x in r)
    path.write_text(text)
    sym = CONFIG / "symbols.txt"
    sym.write_text(split_labels(sym.read_text(), cuts))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()
    units = all_units_ranges()
    new, notes = find(units, {u.removesuffix(".cpp") for u in a.units}, a.v)
    drop_conflicts(units, new, notes)
    if a.units or a.v:
        for unit, ranges in new.items():
            for sec, (s, e) in ranges.items():
                print(f"{unit} {sec}: {s:#x}-{e:#x}")
    if a.units or a.v:
        print("\n".join(notes))
    count = Counter(sec for r in new.values() for sec in r)
    print(f"{sum(count.values())} ranges for {sum(bool(r) for r in new.values())} units: "
          + ", ".join(f"{sec} {n}" for sec, n in count.items()) + f"; {len(notes)} left out (-v lists them)")
    if a.apply:
        write(new)
        print("written; now run: python3 configure.py && ninja")


if __name__ == "__main__":
    main()
