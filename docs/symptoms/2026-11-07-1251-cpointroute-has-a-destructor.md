# CPointRoute has a destructor on PC

Family: classes

**Symptom:** `delete m_pRoute` of a `CPointRoute` compiles to a bare `push eax; call CPointRoute::operator delete`, where the
original tests the pointer first (`test eax, eax; je`), in `CTaskComplexDrivePointRoute::~CTaskComplexDrivePointRoute`
(`643490`) and in every other destructor that deletes one. An unreferenced `sub_63CF70` in TaskCar.cpp's range is
`test byte ptr [esp + 4], 1` and a call to `CPointRoute::operator delete`: a scalar deleting destructor.

**Try:** `~CPointRoute() {}` in `src/Game/Control/Route.h`, though Android's header has none. The destructor matched, and cl then
emits `??_GCPointRoute@@QAEPAXI@Z`, which matched `63cf70`. With no destructor, `delete` doesn't test for `NULL` and no
`??_G` is emitted.
