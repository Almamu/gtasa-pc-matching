# The original loads the other operand of a product

Family: floats

**Symptom:** for a run of products with one shared operand, the original loads the shared one only for the first
(`fld recip`, `fmul in->x`) and for the rest loads the other and multiplies by it (`fld in->y`, `fmul recip`), where this
`cl` loads the shared one every time. With the shared value on the FPU stack it's `fld st(0)`, `fmul right.x` and then
`fld right.y`, `fmul st(2)`, where `cl` does `fld st(1)`, `fmul right.y`. Seen in `RwV2dNormalize`, `_rwV3dNormalize`,
`RwV3dNormalize`, `VectorMultPoint` and `VectorMultVector` (`bavector.c`, whose SDK object is stamped 48 build 9044).

**Try:** nothing found (#358). Which way round the source writes each product makes no difference, nor does a separate
local, `const`, or RenderWare's scale macro against Android's statements. The SDK's `bavector.obj` in `rwcore.lib` has
the game's bytes for all of them, so it's that compiler's code generation, and they were left as drafts.
