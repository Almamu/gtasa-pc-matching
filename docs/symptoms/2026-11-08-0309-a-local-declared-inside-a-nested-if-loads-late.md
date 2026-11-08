# A local declared inside a nested if loads late

Family: order

**Symptom:** the original keeps a member pointer in a callee-saved register across a call (so it isn't reread from
`this`), but loads it only after an earlier flag test (`test bl, 40h; je; mov esi, [esi+18h]`). A local holding it
before the `if` is loaded before the test; no local rereads it after the call.

**Try:** split the condition and declare the local inside the inner `if`: `if (flags & (MCOMBO_FLAG_HIT_FALL <<
MATTACK_3)) { CPed *pTargetPed = (CPed *)m_pTargetEntity; if (pTargetPed && ...) ... }`.
`CTaskSimpleFight::ChooseAttackAI` (624a40) matched with it.
