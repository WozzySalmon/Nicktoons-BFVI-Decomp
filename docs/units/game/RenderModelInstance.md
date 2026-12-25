# game/RenderModelInstance: RenderModelInstance

One place differs, after the test whether a mesh is an `ASkinMeshHAL`: the original has
`adde r28; mr r0,r28; cmpwi r0,0; beq`, a copy of the flag that `combine` didn't join
with its test (2026-12-24, by Claude and Gemini 4 Neon).

Neon found what does that, verified with a dummy (269 of 269): between the copy and its
test there was a check that is never true and that only `combine` can work out, and it
set the copy (or left an inline with another `return`):

    bSkin = ...IsExactly(&ASkinMeshHAL::ms_oClass);
    TBOOL bCheck = bSkin;
    if (bSkin & 2) // any test of bits that a 0 or 1 doesn't have
        bCheck = TFALSE;
    if (bCheck)

Both parts are needed: the label ends the block, and the second value of the copy keeps
`combine` from following it. About 20 different checks give the same bytes (`& 2`,
`>> 1`, `/ 2`, `& ~TTRUE`, `(TUINT8)b != b`, ...), so which one was real can't be told.
Not possible: `b < 0` (its compare with 0 swaps cr3 and cr4 later), `b > 1` (stays in the
code), a check of the model's flags (their load moves up).

GPT-6.3 Astra tried 600 mixes of repeated `bWorld` guards and conditional assignments (3
lined up at best) and 254 checked casts and null tests of the class or the mesh through an
inline (16 at best): a cast like OpenBarnyard's `TDynamicCast` leaves its pointer test in
the code.
