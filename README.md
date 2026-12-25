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

- The build splits `vmtext.bin` into 691 game and engine units plus `lib/opcode`
  and `lib/vmtext_libs`, and `main.dol` into 12 objects, relinks them with the
  original SN linker, and both files come out byte-identical.
- **Every function of the game and its engine matches:** all 10,969 in objdiff's
  strict mode (1,581,940 bytes), and all 694 files are linked from source. 26 of the
  functions are C and in `main.dol`: they start the console and bring `vmtext.bin` in.
- 9,903 of the 10,001 functions that the developers wrote have a name. The other 98 (nearly all
  are empty or return a constant), a class and 2 source files keep an address or a number. So do
  5 class variables; about 200 variables are called `Unused` because nothing reads them. The
  library functions that the game calls have Nintendo's, FMOD's and Bink's names
  (`docs/toshi_engine.md` says where all these come from). Many names
  only describe what the code does: the developers' own aren't on the disc.
- With the SDK and the middleware, which stay as original bytes, that is 70.26%
  of all code.
- About 99% of the game's own data comes from source too. The other 2.8 KB are texts and
  constants that no code refers to: the original linker left their functions out.
- Units marked `Matching` in `configure.py` are linked from source, with their
  data; every other unit is linked from the original bytes. Functions count as
  matching only in objdiff's strict mode (`functionRelocDiffs=all`).
- `ninja` prints the current numbers at the end of every build, and
  `build/GU6E78/progress.html` shows them per function.
- The disc has no symbol map. Initial function boundaries come from Ghidra
  (`fn_ADDRESS`) until named by hand or stub generation.
- Scope: the game and its Toshi engine. Nintendo's SDK and middleware (FMOD,
  Bink, OPCODE, SN's libsn) stay as original bytes unless game code needs them.

## The unusual part: vmtext.bin

`main.dol` holds startup, `libsn`, Nintendo's SDK, and low-level code, while
most game and Toshi engine code lives in `files/vmtext.bin` (2.0 MB). At
startup the game uses Nintendo's VM library (virtual memory backed by ARAM) to
map `vmtext.bin` at `0x7F004000` (`fn_80041BE0`).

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

- `build/GU6E78/asm/` has the disassembly of every object.
- `config/GU6E78/splits.txt` assigns address ranges to source files, and
  `config/GU6E78/symbols.txt` names symbols. `docs/dtk/splits.md` and
  `docs/dtk/symbols.md` describe both formats.
- Add a file to `configure.py` as `Object(NonMatching, "path.cpp")` inside a
  `GameLib(...)`, and switch it to `Matching` once the whole object matches.
- `objdiff.json` is generated for [objdiff](https://github.com/encounter/objdiff).
- `build/GU6E78/progress.html` is an offline function-level progress heatmap
  generated on every build by `tools/progress_map.py`.
- `tools/m2c.sh FUNCTION` turns one function's assembly into a first C draft
  with m2c. Install m2c once with
  `python3 -m venv .venv && .venv/bin/pip install git+https://github.com/matt-kempster/m2c.git`.
- Ghidra: import `main.dol` with the
  [GameCube Loader](https://github.com/Cuyler36/Ghidra-GameCube-Loader) and run
  `tools/ghidra/AddVmtext.java` to add `vmtext.bin`. `tools/ghidra/ExportDtkSymbols.java`
  exports Ghidra's functions in `symbols.txt` format.
- See [`docs/README.md`](docs/README.md) for the full documentation index.

## Credits & Thanks

This project builds directly on the toolchain and workflows developed for the
*Nicktoons Unite!* decompilation, along with open-source tools and community
resources. See [`CREDITS.md`](CREDITS.md) for full acknowledgments.

## License

The project's own work is dedicated to the public domain under CC0 1.0 (see
`LICENSE`). Parts of the build system and the dtk patch come from
[dtk-template](https://github.com/encounter/dtk-template) and the Bustin' Out and
Dragon Ball Z: Sagas decomps, which are also CC0.
