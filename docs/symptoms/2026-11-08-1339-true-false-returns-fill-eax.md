# A Bool8 returned with xor eax, eax and mov eax, 1

Family: flow

**Symptom:** a function returning `Bool8` (or `bool`) ends `xor eax, eax; ret` and `mov eax, 1; ret`, where ours has
`xor al, al` and `mov al, 1`. Its callers still test `al`. `CStreaming::IsVeryBusy` (4076a0).

**Try:** `return (CRenderer::IsLoadingPriority() || ms_numModelsRequested > 5) ? TRUE : FALSE;`. The ternary's operands
are `int`, so the whole register is set before the conversion. Matched. Writing the result to an `int32` local and
returning it does the same.
