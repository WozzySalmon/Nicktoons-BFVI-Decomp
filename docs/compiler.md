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

`configure.py` defaults to `ProDG/3.7` (`PRODG_VERSION`), matching *Nicktoons Unite!*.
Test new matches across versions with `tools/fncmp.py ... -v all` whenever a
codegen discrepancy appears.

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
    (`game/Unk7F0C7868`, `game/Unk7F0933C8`, `game/Unk7F179638`, ...).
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
