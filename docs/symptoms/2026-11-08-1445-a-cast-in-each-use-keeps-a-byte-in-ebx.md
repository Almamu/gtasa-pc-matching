# A cast at each use keeps a byte in a register where a local spills it

Family: locals

**Symptom:** after `__ftol2` the original zero-extends the result into a callee-saved register (`xor ebx, ebx; mov bl, al`)
and pushes `ebx` for several `CRGBA(..., alpha)`s, keeping a constant in another register; ours, with
`uint8 Alpha = fAlpha;`, stores the byte to the stack and reloads it as a dword (`mov [esp+38h], al; mov esi, [esp+38h]`),
and every register after that is different (1343 bytes). Seen in `CMenuManager::PrintStats` (`574900`, #181).
`Int32 Alpha = (uint8)fAlpha;` gave `movzx esi, al` instead.

**Try:** no local: write the conversion at each use, `CRGBA(0, 0, 0, (uint8)fAlpha)`. cl does the conversion once and
keeps it in `ebx`, and the difference went from 1343 bytes to 436, the rest being unrelated.
