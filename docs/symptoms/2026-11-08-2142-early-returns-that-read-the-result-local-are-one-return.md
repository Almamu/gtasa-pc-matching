# Early returns that read the result local are one return at the end

Family: flow

**Symptom:** Android returns `true` from two early branches, but the original's paths jump to the shared epilogue that
loads the result from its stack slot (`mov al, [esp+13h]`), where yours gets `mov al, 1` and an epilogue of its own for
each, with the destructors of the locals copied too.

**Try:** nest the rest of the function in an `else if` and keep a single `return bReturnVal;` at the end, so the value
isn't a known constant where the paths meet. Also: a test `a != X && a != Y`, then `bReturnVal = a != Y` in the else,
came out as `if (a != X) { if (a != Y) ...; else bReturnVal = false; }`. Both in `CWeapon::GenerateDamageEvent`
(73a530, #39).
