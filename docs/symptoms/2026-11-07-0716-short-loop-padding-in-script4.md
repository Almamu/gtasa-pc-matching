# Short loop padding, twice more in script4

Family: tools

**Symptom:** two more functions whose only difference is a loop's padding being shorter than what `cl` emits, as in
[some-of-the-original-isnt-what-cl-emits](2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md):

- `CTheScripts::AddToBuildingSwapArray` (`481140`): a 2-byte `lea ebx, [ebx]` (`8D 1B`) before its second loop, where `cl` has
  the 6-byte one, so the rest sits 4 bytes later here. After its `ret`, the original has `FF B7 EB 60 90 90` and nops.
- `CTheScripts::AddScriptSphere` (`483b30`): a 2-byte `lea ecx, [ecx]` (`8D 09`) where `cl` has the 3-byte `8D 49 00`, so the
  rest sits a byte later. The byte after its `ret` is a stray `36`.

Every instruction and register is otherwise the same. In both the original's loop top isn't 16-byte aligned (`4811ac`,
`483b3f`), where ours is.

**Try:** nothing found: both are drafts. The function next to the first, `AddToInvisibilitySwapArray` (`481200`), has no
loop padding and matched.
