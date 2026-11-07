# A loop that loads through the copy it just made is out of cl 13's reach

Family: loops

**Symptom:** in RenderWare, one byte differs in a list walk: after `mov edx, eax` the original has `mov eax, [edx + 9ch]` and ours
`mov eax, [eax + 9ch]`, with everything around it the same. `rwFrameRemoveChildMacro` in `src/RenderWare/src/baframe.c`, in six
functions.

**Try:** `while ((next = cur->next) != child) cur = next;` gets the loop's shape, with the register-to-register copy. Stepping
`next` in the body and `while (cur->next != child)` were no closer, the latter being a `cmp` on memory. Nothing tried changed
which register the load goes through. It may be the SDK compiler's copy propagation, as `baframe.obj` has these bytes, so it's
unconfirmed that any C gets it from cl 13.
