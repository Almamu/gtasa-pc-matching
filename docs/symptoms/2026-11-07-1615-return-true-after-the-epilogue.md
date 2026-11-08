# The shared return true placed after the epilogue

Family: flow

**Symptom:** a `bool` function ending in an inlined call's result lays out its `return false` epilogue in the middle (after
an earlier `return false`) and a lone `mov al, 1; jmp epilogue` at the very end, which the early `return true`s and the
inlined call's `true` all jump to. Ours, from Android's `if (m_bStartedThrowTask) return pTaskThrow->ControlThrow(...);
return false;`, puts the epilogue last and the `mov al, 1` inside the inlined call. Seen in
`CTaskSimpleThrowControl::ProcessPed` (`61f9f0`, #254); `if (!m_bStartedThrowTask) return false; return ...;` was the same.

**Try:** `if (m_bStartedThrowTask && pTaskThrow->ControlThrow(false, NULL, pVecTarget)) return true; return false;` matched.
