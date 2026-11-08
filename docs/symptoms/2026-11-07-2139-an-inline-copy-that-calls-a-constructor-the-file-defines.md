# An inline copy that calls a constructor the file defines

Family: calls

**Symptom:** an out-of-line copy of an inline constructor, filed under the file that defines its base class, calls the
base's constructor out of line, and compiling it in that file gives a body with the base constructor inlined (0x76 bytes
against 0x50). `CTaskComplexWanderCop`'s constructor at `460c80` (labelled `_ZN18CTaskComplexWanderC2Eih`, in
setpieces.cpp's range) calls `CTaskComplexWander::CTaskComplexWander` (`66f450`), which `TaskGoTo.cpp` defines above its
users, so `cl` inlines it there.

**Try:** leave it in asm: the copy came from a file that only had the base constructor's declaration (here setpieces.cpp,
whose `CTaskComplexWanderCop` destructor and `GetWanderType` copies sit beside it). The same file's copies that only call
the constructor, `Clone` (`460ce0`) and the deleting destructor (`460d60`), did match from `TaskGoTo.cpp`.
