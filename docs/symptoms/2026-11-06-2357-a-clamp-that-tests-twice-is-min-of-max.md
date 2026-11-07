# A clamp that compares its value three times is `MIN` of `MAX`

Family: floats

**Symptom:** `CMaths::Min(limit, CMaths::Max(v, -limit))` from Android comes out far shorter than the original, which compares
`-limit` with `v`, picks one, compares `limit` with that, and then compares `-limit` with `v` again on the way out, keeping
`-limit` in `st(0)` throughout. Seen in `CBouncingPanel::ProcessPanel` (`6f49a0`), three times per axis.

**Try:** the macros, which evaluate their arguments twice: `MIN(limit, MAX(-limit, v))` from `Maths.h`, in that argument order.
`ProcessPanel` matched at once, all 0x500 bytes of it.
