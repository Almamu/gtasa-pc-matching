# VC6: a call the original makes where VC6 inlines is a budget gap the log measures to the unit

Family: calls

**Symptom:** a RenderWare draft has every call of the original but for one or two that VC6 inlines and the original
calls (or the other way round), usually the last calls of a function whose callees are inlined helpers.
`callcmp.py` lists them as `ORIG_CALLS`/`COUNT` (TextureDefaultRead 7f40f0: `RwTextureSetMaskName` for `""`;
RpClumpStreamRead 74b420: one `GeometryListDeinitialize` of three inside the inlined `GeometryListStreamRead`;
RpTriStripMeshTunnel 75b780: `_rpTriStripTunnelEdges`).

**Try:** read the `caller`/`call` lines (docs/decompiling.md#vc6s-inliner) and write the original's verdicts as
inequalities on the sizes: a callee over 40 is inlined if its size fits what's left, the calls in an inlined callee get
(what the caller has left - the callee's size) / `left`, and each inlined callee's size comes off. That gives the exact
gap, and it's exact in practice: TextureDefaultRead needs the inlined TextureDefaultNormalRead at 480 or more (463 in
Android's form); writing out every test in it (`== NULL`, `!= '\0'`, `== FALSE`, `!= 0`, +2 each, `a && b[0]` -> `!= NULL
&& != '\0'` +5) gives 482 and the original's call, and 478 doesn't (194 -> 171 differing lines, the rest is the
allocator). RpClumpStreamRead's inlined GeometryListStreamRead gets (1984 - 3 * 191 - 312) / 13 = 84 for its calls, 3 short
of the first `GeometryListDeinitialize` (87): RpClumpStreamRead 16 bigger (1012 with its tests written out) gives all 16 of
its calls the original's verdicts. A `do { } while (0)` round a macro's body adds 5 per use. The gap says how much size is
missing and where, not which form: weigh it against what else the source suggests, and say in the comment what the
log showed if no natural form fits.
