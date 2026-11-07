# A result read back from the stack

Family: locals

**Symptom:** a `BOOL` result is stored to a stack slot once at the start (`xor edi, edi`, `mov [esp + 0x10], edi`), and an
error path later returns it with `mov eax, [esp + 0x14]` (or loads it into the return register that way), where ours has
`xor eax, eax` or `xor edi, edi` on that path, and the other registers come out swapped.

**Try:** look for an assignment of the value it already has. `RsSavePresetView` (skeleton.cpp) matched once Android's
`result = FALSE;` after `RsErrorMessage("Cannot write to preset view file")` was taken out: `result` was already `FALSE`
from its declaration, and without the assignment `cl` keeps the initial value in memory and reads it back.
