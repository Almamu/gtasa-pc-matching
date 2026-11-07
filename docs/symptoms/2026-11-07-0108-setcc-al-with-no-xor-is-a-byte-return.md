# setcc al with no xor is a byte return, not a bool

Family: classes

**Symptom:** `return this == m_pPed;` gives `xor eax, eax; cmp ecx, edx; sete al`, where the original has just `cmp ecx, [m_pPed]; sete al`.
`CPed::PedIsInvolvedInConversation` shows it, and `CGameLogic::IsPlayerUse2PlayerControls` has the same tail.

**Try:** declare it `Bool8` (an unsigned char) in place of `bool`, as a `bool` return makes cl build a clean int first. `?PedIsInvolvedInConversation@CPed@@QAEEXZ` then
matched at once.
