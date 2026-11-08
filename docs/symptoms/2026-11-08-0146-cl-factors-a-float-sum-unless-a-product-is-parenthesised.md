# cl factors a common term out of a float sum unless a product is in parentheses

Family: floats

**Symptom:** a sum of products that share a factor comes out factored, with one fewer `fmul` and the terms added first,
where the original multiplies each term on its own. Android's `(0.5f + 0.5f * xy_normalised) * fEngineSpeed` gave
`fadd 1.0; fmul 0.5` (`(x + 1) * 0.5`) where `CAEVehicleAudioEntity::ProcessGenericJet` (`4ff900`, #137) has
`fmul 0.5; fadd 0.5`; `20.0f * AudioLog10(a) + 20.0f * AudioLog10(b) + 8.0f` gave one `fmul 20` after an `fadd` of the
two calls (and the `+ 8.0f` merged with the other branch's) where `ProcessAIProp` (`4fdfd0`) multiplies each result by 20;
and `n * RANGE * 0.125f + RANGE * fRatio + MAX` gave `(n * 0.125 + fRatio) * RANGE` in `ProcessDummyBicycle` (`4ffdc0`).

**Try:** parenthesise one of the products, which changes nothing in C but stops the factoring: `(0.5f + (0.5f *
xy_normalised)) * fEngineSpeed`, `(20.0f * AudioLog10(a)) + 20.0f * AudioLog10(b) + 8.0f` and `(n * RANGE) * 0.125f + RANGE *
fRatio + MAX` matched, in the aircraft and bicycle functions of that file. Writing the products the other way round or moving the
literal didn't.
