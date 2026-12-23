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
- `fn_7F07E308` (makes the query object): in OPCODE's `Container::Add(float)`
  the parameter is in the stack frame in the original and in a register in
  ours. Tried: `IR()` as a reference and a pointer cast, a union, a local copy.
- `fn_7F080D24` (moving sphere): 9 instructions too many (register pressure:
  `bHit` is in `r15` in the original and in the frame in ours; the original
  forms `&vPlaneNormal` again at its use, ours keeps it in `r19`). The three
  functions beside it matched once locals went to the right kind of call:
  through an inline helper (`TVector4::DotProduct3`) the local's address is
  formed again, straight to a function it comes from a saved register, and a
  reference local (`TUnk7F07F25CHits &rHits = oHits;`) keeps one for all uses.
