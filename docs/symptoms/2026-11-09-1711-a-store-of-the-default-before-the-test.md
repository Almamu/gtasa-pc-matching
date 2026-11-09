# The default stored before the test

Family: flow

**Symptom:** the original stores a constant to a variable between the `test` and the `je` (`test ebx, ebx` / `mov dword
ptr [esp + 0x268], 0` / `je`), and the other path overwrites it, where your `if (p) x = f(); else x = 0.0f;` (or the
ternary) gives a `je` to a block of its own that stores the constant and a `jmp` back. Seen in `CVehicle::FlyingControl`
(`6d85f0`), at every pad read (`if (pPad) fYawControl = pPad->GetSteeringLeftRight() / 128.0f; else fYawControl =
0.0f;` in Android).

**Try:** write the default first, `fYawControl = 0.0f; if (pPad) fYawControl = ...;`. That gives the original's bytes at
all eleven pad reads (the function is still a draft for other reasons). The same holds for a local kept on the x87 stack
(`float fTailPlane = 0.0f; if (pPad) fTailPlane = ...;`: `fld fZero`, `je`, `fstp st(0)`, and the call).
