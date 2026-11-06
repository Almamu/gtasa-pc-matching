# A byte return gives `mov al, 1` and a bool return `mov eax, 1`

Family: classes

**Symptom:** an out-of-line copy of a `return a && !b;` inline ends in `mov al, 1 / ret` and `xor al, al / ret`, but ours
has `mov eax, 1` and `xor eax, eax`, one byte longer. Seen in `CPad::GetReturnJustDown` (`4d5980`, `CPad__isEnterJustPressed`,
#105), declared `bool` as Android has it. Its neighbours `ButtonCrossJustDown` and `GetKeyJustDown`, which are `bool` in
Android too, do end in `mov eax, 1`, and `GetLeftMouseButtonJustDown`, which Android declares `bool8`, in `mov al, 1`.

**Try:** the return type: with `bool8` (`unsigned char`) `GetReturnJustDown` matched. Here `cl` sets the whole of `eax` for a
`bool` result and only `al` for a byte, so the width of the move tells the two apart.
