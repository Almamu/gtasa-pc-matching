# PC's RenderWare returns NULL once, at the end

Family: flow

**Symptom:** a RenderWare function that returns NULL after each failed allocation in Android has, in the original, one
`xor eax, eax` epilogue at the end that each failure jumps to, and pushes `esi` and `edi` on entry, where cl, from
Android's code, returns the NULL already in `eax` at each failure and pushes `edi` after the first. `_ReqCreate` (`80f460`, #381), and `_ScopeTraceCreate` inlined in
`_TraceClusterScopes`, whose failed path is a `jmp` past an `xor eax, eax`.

**Try:** nest the rest in `if (x != NULL)`, return the result there, and `return NULL;` once after it. `_ReqCreate` matched.
