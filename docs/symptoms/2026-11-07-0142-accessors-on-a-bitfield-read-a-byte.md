# Accessors on a bitfield read a byte

Family: classes

**Symptom:** `mov ax, word ptr [ecx + 0x2e]` and `test al, 0x20` where the original has `mov al, byte ptr [ecx + 0x2e]`,
`shr al, 5`, `test al, 1`, in `CAnimBlendAssociation::UpdateTimeStep`, which tested `m_bRunning` and `m_bMovement` directly.

**Try:** an inline accessor that returns the bit as a `bool`, even in the class's own functions. `IsRunning()` and
`IsMovement()` gave the original's byte reads and shifts. `UpdateTime` went from a word load to `test byte ptr [esi + 0x2e], 1`
the same way.
