# try-func's data check compares the alignment padding after a read-only constant

Family: tools

**Symptom:** `try-func --accept` of AEVehicleAudioEntity.cpp's `MIN_HORIZONTAL_ACCEL` initialiser (`84cd70`, the same
`fld [0.005]; fmul [1/16]; fstp` that matched in 75 other files) fails with `data at 860ae0 differs: 0ad7a33b00000000
against 0ad7a33b66666640`, though the function's bytes match. The object's `.rdata` has `HEADER_CONST_50` at 0,
`HEADER_CONST_3_6` at 4, `MAX_HORIZ_MOUSE_ACCEL` at 8 and then `gVehicleAudioSettings`, aligned, at 0x10, so the check
reads `MAX_HORIZ_MOUSE_ACCEL`'s 4 bytes and the 4 bytes of padding up to the next symbol, where the original has its 3.6f
(its order is 0.005f, 3.6f, 50.0f: cl lays these three out differently from the original in most files, which only shows
when padding follows). Every other file's 0.005f has a symbol right after it, and the five `handlingMgr.h` initialisers
of the same file pass.

**Try:** nothing in the source changes cl's order of the three. The initialiser stays in asm (the five are accepted); a
data check that stops at the symbol's own size, not the next symbol, would take it.
