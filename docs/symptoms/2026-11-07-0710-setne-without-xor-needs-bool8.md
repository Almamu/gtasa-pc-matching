# A setne with no xor before it

Family: calls

**Symptom:** `cmp word ptr [ecx + 0x26], 0; setne al; ret` where `bool` as the return type gives `xor eax, eax` first, with the
compare against ax.

**Try:** return Bool8, the unsigned char typedef, with `return x != 0;` (CPad::GetLookBehindForPed, GetHorn, GetDuck and others).
In the same functions `return a && !b;` still gives `mov eax, 1`.
