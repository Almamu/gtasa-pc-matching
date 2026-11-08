# A class result built only on the path that returns it

Family: locals

**Symptom:** a function returning a class with a constructor (`CNodeAddress`) sets the result's fields only on each
return path, in a dead argument's stack slot, and copies the whole of it to the hidden return pointer:
`mov word ptr [esp + 8], 0FFFFh`, `mov edx, [esp + 8]`, `mov [eax], edx`. One local declared at the top gives the
constructor's store at the start, in a slot of its own. `CPathFind::ReturnInteriorNodeIndex` (`451300`, #25).

**Try:** a local in each path's scope: `CNodeAddress Node; Node.Set(...); return Node;` in the loop's `if`, and
`CNodeAddress Node; return Node;` at the end. `return CNodeAddress();` at the end builds it straight into the return
pointer instead, which is wrong too.
