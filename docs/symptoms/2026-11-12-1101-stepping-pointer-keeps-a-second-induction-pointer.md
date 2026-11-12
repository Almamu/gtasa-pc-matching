# A stepping pointer keeps a second induction pointer

Family: loops

**Symptom:** a loop over an array of structs whose body calls an inlined member that works on a member array (a string,
say) of the element. The original keeps two pointers that both step by the element's size, one to the element and one to
the member (`lea ebp, [edi + 40h]` and `lea esi, [ebp + 14h]`, each `add ..., 44h` per pass), and so has no register free
for a constant. Ours, from `pEntry = &Array[loop];` at the top of each pass, has the one pointer to the member and reaches
the element's first field as `[esi - 14h]`; with the register that frees, cl puts the constant 1 in `ebx` for the whole
function, and every `mov byte ptr [...], 1` and `cmp eax, 1` uses it. cl 13 and VC10 do the same with that source.

**Try:** set the pointer once before the loop and step it, `pEntry = Array; for (loop = 0; loop < N; loop++, pEntry++)`.
In `COnscreenTimer::ProcessForDisplay` (44cc20) that gives the compact exe's bytes with cl 13 and Steam's 4503a0 with VC10,
where indexing the array for the test, the call or all of it, and Android's `&CounterEntry[loop]`, gave neither.
