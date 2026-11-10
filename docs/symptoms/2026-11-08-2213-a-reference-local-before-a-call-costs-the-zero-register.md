# A reference local set before a call costs the function its zero register

Family: locals

**Symptom:** the original does `xor ebp, ebp` in its prologue and uses `ebp` for every 0 and NULL in the function
(`cmp eax, ebp`, `push ebp`, `mov [esi + 20h], ebp`, `mov word ptr [esi + 12h], bp`), where yours has `test eax, eax`,
`push 0` and immediates, pushes `ebp` only later, and every stack offset after it is 4 off.

**Try:** move the local that holds an address into a later spot. In `CTaskSimpleFight::ProcessPed` (629920, #254),
Android's `tMeleeComboSet &currentCombo = m_aComboData[...]` in each branch, or hoisted above the chainsaw test (where the
original's `movsx edi, [esi + 24h]` puts it), both gave no zero register; declared once after the chainsaw test's
`AddAudioEvent` call, cl kept `ebp` = 0 for the whole function and the frame matched. Declaring it as a pointer, or at
the top of the function, didn't help.
