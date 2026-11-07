# An if around a do keeps a callee out of line

Family: calls

**Symptom:** a function called after two loops inlines where the original calls it. `CQuaternion::Normalise` went inline in
`FrameUpdateCallBackNonSkinned`, with `for` loops before it: `weighted=68` against `inlT=74`. It stayed a call in the functions
with `do` loops (`weighted=108`), though `early` was 95 in all of them.

**Try:** the last loop before the call decides. `if (*pp) do { ... } while (*++pp);` brings the call back, keeps the original's
null test, and also gives the loop head its padding. In `FrameUpdateCallBackWithVelocityExtractionNonSkinned` both of its last
two loops needed it. The logging compiler shows it. It's marked as a FAKEMATCH (#662), as Android has `for`.
