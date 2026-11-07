# cl inlines a big function of the same file that RenderWare's compiler calls

Family: calls

**Symptom:** short RenderWare wrappers come out with the body of a 0xe0-byte function of the same file in them (a switch, an
`RWERROR`) where the original has `call`. In `badevice.c` (#363), cl 13.00.9466 at `/O2 /G5` inlined `_rwDeviceSystemRequest`
into all 14 of its callers, `RwEngineGetNumSubSystems` and the rest, while the SDK's `badevice.obj` (48 build 9044, with the
game's bytes for all 25 functions) calls it everywhere. The same compiler inlined the file's two `static` helpers,
`CorePluginAttach` and `EngineOpen`, each called once, which cl only does as `__forceinline`.

**Try:** `#pragma auto_inline(off)` before the function's definition and `#pragma auto_inline(on)` after it: the function and
its callers then matched byte for byte. cl 13 has no `__declspec(noinline)`. It's a FAKEMATCH (#501).
