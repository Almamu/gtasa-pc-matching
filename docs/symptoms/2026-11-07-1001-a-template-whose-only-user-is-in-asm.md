# A class template whose only user is still in asm

Family: classes

**Symptom:** a file's range holds a template instance's members (`CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>`
in script9.cpp, `CTask_85A388__*`), but what instantiated them, a `new` in `ProcessCommands1700To1799`, is too big to
translate yet, so `cl` emits none of them; unreferenced inline copies (`SetMoveState`, `SetEntitySeekPosCalculator`) go
missing the same way.

**Try:** explicit instantiation of each member the original user needed, `template CTask *CTaskComplexSeekEntity<...>::Clone()
const;` and so on, in the vtable's order, with a comment saying what it stands in for. It changes no function's code:
the constructor, destructors, `Clone`, `MakeAbortable`, `CreateFirstSubTask`, `ComputeSeekPos` and the two inlines then
matched (#70). Instantiating the whole class (`template class ...;`) also works, but emits every inline of the class.
