# A clamp on a local in its own statement

Family: floats

**Symptom:** `MAX(0.0f, MIN(p, 1.0f)) * 100.0f` written as one expression copies the proportion before comparing it with 0
(`fld st(0); fld [0.0]; fcomp st(1); ... fstp st(0)`), where the original compares 0 with it straight from the x87 stack
(`fld [0.0]; fcomp st(1)`).

**Try:** clamp the local in its own statement and multiply after: `fPlayProportion = a / b; fPlayProportion = MAX(0.0f,
MIN(fPlayProportion, 1.0f)); x = fPlayProportion * 100.0f;` (Android's local, declared at the top). That matched
`CAEVehicleAudioEntity::CancelVehicleEngineSound` (4f55c0) and kept its two inlined copies matching.
