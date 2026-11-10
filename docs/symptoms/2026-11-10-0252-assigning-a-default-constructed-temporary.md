# Assigning a default-constructed temporary goes through the stack

Family: locals

**Symptom:** a `CRect` member is set through four stack slots (`mov [esp + 8], 0x49742400`, then a load and a store to
the member, per field), with `sub esp, 0x10` added to the frame, where the original stores the constants straight into
the member.

**Try:** call the initialiser on the member instead of assigning a temporary. `CColStore::AddColSlot` (`411140`) had
`pColDef->bb = CRect();`, 0x217 bytes against 0x1f0; Android's `pColDef->bb.Init();`, before `firstModel`, gave the
original's stores in its order.
