# An early return shares the last copy of its code when its `if` wraps the rest

Family: flow

**Symptom:** a function with several `return 1` blocks, two of them after a `Release()` call, is right but for one jump: the
first `return` (a failed call, nothing to release) jumps into the tail of the first `Release(); return 1;` block, where the
original's jumps into the last one's. `diPadEnum` (`747020`, #335), written as `if (CreateDevice(...)) return 1;` followed by
the rest.

**Try:** wrap the rest in the test's opposite and put the early return last: `if (!CreateDevice(...)) { ...; return n != 2; }
return 1;`. The shared `mov eax, 1; pop esi; ret` is then the last block's, as in the original.
