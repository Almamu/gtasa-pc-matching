# Registers saved after an early return

Family: locals

**Symptom:** the original saves its registers at once (`sub esp, 8; test eax, eax; push ebx; push ebp; push esi; push edi;
je`) and its first early returns go through the shared `pop`s, while ours tests, returns and calls first and only pushes
once past them (`je; call; test; je; ...; or eax, -1; add esp, 8; ret`, then `push ebx` further down). Seen in
`_rwPluginRegistryAddPlugin` (#376), which Android writes as `if (!toolkitRegEntries) return -1;` then
`if (_rwGetNumEngineInstances()) { RWERROR(...); return -1; }` before the rest.

**Try:** put the rest of the function inside the first test, with the failing case falling to one `return -1` at the end:
`if (toolkitRegEntries) { if (_rwGetNumEngineInstances()) { RWERROR(...); return -1; } ... } return -1;`. cl then saves the
registers before the first branch, as the original does. Writing the second test as an `if`/`else` with a `goto`
didn't change anything: only the nesting did.
