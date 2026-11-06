# A sum written into both arms of a ternary

Family: order

**Symptom:** the original picks between two sums with two `lea`s around a branch (`cmp ebp, 0x200; lea esi, [eax + 0x200];
jb; lea esi, [eax + ebp]`), while cl picks the addend first and adds once (`cmp ebp, 0x200; mov eax, ebp; ja; mov eax,
0x200; lea esi, [ecx + eax]`). Seen in `RwStreamWrite`'s growing of a memory stream, written as Android has it:
`smpMem->nSize + ((length > rwSTREAMSTACKSIZE) ? length : rwSTREAMSTACKSIZE)`. Turning the test round to
`(length < rwSTREAMSTACKSIZE) ? rwSTREAMSTACKSIZE : length` only swapped the two `mov`s.

**Try:** put the sum in each arm: `(length < rwSTREAMSTACKSIZE) ? smpMem->nSize + rwSTREAMSTACKSIZE : smpMem->nSize +
length`. That matched at once (#356).
