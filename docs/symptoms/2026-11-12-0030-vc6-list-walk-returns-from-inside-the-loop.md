# A RenderWare ForAll walk returns from inside its loop

Family: control flow

**Symptom:** a `RpClumpForAll*`-style walk under VC6 is one or two bytes off. The original reloads the object it returns
from its argument slot (`mov eax, [esp + 0x14]`) on every path, including the empty list's. Ours jumps past the reload
when the list is empty, because the register still holds the object (`je` to the pops, not to the load). Or, with
Android's `next` assigned after the item, the object stays in `ecx` and the empty list gets its own epilogue with
`mov eax, ecx`.

**Try:** Android's body (`RwLLLink *end, *cur, *next;`, the item from `rwLLLinkGetData` first, then `next`), with
`return clump;` in place of `break;` when the callback fails. With `break` VC6 jump-threads the empty list past the
reload. With the return inside the loop, the empty path and the callback-failure path meet at the reload, as the
original's do. `RpClumpForAllAtomics`, `RpClumpForAllCameras` and `RpClumpForAllLights` (749b70, 749bb0, 749c00) all
matched this way. A `for` loop, or `end` assigned before `cur`, changed nothing.

Getting these bodies right also fixed the callers' inlining. With them, VC6 inlines `RpClumpGetNumLights` into
`RpClumpStreamWrite` but leaves its `RpClumpForAllLights(clump, CountLight, ...)` as a call, as the original does, so
`CountLight` keeps its address. The whole 0x430-byte function then matched with no other change. VC6's `/Ob2`
decisions inside a large caller depend on the size of every inlined callee's body, so fix those bodies before you
change the caller.
