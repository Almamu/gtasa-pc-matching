# An array of a class with no constructor of its own still emits one

Family: calls

**Symptom:** a lone `mov eax, ecx / ret` placeholder right before a file's first function, with no callers, after the file's
other used inlines (`sub_6FAA00`, after `CTimeCycle`'s four getters, before `CCoronas::RenderOutGeometryBufferForReflections`).

**Try:** look for a global array of a class that declares no constructor but has a member that does. `CCoronas::aCoronas` is
64 `CRegisteredCorona`s, whose `CVector Coordinates` has the empty `CVector() {}`: compiling `Coronas.cpp` lists
`??0CRegisteredCorona@@QAE@XZ` (and `??_H`, the vector constructor iterator) among its functions, though the object has no
`.text$yc`/`.CRT$XCU` initialiser, and that constructor matched at `6faa00`. `?GetPosition@CColPoint@@QAEAAVCVector@@XZ` has the
same bytes; the implicit constructor was chosen because no other file can emit it, while `CColPoint`'s getter is used in many.
