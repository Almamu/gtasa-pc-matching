# A body cl 13 needed written out by hand can be what stops VC6 inlining it

Family: calls

**Symptom:** under VC6 `/O2 /G5 /Ob2` a plain function that the original inlines into its callers (and also emits) stays
a call, and `__forceinline` or `__inline` keeps it from being emitted. Seen in `baframe.c`: `_rwFrameInternalDeInit`
(7f0470, the SDK's `_rwFrameDeInit`) inlined into `RwFrameDestroy` and `RwFrameDeInit`.

**Try:** undo what was written out for cl 13. `baframe.c` had `RwFrameRemoveChild` and `RwFrameUpdateObjects` as
macros pasted into every caller, and the first level of the recursive `rwSetHierarchyRoot` written out by hand (#418),
because cl 13 wouldn't inline them. With the macro inside it, `_rwFrameDeInit`'s source was too big for VC6 to inline.
With Android's calls (`RwFrameRemoveChild(frame)`, `RwFrameUpdateObjects(child)`, `rwSetHierarchyRoot(child, root)`)
VC6 inlines each where the original does, defined after its caller or not, and inlines one level of the recursion by
itself. The whole file then matched, `#pragma auto_inline(off)` gone, with five drafts written for cl 13 matching too.

VC6 decides on each callee's own source size, so a callee whose callees are calls is small enough even when everything
it calls ends up inlined into it. Moving `RwFrameRemoveChild` (macro body) above its caller didn't help: definition
order isn't it, size is.
