# VC6: a BSP walk's stack counter initialised where it's declared takes ebx from the start

Family: locals

**Symptom:** a RenderWare BSP walk (`spaStack[++nStack]`) keeps `nStack` in ebx, set to 0 before earlier code (a
call, a list walk) and used as the zero register there (`cmp esi, ebx`), with other values pushed to stack slots
and the frame bigger; VC6 gives ebx to something else and zeroes the counter just before the loop. Seen in
`WorldLightSync` (750ac0, 370 bytes: the world in ebx, a 0x11c frame against 0x128) and `WorldCameraSync`
(750480).

**Try:** `RwInt32 nStack = 0;` at its declaration instead of `nStack = 0;` before the loop. That matched
WorldLightSync outright. For a loop over an array with a count, also step the pointer in the for statement with
the count (`for (i = n; i != 0; i--, p++)`) and reach a list through a local (`RwLinkList *list = &(*p)->...`):
that matched `RwCameraForAllClumpsInFrustum` (7516c0).
