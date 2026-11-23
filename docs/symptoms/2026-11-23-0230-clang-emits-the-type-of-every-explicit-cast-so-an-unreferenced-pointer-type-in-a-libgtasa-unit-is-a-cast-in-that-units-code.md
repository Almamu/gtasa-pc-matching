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
