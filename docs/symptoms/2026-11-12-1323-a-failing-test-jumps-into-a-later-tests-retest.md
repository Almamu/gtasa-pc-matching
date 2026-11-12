# A failing test jumps into the next condition's re-test of the same flag

Family: flow

**Symptom:** where a condition fails on its second term, the original jumps into the middle of the NEXT `if`'s
condition (its re-test of a flag still in al), and the two seat tests load the passenger into ecx, not eax
(CCarEnterExit::GetNearestCarPassengerDoor, 650bb0: 855 bytes, with the size differing).

**Try:** write both conditions with the same redundant form, `((bFlag && !p) || !bFlag)`, not only the one the jump
lands in: cl then threads the first test's failure into the second's identical `test al, al` block (650bb0 855 -> 55
bytes; what's left is its coach block's `return false` placement).
