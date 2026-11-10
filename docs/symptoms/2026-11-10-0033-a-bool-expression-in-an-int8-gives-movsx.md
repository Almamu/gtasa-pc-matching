# A bool expression stored in an int8 gives movsx before fild

Family: locals

**Symptom:** the original materialises a `||` as `al` (`xor al, al` / `mov al, 1`), then `movsx edx, al`, stores it and `fild`s it to compare with a float. Cl with an `int32` local sets the 0 or 1 straight into a register and stores that (no `movsx`), and caches 0 in `ebx` across the function, so most of its tests and stores change too. Seen in `CTaskSimpleJetPack::DoJetPackEffect` (`67b7f0`, #261): `targetTime = GetThrust() || m_fThrustStrafe != 0.0f`.

**Try:** declare it `int8 targetTime`. That alone matched the whole function, `ebx` included.
