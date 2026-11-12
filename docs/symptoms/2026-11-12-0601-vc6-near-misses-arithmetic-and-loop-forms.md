# VC6: an update written as the offset's move, a list local, a count test ahead of a do-while

Family: expressions

**Symptom:** small whole-block differences in VC6 RenderWare near-misses that no register or bracket change moves:
- the original re-reads a field after storing a new value through another pointer and computes `size + old - new`
  (`sub edx, eax` / `add ecx, edx`, then `ja` on the result), where `x->offset += size; x->size -= size;` gives a plain
  `sub` and `jne` (`RwD3D9CreateVertexBuffer`, 7f5500);
- a list walk loads the terminator first and the first link through it (`mov edi, [edx]; add edi, 0x38; mov eax, [edi]`)
  where `cur = rwLinkListGetFirstLLLink(&s->list); end = rwLinkListGetTerminator(&s->list);` gives `lea` and a second
  load (`RwCameraForAllAtomicsInFrustum`, 7517f0);
- a binary search works out its high bound after the count's first test, where VC6 sets it at the top
  (`D3D9VertexShaderCacheFind` in `_rpD3D9GetVertexShader`, 75eed0).

**Try:** write the arithmetic the way the asm computes it (`newOffset = *offset + size; freelist->size -= newOffset -
freelist->offset; freelist->offset = newOffset;` matched); read the list into a local and take both links from it
(`list = &(*frustumSectors)->collAtomicsInWorldSector;`), with the sector pointer stepped in the for statement's
increment (`for (i = n; i; i--, frustumSectors++)`, matched); test the count ahead of a do-while that sets the bound
first (29 -> 24 bytes). Also: a call argument worked out into a local before the call (`pool = caps ? DEFAULT :
SYSTEMMEM;`) gave the original's first loads and constant register in `_rwD3D9Im3DRenderOpen`; writing the true-colour
arm first (`depth != 4 && depth != 8`) gave `_rwD3D9ImageFindFormat` the original's layout.
