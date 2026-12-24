# game/ABubbleStreams: FindHit

`ABubbleStreams::FindHit` doesn't match. Two things are missing (2026-12-24, by
Claude and Gemini 4 Neon):

- **32 bytes of the frame** (two `TVector4`, 0x48 and 0x58) that nothing uses, before
  the loop's vectors. They are in the loop's scope or outside it: vectors in a closed
  block before the loop give their space to `vNext` (Neon). With two unused vectors
  only r23 and r24 are swapped.
- **About 7 instructions at GCSE time** that are gone later. The two registers hold
  hoisted values with the same priority, so the order in GCSE's hash table decides.
  341 instructions make 171 buckets, and there the wrong one comes first; 348 to 359
  (175 to 179 buckets) are right, so are 364 to 367 and 372 to 379. Fewer than 308
  would be too, which the function can't reach.

Right after the loop, before `m_pHit = TNULL`, anything that adds them gives the
exact code: a test that is never true with any body, or the two lines after it written
five times or more. So the bytes say how much was there, not what. All of that is a dummy
and isn't written.

Not the answer: headers (they shift `.LC31`, which needs 100 or more), helpers for the
position, a setter for the hit, named locals (cse removes them before GCSE), one `pHit`
for the whole function, flags around the loop, other spellings of the vector operators.
