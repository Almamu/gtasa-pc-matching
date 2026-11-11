# A bitfield cleared after a global read keeps its own store

Family: order

**Symptom:** the original writes a bitfield byte twice: one store with several bits combined (its mask leaves one bit
alone), then, after a load of a global such as the timer, `and al, 0FEh` on the value still in `al` and a second store.
cl merges every assignment to the byte into one store, so the masks differ (`and cl, 0E4h` against `0E5h`) and the
registers of the loads round it change.

**Try:** move the lone bit's assignment after the statement that reads the global, even though the store comes before
that statement's own store. `CCarGenerator::Setup` (6f2e50) matched with `bWaitUntilFarFromPlayer = false;` after
`NextGen = CTimer::GetTimeInMilliseconds() + 1;` (88 to 40 bytes), and then a statement-order search of the other
member stores (one move at a time, `/home/owner/.cache/gtasa-pc/helpers/nvh2/order.py`) found the rest.
