# Parentheses keep a scaled length common to several products

Family: floats

**Symptom:** the original works out `ShadowLength * 0.5f` once (`fld; fmul 0.5; fld st(0); fmul [right.x]`...), where
yours multiplies each term by 0.5 again (`fld; fmul [ecx]; fmul 0.5`), from Android's `ShadowLength * 0.5f * m.GetForward().x`.

**Try:** bracket it: `(ShadowLength * 0.5f) * m.GetForward().x`. `CShadows::RenderExtraPlayerShadows` matched that way, with
`-(ShadowWidth * 0.5f) * m.GetRight().x` for the negated arm (`-(... * ...)` put the `fchs` and a `lea` in another order).
`StoreShadowForVehicle` and `StoreShadowForPole`'s `-((Length * 0.5f) * sun.x)` took the same forms.
