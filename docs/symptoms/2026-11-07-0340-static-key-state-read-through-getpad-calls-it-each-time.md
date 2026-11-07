# A static read through `GetPad` still calls it each time

Family: calls

**Symptom:** `push 0`, `call CPad::GetPad`, `add esp, 4`, and then a `cmp word ptr` of a fixed address that doesn't use the result,
twice in a row, as for the Enter key in `CMenuSystem::InputGridMenu`. A `CPad` accessor that reads both states compiles to one call.

**Try:** go through the pointer for each of the two: `CPad::GetPad(0)->NewKeyState.kENTER && !CPad::GetPad(0)->OldKeyState.kENTER`.
`cl` evaluates the object even for a static member.
