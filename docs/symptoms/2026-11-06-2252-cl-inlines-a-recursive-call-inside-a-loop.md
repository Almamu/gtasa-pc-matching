# cl inlines a recursive function's call inside a loop, and uses what it knows of its registers

Family: calls

**Symptom:** a call to a recursive helper should stay a call, but cl 13 inlines one level of it, or keeps a value in `ecx`
or `edx` across the call where the original saves `ebx`, `esi` or `edi` for it. In `_rwFramePurgeClone` (`baframe.c`,
#360), with the SDK compiler's inlined first level of `rwSetHierarchyRoot` written out by hand (a `while` over the children
calling `rwSetHierarchyRoot(child, newRoot)`), cl 13 inlined those calls one level more, though it leaves the plain
`rwSetHierarchyRoot(root, parent->root)` a call. So "cl never inlines a recursive function" holds for a call on its own,
not for one in a loop. Kept from inlining with `#pragma auto_inline(off)` around the helper, it then kept the child and the
root in `ecx` and `edx` across the calls, as it had compiled the helper already and knew it leaves them alone, `static` or
not. The SDK's own `baframe.obj` saves `ebx`, `esi` and `edi` instead.

**Try:** nothing found that matches: it stays a draft. A helper defined after its callers would hide its registers, but
the helper's place in the file isn't free when another caller follows it.
