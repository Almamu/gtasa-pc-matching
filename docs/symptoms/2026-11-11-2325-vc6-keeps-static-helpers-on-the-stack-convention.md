# VC6 keeps static helpers on the stack convention, so they can be static again

Family: calls

**Symptom:** a RenderWare static helper is external in our source, with a FAKEMATCH saying cl 13 gave a static that's
only called directly a register convention of its own, or it's wrapped in `#pragma auto_inline(off)`, or a setter its
callers inline is `__forceinline`. In `rpmatfx.c` (#846): `MatFXGetData`, `MatFXGetConstData` and
`MatFXMaterialDataClean` external, the last under `auto_inline(off)`, the getters copying their `material` argument into
a local, and `RpMatFXMaterialSetDualTexture` and `RpMatFXMaterialSetDualBlendModes` `__forceinline`.

**Try:** once the file is built with VC6, use Android's forms: all three `static`, no pragma, no argument copy, no
`__forceinline`. Every matched function of `rpmatfx.c` matched that way under VC6: the getters still take their
arguments on the stack, `MatFXMaterialDataClean` is still called from `MatFXMaterialDestructor` and
`RpMatFXMaterialSetEffects`, and the dual setters are still inlined into `RpMatFXMaterialSetupDualTexture`. No alias
rows were needed.
