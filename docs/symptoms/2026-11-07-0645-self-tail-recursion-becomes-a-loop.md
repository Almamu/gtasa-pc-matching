# A self tail call becomes a loop

Family: calls

**Symptom:** the original ends `return f(next, x >> 4, depth - 1);` by writing the new arguments over its own argument
slots and `jmp`-ing back to its own start (a relocation to itself on a `jmp`), and `cl` 13 compiles the same source to a
loop, with a register for each argument and a `push esi` the original doesn't have.

**Try:** nothing found yet. The SDK's compiler (48 build 9044) makes the tail call; `cl` 13 turns the recursion into a loop,
whether the source has one return or two (palquant.c's `GetIndex`, #380, a draft). The same compiler's non-tail recursions
(`CountLeafs`, `DeleteOctTree`) matched.
