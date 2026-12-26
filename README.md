# Nicktoons: Battle for Volcano Island (GameCube) decompilation

A finished matching decompilation of *Nicktoons: Battle for Volcano Island*
for the Nintendo GameCube (USA, `GU6E78`). The source code compiles, with the
game's original compiler, to files byte-identical to the ones on the disc.

No game files are included. You need your own copy of the game.

| | |
|---|---|
| Version | USA, `GU6E78`, revision 0 (`Nicktoons06`) |
| `sys/main.dol` SHA-1 | `d7edf43050f2f751f4af1bbae3a2239638b345a3` |
| `files/vmtext.bin` SHA-1 | `4765439b4604adc481d5a6381ad07251d0e47cd9` |
| Developer / engine | Blue Tongue Software, "Toshi" engine; FMOD sound, Bink video, OPCODE collision |
| Compiler | SN Systems ProDG for GameCube (`ngccc`, GCC 2.95, C++, `libsn` 58) and `ngcld`, **not** Metrowerks. Nintendo's SDK inside it was built with Metrowerks. |

## Status

Finished:

- **Every function of the game and its engine matches:** 10,969 functions in 694 files (548 of the
  game, 146 of the engine), all built from source.
- Nintendo's SDK and the middleware (FMOD, Bink, OPCODE, SN's `libsn`) stay as original bytes, on
  purpose. They are 30% of the code.
- **The game can be changed:** code and data can grow or move. See [`docs/modding.md`](docs/modding.md).

About the names: the disc has none for functions and variables. They come from other Toshi games'
decompilations, from texts in the game, or only describe what the code does
([`docs/toshi_engine.md`](docs/toshi_engine.md) says which). 98 functions, nearly all
empty or returning a constant, still have an address as their name, and so do a class, 2 files
and 5 class variables. About 200 variables are called `Unused` because nothing reads them. 2.8 KB
of texts and constants that no code refers to come from the original's bytes.

## What is where

| Folder | What it holds |
|---|---|
| `src/game`, `include/game` | The game: characters, enemies, levels, menus, sound, cameras |
| `src/toshi`, `include/toshi` | Blue Tongue's Toshi engine: files, memory, textures, models, particles |
| `include/dolphin` | Names for Nintendo's drawing library |
| `config/GU6E78` | Addresses and names (`splits.txt`, `symbols.txt`), build settings, and the log of every try at a function |
| `docs` | Notes on the compiler, the engine and the workflow ([index](docs/README.md)) |
| `tools` | Build, checks, renaming, finding a match. `tools/archive` holds retired ones |

## The unusual part: vmtext.bin

`main.dol` holds startup, `libsn`, Nintendo's SDK, and low-level code, while
most game and Toshi engine code lives in `files/vmtext.bin` (2.0 MB). At
startup the game uses Nintendo's VM library (virtual memory backed by ARAM) to
map `vmtext.bin` at `0x7F004000` (`src/game/initvm.c`).

The tools here expect one executable, so `tools/vmdol.py` makes a combined DOL:
`main.dol` with `vmtext.bin` added as three extra sections: its code (`.vmtext`),
and the GCC constructor and destructor lists at its end (`.ctors` at `0x7F1EB220`,
`.dtors` at `0x7F1EB780`), which are data. The build operates on that file, and
its last step splits it back into `main.dol` and `vmtext.bin` and verifies both.

## Building

Requirements: Linux, Python 3, `ninja`, `git`, and Rust (`cargo`) to build the
patched decomp-toolkit. Everything else (compilers, binutils, objdiff, wibo) is
downloaded into `build/` by the build.

1. Extract your disc (for example with Dolphin: right-click the game,
   Properties, Filesystem, Extract Entire Disc). Put or link the extracted
   folder (with `sys/` and `files/`) at `orig/GU6E78/disc`, and link the two
   code files:
   ```sh
   ln -s disc/sys orig/GU6E78/sys
   ln -s disc/files orig/GU6E78/files
   ```
2. Build the patched decomp-toolkit: `tools/build_dtk.sh`
3. `python3 configure.py && ninja`
4. Optional: `git config core.hooksPath "$PWD/tools/githooks"` so commits made
   by coding agents record the agent and model (`Agent:` trailer).

A successful build ends with:

```
build/GU6E78/main.dol: OK
build/GU6E78/vmtext.bin: OK
```

## Running the rebuilt game

`tools/run_dolphin.sh [SECONDS]` makes a disc folder in `build/GU6E78/disc`
with the rebuilt files and boots it in Dolphin without a window, dumping video
frames. It needs `dolphin-emu-nogui` on `PATH`.

## Working on it

- **Change the game:** [`docs/modding.md`](docs/modding.md).
- **Change the source and keep the match:** [`docs/matching_workflow.md`](docs/matching_workflow.md).
- `build/GU6E78/asm/` has the disassembly of everything, and `build/GU6E78/progress.html` shows every
  function on one page. `objdiff.json` is made for [objdiff](https://github.com/encounter/objdiff).
- `docs/dtk/splits.md` and `docs/dtk/symbols.md` describe the formats of `splits.txt` and `symbols.txt`.
- `tools/trbdump.py` shows what the game's data files hold.
- `tools/m2c.sh FUNCTION` turns a function's assembly into a first C draft. It needs m2c:
  `python3 -m venv .venv && .venv/bin/pip install git+https://github.com/matt-kempster/m2c.git`.
- Ghidra: import `main.dol` with the
  [GameCube Loader](https://github.com/Cuyler36/Ghidra-GameCube-Loader) and run
  `tools/ghidra/AddVmtext.java` to add `vmtext.bin`.

## Credits & Thanks

This project builds directly on the toolchain and workflows developed for the
*Nicktoons Unite!* decompilation, along with open-source tools and community
resources. See [`CREDITS.md`](CREDITS.md) for full acknowledgments.

## License

The project's own work is dedicated to the public domain under CC0 1.0 (see
`LICENSE`). Parts of the build system and the dtk patch come from
[dtk-template](https://github.com/encounter/dtk-template) and the Bustin' Out and
Dragon Ball Z: Sagas decomps, which are also CC0.
