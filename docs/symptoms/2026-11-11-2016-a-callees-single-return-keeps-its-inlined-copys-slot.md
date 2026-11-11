# A callee's single return keeps its inlined copy's slot

Family: calls

**Symptom:** a same-file helper that cl inlines comes out with its result in a register where the original stores it
to a stack slot on every path and reloads it once after the join (`mov [esp+N], eax` in each arm, `mov edx, [esp+N]`
after), and the matched out-of-line copy of the helper is no help, as both shapes give it the same bytes.

**Try:** write the helper with one `return` of a local assigned in each branch (an else-if chain) instead of a return
from each branch. `CShopping::GetKey` that way made `CShopping::LoadStats` (49b6a0) match from 184 bytes off; GetKey
itself and its other callers still match.
