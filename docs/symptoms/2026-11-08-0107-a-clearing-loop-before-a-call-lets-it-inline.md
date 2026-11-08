# A clearing loop ahead of a call lets the call inline

Family: calls

**Symptom:** a call outside any loop stays a `call` where the original has the callee's body, though the same callee is
inlined at a call site inside a loop of the same function. In `CPathFind::DoPathSearch` (`4515d0`, #25), Android's
`memset(apHashTable, 0, sizeof(apHashTable)); AddNodeToList(pTargetNode, 0);` kept the call: the logging compiler gave
it `early=56 weighted=176` against `inlT=74`, where the `AddNodeToList` in the search loop had `weighted=59`. With
`--flags /d2inlT200` the whole function matched.

**Try:** the clearing written as a loop, `for (C = 0; C < PF_HASH_TABLE_SIZE; C++) apHashTable[C] = NULL;` (Android
declares a `C` it never uses, which is the hint). It compiles to the same `rep stosd`, the call after it is inlined, and
`DoPathSearch` matched at the default limits. The loop changes the weight cl gives the blocks after it, so where an
inline decision differs at the top level of a function, look for a `memset` or other call in Android's code that the
original may have written as a loop. The reverse was seen in `CPedPath::CalcPedRoute` (`453690`): turning its
`aDistList` loop into a `memset` raised `PossiblyAddThisNode`'s `weighted` from 55 to 61.
