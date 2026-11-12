# A byte clamp `or cl, 0FFh; movzx ecx, cl` is one `?:` per arm into a uint8

Family: order

**Symptom:** the original shifts an int, compares it with 0FFh, sets the low byte with `or cl, 0FFh` when it's above and
passes it on with `movzx ecx, cl`; an int32 local clamped by an `if` gives `mov ecx, 0FFh` and no movzx, and every
uint8 set from a separate clamped int moves registers all over the function (BreakObject_c::Render, 59e480).

**Try:** clamp in one conditional per arm straight into the uint8, repeating the shifted value:
`alpha = m_timer * 8 > 255 ? 255 : m_timer * 8;` (59e480 matched). Write the shift as a multiply: `m_timer << 1` in the
same form gave `add ecx, ecx` where the original has `shl ecx, 1`, and `* 2` gives the `shl`; `MIN(x, 255)` gives `jl`
where the original has `jle`.
