# The neg of an int before a float add goes away

Family: floats

**Symptom:** the original has `neg edx; fild; fmul 0.5; fadd x`, and yours `fild; fmul 0.5; fsubr x`, for `-m_box->m_width * 0.5f + x`.

**Try:** a float local, as in `float offsetX = -m_box->m_width * 0.5f; centre->x = offsetX + x + 0.5f;`, which matched
`Interior_c::GetTileCentre` (FAKEMATCH #759). Written in one expression `cl` takes the neg away whatever the form: `(int32)` or `(uint32)` casts,
`0 - width`, `/ 2.0f`, `0.5f` on the left, `x` on the left, an int local and an inline function all gave `fsubr`. Assigned with no add,
as in `centre->z = -m_box->m_height * 0.5f`, the neg stays. In `PlaceObject` and `PlaceFurniture` the locals bring the neg back but not the
schedule, so those stayed drafts.
