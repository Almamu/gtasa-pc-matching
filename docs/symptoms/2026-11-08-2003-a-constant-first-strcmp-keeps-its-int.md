# A constant-first strcmp keeps its int

Family: calls

**Symptom:** an inlined `strcmp` against `""` comes out as `repe cmpsb`, then `je` over `sbb eax, eax / sbb eax, -1`, then
`test eax, eax`, where ours folds the test into the flags of `repe cmpsb` and is 25 bytes shorter. Seen in
`CTaskComplexFollowPatrolRoute::CreateNextSubTask` (670d80, #52), whose Android source asks
`m_pRoute->GetAnim(m_iProgress).IsEmpty()` (`return strcmp(m_animName, "") == 0;`).

**Try:** `0 == strcmp(m_pRoute->GetAnim(m_iProgress).GetName(), "")` in the condition, constant first as the function's
task type tests are: it matched. `IsEmpty()`, `strcmp(...) == 0`, `!strcmp`, a `bool8` IsEmpty, `memcmp(..., 1)` and the
whole test turned round all folded the compare.
