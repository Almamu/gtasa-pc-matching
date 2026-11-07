# `if (x) return true; return false;` has no xor before the setcc

Family: flow

**Symptom:** the original ends a `bool` function in `cmp dword ptr [esi + 0x1c], 0x35; setne al`, or `test eax, eax; setne al`, or
`test al, al; setne al` after a call returning `bool`. `return x != y;` gives `xor eax, eax` before it, or a plain `ret` for the call.

**Try:** `if (x != y) return true; return false;`, which folds into a bare setcc. `CEventDamage::DoInformVehicleOccupants`,
`CEventDraggedOutCar::AffectsPed` and every `CEventX::AffectsPed` that only asks `IsAlive`. `return iNumInformed;` from an `int`
does the same for `test eax, eax; setne al` (`CEventEditableResponse::InformRespectedFriends`).
