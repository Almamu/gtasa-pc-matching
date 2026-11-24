# A constructor's mem-initializer stores keep the lines they're written on, so libGTASA's store lines give the list's order, and stores above the brace row are a list

Family: order

**Symptom:** a constructor's exact r15c splice is byte-identical to libGTASA, but the rows come in another line order
than ours. Either our mem-initializer list names the members in another order than libGTASA's store lines, or ours
sets the members in the body while libGTASA's stores sit on lines above the constructor's `{`.

**Try:** clang gives each mem-initializer's store the line its entry is written on. Both clang and cl 13 still
initialise in declaration order, so the list's text order never changes a byte. libGTASA's store lines therefore give
the original's text order of the list, and a store on a line above the `{` row (the prologue row, where the vtable store
also sits) can only be a list entry. ord2 (#4012) put 89 constructors in that order, all with the same bytes. Each row
below was re-read:

- **A list in another order.** `CTaskSimpleSitDown::CTaskSimpleSitDown` (631030) has the
  base constructor at 1307:3, then `m_bIsFinished` (`strb [r0, #9]`) at 1308:3, `m_pAnim` (`str [r0, #0xc]`) at 1309:3
  and `m_sitOnStep` (`strb [r0, #8]`) at 1310:3, with the vtable store on the `{` row 1311:1. The members are declared
  `m_sitOnStep, m_bIsFinished, m_pAnim`, so the list's text order is the only thing the lines can show. It's now
  `m_bIsFinished(false), m_pAnim(NULL), m_sitOnStep(sitOnStep)` (TaskBasic.cpp:734-738). 47 lists were reordered like
  this, in 13 Task files and PedAttractor.cpp.
- **Body stores that were a list.** `CEventVehicleCollision::CEventVehicleCollision` has its eight member stores on
  1043:3 to 1050:3, all above the `{` row at 1051:1, and CEvent's inlined constructor's two stores on 48:3 and 49:3.
  So both are lists (Events.cpp:102-105, 375-386). 42 constructors' leading body stores moved into a list this way:
  CEvent and 34 more in Events.cpp, and seven Task constructors. Moving them changed no cl 13 byte in any of the 42,
  bit-fields included.
- **A body store at the list's end.** `CTaskComplexAvoidEntity::CTaskComplexAvoidEntity` has its stores on 4060 to 4065
  and `{` on 4066. The last line, 4065:3, is the store our body made, `m_bDoingIK = false;`, so it joined the list as
  the last entry (TaskGoTo.cpp:2629-2636).

Entries with no row of their own, because their stores merged or there are none, take the list's free lines in our
existing order. Their order isn't evidenced either way. A list whose rows fall outside the lines just above the `{`, or
that has a multi-line entry, needs placing by hand. Leads that stay: `CLoadMonitor::CLoadMonitor` (mobile's body is 23
lines longer), `CTaskComplexProstituteSolicit`'s 12 bit-field entries with no rows, `CTaskComplexWander` (libGTASA's
list has two more lines than our entries) and `CEventGroup::CEventGroup` (its loop rows are on the `{` line). The kit is
`~/.cache/gtasa-pc/fm/ord2/` (`ordx.py` finds the inversions, `prop.py` reorders a list, `conv.py` moves body stores
into one), and the table is `~/.cache/gtasa-pc/fm/ord2-result.txt`.

**The base class's call places an explicit base initializer (aud41, #4032).** With an implicit base initializer,
r15c puts the `bl` to the base constructor on the signature line. Where libGTASA has it at column 3 on the list's
first line, the list started with an explicit `CTaskSimple()` or `CTaskComplex()`. `CTaskSimpleSitIdle` (631160) has
it at -4:3 and `CTaskComplexWalkRoundCar` (6541b0) at -8:3, so both lists now start with the base, and a `CTaskTimer`
member's explicit default initializer gave up its line (the member gets the same constructor call either way). mil
(#4028) put 40 more constructors' stores where the rows put them, and aud41 left seven more base-call constructors as
leads (`~/.cache/gtasa-pc/fm/aud41-result.txt`).

This is the cheapest backed order fix there is: it costs no byte and no symbol. Most of the sweep's other "order" flags
weren't real, as
[the rsw12 caveats](2026-11-24-0257-rsw12s-sweep-classes-over-report-line-0-is-the-first-rows-line-order-flags-come-from-androids-inlined-callees-and-e-is-no-list-not-no-location.md)
say.
