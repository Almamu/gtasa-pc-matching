# A two-byte read of a class the original reads four bytes of

Family: data

**Symptom:** `mov dx, word ptr [x]` where the original has `mov edx, dword ptr [x]`, before `test dh, dh` and `test dl, dl` on two byte members. `CPad::UpdateMouse` (53f3c0) read `MousePointerStateHelper`'s two bools that way.

**Try:** make the class 4 bytes, with padding at its end: `cl` reads as much as the class holds. It's at `ba6744` and `FrontEndMenuManager` at `ba6748`, so there was room.
