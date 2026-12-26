# Compiler notes

## What built the game

- **Game and engine code: SN Systems ProDG** for GameCube. `main.dol` contains
  `"Please See the ProDG manual"` and SN's debugger stub (`libsn`). ProDG's
  compiler `ngccc` is GCC 2.95 with SN changes; its linker is `ngcld`.
- **The code is C++.** Virtual function tables have GCC 2.95's layout: each
  entry is `{short delta; short index; void* pfn}` (8 bytes), and slot 0 is
  empty. Destructors use GCC 2.95's "in-charge" flag (`2` / `3`).
- Source paths left in the binary include `Z:/Nicktoons06/Source/Startup/initvm.c`,
  `Z:/Toshi/Source/TRender/TGFX_GC.c`, `Z:/Nicktoons06/Source/Sound/ASimpleVOManager.cpp`,
  and `Z:/Nicktoons06/Source/Sound/ASoundManager.cpp`, so startup and some
  low-level renderer files are C while game and Toshi code is C++.
- **Nintendo's SDK** (OS, GX, DVD, VM, etc., in `main.dol`, Nov/Apr 2004 release
  builds) was built by Nintendo with Metrowerks CodeWarrior.
- **FMOD** (`C:/pc/src/sound/fmod/...`, with Ogg Vorbis), **Bink**, and
  **OPCODE / Ice** came as prebuilt libraries. FMOD and Bink live in
  `lib/vmtext_libs` (`0x7F192FF4`–`0x7F1EB220`), and OPCODE/Ice is split out as
  `lib/opcode` (`0x7F0B0C54`–`0x7F0BE9A4`).

**C files:** the game has three, in `main.dol` (`game/initvm.c`, `game/DiscErrorText.c`,
`toshi/TGFX_GC.c`). `configure.py`'s `cflags_game_c` gives them `-O2 -ffast-math -fno-common`:
their globals are in the files' own `.bss` and `.sbss`, not in the common area at the end.
They were C, not C++: see `docs/prodg/rodata_linker.md`, "C files".

## Which ProDG version

`main.dol` prints `<< libsn version %d >>` with **58** (the value at
`0x80091CB4`), the exact same `libsn` version as *Nicktoons Unite!* (`GNOE78`).
The build's compiler pack (`build/compilers/ProDG/`) has:

| Folder | `cc1.exe` version |
|---|---|
| 3.5 | GCC 2.95.2 GameCube BUILD V1.37 |
| 3.5b140 | GCC 2.95.2 SN BUILD v1.40 |
| 3.7 | GCC 2.95.2 SN BUILD v1.46 |
| 3.8.1 | GCC 2.95.2 SN BUILD v1.54 |
| 3.9.3 | GCC 2.95.3 SN BUILD v1.76 |

**The game code was built with 3.9.3, or a version close to it that we don't have** (`PRODG_VERSION` in `configure.py`; the
tools read it from there). Until 2026-12-23 the project used 3.7, like
*Nicktoons Unite!*. The evidence:

- All 10,942 functions of `src/` were compiled with both: none that matches with
  3.7 stops matching with 3.9.3, and every function that differs between the two
  is better with 3.9.3. `fn_7F07E308` (OPCODE's `Container::Add(float)`) went
  from 60 differing instructions to 0 and `ABINKMoviePlayer::PlayMovie` from 2
  to 0, both with plain source; `TParticleSystem::Create` from 78 to 36.
- What differs is a float read as an integer (`(TUINT &)fValue`,
  `*(TINT *)&fValue`): 3.9.3 gives each its own stack slot, made in the order of
  the code. The older versions keep the float in a register and use one shared
  slot. See `docs/prodg/stack_frames_temps.md`.

- *Nicktoons Unite!* says the same (tested 2026-12-23 on a copy, without its
  `-g`, which 3.9.3's assembler can't take): 0 of 15,646 functions worse,
  `Unk7F0379D8` from 58 to 5 and `fn_7F21EAB0` from 102 to 20.

It went unseen because 3.9.3 failed on every unit with `__asm__("fn_...")` names
("Unrecognised opcode .l_f"): it writes a label `.L_fNAME_s:` before each
function, and a name given with `__asm__` puts GCC's `*` into it, which NgcAs
can't read. `tools/prodg_cc.py` (`fix_function_labels`) takes the `*` out.

Two other differences of 3.9.3: its dump files (`-da`) are called
`x.1A2B.TMP.greg`, not `x.i.greg`, and an object has only the sections the file
uses (so `gcc2_compiled.` is undefined in a file without code; harmless).

## Flags

`configure.py` passes `-O2 -fno-weak -frepo -fno-implicit-inline-templates` for
game code, carried over from *Nicktoons Unite!* (same studio, engine, and `libsn` 58):

- **Optimization:** `-O2 -ffast-math`.
- **`-fno-weak`:** needed so vtables go to `.rodata` instead of `.gnu.linkonce.d.*`.
- **`-frepo`:** template repository handled via `tools/prodg_cc.py` (use
  `cflags_game_norepo` only when a unit's template static data members are
  common symbols with a sentry counter in the original).
- **`-fno-implicit-inline-templates`:** keeps non-owned inline template
  functions as external references instead of local copies.
- **Small data:** ProDG's default 8-byte threshold (`r13` reaches `.sdata`,
  `.sbss`, and `.sdata2`).
- **RTTI:** off (ProDG default; vtable slot 0 is empty).
- **`-ffast-math`:** the whole game was built with it. The evidence:
  - The original never branches with `bge`/`ble`/`bns` after `fcmpu`. Plain
    `-O2` gives those for every `a < b` or `a > b`; with the flag the same
    source gives the original's `cror`+`bso`.
  - Float `while` loops test the exact reverse at the top (`cror`+`bso`) of what
    they test at the bottom (`blt`/`bgt`). Only the flag can do that
    (`game/AEntityOctree`, `game/AFXCompositionInstance`, `toshi/TSkeleton`, ...).
  - `fB * fB - 4.0f * fA * fC` in `TMath::SphereVsLine` and
    `0.5f * fSpeed * fSpeed / fGravity` in `AAIJumpTrajectory::CheckValidJump`
    match only with the flag: it moves the constants of a product around.
  - No matched function in the game contradicts it: over 7,600 match with it.

  So write float code the natural way: `a < b` (never `!(a >= b)`), plain
  `while` loops, textbook formulas. Advice in `docs/prodg/` to write
  `!(a >= b)` is from before this was known.
- **Pass-switch flags (`-fno-*`) are not evidence:** never use per-unit
  `-fno-rerun-loop-opt`, `-fno-sched-interblock`, etc. to force a match.

## Useful references

- *Nicktoons Unite!* decomp (`/root/projects/Nicktoons_Unite_Decomp`, same
  studio, Toshi engine, ProDG GCC 2.95, `libsn` 58)
- The Sims: Bustin' Out decomp (ProDG, C++):
  https://github.com/daftblazer/bustin-out-decomp
- Dragon Ball Z: Sagas decomp (ProDG 3.9.3, C):
  https://github.com/thebabyhippo303/dbzsagas-decomp
- LEGO Star Wars decomp (ProDG game code, Metrowerks SDK):
  https://github.com/ellierocks767/lsw1-decomp
