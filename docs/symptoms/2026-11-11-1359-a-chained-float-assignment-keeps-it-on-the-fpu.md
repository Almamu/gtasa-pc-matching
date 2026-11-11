# A chained float assignment keeps the value on the FPU stack

Family: floats

**Symptom:** a float member is copied into the four entries of a local array, and the original loads it once with
`fld dword ptr [esi + 8]` and stores it with three `fst` and an `fstp`, from entry 0 up, where cl copies it through
integer registers (`mov ecx, [esi + 8]`, four `mov`s). Seen in `_rpMatFXD3D9VertexShaderAtomicBumpMapRender`
(`8172f0`, #341), whose pixel shader constant is the environment map's coefficient four times. Four assignments,
parentheses round the value (as in 2026-11-11-0934), a cast, a `RwReal` local, a loop and `* 1.0f` all gave cl's
`mov`s.

**Try:** one chained assignment. `c[0] = c[1] = c[2] = c[3] = coef;` gives `fld` and the `fst`s, but stores `c[3]`
first; written the other way round, `c[3] = c[2] = c[1] = c[0] = coef;`, it stores from `c[0]` up, as the original
does. As the order is only that way round, it may not be what the SDK's source had.
