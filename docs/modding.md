# Changing the game

The source builds the original byte for byte, and since 2026-12-26 also a game whose code or data
has another size: nothing depends on where a thing is in memory any more.

## Build and run a changed game

```sh
git checkout -b my-change        # the main branch has to keep matching
python3 configure.py --non-matching && ninja    # without the comparison with the original
tools/run_dolphin.sh 60          # boots build/GU6E78/main.dol and vmtext.bin in Dolphin
python3 configure.py             # back to the matching build
```

An example is the branch `highjump`: one factor in `APlayerEntity::OnEnterState`, and a function that
writes the height of each jump to Dolphin's log with `OSReport`.

Many numbers aren't in the code but in the game's data files (speeds, damage, colours):
`tools/trbdump.py Entities/Players/data.trb` shows them.

## Before you change much

- **Limits:** the game's code (`vmtext.bin`) can be 4 MB (it is 1.9 MB; `game/initvm.c` checks it). The rest
  takes memory away from the game, which has 24 MB in all. The small variables (`.sdata`, `.sbss`,
  `.sdata2`) can be 64 KB together (they are 13 KB).
- **`tools/movecheck.py`** (on a matching build) links the game with every section moved and lists each address
  that stays behind. Run it after a change to `config.yml`, `splits.txt`, `ldscript.ld` or the
  code in `main.dol`. It has to say `0 addresses stay behind`.
- **Compare with the original**, not only for crashes. When 178 small variables of the SDK still
  had fixed places, the game ran well, but all characters were black.

## What had fixed addresses

All in code that is still the original's bytes; the game's own source had one, the end of its code in
`game/initvm.c`. `config.yml` (`add_relocations`) and `ldscript.ld` name them now:

- `__start`: what it clears, the stack, r2 and r13.
- `OSInit` and the threads: the stack and the free memory after it.
- SN's debugger stub at the start of `.text`: about 100 addresses, only used with a debugger.
- The sound and drawing parts of the SDK: 178 accesses to small variables, in pieces of functions that
  dtk takes for gaps because it ends the function before them.

## Playing by script

Dolphin reads a controller from a named pipe: `Pipes/pad` in its user folder, with `Device = Pipe/0/pad` and
lines like ``Buttons/A = `Button A` `` in `Config/GCPadNew.ini`, and `SIDevice0 = 6` in `Dolphin.ini`. Write
`PRESS A`, `RELEASE A` or `SET MAIN 0.5 1.0` to it. Tapping A, with START now and then, goes through the menus and
films into the first level.
