# A switch's compare tree can show a case that has the default's body

Family: flow

**Symptom:** a three-case `switch` dispatches with `cmp eax, 3f0h; jg default; je case_3f0; sub eax, 0c8h; je ...; sub eax, 8;
jne default`, where Android's three cases compile to a plain chain of `sub`/`je` from the smallest value. Seen in
`CTaskComplexReactToAttack::CreateSubTask` (`620c30`, #254), whose cases are 200, 208 and 1008.

**Try:** cl splits a sparse `switch` into a tree over all its case values before it folds the ones that share the default's
code, so the split point says there's a fourth value above the third. `case CTaskTypes::TASK_FINISHED: pSubTask = NULL;
break;` (1302, the value `CreateNextSubTask` passes it) matched; any value above 1008 gives the same bytes, so say which
one you chose and why.
