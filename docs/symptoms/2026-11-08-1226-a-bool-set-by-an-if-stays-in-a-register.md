# A bool set by an if stays in a register

Family: locals

**Symptom:** `xor bl, bl` ahead of a call, then `test al, al; je; mov bl, 1` after it, where `bool b = f();` gives
`setne byte ptr [esp + N]` to a stack slot. With the slot, one callee-saved register fewer is pushed, and every register
in the function moves (a parameter kept in its argument slot rather than `ebx`, zero in `ebx` rather than `ebp`).

**Try:** `bool b = false; if (fxSystemHitType == 1) { if (TryToExplode()) b = true; ... }`, in `CObject::ObjectDamage`
(`5a0d90`), where Android has `hasExploded = TryToExplode();` into a `bool8`.
