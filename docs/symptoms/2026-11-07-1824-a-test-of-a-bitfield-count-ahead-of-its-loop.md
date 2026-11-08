# A test of a bitfield count ahead of the loop it bounds

Family: loops

**Symptom:** before a `for` over a 4-bit count, the original tests the count twice: `test dl, 0Fh` / `je` on the byte,
then `and edx, 0Fh` / `jle` as the loop's own entry test, where ours has only the second. With the count in a local first
(`Int32 adj = pNode->NumberAdjNodes;`) the first test comes after the store of the local instead: `and eax, 0Fh`,
`mov [esp + 3Ch], eax`, `je`, then `test eax, eax` / `jle`.

**Try:** an explicit `if` on the count around the loop. `CPathFind::CalcRoadDensity` (`44efc0`, #25) needs
`if (pNode->NumberAdjNodes)` for the `test dl, 0Fh` form, and `GeneratePedCreationCoors` (`44e790`) and its `_Interior`
(`44eca0`) `if (adj)` with Android's local. Both are drafts for other reasons, so whether the original wrote the `if` or
something else that gives it is unconfirmed.
