# clang emits the type of every explicit cast, so an unreferenced pointer type in a libGTASA unit is a cast in that unit's code

Family: classes

**Symptom:** you think the original casts `this` (or another pointer) to a class that Android's text never names in that
file. The rows fit the cast's length, but a column alone doesn't show a type. Or a libGTASA unit's DWARF holds a
`DW_TAG_pointer_type` to a declaration-only class, and no variable, member, parameter or return type refers to it.

**Try:** read that pointer type as a cast. clang 5 writes a type DIE for the target type of every explicit cast in the
unit's code, even when no variable has that type. So a pointer type that nothing else in the unit refers to marks a cast
somewhere in the unit. That backs a cast form that Android's text lacks. fin2 (#3861) landed one in
`CPhysical::ProcessCollision` (54dfb0). The trailer arm now writes `((CTrailer *)this)->m_aWheelRatios[j] = 1.0f;`
(Physical.cpp:4603). The include `#include "../Vehicles/Trailer.h"` (Physical.cpp:32) is part of the same form, as the
member access needs the complete class and no header Physical.cpp reads includes it. Same bytes. The evidence is:

- **The rows.** In libGTASA the car arm's store is at Physical.cpp:1495:47, the bike arm's at 1500:41 and the trailer
  arm's at 1505:44 (fin2's result file numbers them 358, 363 and 368). That is 6 columns fewer for `CBike` than
  `CAutomobile`, and 3 fewer for `CTrailer`.
- **The type.** libGTASA's Physical.cpp unit (CU at 0x9d7474) has `DW_TAG_pointer_type` 0x9e2372, whose type is 0x9e2377
  `CTrailer` (`DW_AT_declaration`). No DIE in the unit refers to 0x9e2372. Get it with `llvm-dwarfdump --regex -n
  '.*Physical\.cpp$'` for the CU's offset, then `--debug-info=<offset> -c -r 100000`. The unit's other unreferenced
  pointer types, `CBike *`, `RwFrame *` and `const RwObject *`, are cast targets in our text or in RenderWare's macros.
- **The splice.** Android's text has no CTrailer at all. The r15c splice with the cast gives both the 1505:44 row and
  the unreferenced `CTrailer *` DIE.

Look for the cast on a line whose columns fit the class name's length. fin2's kit and splices are in
`~/.cache/gtasa-pc/fm/fin2/` (`v/`, `cc/`).

**What a cast type does and doesn't show (cst, #3879).** cst scanned all 732 libGTASA units: 978 type DIEs nothing
refers to, 836 of them pointer types. 364 units map to our files. The scanner and its splice kit are in
`~/.cache/gtasa-pc/fm/cst/` (`README.txt`; `kit/unref.py` lists a unit's unreferenced types, `kit/spl.py` splices an
edit into Android's file). Read the DIEs this way:

- **A reference cast leaves no DIE.** `(T &)x` is an lvalue cast and clang writes no type for it, so a missing `T &`
  says nothing. An unreferenced `T *` next to a reference cast of ours means the original cast a pointer there.
  `CCarEnterExit::IsPlayerToQuitCarEnter` now has `((CPlayerPed *)&ped)->GetPadFromPlayer()` (TaskCarUtils.cpp:621).
  The unit has an unreferenced `CPlayerPed *`, and row 1423:37 is the call's column for the pointer form with one tab
  (the reference form gives 35).
- **No `T *` in the unit at all rules out a pointer cast to T** in the code the unit emits, base classes included.
  player.cpp has no `CTaskComplexEnterCar *` at all, only const ones. Its three unreferenced types,
  `CTaskComplexEnterCarAsDriver *`, `CTaskComplexDragPedFromCar *` and `CTaskComplexEnterCarAsPassenger *`, are
  `CPlayerInfo::Process`'s three casts now (player.cpp:1366, 1372, 1391). TaskSecondary.cpp has no non-const
  `CEventEditableResponse *`, and its `CEventGunShotWhizzedBy *` (0x00fe2837) is unreferenced. So
  `CTaskSimpleDuck::MakeAbortable` casts to the derived class (TaskSecondary.cpp:1169), in the arm that tests
  EVENT_SHOT_FIRED_WHIZZED_BY.
- **Const and non-const casts leave different types.** TaskAttack.cpp has an unreferenced non-const
  `CEventGunAimedAt *` (0x00e372b4), so `CTaskComplexKillPedOnFootArmed::MakeAbortable` casts without const
  (TaskAttack.cpp:2372). EventHandler.cpp's `CEventChatPartner *` (0x007aa025) is the same case
  (`ComputeChatPartnerResponse`, EventHandler.cpp:437, where the local stays const as the DWARF has it).
- **A const cast to a type a local already has leaves nothing new (aud28, #3888).** The type is the local's DIE, now
  referenced. So the evidence for a const cast is that the non-const type is missing. EventHandler.cpp's only
  `CEventPedToFlee` pointer types are const: 0x007aa0d3 is the local `pEventPedToFlee`'s type (DWARF 4809), and
  0x007b0265 is the declaration's `this`. The function has concrete inlined instances, so a non-const cast would have
  left a `CEventPedToFlee *`. That's why `ComputePedToFleeResponse` keeps Android's
  `(const CEventPedToFlee *)pEvent` (EventHandler.cpp:492).
- **RenderWare pointer types aren't evidence.** `RwV3d *`, `RwRGBA *`, `RwFrame *` and `const RwObject *` come and
  go between libGTASA's RW headers and Android's RWMBR, which writes some macros as inlines. Most of the 430
  unreferenced types that our .cpp never casts to are RW types (188 are left after taking out the types some header
  casts to).

None of this changes PC's bytes. cl 13 gives the same code for a cast to the derived class that calls an inherited
non-virtual inline, and for a const or a non-const pointer cast. A cast's spelling also costs no symbol. A whole-file
try-func of all five units kept every function, the count-fragile TaskAttack.cpp and EventHandler.cpp included. So the
DIEs choose the form. The rows help where the type's name changes the length: Bike.cpp's
`((CBmx *)pVehicle)->m_nFixRightHand = 0;` (Bike.cpp:3283, with `#include "Bmx.h"`) fits the store's row, 5628:39 (the
`strbne` at 567a34), with two tabs, where the CBike form gives 40. cst's result file calls it 43:39, counted from
the function's first row (5585). Not every DIE had a site. cst's leads are in `~/.cache/gtasa-pc/fm/cst-result.txt`. cst2 (#3890) has since
landed PedIntelligence's `IsInACarOrEnteringOne` (the unit has no `CTaskComplexEnterCar *`, so both of the old casts
were contradicted), Vehicle.cpp's `KillPedsGettingInVehicle`, TaskTypes.cpp's `IsFleePedTask` and script11's
`CHeli *`. TaskGoTo.cpp's non-const event casts, PedGroup's two reference casts and AEPedAudioEntity's `CAutomobile *`
are still open. A cast of ours with no DIE in the unit (`FindPlayerTrain`'s `(CTrain *)`, cheat.cpp's
`(CBmx *)`) is a downcast the code needs, so it can't simply go.
