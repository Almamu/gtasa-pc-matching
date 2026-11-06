# CAnimBlendSequence's flags are read as bitfields and set as a word

Family: classes

**Symptom:** the emitted `SetFlag` and `ClearFlag` (4d0b70, 4d0b80) are `or word ptr [ecx + 4], ax` and `and word ptr`, a plain
`uint16`, as on Android. But reading a flag is `mov al, byte ptr [esi + 4]`, `shr al, 3`, `test al, 1`, and `~CAnimBlendSequence`
is `test byte ptr [ecx + 4], 8`.

**Try:** a union of `uint16 m_bitsFlag` with one-bit fields, in `src/Game/Animation/AnimBlendSequence.h`. A bitfield read
through a `bool` inline gives the shift, and a bitfield tested straight in an `if` gives the `test byte ptr`, so the
destructor reads the field and the rest go through the inline.
