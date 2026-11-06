# `cl` keeps a local in an argument slot only when the argument went through an expression

Family: locals

**Symptom:** two near-identical RenderWare functions, `RwRasterLock` and `RwRasterLockPalette`, both keep their out
pointer (`pixelPtr`, `palettePtr`) in the stack slot of an argument they've already loaded (`lea edx, [esp + 0xc]` after
one push, no `push ecx`), and the SDK's `baraster.obj` (48 build 9044) has the game's bytes for both. `cl` 13 does the same
for `RwRasterLock`, whose `level` goes into `(RwInt32)lockMode + ((RwInt32)level << 8)`, but gives `palettePtr` a slot of
its own (`push ecx`) in `RwRasterLockPalette`, where `lockMode` is passed on unchanged. Casts, a function pointer local, a
result local and an inverted test didn't move it (#365).

**Try:** nothing for an argument passed on as it is: keep it a draft, as `docs/symptoms/*keeps-locals-in-argument-slots*`
(#339) says. When the argument feeds an expression, Android's code may match as it is.
