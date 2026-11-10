# A returned bool call ending in setne is a ternary

Family: flow

**Symptom:** the original ends a `bool` function on a call's result with `call IsAlive; test al, al; pop edi; setne al`, where ours returns `al` straight from the call (`return pPed->IsAlive();`). Seen in `CEventInWater::AffectsPed` (`4b13d0`, #36).

**Try:** `return pPed->IsAlive() ? true : false;` matched. `!= false` and `!!` were 9 bytes off, `== true` 12, and a `bool` local 5.
