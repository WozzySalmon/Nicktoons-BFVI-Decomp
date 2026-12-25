# Nicktoons: Battle for Volcano Island (GameCube, GU6E78) decompilation

Matching decomp: source that compiles with SN Systems ProDG (GCC 2.95) to the
retail `main.dol` and `files/vmtext.bin` byte for byte.

## Documentation map

- [`README.md`](README.md) — setup, build requirements, and current progress.
- [`docs/compiler.md`](docs/compiler.md) — ProDG toolchain versions, flags, and external ProDG references.
- [`docs/prodg_notes.md`](docs/prodg_notes.md) — index/router to split ProDG (GCC 2.95) topic files under [`docs/prodg/`](docs/prodg/INDEX.md) (`grep -i <keyword> docs/prodg/INDEX.md` first, then read only the matching slice).
- [`docs/toshi_engine.md`](docs/toshi_engine.md) — Toshi engine conventions (`TClass` macros, generated stubs, `TSingleton`, `TRef`, `.rodata` `"bad_alloc"`, core types).
- [`docs/unit_notes.md`](docs/unit_notes.md) — router to per-unit notes under [`docs/units/`](docs/units/README.md) (`docs/units/<UNIT>.md`, mirroring `src/` for active `NonMatching` units).
- [`docs/swarm.md`](docs/swarm.md) — the model swarm (`tools/swarm/`): running it, its gate, the review checklist.
- [`docs/dtk/`](docs/dtk/) — upstream `dtk-template` format references (`splits.md`, `symbols.md`, and Metrowerks SDK-only notes).

## Commands

- **Build and verify:** `python3 configure.py && ninja` — must end with
  `build/GU6E78/main.dol: OK` and `build/GU6E78/vmtext.bin: OK`.
- **Rebuild patched dtk** (after changing `tools/dtk-prodg.patch`): `tools/build_dtk.sh`.
- **Boot rebuilt game:** `tools/run_dolphin.sh [SECONDS]` (headless Dolphin; dumps
  frames to `~/.local/share/dolphin-emu/Dump/Frames`).
- **Dashboard:** port 8001 on pi's Tailscale address (`tailscale ip -4`) on the tailnet
  (stats, trend, who matched what, what's left, tokens, milestones, work list).
  `tools/dashboard.py` builds it; systemd rebuilds it after every `ninja`
  (`tools/dashboard_install.sh`). Trend data: `tools/progress_history.py`
  (`backfill` rebuilds past days). Hand-written milestones: `docs/milestones.md`.
- **First C draft of a function:** `tools/m2c.sh FUNC` (m2c in `.venv`, GCC C++ mode).
- **Manual ProDG compile:**
  `SN_NGC_PATH=build/compilers/ProDG/3.9.3 build/tools/wibo build/compilers/ProDG/3.9.3/ngccc.exe -O2 -c x.cpp -o x.o`,
  then `build/binutils/powerpc-eabi-objdump -d x.o`.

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

## Layout of the binary

- `.vmtext` (`0x7F004000`, 2.0 MB): `files/vmtext.bin`, most game and Toshi
  engine code, mapped at startup by Nintendo's VM library (`fn_80041BE0`).
- `.ctors` (`0x7F1EB220`, 335 entries) and `.dtors` (`0x7F1EB780`, 303 entries):
  data sections at the end of `vmtext.bin`.
- `.init` / `.text` (`0x80003100` / `0x800034A0`): `main.dol` code (startup,
  libsn, Nintendo SDK, some engine code).
- `.rodata` `0x80042C60`, `.data` `0x8007C140`, `.bss` `0x800AD4A0`,
  `.sdata` `0x80135080`, `.sbss` `0x80136180`, `.sdata2` `0x801369A0`.
- `r13` = `_SDA_BASE_` = `0x8013D080` (`.sdata`, `.sbss`, and `.sdata2` are
  reached through `r13`).
- The build operates on `orig/GU6E78/main_vm.dol` (created by
  `tools/vmdol.py merge`), referenced by `config/GU6E78/config.yml`.

## Scope

Decompile the game and Blue Tongue's Toshi engine (almost all in `.vmtext`).
Leave Nintendo's SDK, `libsn`, FMOD, Bink, OPCODE, and the C runtime as
original bytes unless game code strictly needs a minimal header/declaration.

Middleware in `.vmtext` (split out under `lib/`, out of scope):
- **OPCODE / Ice** (collision library): `lib/opcode` (`0x7F0B0C54`–`0x7F0BE9A4`,
  from `Ice::Container` through `Opcode::Collider`).
- **Bink video & FMOD + Ogg Vorbis:** `lib/vmtext_libs` (`0x7F192FF4`–`0x7F1EB220`).
  The engine files between the last static constructor (`0x7F18D968`) and there
  are in scope.

## Rules

- **Never commit game files:** the ISO, `IPL.bin`, `BFVI_Extracted_files/`,
  anything in `orig/GU6E78/` except `.gitkeep`, or anything in `build/`.
- **Keep the build green:** never commit a change that breaks the `OK` check
  unless the user explicitly asks.
- **Commits name their agent:** every agent here commits as the same git
  user, so `tools/githooks/prepare-commit-msg` adds `Agent: <agent> (<model>)`
  and `Orca-Session: <chat ID>` lines to each commit an agent makes (on in
  this clone through `core.hooksPath`; never skip or strip them). See who
  made what: `git log --format='%h %(trailers:key=Agent,valueonly) %s'`.
- **Limit dtk memory:** run dtk with `ulimit -v` when testing new configs
  (ProDG code has triggered runaway loops/allocations in upstream dtk).
- **Unique symbol names:** every symbol in `symbols.txt` must be unique
  (duplicate names send linker branches to the wrong copy). The one exception
  is a template vtable the original has twice (see `docs/prodg_notes.md`).
- **One definition per class:** before writing a class in a `.cpp`, look for it
  in `include/` and add what's missing there. A header must compile when it is
  the only include.
- **Evidence-based naming:** rename a symbol in `symbols.txt` only once its own
  code proves what it is — never from caller guesses alone. Name C library
  functions only from a byte-for-byte newlib 1.8.2 match (`tools/libc_match.py`)
  or written proof from its disassembly.
- **No codegen hacks:** never use `volatile` locals (non-MMIO), register pins
  (`register ... asm("rN")`), `noinline`, `#pragma optimize`, inline-asm
  barriers, or per-file/per-method compiler flag overrides to force a match.
  Write clean, natural C++ (the game was built with `-ffast-math`, so also
  `a < b`, never `!(a >= b)`: `docs/compiler.md`); if a function is still off by
  a few instructions, leave it `NonMatching` with a note instead of faking a
  match.
- **Unused locals only as marked `DEADLOCAL`s:** an unused local (one no
  instruction touches) that recreates a gap in the original's stack frame is
  allowed (owner's decision, 2026-12-24) only when the whole function is
  `VERIFIED` with it, with a plain engine type and a `// DEADLOCAL:` comment
  above it: the gap's size, and that type and name are guesses. Look for a
  real source first (a temporary, an inline's local). If the function still
  differs with it, don't add it: leave a `// FRAMEGAP:` comment at the spot and
  log it `parked`. Lists: `rg DEADLOCAL src/`, `rg FRAMEGAP src/`. A value
  computed and not used is written only when the owner says yes to that one,
  with a `// DEADCODE:` comment that says why the original had it (so far:
  AFairy's `fForward`, `~AButtonPrompt`'s `rButton`, `bFound` in the entity
  system's two table loops, `ATrophyPicture::Tick`'s last `fScale` and
  `LoadFromFile`'s `bLoaded` and `TString8::GetWritableBuffer`'s write-back,
  2026-12-24). Any other dummy (a dead read, `x++; x--;`, an
  empty loop) is not written: `// DUMMYLOCAL:` at the spot, saying what matched.
- **Keep docs separated:** keep `CLAUDE.md` to durable repo-wide facts and
  rules. Put general ProDG compiler/linker rules in `docs/prodg/` (and update
  `docs/prodg/INDEX.md` with `tools/prodg_index.py --fix`), engine-wide Toshi
  conventions in `docs/toshi_engine.md`, and active `NonMatching` per-unit
  blockers/layout notes in `docs/units/<UNIT>.md` (delete once `Matching`).
  When a discovery applies across games, also add an atomic note to
  `/root/projects/decomp-vault`.

## Tools on this machine (pi)

- **Shared decomp Obsidian vault:** `/root/projects/decomp-vault` (start from
  `_Index.md` or search on demand with `rg`; never auto-load the whole vault).
- **Sibling GameCube Toshi decomp (same ProDG/Toshi lineage):**
  - Nicktoons Unite! (`GNOE78`): `/root/projects/Nicktoons_Unite_Decomp`
- **Reference Toshi decomps (PC/MSVC):**
  - OpenBarnyard (Toshi 2.0): `/root/tools/OpenBarnyard`
  - OpenJPOG (Toshi 1.0): `/root/tools/OpenJPOG`
  - OpenToshi (de Blob): `/root/tools/OpenToshi`
- **newlib 1.8.2 source:** `/root/tools/newlib/src/newlib-1.8.2`
- **Ghidra project:** `/root/tools/ghidra_proj/NicktoonsBFVI.gpr` (`main.dol` +
  `vmtext.bin`, analysed; headless imports need
  `-loader GameCubeLoader -loader-autoloadMaps false`).
- **Dolphin:** built from source in `/root/tools/dolphin-src`; `dolphin-emu`,
  `dolphin-emu-nogui`, and `dolphin-tool` are in `/root/.local/bin`.
- **decomp-permuter:** `/root/tools/decomp-permuter`.
