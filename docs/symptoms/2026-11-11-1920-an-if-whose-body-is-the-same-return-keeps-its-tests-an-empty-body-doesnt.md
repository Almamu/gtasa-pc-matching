# An `if` whose body is the function's own `return` keeps its tests, and an empty body doesn't

Family: calls

**Symptom:** a small static helper's out-of-line copy evaluates a chain of comparisons (three `cmp`/`jne` to one block and
an `fcomp`/`fnstsw` whose result nothing tests) and then returns `xor al, al` whichever way it went, and where it's
inlined into a loop the loop survives with nothing in it (`add ecx, 4; dec eax; jne`). Ours has the helper as `ret` with
`xor al, al` only, and the inlined loop disappears. Seen in `VehicleModelInfo.cpp`'s material comparison (4c8b00), which
`AddUniqueMaterialToList` (4c8b30) and `UseReducedMaterialListCB` (4c8b60, #96) inline, from
`if (a->texture == b->texture && ... && a->surfaceProps.specular == b->surfaceProps.specular) ; return false;`.

**Try:** make the `if`'s body `return false;`, the same as the return after it. cl's front end drops an `if` with an
empty body (`;` or `{}`, and `(void)0;` and `0;` too) along with its condition, so the loads go and the loop is empty
from the start, which it then removes. With `return false;` in both places the tests are kept until the optimiser
finds both arms go to the same block: it drops the last test (the `fnstsw` stays with nothing after it), the other
`jne`s stay, and the inlined copy's loop keeps its counter and pointer. All three functions matched that way.
