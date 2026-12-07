# 2026-11-06: CPCKeyboard and CDraw

**Done:** all of `Game/Core/ps2keyboard.cpp` (sa_modern#177) and `Game/Renderer/Draw.cpp` (sa_modern#294).

**Learned:** `CDraw` isn't Android's. Here `SetFOV` only stores its one argument, and `CalculateAspectRatio` picks `16/9`, `5/4` or
`4/3` from two flags instead of asking the OS for the screen's size. The shape that matches has identical arms, which is why
it's a FAKEMATCH (sa_modern#391).

**Decided:** both flags stay placeholders, as nothing here shows what they are, and neither is declared as a member of anything
yet.

**Next:** more chunks.
