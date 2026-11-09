# A vector scaled by a global: the original loads it once

Family: floats

**Symptom:** `v *= GLOBAL;` comes out as three `fmul [GLOBAL]`, where the original loads it once and multiplies by `st(1)` three times (`fld [GLOBAL]`, `fld [v.x]`, `fmul st(1)`...). Seen in `CPedGeometryAnalyser::ComputeClearTarget` (`5f5d80`, #238), with `wInitial *= ms_fPedNominalRadius;`.

**Try:** a local first, `const float fRadius = ms_fPedNominalRadius; wInitial *= fRadius;`. `+ 0.0f`, a cast and `1.0f *` didn't change it. (The function is still a draft for other reasons.)
