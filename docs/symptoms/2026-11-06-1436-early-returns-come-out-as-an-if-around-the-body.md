# Early returns come out as an if around the body

Family: flow

**Symptom:** the first branch is inverted, with `jne` over an early `return` where the original has `je` to a return at the end.
`CAEWaveDecoder::GetStreamLengthMs` differed like that with Android's `if (!m_bInitialised) return -1;`.

**Try:** write it the other way round, as `if (m_bInitialised) { ... } return -1;`. That matched for `GetStreamLengthMs` and
`SetCursor`, where the rest of the code was already right. `GetStreamPlayTimeMs` already had that shape on Android.
