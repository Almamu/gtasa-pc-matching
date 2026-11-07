# A zero displacement byte on `[esp]`

Family: locals

**Symptom:** `CBoundingBox::CBoundingBox` (`40faf0`) is the same instructions as the original's, but each access to the
temporary `CVector` at the bottom of the frame is a byte longer: cl encodes `mov dword ptr [esp], 3F800000h` as
`c7 44 24 00 ...` (a zero 8-bit displacement), and the original as `c7 04 24 ...`. Elsewhere the original has the
zero-displacement form too (`CAEAudioUtility::GetCurrentTimeInMilliseconds`'s `lea eax, [esp + 0]`).

**Try:** nothing found yet. Android's `m_boxBound.m_vecMin = CVector(1.0f, 1.0f, 1.0f);`, a named local per vector and one
local reused all give the same bytes. It was left a draft (#14).
