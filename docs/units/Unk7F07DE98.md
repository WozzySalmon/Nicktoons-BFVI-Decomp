# Unit notes: `game/Unk7F07DE98.cpp`

The collision meshes of a model and the queries against them, which OPCODE
does (`include/opcode/Opcode.h`). Unite's `Unk7F064A8C` is the same file with
another version of OPCODE. Its data is linked up; one function is left:

- `fn_7F07F25C` (sphere): `FRAMEGAP`. Exact except for 16 untouched bytes of
  the frame before `vWorld` (sp+0xC8). `fn_7F080D24` beside it has two vectors
  at that place, `vWorld` and `vPlaneNormal`; this one probably declares the
  second as well and never uses it.
