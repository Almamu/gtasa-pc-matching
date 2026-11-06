# Registers saved after an early return

Family: locals

**Symptom:** the game saves its registers at once (`sub esp, 8; test eax, eax; push ebx; push ebp; push esi; push edi;
je`) and its first early returns go through the shared `pop`s, while cl tests, returns and calls first and only pushes
once past them (`je; call; test; je; ...; or eax, -1; add esp, 8; ret`, then `push ebx` further down). Later `return -1`s
then get an epilogue of their own instead of jumping back to the first one, which moves the blocks around them. Seen in
`_rwPluginRegistryAddPlugin` (#376), written as Android has it: `if (!toolkitRegEntries) return -1;` then
`if (_rwGetNumEngineInstances()) { RWERROR(...); return -1; }` before the rest. The SDK's `batkreg.obj` (48 build 9044)
has the game's bytes, so it's that compiler's register saving, like the drafts of #425.

**Try:** putting the rest of the function inside the first test, with the failing case falling to one `return -1` at the
end (`if (toolkitRegEntries) { if (_rwGetNumEngineInstances()) { RWERROR(...); return -1; } ... } return -1;`), makes cl
save the registers before the first branch and gives the game's bytes exactly, unlike the nesting tried in #425. Writing
the second test as an `if`/`else` with a `goto` changed nothing. It was left a draft in Android's form anyway, with the
nested form in its comment, as a source shape that's only there for the prologue counts as bending it.
