# An increment done in memory is the last statement of its block

Family: order

**Symptom:** the original increments a stack counter in place (`inc dword ptr [esp + 10h]`) and then stores another
local, where the draft loads it, increments and stores it back around the other store (`mov eax, [esp+10h]; inc eax;
mov [esp+18h], edi; mov [esp+10h], eax`), 5 bytes longer, and every later address is shifted. `CRadar::ClipRadarPoly`
(585040), 372 bytes off, with Android's `num++; prevClip = beforeClip;`.

**Try:** put the increment last, `prevClip = beforeClip; num++;`: 372 to 22 bytes. The last 22 were the corner copy:
the original stores the constant corners through eax and sets the result 4 after the stores, which
`pClipVerts[num++] = radarCorners[i];` gives where Android's `pClipVerts[i] = radarCorners[i];` and `num = 4;` don't.
That matched, and also without the `__declspec(align(8))` the draft had on `radarCorners` to get the aligned frame,
which was only a guess.
