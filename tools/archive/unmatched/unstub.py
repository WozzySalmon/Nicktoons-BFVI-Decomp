#!/usr/bin/env python3
"""Take units with real code off the class stub list.

Usage: tools/unstub.py UNIT ...     (UNIT like game/AFoo)
       tools/unstub.py --check      (used by tools/githooks/pre-commit)

config/GU6E78/class_stubs.txt lists the units whose source is still exactly
what tools/gen_class_stubs.py wrote, and its --regen overwrites every unit on
that list. For each UNIT this moves it from the list to configure.py
(NonMatching) and replaces the "Stub written by" comment in its source.
Units that aren't on the list are left alone.

--check looks at the staged changes: exit 1, naming the units, when one that
is on the staged list gets new code (added includes and comments don't count).

tools/swarm/land.py does this for the unit it lands.
"""
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import CONFIG, ROOT, STUB_ANCHOR  # noqa: E402

CONFIGURE = ROOT / "configure.py"
STUBS = CONFIG / "class_stubs.txt"
HEADER = re.compile(r"// Stub written by tools/gen_class_stubs\.py: only the registration of\n"
                    r"// (class(?:es)? .*?): the TClass object, GetClass, the functions\n"
                    r"(?://.*\n)*?// original's code\.\n")


def listed(stubs):
    """The units ("game/AFoo") in class_stubs.txt's text."""
    return [l.strip()[:-4] for l in stubs.splitlines() if l.strip() and not l.startswith("#")]


def move(configure, stubs, units):
    """The texts of configure.py and class_stubs.txt after moving `units`."""
    if configure.count(STUB_ANCHOR) != 1:
        raise ValueError("configure.py: the class stub comment wasn't found")
    lines = "".join(f'            Object(NonMatching, "{u}.cpp"),\n' for u in units)
    drop = {f"{u}.cpp" for u in units}
    return (configure.replace(STUB_ANCHOR, lines + STUB_ANCHOR),
            "".join(l for l in stubs.splitlines(keepends=True) if l.strip() not in drop))


def fix_header(source):
    return HEADER.sub(lambda m: f"// Registers {m.group(1)}.\n// Partly decompiled: some class layouts may "
                                "still be placeholders of the right size.\n", source, count=1)


def unstub(units):
    """Take `units` off the list; returns the ones that were on it."""
    stubs = STUBS.read_text()
    on_list = set(listed(stubs))
    units = [u for u in dict.fromkeys(units) if u in on_list]
    if units:
        configure, stubs = move(CONFIGURE.read_text(), stubs, units)
        CONFIGURE.write_text(configure)
        STUBS.write_text(stubs)
        for u in units:
            src = ROOT / "src" / f"{u}.cpp"
            src.write_text(fix_header(src.read_text()))
    return units


def edited(diff, stubs):
    """Units on the list `stubs` that a `git diff -U0` text adds code to."""
    on_list, out, unit = set(listed(stubs)), [], None
    for line in diff.splitlines():
        if line.startswith("+++ "):
            m = re.match(r"\+\+\+ b/src/(.+)\.cpp$", line)
            unit = m.group(1) if m and m.group(1) in on_list else None
        elif unit and unit not in out and re.match(r"\+\s*(?!#include|//)\S", line):
            out.append(unit)
    return out


def check():
    git = lambda *a: subprocess.run(["git", *a], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    # A new stub is code that was just generated, so only changed files count.
    diff = git("diff", "--cached", "-U0", "--diff-filter=M", "--no-ext-diff", "--", "src")
    units = edited(diff, git("show", f":{STUBS.relative_to(ROOT)}")) if diff else []
    if units:
        sys.exit("these units have real code now but are still on the class stub list, where\n"
                 "tools/gen_class_stubs.py --regen would overwrite them. Run this and stage the result:\n"
                 "  tools/unstub.py " + " ".join(units))


def main():
    args = sys.argv[1:]
    if args == ["--check"]:
        check()
    elif not args or args[0].startswith("-"):
        sys.exit(__doc__)
    else:
        units = [a.removesuffix(".cpp") for a in args]
        done = unstub(units)
        for u in units:
            print(f"{u}: {'off the stub list' if u in done else 'was not on the stub list'}")


if __name__ == "__main__":
    main()
