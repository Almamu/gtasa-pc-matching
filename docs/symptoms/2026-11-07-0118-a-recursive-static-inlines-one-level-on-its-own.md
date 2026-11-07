# A recursive static inlines one level on its own

Family: calls

**Symptom:** a RenderWare caller has one level of a recursive static helper in its body and calls the helper for the level
below, as the 9044 compiler does (`docs/symptoms/*inlines-one-level-of-recursion*`). `_rwFrameListInitialize` (`8075d0`,
#374) stores the child, then calls `breadthFirst` for the child's `next` and `child`.

**Try:** write the plain call first: at `/d2inlS100` cl 13 inlines one level of `static RwBool breadthFirst(RwFrame ***,
RwFrame *)` into its caller by itself, with no level written out by hand. What's left there was PC's own code (the root is
stored and only its `child` goes to `breadthFirst`, not Android's whole `rwFrameListMakeBreadthFirst(&fppCur, frame)`) and
`fppCur` in the argument's slot (#642).
