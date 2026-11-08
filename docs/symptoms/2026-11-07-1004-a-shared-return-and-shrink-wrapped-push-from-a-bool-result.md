# A bool result kept in bl, and a push only in the block that needs it

Family: flow

**Symptom:** the original returns a `bool` from `bl` (`mov al, bl`) on every path, sets it with `xor bl, bl` before the
first test, and pushes `ebp` only inside the last block, the one that uses it, while Android's form (`return false` here,
`return true` there, an early `if` after the `else`) gives `mov al, 1`/`xor al, al` returns and `push ebp` in the prologue.
Seen in `CTaskSimplePlayerOnFoot::MakeAbortable` (6857e0).

**Try:** one `bool bReturn = false;`, set in each arm of the priority `if` chain (including `bReturn = false` where Android
returns), then a single `if (bReturn == true && (...))` around the last block with no `return` inside it (its early
`return true`s folded into the condition of the one `if` that does the work), and one `return bReturn;`. That matched.
`CTaskSimpleSwim::ProcessPed` (68b1c0) has the same shape (its first two branches share the inlined `DestroyFxSystem` and a
`mov al, bl`), and writing it that way took it to a single difference: the original also keeps 0 in `ebp` from the top.
