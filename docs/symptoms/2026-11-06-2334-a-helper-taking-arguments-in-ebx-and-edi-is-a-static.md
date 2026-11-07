# A game helper taking its arguments in ebx, edi or esi is a static

Family: calls

**Symptom:** a placeholder in game code reads arguments from registers its callers load just before the call, with no
standard convention behind it: `sub_72E080` takes the stream in `ebx` and the list in `edi`, `sub_72e270` the stream in
`eax`, the frame list in `ebx` and the geometry list on the stack, `dummy_72E360` the list in `esi` (`lea esi, [esp + 024h]`
/ `call dummy_72E360`). These are `ClumpLoad.cpp`'s (#316) `static` helpers, filed under the chunk before it
(`zonecull.cpp`, #315) because they sit before its first named function.

**Try:** write it `static`, as Android has it: `cl` 13 at `/O2` picks the same registers for a `static` that's only called,
and all six of `GeometryListStreamRead`, `...Read1`, `...Read2`, `ClumpAtomicGtaStreamRead` and `GeometryListDeinitialize`
matched first time with Android's bodies. Unlike RenderWare's `static`s (2026-11-06-2056), the game's original did use the
registers, so nothing has to be made external.
