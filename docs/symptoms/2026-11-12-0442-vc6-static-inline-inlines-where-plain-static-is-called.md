# VC6: `static __inline` inlines a helper that a plain `static` leaves as a call

Family: calls

**Symptom:** a d3d9device.c helper the SDK's object has no copy of (so it was inlined at every call),
`D3D9RestoreVideoMemory`, is called out of line by VC6 when it's a plain `static` (290 instructions off in
`RwD3D9ChangeVideoMode`), and the file carried `__forceinline` as a FAKEMATCH (#1755).

**Try:** `static __inline`, the form the SDK's own headers use for their inline helpers (rwplcore.h). VC6 then inlines it
at all five call sites, and every function in the file that matched with `__forceinline` still matches. Also from #1755:
in `RwD3D9ChangeMultiSamplingLevels`, three saved values initialised at their declarations need the struct copy declared
first (otherwise two registers swap), but declared in any order and assigned in statements after the declarations they
match as well.
