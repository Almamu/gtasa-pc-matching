# Increment order in a copy loop

Family: loops

**Symptom:** in a `dst[ti] = src[i]` loop that ends at a terminator, the original steps the source pointer before the store
and reloads from it (`inc ecx; mov [edx + ebx + 9ah], al; mov al, [ecx]; inc ebx`), with no alignment padding before the
loop. Written `dst[ti] = src[i]; ti++; i++;`, cl aligns the loop head (`jmp` over `lea esp, [esp]`) and reads ahead with
`mov al, [ecx + 1]; inc ebx; inc ecx`, which is 9 bytes longer. Seen in `CBugstarInterface::ParseParameterLine` (`508f90`)'s four copy loops.

**Try:** increment the source index first, `dst[ti] = src[i]; i++; ti++;`, which matched (#144). `dst[ti++] = src[i++];`
didn't (0x1b9 bytes against 0x1b0).
