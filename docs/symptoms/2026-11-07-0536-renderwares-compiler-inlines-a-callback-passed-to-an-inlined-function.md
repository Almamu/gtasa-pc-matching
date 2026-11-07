# RenderWare's compiler inlines a callback passed to a function it inlines

Family: calls

**Symptom:** where a RenderWare function calls a `static` helper with a function's address as an argument, the original
inlines the helper and then the callback in its loop, keeping `mov eax, offset _Callback` / `test eax, eax` for the helper's
NULL test. `_ForAllNodesWriteClusterAllocations` (`80fc30`, #381) does it to `_EnumPipelineClusters` and
`_MyEnumPipelineClustersCallBack`, whose `StalacMiteAlloc(8)` is in its body; the SDK's `p2dep.obj` (48 build 9044) has the
game's bytes. cl 13 inlines `_EnumPipelineClusters` but calls the callback through the pointer.

**Try:** nothing short of writing the callback's body into the loop by hand, so it's a draft.
