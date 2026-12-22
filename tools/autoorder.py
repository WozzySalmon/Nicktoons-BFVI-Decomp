#!/usr/bin/env python3
"""Put the function definitions of units in the original's address order.

Usage: tools/autoorder.py UNIT ...       (UNIT like game/AFoo; run ninja first)

ProDG emits a unit's functions in the order the source defines them, and the
unit can't link until that is the original's order. For each unit this matches
the out-of-class definitions to their original addresses (symbols.txt names,
or the fn_ label of the declaration) and sorts them into the places those
definitions hold. A definition the original has after the static initialiser
becomes `inline`, which is what puts it there. The result is kept only when
the unit still compiles, `tools/fncmp.py --all -q` says the same of every
function, and tools/fnorder.py reports fewer misplaced ones; otherwise the
source is restored. Functions whose name isn't in symbols.txt stay where they
are (they are listed: usually the symbol needs its mangled name fixed).
Run ninja, tools/check_link.py and tools/report_diff.py after.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dataranges import CODE, Elf  # noqa: E402
from nulib import CONFIG, ROOT, function_index, parse_fncmp, resolve_address, sh, unit_ranges  # noqa: E402

NOT_A_FUNCTION = re.compile(r"(class|struct|extern|static|inline|template|typedef|enum|union|namespace"
                            r"|TDEFINE|TIMPLEMENT|TClass \w+::ms_)")


def definitions(text):
    """[(start, end)] of the out-of-class function definitions, with the
    comment lines right above each."""
    lines = text.splitlines(keepends=True)
    pos = [0]
    for line in lines:
        pos.append(pos[-1] + len(line))
    out, i = [], 0
    while i < len(lines):
        line = lines[i].rstrip()
        if (re.match(r"[A-Za-z_]", line) and "(" in line and not NOT_A_FUNCTION.match(line)
                and not line.endswith((";", ","))):
            end = i
            if not line.endswith("}"):
                while end < len(lines) - 1 and lines[end].rstrip() != "}":
                    end += 1
            start = i
            while start and lines[start - 1].startswith("//"):
                start -= 1
            out.append((pos[start], pos[end + 1]))
            i = end
        i += 1
    return out


def pattern(symbol, text):
    """A regex for the definition line of the function with this mangled name, or None."""
    if symbol.startswith("fn_"):
        m = re.search(r"(~?\w+)\([^;{}]*\)\s*(?:const)?\s*__asm__\(\"" + symbol + r"\"\)", text)
        return m and r"\b(?:\w+::)?" + re.escape(m.group(1)) + r"\("
    m = re.match(r"(_\._|__(?=\d)|\w+?__C?(?=\d))(\d+)(\D.*)", symbol)
    if not m:
        return None
    cls = m.group(3)[:int(m.group(2))]
    if m.group(1) in ("_._", "__"):
        return rf"\b{cls}::{'~' if m.group(1) == '_._' else ''}{cls}\("
    return rf"\b{cls}::{re.escape(re.sub(r'__C?$', '', m.group(1)))}\("


def reorder(text, placed, static_init):
    """`text` with its definitions sorted. `placed` is [(address, start, end)]."""
    late = [text[s:e] for a, s, e in placed if a > static_init]
    early = [p for p in placed if p[0] < static_init]
    out = text
    for (_, s, e), (_, s2, e2) in sorted(zip(sorted(early, key=lambda p: p[1]), sorted(early)),
                                         key=lambda x: -x[0][1]):
        out = out[:s] + text[s2:e2] + out[e:]
    for body in late:
        k = re.search(r"(?m)^(?!//)", body).start()
        out = out.replace(body, body[:k] + "inline " + body[k:], 1)
    return out


def misplaced(unit):
    """How many functions fnorder.py finds out of place, after compiling the unit."""
    rc, out = sh(["ninja", f"build/GU6E78/src/{unit}.o"])
    if rc:
        return 1 << 20
    return sh(["python3", "tools/fnorder.py", unit])[1].count("!!")


def statuses(unit):
    return {n: s for n, (s, _) in parse_fncmp(sh(["python3", "tools/fncmp.py", f"src/{unit}.cpp", "--all", "-q"])[1]).items()}


def run(unit):
    src = ROOT / "src" / f"{unit}.cpp"
    text = src.read_text()
    rng = unit_ranges(unit)[CODE]
    idx = function_index((CONFIG / "symbols.txt").read_text())
    defs, placed, unknown, static_init = definitions(text), {}, [], 1 << 40
    for name, sec, _, _, kind in Elf(ROOT / "build/GU6E78/src" / f"{unit}.o").syms:
        if sec != CODE or kind != 2 or name.startswith("_GLOBAL_"):
            continue
        addr = resolve_address(idx, rng, name)
        if name.startswith("__static_initialization"):
            static_init = addr or static_init
            continue
        rx = pattern(name, text)
        head = lambda d: re.sub(r"(?m)^//.*", "", text[d[0]:d[1]]).split("{")[0].split("\n    :")[0]
        hits = [d for d in defs if rx and re.search(rx, head(d))]
        if addr is None:
            unknown.append(name)
        elif len(hits) == 1:
            placed[hits[0]] = min(addr, placed.get(hits[0], addr))
    note = f" (not in symbols.txt: {', '.join(unknown)})" if unknown else ""
    new = reorder(text, [(a, s, e) for (s, e), a in placed.items()], static_init)
    if new == text:
        return "nothing to move" + note
    before, was = misplaced(unit), statuses(unit)
    src.write_text(new)
    now = misplaced(unit)
    if now < before and statuses(unit) == was:
        return f"reordered, {before} -> {now} misplaced" + note
    src.write_text(text)
    sh(["ninja", f"build/GU6E78/src/{unit}.o"])
    why = "it doesn't compile" if now == 1 << 20 else f"{before} -> {now} misplaced"
    return f"restored ({why})" + note


def main():
    if len(sys.argv) < 2 or sys.argv[1].startswith("-"):
        sys.exit(__doc__)
    for unit in sys.argv[1:]:
        unit = unit.removesuffix(".cpp")
        print(f"{unit}: {run(unit)}", flush=True)


if __name__ == "__main__":
    main()
