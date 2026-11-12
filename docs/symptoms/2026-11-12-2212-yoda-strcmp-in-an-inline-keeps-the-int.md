# `0 == strcmp` inside an inline keeps strcmp's int where the caller needs it

Family: order

**Symptom:** a caller inlines a `strcmp(x, "") == 0` helper and cl folds the compare into `repe cmpsb`'s flags, where the
original keeps strcmp's int (`sbb eax, eax / sbb eax, -1`) and tests it; the caller had been written with the strcmp
spelled out instead of the helper, so the helper's copy never came out (CAnimNameDescriptor::IsEmpty, 667460).

**Try:** write the helper's body with the constant first, `return 0 == strcmp(m_animName, "");`: the caller
(CTaskComplexFollowPatrolRoute::CreateNextSubTask) matches calling `IsEmpty()` as Android does, and the copy matches too.
