# Matching a function: the workflow

How the functions of this game were matched, moved here from `CLAUDE.md` when the last one
was done (2026-12-25). It is still the way to go when a change breaks a match, and for
the sister games.

## Choosing what to work on

- `tools/backlog.py --refresh` (after `ninja`) lists what's left in groups,
  ranked by bytes gained per effort: A ready to link, B matches in fncmp but
  not counted by objdiff (name labels, give data ranges), C near misses, D
  rewrites, E not written, P parked. Take work from the top of it.
- `tools/labelsweep.py [--apply]` (after `ninja`) does group B's easy part:
  it finds address labels (`lbl_...`) that matching functions use where the
  compiled object has a vtable or static name, and renames the one-to-one,
  same-size ones.
- `tools/dataranges.py [UNIT...] [--apply]` (after `ninja`) finds each unit's
  data ranges (`.rodata`, `.bss`, ...) and writes them to `splits.txt`; without
  them finished functions don't count and units can't link. Run it again after
  a batch of new matches: each match is evidence for more ranges.
- Log every real try at a function in the attempts log, including failures:
  `tools/attempts.py add FUNCTION claude matched|closer|nochange|rejected|parked "NOTE" [--unit UNIT]`
  (`parked` = given up for now; the note says why and what was tried).
  Commit `config/GU6E78/attempts.tsv` with the work. The backlog and the
  swarm's job picker use it so no model gets a function a stronger model
  (or lead) already failed on.

## Decompiling a function

1. **Research:** Start with `python3 tools/unit_dossier.py UNIT` for a one-shot
   summary (`splits.txt`, per-function `report.json` match %, strings, `TClass`,
   external callees/globals annotated with existing `include/` headers,
   reference repo matches, and `docs/units/<UNIT>.md` notes) instead of dozens
   of serial greps. (`tools/strrefs.py` and `rg` still work for targeted lookups.)
   Cross-check classes against *Nicktoons Unite!* (`/root/projects/Nicktoons_Unite_Decomp`),
   OpenBarnyard (Toshi 2.0), OpenJPOG (Toshi 1.0), and OpenToshi (see
   [`docs/toshi_engine.md`](docs/toshi_engine.md)).
2. **Draft:** `tools/m2c.sh fn_7FXXXXXX`.
3. **Implement:** Write source in `src/game/UNIT.cpp` (or `src/toshi/UNIT.cpp`)
   and headers in `include/`. Keep `#include <new>` first in ProDG units so
   `.rodata` starts with `"bad_alloc"`. Unknown classes and globals keep
   address names (`TUnk7F055728`, `lbl_800AD4A0`) so they still link. If the
   unit has a generated class stub in `config/GU6E78/class_stubs.txt`, replace
   it and run `tools/unstub.py UNIT` (see [`docs/toshi_engine.md`](docs/toshi_engine.md)).
4. **Verify:** `tools/fncmp.py src/game/UNIT.cpp MANGLED_NAME fn_7FXXXXXX`
   (add `-v all` to try every ProDG version, `-q` for one line, `--all -q` to
   check every function of the unit in one compile, or `--variants 0..15` /
   `--sweep CAND1.cpp CAND2.cpp ...` to test many variants in parallel in
   `/dev/shm`). It checks instructions, call/data targets (`@@`), and `.rodata`
   bytes (`$$`).
   - **Focused diff views:** `--calls`, `--seg` / `--seg K..K2`, `--noreg` /
     `--shape`. For repo-wide call/op scans, run `tools/callscan.py [--ops] [--top N]`.
   - **Single-shot RTL inspection:** `tools/rtlinspect.py SRC FUNC`
     (`--pass gcse|lreg|greg|... --regs`, `--slots`, `--reg N` / `--grep RE -C 2`,
     `--diff cse gcse`, `--compare CAND.cpp --pass lreg`).
   - **Parallel rewrites & helper tools:** `--variants 0..N`, `--sweep`,
     `tools/stmtswap.py`, `tools/loopdump.sh`, `tools/schedrank.py`,
     `tools/gcseorder.py`, `tools/scheddump.sh`, `tools/fpbranches.py`,
     `tools/trysub.py`, `tools/sweep.py`, `tools/varmerge.py`, `tools/flagdiag.py`,
     `tools/vtcheck.py`.
   - **Search tools (try these before the permuter):** `tools/evolve.py UNIT FUNC
     [SECONDS]` combines rewrites that were the real answer somewhere
     (`tools/mutate.py` lists them) and is right far more often than the permuter;
     `tools/manyforms.py` ranks thousands of hand-made spellings of one small
     function in a second. Read what a hit changed and write it naturally.
     `tools/alignscore.py UNIT FUNC FILE...` ranks whole-file versions by the
     instructions left over when both sides are lined up: one moved instruction
     then counts once, where fncmp counts every line after it.
     `tools/probe.py UNIT FUNC` says in seconds what a near miss lacks and where:
     a local declared at the top, a variable that is used again later, an object
     with an empty destructor. Mostly a diagnosis: find the real source from it.
     `tools/headermut.py` changes one thing at a time in the shared headers and
     shows which unfinished functions get closer; `--check` tests a hit on the
     whole game in seconds. A function that resists every rewrite may only need
     a class to be right.
   - **Permuter:** `tools/permute.py run SRC MANGLED_NAME fn_7FXXXXXX [-s SECONDS]`
     and `tools/permute_batch.py [--top N] [-s SECONDS] [-j THREADS] [--skip-existing]`.
     Only `fncmp`'s `VERIFIED` counts; treat permuter hits as hints and write
     natural C++.
   - **Know when to park and move on:** If a stubborn function hasn't moved
     after a few distinct compiler hypotheses and a `permute.py` run (or hits
     an unresolved `FRAMEGAP`), record the exact mechanism/blocker in
     `config/GU6E78/attempts.tsv` and move on.
   - Only `VERIFIED` (exit 0) counts as a match (`UNVERIFIED`, exit 3, means
     some targets checked as `%%` aren't named in `symbols.txt` yet).
     `objdiff` in strict mode (`functionRelocDiffs=all`, `build/GU6E78/report.json`)
     is the final word.
   - **Calling unverified functions/globals:** Declare with the original label
     instead of inventing a C++ name in `symbols.txt`:
     `void Init() __asm__("fn_7F0115C4");` or
     `static TUnkX *ms_pSingleton __asm__("lbl_80135080");`.
     **Never** put `__asm__` on a destructor.
   - **Data ownership & split labels:** A unit's strings/constants only pass
     strict mode once it owns its `.rodata` range in `splits.txt`. Merge
     multiple `lbl_` labels belonging to one object into the real symbol with
     its compiled size.
5. **Rename:** Once verified, rename symbols in `config/GU6E78/symbols.txt`
   with `tools/rename.py OLD NEW` (refuses duplicates and entries in
   `config/GU6E78/rejected_renames.tsv`; add wrong names there).
   `tools/unlabel.py [--apply]` does it for every matched function whose
   declaration has a name and still a `__asm__("fn_...")` label: the compiler
   gives the exact mangled name, and the labels go. `tools/rename_class.py OLD=NEW`
   and `tools/rename_method.py CLASS::OLD=NEW` rename a proven class or method
   everywhere (source, headers, symbols, logs). `tools/rename_unit.py OLD=NEW`
   renames a source file (and its unit), and `tools/rename_member.py CLASS::OLD=NEW` a
   member of a class (the compiler finds its uses). `tools/rename_global.py` does global
   variables (`lbl_...`), `tools/rename_lib.py` library functions (`tools/sdk_match.py`
   finds Nintendo's names). After a build, `tools/syncnames.py [--apply]`
   finds symbols that the compiled objects call something else.
   - Never mark a renamed symbol `scope:local` (dtk appends `_ADDRESS` and
     objdiff stops pairing it), **except** per-unit compiler-generated
     functions (`__static_initialization_and_destruction_0`, `_GLOBAL_.I/.D.*`),
     which **must** stay `scope:local`.
   - A unit with no global symbol gets a random `_GLOBAL_.I` name — leave that
     symbol as `fn_`.
6. **Link (`Matching`):** Only units marked `Matching` in `configure.py` are
   linked from compiled source (others link original bytes). Once all code and
   data match, assign `.rodata`/`.data`/`.bss`/`.sdata` ranges in `splits.txt`,
   split any crossing labels, and switch to `Matching` (use
   `tools/link_unit.py LINK.json` to apply safely). Verify `ninja` prints both
   `OK`s and `tools/check_link.py` reports no missing symbols (`ngcld` can
   silently resolve missing symbols to `0` or exit `99` with no message).
   - `tools/trylink.py UNIT...` switches each fully matched unit to `Matching`
     and keeps it only if the build is OK, `check_link` passes, and
     `tools/report_diff.py` shows no regressions.
   - `tools/linktry.py UNIT...` tests many links at once in RAM copies (the
     working tree stays untouched) and says why a unit fails; try there first.
   - Link diagnostics: `tools/linkdiag.py`, `tools/secdiff.py`, `tools/fnorder.py`,
     `tools/reorder_defs.py`, `tools/secgaps.py`, `tools/outline.py`,
     `tools/trimincs.py`, `tools/poolmap.py`, `tools/headertry.py`,
     `tools/autoorder.py`, `tools/rodata_blocks.py`, `tools/splitunit.py`.
