# VC6: an explicit compare with zero is the one node more that keeps a helper out of line

Family: calls

**Symptom:** under VC6 `/O2 /G5 /Ob2` a helper is inlined into a caller (or a static into every caller and dropped)
where the original calls it, its own bytes match, and the drafts so far only kept it out of line with a dead local or a
statement split in two (docs/symptoms/2026-11-12-0018-vc6-inlines-a-helper-whose-body-is-a-few-statements-smaller.md).

**Seen:** VC6 weighs a test written as `x != 0` more than the bare `x`, while both compile to the same `cmp`/`test`
and jump. One such test was enough twice:

- `SkinFindNumUsedBones` (7c70c0, rpskin.c): `if (((RwUInt32 *)&weights[i])[j] != 0)` keeps it out of line in
  `SkinGeometryRead`, `SkinAtomicRead` and `RpSkinCreate`, as the original calls it; with `if (...[j])` it was inlined
  into all three unless a `shift` local was added (#1867).
- `RxHeapAlloc` (809aa0, p2heap.c): `} while (--n != 0);` keeps it a call in `RxHeapRealloc` (809d10); with
  `while (--n)`, Android's, VC6 inlined it there unless the result went through a local first (#1967).

`(RwUInt8)` casts in place of `& 0xFF`, `size <= freeEntry->size` and a declaration split from its assignment didn't
change the inlining in these two.

**Try:** before a dead local or a split statement, write the function's bare tests (`if (x)`, `while (--n)`) as
explicit compares with zero, one at a time, and check the callers with `try-func.py`. RenderWare's own headers
write their tests that way (`(determinant.nInt != 0)?` in rwplcore.h's matrix macros), so it's the plain form.
