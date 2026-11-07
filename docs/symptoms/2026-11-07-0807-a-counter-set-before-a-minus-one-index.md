# A loop counter the original zeroes before a -1 index

Family: order

**Symptom:** `or esi, -1` before `xor edx, edx` at the top of a search loop, where the original has the `xor` first. Seen in
`CScriptResourceManager::AddToResourceManager` (`4704b0`), with Android's `int32 loop, free_index = -1;` and
`for (loop = 0; ...)`. Declaring `free_index` alone, `for (int32 loop = 0; ...)`, a separate `free_index = -1;` statement and
an unsigned counter all keep cl's order.

**Try:** `int32 loop = 0, free_index = -1;` and `for (; loop < 75; loop++)`, which matched. It's a FAKEMATCH (#901), as the
original probably sets the counter in the `for`.
