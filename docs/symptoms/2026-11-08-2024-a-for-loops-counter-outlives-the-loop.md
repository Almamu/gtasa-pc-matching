# A for loop's counter outlives the loop

Family: loops

**Symptom:** after declaring a 16-bit counter in one `for` to keep a four-pass loop rolled (`for (uint16 i = 0; ...)`,
as in [the loops table](../decompiling.md#loops-loops)), the following loops that use the function's `int32 i` turn
into 16-bit ones too (`cmp bx, 2`, count-down `dec ecx` loops), where the original counts them with an int
(`cmp edi, 80h; jl`). Seen in `CBike::ProcessControl` (`6b9250`, #274): the suspension ratio loop is rolled in the
original, and the offset and spring loops after it count with an int.

**Try:** `cl` 13 keeps a `for`'s declaration in the enclosing scope, so the `uint16 i` hides the outer `i` for the rest
of the block. Put that loop in a block of its own, `{ for (uint16 i = 0; i < 4; i++) ... }`.
