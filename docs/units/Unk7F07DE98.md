# Unit notes: `game/Unk7F07DE98.cpp`

The collision meshes of a model and the queries against them, which OPCODE
does (`include/opcode/Opcode.h`). Unite's `Unk7F064A8C` is the same file with
another version of OPCODE. Its data is linked up; two functions are left:

- `fn_7F07F25C` (sphere): `FRAMEGAP`. Exact except for 16 untouched bytes of
  the frame before `vWorld` (sp+0xC8). `fn_7F080D24` beside it has two vectors
  at that place, `vWorld` and `vPlaneNormal`; this one probably declares the
  second as well and never uses it.
- `fn_7F07E308` (makes the query object): in OPCODE's `Container::Add(float)`
  the parameter is in the stack frame in the original and in a register in
  ours. The same open problem as `TParticleSystem::Create`: every float read as
  an integer has a stack slot of its own. Tried: `IR()` as a reference and a
  pointer cast, a union, a local copy, a reference made before the branch.
  Reading it as `*(volatile TUINT *)&a_fEntry` in `Container::Add(float)`
  gives all 108 instructions (fncmp `VERIFIED`), so nothing else in the
  function is wrong; it is a banned hack, so it is not used. 15 plain forms
  (const parameter, const reference, inline `IR()` by reference, pointer and
  const reference, one-word structs, a template store, a float store) don't.
