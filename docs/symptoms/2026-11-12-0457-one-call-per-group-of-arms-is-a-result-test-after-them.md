# One call per group of arms is a result test after them

Family: flow

**Symptom:** the original pushes a different constant in each arm of an if/else-if chain and jumps to one shared `mov ecx,
edi; call f; cmp eax, -1; jne return`, where yours calls `f` in every arm (more calls in the per-target count). And a
`mov eax, esi` return of the variable the original keeps in a callee-saved register, where yours returns the constant cl
knows it holds on that path (`or eax, -1`) and so doesn't keep it in a register at all.

**Try:** let the arms only assign (`x = f(a, LIST_1);`) and test the result once after the whole chain
(`if (x != -1) return x;`): arms that didn't call jump straight past the test, as `x` is still the value it had, and the
calls share one tail. For the register, end the function in one `return x;` that a path where `x` isn't known also reaches
(here the `!= -1` test before the rest moved inside `if (x == -1) { ... }`). Both together matched
`CAERadioTrackManager::ChooseDJBanterIndex` (4ea2d0) from 112 differing instructions; dropping the switch's
`default: x = -1;` and the `else x = -1;` that only repeated the initial value gave the original's jumps over them.
