# A VC6 caller can need a called draft's definition above it, even when it isn't inlined

Family: calls

**Symptom:** `try-func ... --flags /DNONMATCHING` says a RenderWare draft matches, and the matching build of it, with
its `#ifdef` gone, differs in where a store is scheduled (`RwMatrixQueryRotate`, 7f2720: `mISubMatInverse`'s flags
stored after the products, 9 instructions), although the function it calls, `MatrixInvertGeneric` (7f2160, a draft), is
called in both builds, not inlined.

**Try:** it's the callee's definition: with `MatrixInvertGeneric`'s body compiled above it the caller matches, and with
a one-line body in its place it doesn't. As with cl 13 (#1703), the caller can only be accepted once the callee is
compiled in the matching build; in C that also means accepting the callee first, as its name is its asm label.
`RwMatrixQueryRotate` stays a draft until then.
