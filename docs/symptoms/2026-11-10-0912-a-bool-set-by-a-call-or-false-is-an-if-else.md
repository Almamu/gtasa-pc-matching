# A bool set by a call or false is an if/else

Family: locals

**Symptom:** the original sets a `bool` local with `test ecx, ecx; je no; call IsPlayer; mov bl, al; jmp done; no: xor bl, bl`. A `p && p->IsPlayer()` local gives `mov bl, 1` / `xor bl, bl` after its own test of the result. A ternary, or a `false` default with an `if` assigning the call, is laid out otherwise. Seen in `CEventAcquaintancePed::TakesPriorityOver` (`4af8f0`) and `CEventGunShot::TakesPriorityOver` (`4ac780`, #36).

**Try:** `bool b; if (p) b = p->IsPlayer(); else b = false;`. These two also needed `if (bIsPlayer) return bIsOtherPlayer ? false : true; return false;` to get the original's `test al, al; sete al`: `!bIsOtherPlayer` and `== false` gave `sete cl; mov al, cl`.
