# RenderWare's compiler inlines strlen as repne scasb

Family: calls

**Symptom:** the original has `or ecx, -1; xor eax, eax; repne scasb; not ecx` for a `strlen`, and cl 13.00.9466 at
`/O2 /G5` compiles the same `strlen` to a byte loop (`mov cl, [eax]; inc eax; test cl, cl; jne`, then `sub eax, edi`). It's
longer, so nothing lines up after the first one. Seen in `_NodeClone` (`805a20`, `p2define.c`, #372), which has four of them:
0x301 bytes against 0x2f0. The SDK's `p2define.obj` in `rwcore.lib` (48 build 9044) has the game's bytes, `repne scasb`
included. The inline `strcpy` next to it is the same byte loop in both.

**Try:** nothing found. If the SDK object has `repne scasb` where cl gives a loop, it's that compiler's intrinsic, and the
function stays a draft, as `_NodeClone` does.
