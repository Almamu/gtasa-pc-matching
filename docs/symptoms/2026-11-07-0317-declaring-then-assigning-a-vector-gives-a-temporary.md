# Declaring a vector, then assigning it, gives a temporary and a copy

Family: locals

**Symptom:** the original's frame is 12 bytes bigger, and it builds `a - b` in one slot (`fstp [esp+58h]`) and copies it to
another (`mov eax, [esp+58h]; mov [esp+64h], eax`), reading the first for what follows. Yours builds it straight into the
variable.

**Try:** `CVector Diff; Diff = aPoints[NextIndex] - aPoints[Index];` instead of Android's `CVector Diff = ...;`: assignment
goes through `operator-`'s temporary, where initialisation constructs in place (`CWaterCannon::Render`, 728da0, #313).
Declaring `Diff` at the top of the function instead put it elsewhere in the frame.
