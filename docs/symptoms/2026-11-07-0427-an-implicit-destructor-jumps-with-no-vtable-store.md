# A class with no destructor of its own gets a bare jump

Family: classes

**Symptom:** a destructor is only `jmp ~Base` (`CTaskSimpleRunAnimLoopedMiddle`, `61bca0`), where ours stores the vtable first:
`mov dword ptr [ecx], offset vtable / jmp ~Base`.

**Try:** remove `virtual ~X() {}` from the class, leaving the implicit one. The explicit empty destructor is what stores the
vtable. `CTaskSimpleRunNamedAnim` (`61bf10`) is the same, though Android's header declares one to control the order in its
object file.
