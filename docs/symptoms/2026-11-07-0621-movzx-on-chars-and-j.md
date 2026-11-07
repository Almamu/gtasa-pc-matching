# movzx on chars, and /J

Family: locals

**Symptom:** in `skeleton.cpp`, RenderWare's sample-framework layer, a `RwChar` widened to `int` comes out `movzx` in the
original and `movsx` from Android's source: the separator passed to `rwsprintf("textures%c")` in `RsSetModelTexturePath`,
and the argument of `isprint` in `RsLoadPresetViews`.

**Try:** a `(RwUInt8)` cast matched both (FAKEMATCH #859). `try-func.py ... --flags '/J'`, which makes `char` unsigned,
matched both with no cast, so it's a quick test of whether a whole file was built that way: unconfirmed, as the build can't
set flags per file. A `RwUInt8` local for the separator doesn't work, as the byte compares in the loops then widen too.
