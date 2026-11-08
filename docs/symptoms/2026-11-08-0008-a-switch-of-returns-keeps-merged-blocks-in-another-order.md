# A switch of constant returns keeps its merged blocks in another order

Family: flow

**Symptom:** a `switch` that returns a constant per case has the right jump table, but its `mov eax, N / ret` blocks
come out in another order, so every table entry points elsewhere. `CReplay::FindSizeOfPacket` (`45c850`, #50) returns
one of 11 sizes for 20 packet types, and its blocks run 4, 0x38, 0x3c, 0x4c, 0x34, 0x58, 8, 0x1c, 0x10, 0x14, 0x78.
Written in case order (0 to 19, one `return` each), `cl` merged the duplicate returns but placed them as 4, 0x34, 0x58,
8, 0x1c, 0x14, 0x10, 0x38, 0x3c, 0x4c, 0x78: a merged block isn't where its first case is. Giving the cases of one value a
shared body with fall-through labels changed the code itself to a byte table and a second jump table.

**Try:** keep one `return` per case, but write the cases grouped by value, the groups in the original's block order
(`case 0: return 4; case 6: return 4; ... case 2: return 0x38; case 15: return 0x38; ...`). That matched at once.
