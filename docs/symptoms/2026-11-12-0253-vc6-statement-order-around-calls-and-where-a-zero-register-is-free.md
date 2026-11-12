# VC6 keeps statements on their side of a call, and a zero in a register is only pushed while no variable owns it

Family: order

**Symptom:** under VC6 a store the original makes before a call (`mov ebx, 2` before the pushes of a
`RwD3D9SetRenderState`, `or ebx, 1` between the pushes of a `RwD3D9SetTexture`) comes after the call, and the
`RwD3D9SetTexture` calls of an if/else aren't merged into one call as they are in the original. Separately, the
original pushes `edi` (holding 0) for every literal 0 argument of a run of calls, where VC6 pushes `6a 00`. Seen in
`_rxD3D9DefaultRenderCallback` (D3D9pipe.c, 756df0).

**Try:** write the store before the call (`renderFlags = 2;` then `RwD3D9SetRenderState(...)`; `renderFlags |= 1;`
then `RwD3D9SetTexture(material->texture, 0);`): VC6 doesn't move it across the call, and with both arms ending in
the call it merges them. For the zero, see which variable lives in the register: here the unlit path's `alphaBlend`
flag, initialised `= FALSE` at its declaration, bound `edi` from the top of the block, and VC6 then pushes literals;
with `alphaBlend = FALSE;` written just before the loop that uses it, `edi` is a plain zero until then and VC6 pushes it
for each 0. Both together matched the function (843 bytes before).
