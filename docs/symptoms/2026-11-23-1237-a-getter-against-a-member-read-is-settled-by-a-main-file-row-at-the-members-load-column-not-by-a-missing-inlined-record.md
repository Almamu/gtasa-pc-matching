# A getter against a member read is settled by a main-file row at the member's load column, not by a missing inlined record

Family: calls

**Symptom:** our text calls a one-load getter (`GetRwObject()`, `GetModelIndex()`) where libGTASA has no inlined-call
record for it, or reads the member where Android calls the getter. cl 13 gives the same bytes either way, and
[11-19-2311](2026-11-19-2311-libgtasas-inlined-call-records-name-the-helper-the-original-called-and-none-for-an-accessor-is-a-direct-read.md)
reads the missing record as "the original read the member". But clang also drops a getter's record when CSE leaves the
getter no code of its own (a second `GetModelIndex()`, `GetNormal()` on an element it already holds), so a missing
record of a pure getter proves nothing alone
([11-23-1130](2026-11-23-1130-an-accessor-whose-only-instruction-clang-reuses-leaves-no-inlined-record-so-its-absence-doesnt-rule-the-call-out.md),
fmp's case).

**Try:** read the row of the member's load in libGTASA (`tools/lines.py --cols`). A member read leaves the load in the
main file, at the member name's column. A getter moves the load into the header, onto the getter's own line, so a load
on a main-file row can't come from an inlined getter. wro (#3931, and its update after review) settled three sites this
way, all with the same bytes:

- `PhonePickUpCB` (453e40, phones.cpp:68 and 72): libGTASA's `ldr r0, [r0, #0x18]` loads are main-file rows 59:56 and
  62:57, the column right after `pCallBackPed->`, and the function has no GetRwObject record. An r15c splice of
  `pCallBackPed->m_pRwObject` gives both rows. `GetRwObject()` takes them away. So the member stays.
- `CBoat::Render` (6f0210, boat.cpp:624): the switch's `ldrsh.w r1, [r4, #0x26]` is the main-file row 595:9, with no
  record. The same function's skimmer test shows what the getter looks like: there the `ldrh r0, [r4, #0x26]` is
  `Core/Entity.h:239:40`, and there's a GetModelIndex record at 577. So `switch (m_nModelIndex)` stays.
- The coast-guard test in the same function (boat.cpp:714) is a switch. Its `ldrh` is the main-file row 694:9 and its
  compare is 694:2, at the keyword, which is the layout of the switch at 595 (595:2/595:9). The skimmer `if` at 577 has
  its compare at :5 instead. A switch's compare sits at the keyword and its load at the member, while `if (x == k)` puts
  both at the condition. wro first read 694 as undetermined and kept `if (GetModelIndex() == MODEL_COASTG)`. aud33
  (#3941) made it the one-case `switch (m_nModelIndex) { case MODEL_COASTG: ... }` that the row shows. A one-case switch
  is still a switch.

A missing record is still evidence for a store, which can't disappear under CSE. `CPed::ProcessEntityCollision`
(5e2530, Ped.cpp:2099): libGTASA's line 4055 has records for `GetPosition`, `operator*` and `operator-`, and none for
`CColPoint::SetPosition`. Our `SetPosition(...)` added one, so the steep-slope store is written out as
`aColPoints[nNoOfCollisions].m_vecPosition = ...`. The `GetNormal()` reads around it have only one record between
them, at 4050. The rest are CSE drops, so those reads stay undetermined.

One lead is left. `CTaskSimpleHoldEntity::DropEntity` (6930f0) has no `SetMoveSpeed` records, though Android's text
calls it twice, so the original wrote the stores out. But `m_vecMoveSpeed = CVector(0, 0, 0)`, whose constructor folds
away and leaves no record, against three member stores isn't settled yet. (lds19, #3946, has since settled it: both
stores are `m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f)`, with libGTASA's main-file rows at the `=`, 1217:27 and
1243:26.)

Other column tests of the same kind: an array index's row that the original's line lacks means it called the getter
([11-14-1056](2026-11-14-1056-an-index-row-on-the-line-is-an-inline-getter-the-original-called.md)), and a missing
`CVector` constructor record is settled by the columns too
([11-21-0112](2026-11-21-0112-a-missing-inlined-cvector-constructor-record-doesnt-rule-out-the-constructor-the-columns-do.md)).

gvm (#3933) used the same test at more sites. Not every swap was byte-neutral there. In
`CTaskSimplePlayerOnFoot::PlayerControlFighter` (687530) libGTASA calls the getters, and cl 13 with them is 6 bytes or
more than 1,100 bytes off, so those six sites are tagged #3818 instead (TaskPlayer.cpp:886).
