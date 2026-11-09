# A switch's shared tail laid out after its first case, the other cases after the epilogue

Family: flow

**Symptom:** inside a loop, a jump table's first case falls into a tail every value-setting case shares (`cmp eax, -1;
je latch; cmp eax, [max]; ...`), then the loop's latch and the function's epilogue, and every other case (`push eax; call
...; jmp tail`) comes after the `ret`. Ours puts all the cases first and the tail after them. Seen in
`CFileLoader::LoadObjectTypes` (`5b8400`, #152), written with `continue` in the cases that set nothing and the tail after
the switch; tracking the index in every case came out further off.

**Try:** Android's form with the test the original has: `index = -1;` before the switch, `break` in every case (also the
ones that only call something), and `if (index != -1) { ... }` after it. It matched at once, though Android's own
unguarded tracking had been tried before and was further off.
