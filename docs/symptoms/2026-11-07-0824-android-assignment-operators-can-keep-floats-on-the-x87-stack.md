# A member-wise `operator=` keeps floats on the x87 stack

Family: floats

**Symptom:** `vec2DRadarOrigin = CVector2D::ConvertTo2D(...)` in `CRadar::DrawMap` is several `fld dword ptr [eax]` / `fld
dword ptr [eax + 4]` joining one `fstp`, `fstp` at the end of the `switch`, and ours copies through a temporary with `mov`.

**Try:** give the class Android's own `operator=`, assigning each member. With it and the static `ConvertTo2D`, `DrawMap` matched
with nothing else changed, and `try-func.py --all` still passed with it in `Vector2D.h`.
