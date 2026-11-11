# A four-entry jump table needs case 0 written out beside default

Family: flow

**Symptom:** the original dispatches `switch (x)` with `cmp eax, 3; ja default; jmp [eax*4 + table]`, the table's entry
0 and the `ja` both going to the default's code, where Android's cases 1, 2, 3 and `default` give a `dec eax; je` chain.
`case 0: default:` on one body changes nothing: cl drops a case label that goes to the default.
`CCam::Process_M16_1stPerson` (5105c0), the attach direction switch.

**Try:** an explicit `case 0:` with its own copy of the default's body, followed by `default:` with the same body. The two
copies merge into the one block the table and the `ja` share, and the dispatch becomes the original's table.
