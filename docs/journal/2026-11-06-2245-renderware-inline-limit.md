# 2026-11-06: RenderWare's inline limit

**Done:** `/d2inlS100` is in `RENDERWARE_FLAGS`, and 28 of the 30 `__forceinline`s in code that's linked are gone, with the
exact executable. Issues sa_modern#418, sa_modern#423, sa_modern#424, sa_modern#430, sa_modern#441, sa_modern#442 and sa_modern#476 had nothing left to mark.

**Learned:** each one was removed only if every matching function of its file stayed the same. `_rwFrameSyncHierarchyLTM` was the
best evidence: Android's plain recursive call matches now, where a level had to be written out by hand. See `docs/symptoms/`.

**Decided:** the value came from a sweep from 60 to 150, so it's a fit, and it stands in for a compiler we don't have. The drafts'
`__forceinline`s stay, as nothing checks them, and comments in drafts saying `cl` needs them may be out of date.

**Next:** see which drafts this helps, as their notes were written under the old limit.
