# Unk7F0D2C6C (`AEnemySchedule`)

Everything matches except `StartTask` (`fn_7F0D2F14`): the code is the same, but
the compiler merges the ends of the cases ("cross-jumping") in other places.

- The original keeps the first `return TFALSE` (after case 11's
  `OnTaskFailed(11)`) and case 1's `OnTaskFinished(1, TFALSE)`, and the later
  cases jump there. Ours keeps the ones of case 8, the last.
- `return TTRUE` is at the end of the function in both.
- Tried: every mix of `break` and explicit returns (a search from 64 starting
  points), every mix of `if (x) { ...; break; } return TFALSE;` and `if (!x)
  return TFALSE;` over the eight places, and the permuter. With all of the
  first form the function has the right number of instructions (457).
