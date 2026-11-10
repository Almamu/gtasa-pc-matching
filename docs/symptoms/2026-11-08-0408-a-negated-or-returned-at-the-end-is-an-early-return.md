# A negated || returned at the end is an early return and a sete

Family: flow

**Symptom:** the function ends with a shared `xor eax, eax` epilogue and a separate `mov eax, 1` one where the original
has `xor eax, eax`, `test cl, cl`, `sete al` for the last flag, and every register from the first compare on is rotated
(`dl` for `cl`, `ecx` for `edx`) though the instructions are the same. Android's last line in
`CCarCtrl::IsThisAnAppropriateNode` (42dab0, #27) is `return !((pCandidateNode->SwitchedOff && !pOldNode->SwitchedOff) ||
bGoingAgainstTraffic);`.

**Try:** `if (pCandidateNode->SwitchedOff && !pOldNode->SwitchedOff) return false; return !bGoingAgainstTraffic;`. That
fixed the end and the register rotation at the top together.
