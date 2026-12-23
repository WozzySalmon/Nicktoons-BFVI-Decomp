# `game/Unk7F0CF19C.cpp` (AEnemyBehaviour)

Everything matches except `UpdateEnemyList` (324 of 327 instructions), which
also keeps the unit from linking.

**Blocker:** the original has two registers for the loop's node: `r31` (the
iterator's value from the loop test) and `r30` (a copy, `mr r30,r31`). The first
half of the loop, up to the line-of-sight test, uses `r30`, the rest `r31`. Ours
uses one register. A useless read of `pNode->m_fFrustration` in the arm for an
enemy out of sight (after `m_fLostTime` grows) makes ours the same except for the
read itself, so the original's source mentions the node there once more in a way
that leaves no code. Tried without success: other loop headers, a reference or
second pointer for either half, `it++`, locals for the times, each `if` turned
around, `IsLinked()` before `Remove()`.
