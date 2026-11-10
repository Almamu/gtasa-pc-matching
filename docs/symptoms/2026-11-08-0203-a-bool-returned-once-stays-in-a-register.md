# A bool returned once at the end stays in a register

Family: flow

**Symptom:** the original keeps a `bool` result in `bl` and returns it with `mov al, bl` on both paths, after
`test bl, bl / je`, where a `return true` / `return false` in each branch, or a `return b` inside the `if`, gives the
constants (and no `push ebx`).

**Try:** one `return b` at the end, with the other branch as an `else if`. In
`CTaskSimpleWaitUntilLeaderAreaCodesMatch::ProcessPed` (`6356c0`) `const bool b = Base::ProcessPed(pPed); if (b)
pPed->SetUsesCollision(true); else if (!m_b && ...) { ... } return b;` matched; Android's early `return true` and final
`return false` was 69 bytes off, and `return b` in both places 67.
