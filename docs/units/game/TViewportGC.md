# game/TViewportGC: BeginSKU

`TViewport::BeginSKU` (`fn_7F187498`) differs at the first writes of the clear quad to
the FIFO. The same place is open in Nicktoons Unite! (2026-12-24, by Claude and Gemini 4
Neon).

- With the depth (`lbl_80135754`) read directly in the helper, the first scheduling pass
  already gives the original's order for all 28 instructions (Neon). The second pass
  breaks it: the load of 0.0f and the load of the first colour byte both have priority
  42, and the byte has more dependents (24 against 11).
- With the depth by const reference, 0.0f has 44 and comes first, but the depth then
  waits two cycles for the first write, one too many: 6 differ.
- So 0.0f needs priority 43 without that wait, or the colour bytes fewer than 11
  dependents (they would have to be const memory, although GetBackgroundColor writes
  them).

Not the answer: about 8,000 forms of helpers, macros, volatile and const variants, the
colour worked out elsewhere, coordinates in variables, a never-true test between any two
of the writes (46 or more differ).
Astra: 72 constructors of a const colour, 126 ways to return or read it as one struct and
240 forms of the FIFO and channel writes, none under 6. The three loads of the colour
bytes are marked as plain scalars (`mem/f`) in the first scheduling pass, but no longer
in the second (their address was rewritten to `r1`), which is where the first byte gets
its 24 dependents.
