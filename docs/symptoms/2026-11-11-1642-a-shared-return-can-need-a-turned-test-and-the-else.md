# A shared return can need both a turned test and the `else`

Family: flow

**Symptom:** several `return true`s share one block, and the original keeps the first branch's copy (after its
`SetBlendDelta`/`SetFlag`) with the later ones jumping back to it, where cl keeps the last. In
`CTaskSimpleFacial::ProcessPed` (692e80, #266) Android's form, `if (talking) { ...; return true; } else if
(!m_timer.IsSet()) { ... } else if (pAnim) { if (m_timer.IsOutOfTime()) { ...; return true; } return false; } return
true;`, was 33 bytes off, and its timer stores and pops were scheduled differently.

**Seen:** turning the last `pAnim` test round (`else if (!pAnim) return true; else if (m_timer.IsOutOfTime()) { ...;
return true; } return false;`) brought it to 11 bytes, with the right stores but the `!pAnim` returns still going to the
last copy. The `else` of [2026-11-11-1230](2026-11-11-1230-an-else-after-the-first-return-keeps-its-copy-of-the-shared-return.md)
round everything after the first branch, on its own, had been tried before; with the turned test as well, it matched.
Without the turned test, the else alone and the not-set branch turned round were 21 bytes off.

**Try:** when the `else` alone doesn't move a shared return, look for a test whose arm is the shared value and turn it so
that arm is an early return (the polarity of
[2026-11-11-0435](2026-11-11-0435-a-merged-return-follows-the-ifs-polarity.md)), then add the `else` again. Tag it, as
it isn't Android's (#1736).
