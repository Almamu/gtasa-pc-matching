# PC's CFont text is 8-bit, and SetScale takes two floats

Family: game

**Symptom:** a call to `CFont::PrintString` or `AsciiToGxtChar` whose string buffers are 256 bytes for 256 characters, and
`CFont::SetScale` called with two floats pushed, where Android's `GxtChar` is 16-bit and its `SetScale` takes only a height.

**Try:** declare them with `char *` and `SetScale(float, float)` (width first: `SetScale` at `719380` stores `[esp+4]` to
`c71a64` and `[esp+8]` to `c71a68`), as `src/Game/Renderer/font.h` does. The asm labels `_ZN5CFont11PrintStringEffPc` and
`_Z14AsciiToGxtCharPKcPc` agree; other `CFont` labels still carry Android's `Pt`. `SecuromStateDisplay` (`744ae0`, #334)
passes `0.5f, 0.8f` where Android passes `0.8f`.
