# RenderWare's compiler tests a loop's first iteration again after an if that implies it

Family: flow

**Symptom:** `if (n > 1) { ...; for (i = 1; i < n; i++) ... }` comes out in the SDK's objects (48 build 9044) as
`cmp ecx, 2` / `jb`, then `cmp ecx, ebp` / `jbe` with `ebp` = 1 before the loop; cl folds the second test into the first,
and the registers that follow differ. Seen in `_rpTriListMeshGenerate` and `TriStripMeshGenerate` (#346).

**Try:** nothing found: they stay drafts. The same compiler keeps a 0 it stores in a callee-saved register and compares
call results against it (`cmp eax, esi` in `_rpWorldPipelineOpen`), where cl uses `test eax, eax`.
