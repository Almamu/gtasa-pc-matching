# `and eax, -3` where cl gives `and eax, 0xfffd`: the bitfield is signed

Family: data

**Symptom:** clearing a one-bit field of a 16-bit bitfield word with a branch (`if (Flags & 1) b = false; else b = true;`)
reads the word with `xor eax, eax; mov ax, [...]`, then the original has `and eax, 0FFFFFFFDh` (`83 E0 FD`) where cl gives
`and eax, 0FFFDh` (`25 FD FF 00 00`) for `UInt16 b : 1`. Seen in `AddWaterLevelTriangle` (6e7d40) and `AddWaterLevelQuad`
(6e7ef0), #287.

**Try:** declare the bitfields `Int16` (signed): the mask is then computed as a sign-extended `-3`. It also moved the rest
of `AddWaterLevelTriangle` closer (106 to 67 bytes); every other function of WaterLevel.cpp still matched.
