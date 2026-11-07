# MIN as a macro keeps one copy of the expression, where CMaths::Min isn't inlined

Family: calls

**Symptom:** `fld; fadd c; fcom limit; fnstsw; test ah, 5; jnp keep; fstp st(0); fld limit; keep: fstp`, or the same with `test ah,
41h; je keep` for a maximum, and `CMaths::Min` stays a call. In `CAEAmbienceTrackManager::UpdateAmbienceTrackAndVolume` the
logging compiler gave `CMaths::Min` `early=20` and `weighted` from 200 to 1258, against `inlS=9` and `inlT=74`, at all six sites.

**Try:** the macros: `m_fAmbienceVolume = MIN(m_fAmbienceVolume + 1.0f, fMaxAudioZoneVolume);` matched at all six. The compiler
merges the macro's two `m_fAmbienceVolume + 1.0f`, so the asm shows one evaluation and doesn't look like a macro at all.
