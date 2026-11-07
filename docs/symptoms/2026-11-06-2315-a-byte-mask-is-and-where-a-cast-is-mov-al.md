# A byte of a word is `and eax, 0xff` where a cast gives `xor` and `mov al`

Family: order

**Symptom:** the original loads a whole word and masks it, `mov eax, dword ptr [esi]` then `and eax, 0xff`, where `cl` gives
`xor eax, eax` and `mov al, byte ptr [esi]`. Android's `SkinGeometryWrite` (#350) builds its `skinInfo` with
`(RwUInt8)skin->boneData.numBones`.

**Try:** `skin->boneData.numBones & 0xFF` for that term (the other two terms, which go into `dh` and `dl`, kept their casts).
It's what made `SkinGeometryWrite`'s only difference its epilogues, in `rpskin.c`.
