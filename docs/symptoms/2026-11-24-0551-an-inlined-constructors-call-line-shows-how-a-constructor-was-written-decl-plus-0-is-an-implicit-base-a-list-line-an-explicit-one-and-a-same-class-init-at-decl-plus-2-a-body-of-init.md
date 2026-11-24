# An inlined constructor's call line shows how a constructor was written: decl+0 is an implicit base, a list line an explicit one, and a same-class Init at decl+2 a body of `Init();`

Family: classes

**Symptom:** a constructor's exact r15c splice is byte-identical to libGTASA and its member stores sit on libGTASA's
lines, but the base constructor or a helper is inlined, so there's no `bl` row to place it. Or libGTASA's store rows
are on another function's lines (its `}` row comes before them), where Android's text sets the members directly.

**Try:** list the `DW_TAG_inlined_subroutine`s directly under the constructor and compare each one's
`DW_AT_call_line` with the constructor's `DW_AT_decl_line`, then pair our splice's rows with libGTASA's by code offset
and count lines from the decl line or the `{`, never from our list's first line (our signatures wrap). Each DIE and
row below was re-read:

- **An inlined base at decl+0 is implicit, and on a list line it was written.** `CEventSexyVehicle::CEventSexyVehicle`
  (4af010) is declared at 4319, inlines `CEvent::CEvent` at call line 4320, stores `m_pSexyVehicle` at 4321:3 and has
  its `{` row at 4322:1. Our implicit base put the call on the decl line. aud42 (#4047) wrote `: CEvent(),` there and
  in nine more Events.cpp constructors, which moved every splice's call line to decl+1 with the same ARM and cl 13
  bytes (Events.cpp:1410-1413). The control is `CEventCopCarBeingStolen` (4b1740): declared at 6671 with `CEvent` at
  6671, so it keeps its implicit base. aud41's out-of-line rule (#4032, in
  [the mem-initializer file](2026-11-24-0257-a-constructors-mem-initializer-stores-keep-the-lines-theyre-written-on-so-libgtasas-store-lines-give-the-lists-order-and-stores-above-the-brace-row-are-a-list.md))
  only read `bl` rows, so it couldn't see these.
- **Count from the decl line or the `{`.** `CTaskComplexSitDownThenIdleThenStandUp` (631460) is declared at 1670,
  with `blx CTaskComplex::CTaskComplex` at 1671:4, stores on 1672-1674 and `{` at 1675:1. Our signature takes two
  lines, so `: CTaskComplex(),` is on TaskBasic.cpp:892, four lines above our `{` at 896, as in libGTASA.
  `CTaskComplexEnterCar` (63a220) has its base call at 1801:3, decl+2 (TaskCar.cpp:70, after a three-line signature).
  aud41's scan wanted libGTASA's row at or below our first list line, and missed both.
- **Implicit member initialisers also go on the decl line.** `CTaskSimpleStandStill` (62f310) is declared at 82 with
  its implicit base call at 82:24, the constructor name's column, and `CTaskTimer::CTaskTimer` inlined at call line
  82 too, its stores on TaskTimer.h:13. The members are stored on 83:3 to 86:3 and the `{` is at 87:1, so there's no
  list line for our `m_timer()` (TaskBasic.cpp:95). aud42 found 19 constructors that write `m_timer()` where every
  libGTASA `CTaskTimer` call is at decl+0, and 38 more Events.cpp constructors whose inlined base is at decl+1 while
  ours is implicit. Both are readable either way, so they're leads, not debt
  (`~/.cache/gtasa-pc/fm/aud42/leads-inl.txt`).
- **A same-class helper at decl+2 whose stores are on its own lines is a body of one call.**
  `CPlaceName::CPlaceName` (571f10) is declared at 30, inlines `CPlaceName::Init` at call line 32, has its store rows
  on Init's lines (user.cpp:39:11 and 40:8) and its `}` at 33:1. `CCurrentVehicle::CCurrentVehicle` (572030) is
  declared at 214, inlines `CCurrentVehicle::Init` at 216, stores at 221:18 and has its `}` at 217:1. mil2 (#4042) wrote
  both as `{ Init(); }` (user.cpp:102-105, 145-148), and the splice reproduces the `}` row four lines before the store.
  Android's direct stores aren't the original's text here. The other constructors whose libGTASA copy inlines a
  same-class helper (CFire, CDecision, CPedClothesDesc, `CMatrix(RwMatrix *)`, CWeapon and others) already call it on
  libGTASA's call line.

**A merged store sits on the first member's line, in declaration order.** In `CTaskComplexBeStill::CreateFirstSubTask`
(call line 294), the inlined `CTaskSimpleStandStill` stores `m_bForever` and `m_bTillStopped` with one `strh r3, [r0,
#0x18]` at 84:3, which is `m_bForever`'s line. The out-of-line copy stores them separately, `strb` at 84:3 and 85:3.
So an inlined instance shows where an entry with no row of its own was written: map each instance's store offsets to
members through the DWARF's member offsets (mil2's `inlprof.py`, `inlshow.py` and `layout.py` in
`~/.cache/gtasa-pc/fm/mil2/kit/`). mil2 saw one exception: a bit-field word's merged store took the last bit-field's
line. Leads: `CTaskComplexWander`'s two `CNodeAddress` entries are explicit at decl+5 and decl+6, and
`CTaskComplexKillPedOnFootArmed`'s two `CVector` entries are adjacent (decl+15/+16) where ours are at +18/+20.
