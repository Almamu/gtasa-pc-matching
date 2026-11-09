# The order of assignments in a loop's first if/else decides whether its head is aligned

Family: loops

**Symptom:** the original enters a `for (int i = 0; i < 2; i++)` loop with `jmp` over alignment padding
(`lea esp, [esp]`, `lea ecx, [ecx]`) and loads one of the arguments once before the `if (i == 0)` that opens the body
(`mov eax, [esp + 0B0h]`, used by both arms), where yours has no padding, loads every argument inside each arm, and
is 0x11 bytes shorter. Seen in `CAECollisionAudioEntity::PlayOneShotCollisionSound` (4db150, #115), whose arms set
two surfaces and two entity pointers.

**Try:** reorder the assignments in the arms. Android's order (surfaces first, then entities) gave no alignment;
entities first, then surfaces, gave the original's padding, the shared load and the same size, and the function then
matched once the other differences were fixed. Moving the loop counter's declaration or the statement before the `if`
changed nothing.
