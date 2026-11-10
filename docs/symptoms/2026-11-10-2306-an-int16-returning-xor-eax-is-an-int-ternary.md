# An Int16 returning 0 with xor eax, eax is an int ternary

Family: flow

**Symptom:** a function returning `Int16` has its early `return 0` as `xor ax, ax; ret` in line and its last one as
`fstp st(0); xor eax, eax; ret`, while ours gives `xor ax, ax` for both and sends the early one to the end. Seen in
`CPad::SniperModeLookLeftRight` and `SniperModeLookUpDown` (540bd0, 540cc0, #38), whose dead zone ends in
`if (Abs(f) > 35.0f) { if (f > 0.0f) return (Int16)(...); return (Int16)(...); } return 0;`. `return 0.0f`, `false`,
`(Int32)0` or an `Int32` result local didn't do it.

**Try:** the whole tail as one `return` of a ternary whose arms are `int`:
`return CMaths::Abs(f) > 35.0f ? (f > 0.0f ? (Int32)(...) : (Int32)(...)) : 0;`. Both matched. With `(Int16)` arms the
0 comes out right but each `__ftol2` gets a `movsx eax, ax` after it, since the ternary's type is still `int`.
