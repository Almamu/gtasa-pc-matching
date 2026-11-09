# One || among early returns moves their shared block

Family: flow

**Symptom:** a run of early `return true`s jumps to a shared `mov al, 1` epilogue that the original lays out in line,
right after the last test, where ours puts it after the rest of the function, with long jumps to it. Seen in
`CTaskSimpleCarSlowDragPedOut::ProcessPed` (`64e060`, #255): Android's four ifs, one of them `if (a == 15 || a == 24)`.
Combining all the tests into one condition, or wrapping the rest in an `else`, kept it last too.

**Try:** give each test its own `if (...) return true;`, with no `||` among them; a final `if (x && y) return true;` is
fine. That matched. It's the shared-block case of the `||` layout rule in the tables: one `||` is enough to move the
block the others share.
