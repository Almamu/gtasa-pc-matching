# A cl 13 `__forceinline` on a helper makes VC6 inline what the original calls from it

Family: calls

**Symptom:** a RenderWare draft that inlines a helper the SDK's object has no copy of (so it was inlined everywhere)
also inlines a static that the helper calls, where the original calls that static out of line. The draft is too big
by roughly the static's size. Seen in rpskin.c: `SkinAtomicRead` (7c72a0) inlined `SkinCreateSkinData` through
`SkinCreate` (0x2be bytes against 0x260), and `SkinGeometryRead` (7c6d20) inlined one of its two.

**Try:** drop the `__forceinline` that was there for cl 13, and leave the helper a plain `static` defined above its
callers. VC6 still inlines the helper into every caller, as the original's compiler did, but it then weighs the helper's
own calls as second-level calls ([2026-11-12-0130](2026-11-12-0130-vc6-inlines-each-level-in-turn-within-a-budget-set-by-the-callers-size.md))
and keeps `SkinCreateSkinData` and `SkinFindNumUsedBones` out of line, as the original does. `SkinAtomicRead` matched
with only that. `SkinGeometryRead` also needed its `maxWeights` test as `if (!maxWeights)` with the old layout's arm
first, where Android tests `if (maxWeights)`
([2026-11-12-0022](2026-11-12-0022-vc6-lays-out-the-if-arm-first.md)).
