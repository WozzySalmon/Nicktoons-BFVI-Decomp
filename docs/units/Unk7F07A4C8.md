# game/Unk7F07A4C8 (TUnk80135250)

All functions match; the unit can't link because of their order.

- The original has `ACollisionFunctor`'s seven inline virtual functions
  (`0x7F07A97C`-`0x7F07A9AC`) after the `T2DList<TUnk7F07A048>` functions, so
  they are inline in the class in the original, and this is the first unit
  whose vtable needs them. There is no vtable of `ACollisionFunctor` itself.
- Defined `inline` in this file they are not written out at all (the class's
  first virtual function that isn't inline, `HitIgnorableObject`, is in another
  unit). With `#pragma implementation` the class's vtable would come too.
  Without `inline` they come before the list's functions.
- What would fix it: a way in `tools/prodg_cc.py` to leave out a class's
  vtable that has no name in the unit's ranges.
