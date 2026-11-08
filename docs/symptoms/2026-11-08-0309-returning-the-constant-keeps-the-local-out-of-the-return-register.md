# Returning the constant keeps the local out of the return register

Family: locals

**Symptom:** a function returns a local on most paths and a constant on a few, and the original keeps the local in `al`
as well as in a stack slot, with every constant path a `mov al, 4` before a shared epilogue (or, inlined, a `mov cl, 4`
next to a `mov cl, bl` at the join). Yours rereads the local from its slot, gives one test a return of its own, and in the
inlined copy merges the local and the result into one register (`mov bl, 4`).

**Try:** return the constant instead of assigning it to the local and falling through to `return local`.
`CTaskSimpleFight::GetAvailableComboSet` (61c7f0) matched, and so did `CTaskSimpleFight::StartAnim` (623b10), which
inlines it, once both of its `nComboSet = MCOMBO_UNARMED_1` were `return MCOMBO_UNARMED_1`. With only one of them changed
neither matched.
