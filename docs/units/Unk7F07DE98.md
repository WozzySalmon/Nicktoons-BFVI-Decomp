# Unit notes: `game/Unk7F07DE98.cpp`

The collision meshes of a model and the queries against them, which OPCODE
does (`include/opcode/Opcode.h`). Unite's `Unk7F064A8C` is the same file with
another version of OPCODE.

What is left (all written):

- `fn_7F07F25C` (sphere): `FRAMEGAP`. Exact except for 16 untouched bytes of
  the frame before `vWorld` (sp+0xC8). With a dummy `TVector4` there it is
  VERIFIED, so the code is right.
- `fn_7F07ECB8` (ray with hit list): 3 instructions. The three argument moves
  of `Iterator(a_pHits, j)` come in another order (`r3` first in the original).
- `fn_7F0801A0` (step height): 20. `fHeight` and `fRise` have each other's
  registers (`f1`/`f13`).
- `fn_7F07FF74` (point on a line): the first `return TFALSE` keeps its own
  `li r3,0; b` in the original, and `&vLine` is computed again after it.
- `fn_7F07E308` (makes the query object): in OPCODE's `Container::Add(float)`
  the parameter is in the stack frame in the original and in a register in
  ours. Tried: `IR()` as a reference and a pointer cast, a union, a local copy.
- `fn_7F080414` (moving box): 1 instruction short. The original computes
  `&vDirection` again at each use; ours keeps it in a register.
- `fn_7F080D24` (moving sphere): 11 too many; register pressure, `bHit` is in
  `r15` in the original and in the frame in ours.
