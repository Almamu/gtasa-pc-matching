# A returned `&&` is an int, an `if` returning true a byte

Family: flow

**Symptom:** a `bool` function's true and false come out as `mov eax, 1` / `xor eax, eax` where the original has
`mov al, 1` / `xor al, al`, or the other way round. Seen in `CEventSexyVehicle::AffectsPed` (`4af100`, #36).

**Try:** cl gives the int form for a returned `&&` (or `||`), `return pPed->IsAlive() && m_pSexyVehicle;`. It gives the
byte form for `if (pPed->IsAlive() && m_pSexyVehicle) return true; return false;`. Returning a `bool` call's result
through another comparison, `return pPed->IsAlive() == true;` or `!= 0`, gives `dec al / neg al / sbb eax, eax / inc
eax`, and the original's `test al, al / setne al` was again the `if` form (`CEventCarUpsideDown::AffectsPed`, `4b1db0`).
`CEventObjectCollision::AffectsPed` (`4ace30`) mixes them: an early `xor al, al` and a final `mov eax, 1` /
`xor eax, eax`.
