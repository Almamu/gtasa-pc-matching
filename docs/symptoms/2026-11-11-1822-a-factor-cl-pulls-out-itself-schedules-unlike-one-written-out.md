# A factor cl pulls out itself schedules unlike one written out

Family: floats

**Symptom:** the original has the factored form (`fadd 1.0; fmul 0.2`, or one `fmul 255` after an `faddp`), and writing that
form in the source gives the same instructions but scheduled differently: in `Fx_c::AddWheelSpray` (`49fb30`) Android-like
`(ratio + 1.0f) * 0.2f` read `bInWater` after the `fld` of ratio where the original reads it before; in
`CPlantMgr::Render` (`5dbae0`) `(lightDay * (1.0f - balance) + lightNight * balance) * 255.0f` moved the third colour's `shr`
after the store of the second. No order of the operands or parentheses round the factored form changed either.

**Try:** write it out unfactored and let `cl` factor it (see `*cl-factors-a-constant-out-of-x-times-c-plus-c*`):
`0.2f + ratio * 0.2f` (as the next line of AddWheelSpray writes the size) and `lightDay * (1.0f - balance) * 255.0f +
lightNight * balance * 255.0f` both matched, giving the same instructions as the factored source in the original's order.

Also `CSprite::RenderBufferedOneXLUSprite_Rotate_2Colours` (70ede0): the draft's `(sum + 1.0f) * 0.5f` for each vertex's
`Colour1` zero-extended the previous vertex's blue after the `fmul 0.5`, where the original does it before; Android's
`sum * 0.5f + 0.5f` (which cl factors into the same `fadd 1.0; fmul 0.5`) matched. Its twin
`RenderOneXLUSprite_Rotate_2Colours` (70db60) has the same 5-byte draft comment.
