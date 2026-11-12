# VC6: a pointer NULL at its declaration, ahead of a test, keeps an argument in ebp and an error arm apart

Family: locals

**Symptom:** a RenderWare function's original loads its first argument into ebp after the saves
(`mov ebp, [esp+24h]`) and keeps it there; ours loads it into edx ahead of `sub esp` and moves it about. Further
down the original zeroes a local's register (`xor esi, esi`) ahead of a limit test whose arm is an error return,
long before the loop that uses it, and gives the first of three RWERROR arms its own RwErrorSet and epilogue, where
VC6 merged it with the others. Seen in `RxLockedPipeAddFragment` (806be0, p2define.c; 443 bytes off), whose
Android text sets `prevnode = NULL;` after `va_start`, just before the loop.

**Try:** the local initialised at its declaration, `RxPipelineNode *prevnode = NULL;`, with the later assignment
dropped. That alone matched the whole function, registers, frame and the separate error arm included, as rw26's
early zero stores in RpGeometrySortByMaterial (2026-11-12-1227). Where the original zeroes a register or slot well
before its first use, look for a declaration with an initialiser first.
