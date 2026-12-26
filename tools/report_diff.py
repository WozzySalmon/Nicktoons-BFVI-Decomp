#!/usr/bin/env python3
"""report_diff.py BEFORE_REPORT AFTER_REPORT [--moved-ok UNIT]: what got worse between two
objdiff reports (build/GU6E78/report.json, strict mode).

Fast (no compiling): flags every unit whose matched code went down, every
unit whose compiled code shrank to nothing (ProDG's silent empty object), and
every function that was at 100% before and is below 100% or gone after.
A function that is gone under its old name may have been renamed: those are
listed apart, as "renamed?", and don't fail the check on their own when the
unit's matched code didn't go down.

--moved-ok UNIT (like game/AFoo): in that unit, a function may drop below 100%
as long as the unit's matched code goes up. New code can move a finished
function's constants to another offset, and objdiff stops counting it although
its code is right. The caller must check with fncmp that no VERIFIED function
of the unit was lost (tools/archive/swarm/gate.py and land.py did).

Exit 0: nothing got worse. Exit 1: something did (listed).
"""
import json
import sys


def load(path):
    units = {}
    for u in json.load(open(path))["units"]:
        m = u.get("measures", {})
        funcs = {f["name"]: float(f.get("fuzzy_match_percent", 0) or 0) for f in u.get("functions", [])}
        units[u["name"]] = (int(m.get("matched_code", 0) or 0), int(m.get("total_code", 0) or 0), funcs)
    return units


def compare(before, after, moved_ok=None):
    """(number of units that got worse, lines to print) for two load() results."""
    bad, lines = 0, []
    for name, (mb, tb, fb) in sorted(before.items()):
        if name not in after:
            # Units get renamed and split; their functions show up elsewhere.
            lines.append(f"  {name}: unit not in the new report (renamed or split?)")
            continue
        ma, ta, fa = after[name]
        lost = [f for f, p in fb.items() if p >= 100.0 and f in fa and fa[f] < 100.0]
        gone = [f for f, p in fb.items() if p >= 100.0 and f not in fa]
        empty = mb > 0 and ma == 0
        if lost and ma > mb and moved_ok and name.endswith("/" + moved_ok):
            lines.append(f"  {name}: matched code {mb} -> {ma}; no longer counted: " + ", ".join(lost[:12]))
        elif ma < mb or lost or empty:
            bad += 1
            msg = f"  {name}: matched code {mb} -> {ma} of {ta}"
            if empty:
                msg += " (nothing matches any more: empty object?)"
            if lost:
                msg += "; below 100%: " + ", ".join(lost[:12]) + (" ..." if len(lost) > 12 else "")
            if gone:
                msg += "; gone: " + ", ".join(gone[:12])
            lines.append(msg)
        elif gone:
            lines.append(f"  {name}: renamed? " + ", ".join(gone[:12]))
    return bad, lines


def main():
    args = sys.argv[1:]
    moved_ok = None
    if "--moved-ok" in args:
        i = args.index("--moved-ok")
        moved_ok = args[i + 1]
        del args[i:i + 2]
    if len(args) != 2:
        sys.exit(__doc__)
    bad, lines = compare(load(args[0]), load(args[1]), moved_ok)
    print("\n".join(lines + [f"report_diff: {bad} units got worse" if bad else "report_diff: nothing got worse"]))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
