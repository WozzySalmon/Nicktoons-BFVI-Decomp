# Nicktoons: Battle for Volcano Island (GameCube, GU6E78) decompilation

Matching decomp: source that compiles with SN Systems ProDG (GCC 2.95) to the
retail `main.dol` and `files/vmtext.bin` byte for byte.

## Documentation map

- [`README.md`](README.md) — setup, build requirements, and current progress.
- [`docs/compiler.md`](docs/compiler.md) — ProDG toolchain versions, flags, and external ProDG references.
- [`docs/prodg_notes.md`](docs/prodg_notes.md) — index/router to split ProDG (GCC 2.95) topic files under [`docs/prodg/`](docs/prodg/INDEX.md) (`grep -i <keyword> docs/prodg/INDEX.md` first, then read only the matching slice).
- [`docs/toshi_engine.md`](docs/toshi_engine.md) — Toshi engine conventions (`TClass` macros, generated stubs, `TSingleton`, `TRef`, `.rodata` `"bad_alloc"`, core types).
- [`docs/unit_notes.md`](docs/unit_notes.md) — router to per-unit notes under [`docs/units/`](docs/units/README.md) (`docs/units/<UNIT>.md`, mirroring `src/` for active `NonMatching` units).
- [`docs/matching_workflow.md`](docs/matching_workflow.md) — how a function is matched, step by step, and the tools for it.
- [`docs/modding.md`](docs/modding.md) — building a changed game, its limits, and `tools/movecheck.py`.
- [`docs/swarm.md`](docs/swarm.md) — the model swarm (`tools/swarm/`): running it, its gate, the review checklist.
- [`tools/archive/`](tools/archive/README.md) — old scratch scripts and drafts, not kept up.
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

## State

Everything matches: all 10,969 functions of the game and its engine, in 694 files that are
all linked from source, the 26 C functions in `main.dol` included. What is left:

- **Names:** 98 functions (nearly all empty or returning a constant), one class
  (`TUnk7F0110B0`), 2 files and 5 class variables keep an address or a number.
- **Data:** about 2.8 KB that no code refers to (texts and constants of removed functions)
  still come from the original's bytes.
- **Plain numbers:** about 170 `case` lines, nearly all real numbers (a line, a slot, a corner).
- **Gaps:** 32 arrays `m_aUnk...` in classes that only exist in memory. Members called
  `m_...Unused...` have a type, and their value when it is on the disc, but no known purpose.

## Changing the code

1. Save `build/GU6E78/report.json` somewhere, edit, run `ninja -k 0`. Its exit code must be 0:
   after a failed link the checksums can say `OK` for the old files.
2. Run the checks: `tools/check_link.py`, `tools/report_diff.py OLD.json build/GU6E78/report.json`,
   `tools/movecheck.py` (nothing may depend on a fixed address),
   `tools/layoutcheck.py` (place, size and starting value of every variable; nothing else
   sees a wrong one while a file is linked from the original's bytes), `tools/syncnames.py`,
   and `tools/tests/test_*.py`.
3. When a function stops matching: `tools/fncmp.py src/game/UNIT.cpp --all -q`, then
   [`docs/matching_workflow.md`](docs/matching_workflow.md) (search tools, diff views,
   the permuter, data ranges, linking).

- Names can change the code: the compiler orders some instructions by a symbol's text.
- **Renaming:** `tools/rename_member.py`, `rename_method.py`, `rename_class.py`, `rename_unit.py`,
  `rename_global.py`, `rename_lib.py` (libraries), then `tools/syncnames.py --apply`. Most only
  show what they would do without `--apply`.
- **Numbers with names:** entity flags and levels of detail (`AEntityFlags`), messages
  (`AEntityIOPacket::MESSAGE_`), attacks (`AAttackMessage::ATTACK_`), AI tasks (`BASETASK_`,
  `ENEMYTASK_`), pickups, enemies, menus and collision masks (`game/APickupTypes.h`,
  `AEnemyTypes.h`, `AMenuIDs.h`, `ACollisionMasks.h`), all texts (`game/ALocaleString.h`),
  buttons (`AInputMap::ACTION_`, `CONTEXT_`), places on the screen (`T2GUIATTACHMENT_`), and
  everything passed to a `GX...` function (`dolphin/gxenum.h`). Use them in new code. Sources of
  the names: [`docs/toshi_engine.md`](docs/toshi_engine.md).
- **What a data file holds:** `tools/trbdump.py Entities/ABob/data.trb` (types and values of a
  settings structure), `tools/trbdump.py --texts [WORD]` (the texts and their names).
- **Constants** that several files read are in `toshi/TMathConstants.h` and `game/AMoveConstants.h`.

## Layout of the binary

- `.vmtext` (`0x7F004000`, 2.0 MB): `files/vmtext.bin`, most game and Toshi
  engine code, mapped at startup by Nintendo's VM library (`fn_80041BE0`).
- `.ctors` (`0x7F1EB220`, 335 entries) and `.dtors` (`0x7F1EB780`, 303 entries):
  data sections at the end of `vmtext.bin`.
- `.init` / `.text` (`0x80003100` / `0x800034A0`): `main.dol` code: startup,
  libsn, Nintendo's SDK, and at the end (`0x80041B7C`) the game's three C files,
  `game/initvm.c`, `game/DiscErrorText.c` and `toshi/TGFX_GC.c`.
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
