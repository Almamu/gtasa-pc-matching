# A divide and a multiply by constants fold into one, unless the constant comes first

Family: floats

**Symptom:** the asm computes `RsGlobal.screenWidth * (1/640)` once (`fild`, `fmul` by `0x3accccd`) and multiplies it by
`200.0f` with `fld 200 / fmul st, st(1)`, keeping it for the other coordinates of the same `CRect`. Android's
`RsGlobal.screenWidth / 640.0f * 200.0f` compiles to a single `fmul` by `200/640` (`0x3ea00000`), so the reciprocal isn't
there to share, the frame is 4 bytes smaller and every coordinate differs.

**Try:** put the constant first: `200.0f * (RsGlobal.screenWidth / 640.0f)` keeps the division (still a multiply by the
reciprocal) apart and shares it across the expression. That matched `ConvertingTexturesScreen` (`731280`, #322), for the
`CRect`s, `SetScale` (`0.45 * (...)`, double) and `PrintString`'s position alike.
