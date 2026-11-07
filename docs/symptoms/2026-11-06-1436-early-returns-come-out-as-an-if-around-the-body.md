# Early returns come out as an if around the body

Family: flow

**Symptom:** the first branch is inverted, with `jne` over an early `return` where the original has `je` to a return at the end.
`CAEWaveDecoder::GetStreamLengthMs` differed like that with Android's `if (!m_bInitialised) return -1;`.

**Try:** write it the other way round, as `if (m_bInitialised) { ... } return -1;`. That matched for `GetStreamLengthMs` and
`SetCursor`, where the rest of the code was already right. `GetStreamPlayTimeMs` already had that shape on Android.

`List_c::RemoveHead` and `RemoveTail` (`4a8e70`, `4a8fd0`, #80) are the same: Android's `if (returnPtr == NULL) return NULL;`
gives `jne` over a `ret` in line, and the original's `je` to an `xor eax, eax / ret` at the end comes from
`if (returnPtr) { ...; return returnPtr; } return NULL;`. cl doesn't reuse the zero it just tested there.

`CCollisionData::GetNumOfShadTriangleVerts` (`537510`, #153) is the same with a counter: Android's `if (n == 0) return 0;`
before the loop gives `jne` over an inline `ret`, and the original's `je` to the shared `ret` (with `eax` already 0) comes
from `if (n != 0) { loop; count++; } return count;`.
