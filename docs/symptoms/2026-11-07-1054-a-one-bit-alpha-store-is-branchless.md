# Storing 0xff or 0 for one bit is branchless in cl

Family: flow

**Symptom:** the original tests a bit and stores one of two bytes (`test ah, ah`, `jns`, `mov byte ptr [ecx + 3], 0ffh`,
`jmp`, `mov byte ptr [ecx + 3], 0`), where cl computes it (`and edx, 8000h`, `neg edx`, `sbb dl, dl`, `and edx, 0ffh`).
Seen in d3d9convrt's `D3D9ConvA1R5G5B5ToR8G8B8A8` (`7ffc70`) and the 1555 case of `_rwD3D9PixelToRGB` (`7ff070`), #341.

**Try:** nothing found: an `if`/`else` with both stores, `?:`, `(RwInt16)x < 0`, `(x >> 15) & 1`, `(x << 16) < 0` and
`(x & 0x8000) == 0x8000` all came out branchless or longer. Both stay drafts. Where the second value isn't a constant
(`D3D9ConvA4R4G4B4ToR8G8B8A8`'s `0xff` or `(x >> 8) & 0xf0`), the plain `if`/`else` keeps the branch and matches.
