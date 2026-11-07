# An if around a float against a ternary

Family: floats

**Symptom:** `float fAlpha = 0.0f; if (d != 0.0f) fAlpha = (d - t) / d;` keeps `fAlpha` in a stack slot and has a `fstp`, where the
original has `fld dword ptr [fZero]` in an arm of its own and keeps the value on the FPU stack, in `CAnimBlendNode::Update` and
`GetCurrentTranslation`. The extra slot also moves what's saved in registers around the code.

**Try:** `float fAlpha = d != 0.0f ? (d - t) / d : 0.0f;`. That was all `Update`, `UpdateCompressed`, `GetCurrentTranslation` and
`GetCurrentTranslationCompressed` needed.
