# cl folds a one-bit mask compare into test

Family: flow

**Symptom:** the original tests a single flag with `mov ecx, [eax + 0Ch]`, `and ecx, 20000h`, `cmp ecx, 20000h`, `je`
(often on a copy of the flags that it keeps for a second test, `and edx, 3` / `cmp dl, 3`), where cl emits
`test dword ptr [eax + 0Ch], 20000h` / `jne`. Seen in the 9044-built `d3d9vertexshaderutils.obj` (#341): eight functions
test `rwMATRIXINTERNALIDENTITY` like that, while d3d9device's (also 9044) `RwD3D9SetTransformWorld` uses `test`.

**Try:** nothing reaches it. With cl 13 at `/O2 /G5`, `(f & C) == C`, `!= C`, `!((f & C) ^ C)`, a cast to `int`, a local
holding the masked value and a `switch` on it all came out as `test`; `(f & C) < C` keeps `and`/`cmp` but branches with
`jae`/`jge`. A mask of more than one bit (`(f & 20003h) != 20000h`) does keep `and` and `cmp`. The eight functions are
drafts.
