# VC6 calls the statics defined below a caller once its inlining runs out, and the SDK object's order shows where they were

Family: calls

**Symptom:** under VC6 `/O2 /G5 /Ob2` a big function inlines every static it calls, while the original calls some of
them and inlines others, and moving its cases into helpers either changes nothing or stops the helpers inlining
along with everything in them ([2026-11-12-0130](2026-11-12-0130-vc6-inlines-each-level-in-turn-within-a-budget-set-by-the-callers-size.md)).
Seen in `D3D9System` (d3d9device.c, 7f5f70), whose original calls `D3D9ClearCacheShaders`, `D3D9ClearCacheMatrix`
and one of its three `D3D9CalculateMaxMultisamplingLevels`, and inlines the rest.

**Look at the order of the SDK object's functions** (`objdump -d` on the object from the SDK's lib, as /Gy gives each
its own section). VC6 emits a file's functions in source order, and a static whose first caller comes after it once
that caller is done. `d3d9device.obj` has `D3D9System` straight after `_rwDeviceRegisterPlugin`, followed by the
statics it calls out of line (`D3D9ClearCacheShaders`, `D3D9ClearCacheMatrix`, `D3D9CalculateMaxMultisamplingLevels`,
`D3D9SetPresentParameters`, `D3D9DeviceSystemStop`, ...), so the source had `D3D9System` above them, with prototypes.

**Try:** put the caller where the object has it, with prototypes for the statics below it. With `D3D9System` there
and its OPEN, START, CLOSE and FOCUS cases in helpers of their own (like the SDK's `D3D9DeviceSystemStop`), VC6
inlined the helpers and the small statics, and called exactly the three the original calls. The same helpers with
`D3D9System` below its statics, as it was, inlined everything or nothing, whatever else changed (removing or adding
statements in other cases, other sets of helpers).
