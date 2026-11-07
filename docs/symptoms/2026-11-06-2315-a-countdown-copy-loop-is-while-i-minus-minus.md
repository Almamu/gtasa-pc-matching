# A loop that copies from the last element down is `while (i--)`

Family: loops

**Symptom:** a copy loop counting down to zero tests its count with `je` where `cl` gives `jbe`, and its body goes `sub eax,
0x40`, `add edi, eax`, `dec ebx`, `lea esi, [eax + ecx]`, where `cl` folds the `- 1` into `lea esi, [ecx + eax - 0x40]`.
Android's `SkinCreateSkinData` (#350) has `for (iBone = numBones; iBone > 0; iBone--) dst[iBone - 1] = src[iBone - 1];`.

**Try:** `iBone = numBones; while (iBone--) dst[iBone] = src[iBone];`. Writing `iBone != 0` in Android's `for` fixed the `je`
but not the body; the `while` gave both, in `rpskin.c`'s `SkinCreateSkinData`.
