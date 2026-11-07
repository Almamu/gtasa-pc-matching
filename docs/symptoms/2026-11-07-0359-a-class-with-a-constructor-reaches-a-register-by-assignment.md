# A returned class with a constructor reaches a register only by assignment

Family: locals

**Symptom:** the original copies a function's small returned class into a register (`call ...; mov ebp, [eax]`) with the return
buffer as a stack temporary, and yours gives that call the variable's own stack slot as its buffer.

**Try:** declare it earlier and assign it. In `InteriorGroup_c::SetupPaths`, `CNodeAddress doorAddr = ThePaths.AddNodeToNewInterior(...)`
stays in memory, and `nodeAddr = ThePaths.AddNodeToNewInterior(...)` with `CNodeAddress nodeAddr;` in front of the loop gives the
`mov ebp, [eax]`. The constructor's store goes away as the value's never read. Android still has that `CNodeAddress nodeAddr;`, unused.
