# RenderWare's compiler inlines functions that cl won't

Family: calls

**Symptom:** a RenderWare function has the body of a bigger function of its file in it, where cl 13 at `/O2 /G5` keeps the
call. The SDK's `bamatlst.obj` in `rpworld.lib` (48 build 9044, the same bytes as the game) inlines `_rpMaterialListStreamGetSize`
into `_rpMaterialListStreamWrite`, and `_rpMaterialListSetSize` and `_rpMaterialListDeinitialize` (five times) into
`_rpMaterialListStreamRead`. cl did inline the small ones by itself (`_rpMaterialListAlloc`, `_rpMaterialListGetMaterial`,
`_rpMaterialListInitialize`, a `static` size helper), and `__inline` on the bigger ones changed nothing. `__forceinline` on
their definitions did inline them, and their out-of-line copies still matched. With that, both callers were left with one
difference each in where their returns go: the original gives some returns an epilogue of their own (returning the zero a
call left in `eax`, or `mov eax, esi` straight after the `len == 0` test), while cl sends them to another return's epilogue.
Nothing tried in the source changed that (single exits, nested `if`s, returning the call's value, `||`).

**Try:** check the SDK's object first: if it has the inlined body, `__forceinline` gets it, but it's a FAKEMATCH, and the
return merging may still leave the caller a draft, as `_rpMaterialListStreamWrite` and `_rpMaterialListStreamRead` are (#340).
