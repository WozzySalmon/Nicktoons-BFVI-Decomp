# When a change breaks a match

Every function matches. A change can break that: another type, another order of statements,
sometimes only another name. This page is the way back. All tools here run after `ninja`.

## Finding what broke

1. `tools/report_diff.py OLD.json build/GU6E78/report.json` lists what got worse between two builds.
2. `tools/fncmp.py src/game/UNIT.cpp --all -q` checks every function of a file in one compile.
   For one function: `tools/fncmp.py src/game/UNIT.cpp MANGLED_NAME ORIGINAL_NAME`.
   It compares instructions, call and data targets (`@@`) and `.rodata` bytes (`$$`).
   Only `VERIFIED` (exit code 0) is a match. `UNVERIFIED` (3) means that a target checked as `%%`
   has no name in `symbols.txt`. objdiff in strict mode (`build/GU6E78/report.json`) has the last word.
3. The code matches, but the checksum fails? Then data is wrong: `tools/layoutcheck.py`
   (variables), `tools/secdiff.py`, `tools/poolmap.py` (constants), `tools/vtcheck.py` (tables of
   virtual functions), `tools/fnorder.py` (order of functions), `tools/linkdiag.py` (first
   differing byte), `tools/check_link.py` (missing names: `ngcld` can turn one into address 0, or
   stop with exit code 99 and no message).

## Finding the source that matches

First search the compiler notes: `grep -i <keyword> docs/prodg/INDEX.md`. Most differences are in there.

- **Looking closer:** `fncmp.py` with `-v all` (every ProDG version), `--calls`, `--seg K..K2`, `--noreg` or
  `--shape`. `tools/m2c.sh FUNCTION` writes a first C draft from the original's assembly,
  `tools/strrefs.py` lists the texts a function uses.
- **Diagnosis:** `tools/probe.py UNIT FUNC` says in seconds what a near miss lacks and where (a local
  declared at the top, a variable that is used again later, an object with an empty destructor).
  `tools/emptyloop.py` and `tools/condtemp.py` find where a difference starts.
- **Inside the compiler:** `tools/rtlinspect.py SRC FUNC` (`--pass gcse|lreg|greg --regs`, `--slots`,
  `--compare CANDIDATE.cpp`), `tools/loopdump.sh`, `tools/scheddump.sh`, `tools/schedrank.py`,
  `tools/gcseorder.py`, `tools/regprio.py`.
- **Trying versions by hand:** `fncmp.py --variants 0..15` or `--sweep A.cpp B.cpp ...`,
  `tools/manyforms.py` (thousands of spellings of one small function in a second),
  `tools/alignscore.py` (ranks versions so that one moved instruction counts once).
- **Searching:** `tools/evolve.py UNIT FUNC [SECONDS]` combines rewrites that were the real answer
  elsewhere (`tools/mutate.py` lists them); try it before the permuter,
  `tools/permute.py run SRC MANGLED_NAME ORIGINAL_NAME [-s SECONDS]`. One kind of rewrite at a time:
  `tools/stmtswap.py`, `tools/varmerge.py`, `tools/trysub.py`, `tools/sweep.py`.
  `tools/headermut.py` changes one thing at a time in the shared headers.
  A hit is a hint: read what it changed and write that as natural C++.

A function that resists every rewrite may only need a class to be right.

## Names and labels

- `tools/rename.py OLD NEW` changes one name in `config/GU6E78/symbols.txt`. It refuses duplicates and
  names in `config/GU6E78/rejected_renames.tsv` (add wrong names there). For classes, methods, members,
  global variables, files and library functions there are `tools/rename_*.py`; then
  `tools/syncnames.py --apply` and `tools/unlabel.py --apply`.
- Never mark a renamed symbol `scope:local` (dtk adds `_ADDRESS` and objdiff stops pairing it), **except** the
  functions the compiler makes per file (`__static_initialization_and_destruction_0`,
  `_GLOBAL_.I/.D.*`), which **must** be `scope:local`.
- A file with no global symbol gets a random `_GLOBAL_.I` name: leave that symbol as `fn_`.
- Something without a proven name is declared with its label:
  `void Init() __asm__("fn_7F0115C4");`. **Never** put `__asm__` on a destructor.
- A file's texts and constants only count once it has its `.rodata` range in `splits.txt`:
  `tools/dataranges.py [UNIT...] [--apply]`.

## Log

`config/GU6E78/attempts.tsv` has every try at a function, failures too. Add yours:
`tools/attempts.py add FUNCTION WHO matched|closer|nochange|rejected|parked "NOTE" [--unit UNIT]`.

## Tools from before everything matched

Those that look for functions still to be written, or that link a file for the first time, are in
[`tools/archive/unmatched/`](../tools/archive/README.md), and the runner for many cheap models in
[`tools/archive/swarm/`](../tools/archive/swarm/README.md). Another decompilation could use them.
To run them, take the last version where they worked: `git checkout 06b8637`.
