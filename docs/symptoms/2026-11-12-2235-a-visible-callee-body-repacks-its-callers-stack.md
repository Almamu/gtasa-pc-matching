# Compiling a callee's body can repack its caller's stack

Family: locals

**Symptom:** a draft that matches on its own breaks an already-matching caller in the same file when it's taken out of
`#ifdef NONMATCHING`, whatever the draft's body says (Android's form, an older form). `CWaterLevel::CalculateWavesForCoordinate`
(6e6ef0, called with `&Shading, &HighLight`): with any body of it compiled, `RenderHighDetailWaterTriangle_OneLayer`
(6e8780) gets a frame 4 bytes smaller and the two out-parameter locals no longer share the slots of earlier CVector2D
temporaries. A 0-63 forward-declaration pad between them changes nothing, so it isn't the symbol count.

**Try:** nothing found yet: keep the callee a draft and record it. The caller's own source (where the out-parameter locals
are declared, a value overwritten right after the call) is where the original must differ; moving the declarations to the
function's top or splitting them didn't help.
