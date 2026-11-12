# A positive test separates a shared constructor call

Family: flow

**Symptom:** a switch returns `new A(p, NULL)` from two cases (and `new B`, `new C` from others). cl shares the two A
blocks after their EH-state stores. The original's shared block has a lone call's order (`push 0; push esi; mov ecx,
eax`); cl's has `mov ecx, eax` before `push esi` (2 off), however the arguments or the cases are spelled.

**Try:** turn the early `if (!p) return NULL;` before the switch into `if (p) { ...switch... } return NULL;`. The
shared block then gets the lone order. Matched
`CTaskComplexUseClosestFreeScriptedAttractor::CreateFirstSubTask` (639530). An if/else-if chain in place of the switch
is 46-49 off.
