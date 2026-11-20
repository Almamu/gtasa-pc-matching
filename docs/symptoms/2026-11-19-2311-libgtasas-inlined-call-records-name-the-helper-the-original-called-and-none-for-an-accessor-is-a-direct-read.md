# libGTASA's inlined-call records name the helper the original called, and none for an accessor is a direct read

Family: calls

**Symptom:** our text calls a helper or accessor where Android's reads a field, or the other way round
(`GetModelIndex()` against `m_nModelIndex`, `CMaths::Max` against `MAX`, `GetColModel()` reached two ways), and
cl 13 gives the same bytes for both, so the binary can't choose.

**Try:** compare the function's `DW_TAG_inlined_subroutine` records with libGTASA's: compile our text spliced into
Android's file with r15c and diff the callees as a multiset per function (`dwcmp --inlined`, inl2's isweep2.py,
inl's cmp.py). Count the callees whose call file is the unit's (ours under both our file's name and Android's), or
same-file statics show as false misses. inl and inl2 (#3479, #3478) compared about 7,100 functions (inl2: 4108 agree,
292 differ, 660 don't compile) and landed 80 with the same bytes:

- **A helper the record names.** `CModelInfo::GetColModel` at eight sites (BreakObject_c::Init 990/995, cargen
  639, ...), `CVector::operator/=` and `operator+=` in handy.cpp, `CGeneral::SetRandomSeed` for `srand`, `CMaths::Floor`
  for `floor`:

  ```cpp
  objPos.z += CModelInfo::GetColModel(pObj->GetModelIndex()).GetBoundBoxMin().z + 0.25f;
  ```
- **No record for an inline accessor we call** means the original read the member: 13 `m_nModelIndex` sites with no
  GetModelIndex record, `m_nPedType` with no GetPedType, `GetBoundSphere().m_fRadius` with no Get/SetBoundRadius, and
  `CPlayerPed::MakePlayerGroupDisappear`/`Reappear` with no SetIsVisible record:

  ```cpp
  -            pPed->SetIsVisible(false);
  +            pPed->m_nFlags.bIsVisible = false;
  ```
- **Macros leave no record; `CMaths::Max`/`Min` do.** `DoSoftGroundResistance` and `DoBurstAndSoftGroundRatios` have
  no Max record and took `MAX(0.2f, ...)`; `ControlButtonSprint` (5504, 5506) and `cBuoyancy::CalcBuoyancyForce` (354)
  have one and took `CMaths::Max`. cl gave the same bytes in all six but `CTaskSimpleUseGun::SetMoveAnim` (tagged
  #3473).

A missing record is evidence only against forms that would leave instructions of their own: a temporary's constructor
folded into an assignment (setpieces' `TryToGenerateCop*`) or a dead read leaves none, and so does a reference getter
([11-14-2039](2026-11-14-2039-a-reference-getter-leaves-no-inlined-entry-in-libgtasas-dwarf.md)). And PC's own object
can overrule it: TaskCarUtils.obj has `GetAnimSequences` out of line (4d1350), called only from
`SetAnimOffsetForEnterOrExitVehicle`, so PC's source called it there, though libGTASA inlines `GetAnimSequence(0)` five
times. Where cl needs the form the record contradicts, the passes tagged it (#3464, #3473): `SetEntryExitFlagWithIndex`
(GetSlot inlined, no GetEntryExit), `ReadStreamedScriptData` (ReadInt32FromScript at 516/530/544/564),
`TestLineAgainstWater` (CMaths::Abs at 1583), `ProcessControlInputs` (CMaths::Clamp at 8424).
