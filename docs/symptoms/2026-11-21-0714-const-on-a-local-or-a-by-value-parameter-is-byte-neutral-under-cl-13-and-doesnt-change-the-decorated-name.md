# `const` on a local or a by-value parameter is byte-neutral under cl 13, and doesn't change the decorated name

Family: locals

**Symptom:** libGTASA's DWARF has `const` (or pointer-to-const, reference-to-const) on a local or a by-value parameter
where ours has none, or the other way round, and you can't tell from the bytes which one PC's source had.

**Try:** take the DWARF's qualifier. qul (#3674) did this for 60 of typ's 75 qualifier leads, adding `const` on 35 and
removing it on 25, and every one kept the same bytes (whole-file try-func, 0 failed). That included these cases:

- initialised local aggregate arrays, which cl 13 still builds on the stack with `const` (`whitespace[]` in
  LoadVehicleUpgrades and LoadClothesFile, `pUpgradePrefixes[14]`/`pReplacementPrefixes[9]` in
  `CAtomicModelInfo::SetupVehicleUpgradeFlags`, `aIdleAnims[4][2]` in `CTaskSimplePlayerOnFoot::PlayIdleAnimations`):

  ```cpp
  const UpgradePrefix pUpgradePrefixes[14] = {
  ```
- ints and floats with constant initialisers, which cl folds either way (CHeli::Render's `ROTOR_MOVING_MAX_ALPHA`
  lost its `const`, CTaskComplexBeInCouple::ControlSubTask's `fOffset` too);
- pointer-to-const locals that are then cast (ComputePedToFleeResponse's and ComputeVehicleToStealResponse's event
  pointers, with the casts as they were).

Top-level `const` on a by-value parameter isn't part of MSVC's decorated name, so it can be written in the definition
alone and the header's declaration left as it is. It links and matches:

```cpp
CTask *CPedIntelligence::FindTaskByType(const int iType) const    // PedIntelligence.h still has (Int32 Type)
CTaskSimpleHoldEntity *CPedIntelligence::GetTaskHold(const bool bOnlyReturnSecondaryTask) const    // and (bool ...)
```

The same went for removing it, in `CTaskSimpleAnim::CTaskSimpleAnim` and three `CreateSubTask(int iSubTaskType)`s.
Where `const` doesn't compile because the local is written again later, the DWARF's qualifier backs a single
initialiser. `CPedGeometryAnalyser::ComputeEntityHitSide` (5f1450) had `f0 += segmentplane_ds[i0];` after the
declaration. It took Android's one-statement form, which came out the same bytes:

```cpp
const float f0 = DotProduct(vPos, segmentplane_normals[i0]) + segmentplane_ds[i0];
const float f1 = DotProduct(vPos, segmentplane_normals[i1]) + segmentplane_ds[i1];
```

Leads to skip: a lead's local that's assigned after its declaration (a loop counter, a switch-assigned flag) or
written through a reference is a mispairing, not a qualifier. qul skipped five of these. The typedef spellings of the
same pairing are in
[11-21-0401](2026-11-21-0401-libgtasas-dwarf-keeps-typedef-names-so-a-plain-int-there-backs-int-over-int32.md).
