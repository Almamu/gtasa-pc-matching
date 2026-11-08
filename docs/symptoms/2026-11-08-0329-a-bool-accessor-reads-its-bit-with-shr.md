# A bool accessor reads its bit with shr

Family: flow

**Symptom:** the original tests a flag with `mov eax, [esi + N]; shr eax, k; test al, 1` where yours has
`test byte ptr [esi + N], mask` (or folds two flags into one `test`, as `bIsStanding || bWasStanding` gave
`test byte ptr [esi + 46Ch], 3`). Seen in `CPedStuckChecker::TestPedStuck` (602C00, #55) for `bWasStanding` and `bIsStuck`,
and in `CCollisionEventScanner::ScanForCollisionEvents` (604500) for `bIsStuck`.

**Try:** read the bit through Android's `bool` accessor (`GetWasStanding()`, `GetIsStuck()`), whose return value `cl`
extracts with the shift before testing it. Bit 0 needs no shift, so `GetIsStanding()` still comes out as
`test byte ptr [esi + 46Ch], 1`.
