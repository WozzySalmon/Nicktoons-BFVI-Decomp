# Archive: retired tools

Nothing here is kept working. Every function matches now, so tools that look for differences find none.

- [`unmatched/`](#unmatched-tools-for-functions-that-had-no-match-yet): tools of this repo that were for writing functions, linking files
  for the first time and naming libraries. Retired on 2026-12-26.
- [`swarm/`](swarm/README.md): the runner that gave small functions to many cheap models, with its
  gate and its lessons ([`swarm.md`](swarm/swarm.md)). Retired on 2026-12-26.
- `linking/`, `matching/`, `drafts/`: scratch scripts (below).

To run a tool from `unmatched/` or `swarm/`, take the last version where all of them worked:
`git checkout 06b8637`.

## `unmatched/`: Tools for functions that had no match yet

| File | What it did |
|---|---|
| `argflow.py` | Find arguments that a declaration may be missing. |
| `argorder.py` | Flag functions whose prologue copies float and integer arguments to saved registers in a different order from the original's. |
| `autoorder.py` | Put the function definitions of units in the original's address order. |
| `callscan.py` | Scan non-matching functions for call-target or indirect/loop-op mismatches. |
| `class_units.py` | List the units that register Toshi classes, and what each one holds. |
| `flagdiag.py` | Which compiler pass keeps each unmatched function from matching? |
| `gen_class_stubs.py` | Give each class-registering unit a stub source file with its class registration. |
| `gen_vmtext_splits.py` | Generate the .vmtext source-file splits in config/GU6E78/splits.txt. |
| `headertry.py` | Find the header-string includes a unit's `.rodata` starts with. |
| `inline_literals.py` | Replace a unit's own strings and floats, declared as extern labels, with literals. |
| `labelsweep.py` | Find data labels that only need a name for objdiff to count matching code. |
| `libc_match.py` | Name C library functions in main.dol from compiled newlib source. |
| `link_unit.py` | Rename and link one unit from a small JSON file, with checks. |
| `linktry.py` | Try linking many units at once, each in its own copy of the repo. |
| `outline.py` | Move in-class inline member functions out of a class body. |
| `permute_batch.py` | Batch-run tools/permute.py (fast COW fork-server mode) over backlog near-misses. |
| `reorder_defs.py` | Reorder function definitions in a source file. |
| `rodata_blocks.py` | Find the original source files inside a unit through their "bad_alloc" blocks. |
| `sdk_match.py` | Find the names of Nintendo's library functions with Dolphin's signature database. |
| `secgaps.py` | Where a unit's data sections could go in splits.txt. |
| `splitunit.py` | Split one unit's source into several units by original address. |
| `test_autoorder.py` | tests of autoorder.py |
| `test_unstub.py` | tests of unstub.py |
| `trimincs.py` | Drop the #include lines a source file doesn't need. |
| `trylink.py` | Try linking units from source, keeping each one only when nothing breaks. |
| `unit_dossier.py` | Print a compact one-shot dossier for a Nicktoons: Battle for Volcano Island decomp unit. |
| `unitematch.py` | Find this game's unwritten functions that Nicktoons Unite! already has source for. |
| `unstub.py` | Take units with real code off the class stub list. |
| `vtdecl.py` | vtdecl.py CHILD_VT PARENT_VT HEADER... : the slot declarations of a derived class. |
| `vtdiff.py` | vtdiff.py CHILD_VT [PARENT_VT] [--repo DIR] [-v]: compare two original vtables slot by slot. |

## Scratch scripts

Hand-written helpers and drafts that agents had left in `/dev/shm` (a folder in
memory that is lost at a restart), moved here on 2026-12-25. They are a record.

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
