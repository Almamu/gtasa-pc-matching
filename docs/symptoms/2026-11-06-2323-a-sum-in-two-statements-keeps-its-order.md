# A sum written in two statements keeps cl from folding it into one lea

Family: order

**Symptom:** the original adds a constant to a call's result and then a shifted count (`add ecx, 4`, `shl eax, 5`,
`add eax, ecx`), where cl turns Android's single `return f(x) + 4 + n * 32;` into `shl ecx, 5` / `lea eax, [eax + ecx + 4]`.
Seen in `RpUVAnimKeyFrameStreamGetSize` (`7cc9d0`), whose SDK object (48 build 9044) has the game's bytes.

**Try:** `size = f(x) + 4; size += n * 32; return size;` matched, as a FAKEMATCH (#523).
