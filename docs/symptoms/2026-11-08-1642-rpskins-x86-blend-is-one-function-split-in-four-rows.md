# rpskin's x86 matrix blend is one function that functions.csv splits in four

Family: game

**Symptom:** `sub_7cb390`, `sub_7cb540`, `sub_7cb6a0`, `sub_7cb828`, `sub_7cb8b0` and `sub_7cb929` sit after
`_rpSkinD3D9CreatePlainPipe` with no names, the last three at addresses that aren't 16-byte aligned.

**Try:** they're rpskin.lib's `x86matbl.obj`: `_rpSkinPrepareAtomicMatrix` (7cb390), `_rpSkinPrepareAtomicMatrixWorldSpace`
(7cb540, both Android's mbr/x86matbl.cpp) and `_rpSkinIntelx86MatrixBlend` (7cb6a0-7cb935, 0x296 bytes), an `__asm` block
whose two `call`ed routines and tail are the other three rows. Transcribed from the SDK object it compiles to the game's
bytes (the local it keeps at `[ebp - 4]` can't be called `offset`, a MASM keyword), but it can only be accepted once the
four rows are one; #341's part 7 leaves it a draft and proposes the row change. The same transcription (labels for
`call` targets too) matched all four of `ssematbl.obj`'s SSE blends at the first try.
