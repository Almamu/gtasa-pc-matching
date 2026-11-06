# RenderWare's inlining limit looks higher

Family: calls

**Symptom:** a RenderWare function inlines a callee that `cl` won't without `__forceinline`, the cases behind #423, #424, #430,
#441 and #442.

**Try:** with every `__forceinline` removed from RenderWare, the default limit changed 16 of 259 matching functions and
`/d2inlS100` only 3, the fewest of any value tried from 60 to 150. So its compiler's inliner seems to reach further than this
one's, and `--flags '/d2inlS100'` shows whether that's all a function needs. `/Ox`, `/Ob2` and `/GF-` made no difference to this.
It's a fit, not proof of what RenderWare was built with, as its objects are stamped with another tool, but `RENDERWARE_FLAGS` has it now. It also makes
`_rwFrameSyncHierarchyLTM` match as Android has it, with a plain call to a recursive function that used to need one level written
by hand (#418). `__forceinline` is only left where this limit doesn't reach: `RpWorldRemoveAtomic`, `RpWorldRemoveLight`, and a
`static` a draft needs that has no address of its own (#473).
