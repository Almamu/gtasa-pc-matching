# A post-decrement loop indexes with -1 and decrements last

Family: loops

**Symptom:** a loop going down keeps `i` itself as the index, `mov eax, [edx + esi*4 - 4]`, `mov cl, [esp + esi + 0Fh]`, then
`dec esi`, then a store, then `jne` on the `dec`'s flags, with a plain `test esi, esi; je` before it. Writing `[i - 1]` and
`i--` in the body turns the byte array into a pointer (`lea eax, [esp + 10h]`, `dec eax`) that adds 2 bytes.
Seen in `CVisibilityPlugins::RenderAtomicWithAlpha` (`732480`, #324).

**Try:** `while (i--) ... a[i] ...`. `do`/`while (--i)` under an `if`, `[i - 1]` with a local, and `while (i-- > 0)` didn't get it.
