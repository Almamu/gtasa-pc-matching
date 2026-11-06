# Zero held in a register

Family: locals

**Symptom:** the original keeps `0` in a register, `xor esi, esi` and then `cmp eax, esi` and `mov [edx], esi`, where ours
has `test eax, eax` and `mov [edx], 0`, with no `push esi`, and comes out a few bytes shorter. In `CEntity::ResolveReferences`
it went with a different loop: Android's walk to the end of the list, `while (pRef) { pLastRef = pRef; ...; pRef =
pRef->pNext; }`, gave immediates.

**Try:** look for a shape of the code that compares with or stores `NULL` more often. `pRef->ppReferenceAddress = NULL;
while (pRef->pNext) { pRef = pRef->pNext; pRef->ppReferenceAddress = NULL; }`, which tests `pNext` in the loop and needs no
`pLastRef`, matched, `esi` and all.
