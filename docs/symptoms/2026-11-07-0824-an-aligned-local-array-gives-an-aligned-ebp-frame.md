# An aligned local array gives the `and esp, -8` frame

Family: locals

**Symptom:** the original starts `push ebp; mov ebp, esp; and esp, 0xfffffff8; sub esp, N` and still addresses its locals from
`esp`, with each local array of `CVector2D` on an 8-byte boundary. `CRadar::DrawRadarMask` and `ClipRadarPoly` do, and
`DrawRotatingRadarSprite`, with a `CVector2D verts[4]`, doesn't. What the first two have is a corners array initialised with
`CVector2D` temporaries.

**Try:** `__declspec(align(8))` on the array gave the same frame, and `DrawRadarMask` matched that way. It isn't what the original
said (#916), and the temporaries alone don't do it here.
