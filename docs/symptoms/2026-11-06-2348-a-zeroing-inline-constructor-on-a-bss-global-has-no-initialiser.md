# A `.bss` global whose inline constructor only zeroes it has no static initialiser

Family: classes

**Symptom:** a global of a class with a constructor has no function in "Static initializers" storing to it, yet an
unreferenced out-of-line copy of the constructor sits at the head of its file. `PcSaveHelper` (`c17034`) and
`sub_619010` (`mov eax, ecx / mov dword ptr [eax], 0 / ret`) are like this.

**Try:** define it as Android does. `C_PcSave PcSaveHelper;`, with Android's inline `C_PcSave() : ErrorCode(0) {}`, compiles
to no `.text$yc` or `.CRT$XCU` section at all, as `cl` sees the store is the zero `.bss` already holds, but the constructor's
copy is still emitted, and it matches `619010`. So the rule against defining globals with constructors (PR #548) doesn't
apply to one like this: check the object's sections (`objdump -h`) before leaving it `extern`.
