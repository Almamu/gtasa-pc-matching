# A file static divisor becomes one reciprocal

Family: floats

**Symptom:** the original divides several members by the same global with `fld fOne; fdiv [g]` once, then `fmul`s by
the result (kept on the stack, with `fst [esp+4]` to keep a copy), where yours has an `fdiv [g]` for each. Seen in
`cHandlingDataMgr::ConvertDataToWorldUnits`, where `g` is `unk_c2b9b4` (`GAME_ACCELERATION_CONST`).

**Try:** make the global a `static` of the file (`static float GAME_ACCELERATION_CONST;`, or `static const` with its
initializer): `x /= g` then compiles to the reciprocal, as nothing can write it through a pointer. An `extern "C" const float`
placeholder gives plain divisions. Such a static is aliased to its label like any other (`__local_..._GAME_ACCELERATION_CONST`).
