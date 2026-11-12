# A search's result tested again after it puts the shared tail right after the found arm

Family: flow

**Symptom:** a VC6 draft has `if (cached != key) { index = find(key); if (index >= 0) last = &cache[index]; else
{ ...; return made; } } tail; return last->x;`, and VC6 lays the not-found arm before the tail, with a `jmp` from the
found arm to the tail at the end. The original falls from the found arm straight into the tail and puts the not-found
arm (and the inlined search's side blocks) after the tail's `ret`. `_rpD3D9GetVertexShader` (75eed0,
d3d9vertexshader.c), 293 bytes off. Writing `if (index < 0) { ...; return made; }` first is worse: VC6 lays that arm
out first.

**Try:** rw22's flag form ([2026-11-12-0320](2026-11-12-0320-vc6-one-copy-of-a-tail-two-arms-share-is-a-flag-tested-after-them.md))
with the search's own result as the flag: `RwInt32 index = 0;` before the cache test, the search and the store of
`last` inside it, then `if (index >= 0) { tail; return last->x; }` and the not-found code after it. VC6 threads the
`index = 0` path straight into the tail and the found arm falls into it. 293 bytes to 29 (a register swap in the
inlined search is left).
