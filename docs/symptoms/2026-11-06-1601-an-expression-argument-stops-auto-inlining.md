# An expression as the argument stops auto-inlining

Family: calls

**Symptom:** a small function of the same file that the original inlines is called instead (`push ecx`, `fstp [esp]`,
`call`), although the same function is inlined into another caller. In `bavector.c`, `_rwSqrt` was inlined into
`RwV2dNormalize`, where its argument is a local, but not into `RwV3dLength` or `RwV2dLength` written as Android has them,
`length = _rwSqrt(RwV3dDotProduct(in, in))`. Moving `_rwSqrt` above them, or declaring it `__inline`, didn't change that.

**Try:** pass a variable. RenderWare's own macros do: `RwV3dLengthMacro(length, in)` and `RwV2dLengthMacro(length, in)`
from `rwplcore.h` assign the dot product to `length` first and then call `_rwSqrt(length)`, and both functions matched with
them, in Android's order of definitions (#358). Look for an SDK macro behind an Android RenderWare expression.
