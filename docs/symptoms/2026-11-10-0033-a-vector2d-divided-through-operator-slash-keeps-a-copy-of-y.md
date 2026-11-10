# A CVector2D divided through operator/ keeps a copy of y

Family: locals

**Symptom:** after a stick vector is divided by 128 (`fmul` by `1/128`), the original stores the new y twice (`fst dword ptr [esp + 18h]`, `fstp dword ptr [esp + 24h]`) and the new x to a third slot or not at all, and later products use the first copy. With `vec /= 128.0f` cl stores y once, and the products that follow come out with their operands swapped (`fmul THRUST_MAX_ANGLE` before `fmul y`). Seen in `CTaskSimpleJetPack::ProcessControlInput` (`67e7b0`, #261).

**Try:** `vec = vec / 128.0f;`, through Android's `operator/(const CVector2D &, float)` (`return v * (1.0f / f);`, with `operator*(float, const CVector2D &)`). The temporary is the extra copy; x's store to the named vector is dropped as dead when nothing reads it later. PC's `Vector2D.h` had no such operator, so `TaskJumpFall.cpp` defines it, which keeps the change to the one file that needs it.
