# An else-if chain that ends in an else merges equal returns forward

Family: flow

**Symptom:** a long run of `strcmp` tests returns the same small values more than once, and in the original each value's
`mov eax, k; ret` block sits after the *last* test that returns it, the earlier tests jumping forward to it with `je`.
Yours has the block after the *first* such test, the later tests jumping back. `FurnitureManager_c::GetSubGroupId`
(5bfbf0, 51 tests, values 0-14 repeating per furniture group) was a draft for this; separate `if (...) return k;`
statements, `!strcmp`, a `? :` chain and a result variable with an else-if chain all gave other layouts.

**Try:** an else-if chain whose last arm is an `else`: `if (strcmp(s, "A") == 0) { return 0; } else if (...) { return 1; }
... else { return -1; }`. It matched at once. The same chain with a plain `return -1;` after it, instead of the `else`,
still has 942 bytes in the wrong place.
