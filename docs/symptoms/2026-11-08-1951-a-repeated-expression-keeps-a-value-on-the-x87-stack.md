# A repeated expression, not its variable, keeps a value on the x87 stack

Family: floats

**Symptom:** the original stores a computed float with `fst` and keeps it on the x87 stack, uses that copy once (`fsub
st(2)`, or `fmul` into the next value) and throws it away later with `fstp st(0)`, while reading the variable back from
memory for its other uses. cl, given the variable everywhere, stores with `fstp` and reloads it. `CHud::DrawCrossHairs`
(`58e020`, #185): `ch_size_x = HUD_X(64.0f) * fScopeSizeMult` and then `f3rdPersonAimX + ch_size_x * 0.5f - ch_size_x`.

**Try:** write the expression again where the register copy is used: `f3rdPersonAimX + ch_size_x * 0.5f -
HUD_X(64.0f) * fScopeSizeMult` (and `RsGlobal.screenWidth / 2 - HUD_X(64.0f) * 0.5f` in the branch without the scope)
gave the original's x87 code for both crosshair branches; cl shares the expression with the variable's initialiser and
keeps it in a register. Only a draft there, so it's unproven that this is the original's form.
