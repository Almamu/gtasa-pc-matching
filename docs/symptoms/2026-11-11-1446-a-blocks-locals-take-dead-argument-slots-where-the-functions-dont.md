# A block's locals take dead argument slots, where the function's don't

Family: locals

**Symptom:** the original gives the locals of a late block slots of their own in the frame, where cl puts some of them
in the slots of arguments that are dead by then (kept in a register since): the frame is smaller than the original's
and those locals' `lea`s point above the return address. Seen in `_rpMatFXD3D9VertexShaderAtomicDualRender`
(`816a80`, #341, effectPipesD3D9.c), whose second pass declared `srcBlend`, `destBlend`, `zWriteEnable` and `fogColor`
in its `if (secondPass)` block: cl put `zWriteEnable` and `fogColor` in `instancedData`'s and `resEntryHeader`'s slots,
for a frame of `0x18` against the original's `0x20`.

**Try:** declare them at the top of the function. With the four at function scope cl gave each its own slot, at the
original's offsets, and the frame was `0x20`; with only `zWriteEnable` and `fogColor` at the top it stayed `0x18`. It works the other way too:
where the original does keep a local in a dead argument's slot (`dualDesc` in `dispatch`'s), copying the argument to a
local (#563's copy) let cl do it. Moving locals to the top doesn't help where the original shares more than cl does:
in `_rpMatFXD3D9VertexShaderAtomicEnvRender` (`816310`) it only made cl's frame bigger.
