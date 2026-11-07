# A one-case switch is dec and jne

Family: flow

**Symptom:** the original loads a value and tests it against 1 with `mov eax, [ecx+4]` / `dec eax` / `jne`, where ours has
`cmp dword ptr [ecx+4], 1` / `jne`, and nothing else differs. `CWindModifiers::FindWindModifier` (0x72c950, #87), with
Android's `if (Array[C].Type == WINDMODIFIER_HELI)`.

**Try:** a `switch` with the one case: `switch (Array[C].Type) { case WINDMODIFIER_HELI: ... break; }` gave the `dec` and
matched.
