# Archive: scratch scripts from the matching work

Hand-written helpers and drafts that agents had left in `/dev/shm` (a folder in
memory that is lost at a restart), moved here on 2026-12-25. They are a record: nothing uses them,
and nobody keeps them working.

- Every function matches now, so scripts that look for differences find none.
- Many have old names in them (`Unk7F08C314`) or read files of that day from `/tmp` and
  `/dev/shm/cl_link`. Their paths are as they were.
- For the tools that are kept up, see `tools/` and `CLAUDE.md`.

Not kept: compiled files, caches, copies of this repo, and the thousands of
versions of source files that the permuter and the other search tools made.

## `linking/`: Naming, data ranges and linking

| File | What it did |
|---|---|
| `ad2.py` | ad2.py UNIT SYM TARGET [SRC] [-n N]: opcode-aligned diff (ignores registers and stack offsets) of a compiled function and the original |
| `align.py` | align.py BUNIT LO HI UUNIT [-m]: order-preserving alignment of BFVI functions with a Unite unit's (3-gram similarity + size) |
| `b1.py` | wrote the source files of a batch of menu states (needs `menu.py`) |
| `batch1.py` | one-off source rewrite (projectile classes) |
| `batch2.py` | one-off source rewrite (sand grunts) |
| `batch3.py` | one-off source rewrite (pooled strings) |
| `byaddr.py` | byaddr.py UNIT START END: name symbols START<=a<END (all .vmtext, not static init/_GLOBAL_) after /tmp/n_UNIT.o's T symbols, in order |
| `chk.sh` | chk.sh UNIT...: fncmp every function of the units, show only what isn't verified |
| `cuts.py` | cuts.py UNIT [-a]: functions of a unit in order with the rodata file blocks they read; runs folded unless -a |
| `extlit.py` | string and constant ranges of the units, for literals that another unit owns |
| `firstdiv.py` | the first difference between a unit's compiled and original .rodata |
| `fuzz.py` | fuzz.py [MIN]: unmatched functions of this game and the most similar MATCHED function of Unite (opcode + call-target n-grams) |
| `globfix.py` | glob.py UNIT...: rename a unit's _GLOBAL_.I/.D symbols to the compiled object's names |
| `gp.sh` | compiler dumps for five functions of TGenericParticles |
| `kit.py` | kit.py UNIT: a unit's source next to the assembly of its unmatched functions |
| `lt.sh` | lt.sh UNIT... : parallel link try of each unit (alone) in isolated copies, short report |
| `menu.py` | text blocks for the source of a menu state: title, items, class registration |
| `miss.py` | unwritten and differing functions of the units in a list |
| `namesweep.py` | names for fn_ functions from fncmp's saved results |
| `on.sh` | on.sh UNIT... : mark units Matching in the real tree, full build + every check |
| `pair.py` | pair.py UNIT [--apply]: names for a unit's functions from its built object: in-order alignment on identical masked instructions |
| `ra.py` | ra.py ADDR=NAME ...: rename whatever symbol is at ADDR |
| `rd.py` | rd.py LO-HI...: dump addresses of the original DOL |
| `reg.py` | reg.py [--log NOTE] [--save]: compare matched functions by address with the last saved set |
| `reord.py` | reord.py UNIT...: put function definitions in original address order; anything without an address stays behind the definition before it |
| `reord.sh` | reord.sh UNIT...: put a unit's definitions in original address order (splitunit with a single piece) |
| `rep.py` | unmatched functions ranked by how much of their code is repeated (compressibility of masked opcodes) |
| `rod.py` | rod.py LO HI : dump .rodata words/strings with the functions that use them |
| `rodiff.py` | rodiff.py UNIT...: original vs compiled .rodata (words; relocated words as symbol names), aligned diff |
| `round.sh` | build, name matched functions, fix labels/data ranges, rebuild (each build only if something changed) |
| `rouse.py` | rouse.py UNIT [LO HI]: each original .rodata word with the functions that read it |
| `run.sh` | run.sh SLOT UNIT... : link diagnostics in an isolated copy |
| `save.sh` | save.sh "message": commit every change under the project's source/config paths, push, keep new baseline |
| `scr.sh` | compile one scratch file |
| `shift.py` | symbols of the linked ELF that aren't at their address, and the first differing bytes of vmtext.bin |
| `sib.py` | sib.py BASE UNIT...: functions of UNIT whose normalised code equals one of BASE's are named; others printed compactly |
| `sim.py` | sim.py UNIT: unmatched functions with their nearest sister-project functions (from /tmp/fz.json, /tmp/sim.json) |
| `splitcfg.py` | splitcfg.py UNIT NEW VM RO: NEW (address name) takes UNIT's code from VM and .rodata from RO, and its ctors/dtors/bss |
| `stale.py` | fn_/lbl_ labels in src and include that no symbol has any more, with the symbol now at that address |
| `strip.py` | strip.py HEADER CLASS: move a class's inline member bodies out (TSTRIPPED + inline after), so they aren't emitted by the vtable's file |
| `survey.py` | NonMatching units: size, bad_alloc blocks their code reads, group B bytes, counted/total functions, has .rodata range |
| `todo.py` | units not linked yet, with how many functions differ |
| `twin.py` | nearest Unite function for every unmatched function (opcode 3-gram cosine, idf weighted) -> /tmp/twin.json |
| `um.py` | um.py UNIT...: match percentages of a unit, its sections and functions |
| `undef.sh` | undef.sh UNIT...: names an object needs that symbols.txt does not have (in the newest copy built) |
| `vt.py` | vt.py ADDR...: slots of a vtable (offset:function, thunk delta if any); -d BASE: only slots differing from BASE's |
| `why.sh` | why.sh SLOT UNIT: full linker output when a unit does not link |
| `whyb.py` | for each group B function, the relocation names that differ (original -> ours) |
| `whynot.py` | why group B functions of the backlog are not counted by objdiff |

## `matching/`: Variants of single functions

| File | What it did |
|---|---|
| `l4.py` | variants of ATerrainInterface::LoadFromFile |
| `l5.py` | the same, second set (a part of l5b.py) |
| `l5b.py` | the same, second set |
| `l6.py` | the same, third set, compared by instruction pattern |
| `ord.py` | variants of T2SortedList's insert |
| `ord2.py` | variants of AAINetwork's file (net0/net1 in drafts/) |
| `pat.py` | helper: disassembly of one function of a scratch file, without addresses |
| `sw.py` | helper: many versions of a file through fncmp --sweep, ranked |
| `unmatched_2026-12-24.txt` | the functions that were unmatched then |
| `vd.py` | compare two of vv.py's results |
| `vv.py` | fncmp --all over every unit, saved as JSON |

## `drafts/`: versions of source files

Unfinished versions of functions that match now: `net0`/`net1` and `exp_*` (small
experiments), `condtemp_v00`, `evolve_*`, `tail_winner` and `pair_winner` (best results of
search tools), `Unk7F0E6F68.stmtswap`, `T2SortedList.keep.h` (a header during a test).
