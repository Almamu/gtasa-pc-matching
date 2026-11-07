# A row copy indexed on both sides is two cursors

Family: loops

**Symptom:** in a copy loop the original keeps the index and both bases (`mov dl, [ecx + eax]` / `mov [ecx + esi], dl`,
`inc ecx`, `cmp ecx, 20h`). `pDst[k] = pSrc[k]` instead gives one pointer and the bases' difference with a down-counter
(`mov bl, [edi + ecx]` / `mov [ecx], bl`, `dec ebp`), which takes more registers and spills the outer loop's variables
(`drawPlateTextEE` in `CustomCarPlateMgr.cpp`, a 0x18 frame where the original's is 0x10).

**Try:** copy through two cursor locals, `uint8 *pS = pSrc; uint8 *pD = pDst; for (k = 0; k < 32; k++) *pD++ = *pS++;`, which
`cl` turns back into the index form. `pDst[j * dstStride + k] = pSrc[j * srcStride + k]` gets the index form too but swaps
base and index in both addresses (`[eax + ecx]`): an address from a pointer advanced in the loop puts the index first, one
from `j * stride` puts the base first.
