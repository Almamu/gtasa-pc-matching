# A call made when an earlier test fails: `a && b || c`

Family: flow

**Symptom:** a `null` test jumps straight to the second call of an `||` (`test edi, edi / je` to the `IsDriver` call),
where yours jumps past both calls. `CTaskComplexWaitForBus::CreateNextSubTask` (`632940`, #239), from Android's
`if (pPlayerPed && (m_pBus->IsPassenger(pPlayerPed) || m_pBus->IsDriver(pPlayerPed) == true))`.

**Try:** the condition without Android's parentheses, `if (pPlayerPed && m_pBus->IsPassenger(pPlayerPed) ||
m_pBus->IsDriver(pPlayerPed))`, which `&&` binding tighter than `||` makes `(a && b) || c`: the original calls `IsDriver`
with a null player ped. That part then matched (the function is a draft for its returns).
