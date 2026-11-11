# Android's early returns give the original's zero register

Family: locals

**Symptom:** the original keeps 0 in a callee-saved register from the top (`xor ebp, ebp; cmp eax, ebp`, `push ebp` for
NULL and false arguments, `mov [edi + 5Ch], ebp`), where yours uses immediates and is 3 bytes short; everything else the
same. `CTaskSimpleSwim::ProcessPed` (68b1c0, #264), whose first two branches had been written as an if/else-if chain
sharing one `DestroyFxSystem(); return true;` at the end.

**Try:** Android's own shape, `DestroyFxSystem(); return true;` at the end of each branch: cl inlines both copies (more
uses of 0, so it gives 0 a register) and then tail-merges them into the one block the original has.
