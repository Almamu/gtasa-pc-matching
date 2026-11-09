# fild then fsub of 128.0: the subtraction is in float

Family: floats

**Symptom:** `and eax, 0xff; mov [esp + N], eax; fild [esp + N]; fsub dword ptr [128.0]; fmul [k]` where Android's
`((CGeneral::GetRandomNumber() & 255) - 128) * k` gives `sub eax, 0x80` before the `fild`. Seen in all five random
rotations of `CRoadBlocks::CreateRoadBlockBetween2Points` (`4619c0`, #54).

**Try:** subtract a float: `((CGeneral::GetRandomNumber() & 255) - 128.0f) * 0.004f`. The `fsub` with the constant
then comes out as in the original.
