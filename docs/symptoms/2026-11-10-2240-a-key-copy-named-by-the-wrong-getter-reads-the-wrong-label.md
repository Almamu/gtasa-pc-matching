# A key getter's copy tried as the wrong getter reads another label

Family: tools

**Symptom:** `57c360` was taken for `CPad::GetEscapeJustDown` and tried from Frontend.cpp, and `--accept` refused it
because its `NewKeyState`/`OldKeyState` reads went to `unk_b731b0 + 28` and `unk_b72f40 + 28` while every alias file
sends those names to `_ZN4CPad11NewKeyStateE` (b73190) and `_ZN4CPad11OldKeyStateE` (b72f20). The labels between them in
`asm/bss` are IDA's, so any address inside the 0x270-byte `CKeyboardState` that the code didn't mean is named after the
nearest one before it.

**Try:** Read the offset the asm reads from the state's start. `57c360` reads b733e4 and b73174, 0x254 into both
states, which is `kBACKSP`: it's `CPad::GetBackspaceJustDown`, which Frontend_PC.cpp emits next to its other pad copies
(57c330 `GetReturnJustUp`, 57c3a0 `ButtonCrossJustUp`). `GetEscapeJustDown`'s `kESC` is at 0x218, and its copy is 572db0.
Compiled as itself the references went to the right labels with no alias change. Its body is the `if (...) return true;
return false;` form (`mov al, 1`): Pad.h's `return a && !b;` gives `mov eax, 1`, as in
[2026-11-10-0451](2026-11-10-0451-a-returned-and-is-an-int-an-if-returning-true-is-a-byte.md).

That change to Pad.h flips Stats.cpp's `FindCriminalRatingString` pad (#1259): three bytes at 55a40f, and the build
matches again with one `struct Dn;` fewer there. Changing a one-line inline into an `if` form adds no declaration, so the
count that pad depends on isn't only declarations.
