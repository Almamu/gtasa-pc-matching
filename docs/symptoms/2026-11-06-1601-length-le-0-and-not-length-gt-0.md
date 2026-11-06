# length <= 0 and !(length > 0) compile differently

Family: floats

**Symptom:** a float compared with zero, where the original has `fcomp [fZero]`, `fnstsw ax`, `test ah, 41h`, `jp` and this
compiles to `and eax, 4100h` with `je`/`jne`. The two are 2 bytes apart, so everything after shifts. Android writes the
test in `RwV2dNormalize` and `RwV3dNormalize` as `if (!(length > 0))`.

**Try:** `if (length <= 0)` gives `test ah, 41h; jp`. `length < 0` gives `test ah, 5`, `length == 0` `test ah, 44h`, and
`0 >= length` the `and` form again (#358). The two differ only for a NaN, so Hex-Rays' form can't be trusted on this.
