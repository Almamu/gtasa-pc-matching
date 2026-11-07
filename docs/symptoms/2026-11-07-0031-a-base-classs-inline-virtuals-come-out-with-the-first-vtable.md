# A base class's inline virtuals come out with the first vtable that uses them

Family: classes

**Symptom:** a run of tiny `CEntity` virtuals (`SetIsStatic`, `ProcessControl`, `ProcessCollision`, `ProcessShift`,
`TestCollision`, `Teleport`, `SpecialEntityPreCollisionStuff`, `SpecialEntityCalcCollisionSteps`,
`FlagToDestroyWhenNextProcessed`, `403e20`..`403eb0`) right after `CBuilding::CBuilding`, filed partly under `Building.cpp`
(#3) and partly under `Entity.cpp` (#4), though `CBuilding` overrides none of them.

**Try:** make them inline in `Entity.h`, with Android's bodies (`{}`, `{ return false; }`, `{ return 1; }`), and compile the
file whose constructor emits the first vtable that names them: `Building.cpp` lists all nine, and they matched there. The
same file's pool inlines (`CPool<CBuilding>`'s `GetIsFree`, `GetReference`, `SetIsFree`, `SetReference`, `New`, `Delete`,
`IsValidPtr`, `403f20`..`404050`) sit between its own functions, before `operator new`, and matched as `Building.cpp`'s too.
Other files that emit a `CEntity`-derived vtable (`DummyObject.cpp`) then emit copies of their own, and still compare clean.
