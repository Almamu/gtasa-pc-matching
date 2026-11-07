# A ternary in an argument against two calls that merged

Family: flow

**Symptom:** `test`, the second argument's `push` and only then the branch, with each arm working out the first argument in
a register of its own and pushing it, the arms joining at or just before one `call`. `CAnimBlendSequence::SetNumFrames` has
`test bl, bl`, `push eax`, `je`, then `mov eax, edi`, `shl eax, 4` against `mov ecx, edi`, `shl ecx, 5`, `push ecx`.
`Malloc(n * (c ? 16 : 32), 0)` gives `neg`, `sbb` and an `imul` instead, and `Malloc(c ? n * 16 : n * 32, 0)` picks the size
in one register and pushes the 0 after the branch.

**Try:** two calls, `if (c) p = Malloc(n * 16, 0); else p = Malloc(n * 32, 0);`. They come out as one call by tail merging,
with their common second argument pushed ahead of the branch. Android's single call with a ternary was a decompiler's
reading of it. The `push eax` is a literal 0 too: the compiler uses `pKeyMem`'s register, which it knows is 0 under
`if (pKeyMem == NULL)`.
