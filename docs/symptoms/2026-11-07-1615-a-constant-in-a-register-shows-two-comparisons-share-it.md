# A constant kept in a register shows two comparisons used the same value

Family: data

**Symptom:** the original loads a small constant into a callee-saved register early (`mov ebp, 9`) and compares a member
with it twice (`cmp [ebx+10h], ebp; jle` and later `cmp [ebx+10h], ebp; jge`), where Android's `>= WEAPONTYPE_DILDO1` and
`<= WEAPONTYPE_KATANA` give `cmp [ebx+10h], 0ah; jl` and `cmp [ebx+10h], 8; jg`, and the frame has one register fewer.
Seen in `CTaskComplexReactToAttack::CreateFirstSubTask` (`625c70`, #254).

**Try:** write both comparisons against the one constant the register holds: `m_eWeaponUsed > WEAPONTYPE_CHAINSAW` and
`m_eWeaponUsed < WEAPONTYPE_CHAINSAW` matched.
