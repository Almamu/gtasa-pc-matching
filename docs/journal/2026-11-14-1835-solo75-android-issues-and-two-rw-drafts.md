# 2026-11-14: solo75, Android issues from sa_modern#2478 on, and RpClumpClone and _rxChaseDependencies

**Done**
- Read the PRs merged from sa_modern#2478 to sa_modern#2500 against Android's main and libGTASA's DWARF and line table. Opened thirteen issues
  on Almamu/gtasa-android-matching, sa_modern#2583 to sa_modern#2592: _rwPalQuantMatchImage (sa_modern#2484), CameraBuildPerspClipPlanes
  (sa_modern#2488), CameraUpdateZShiftScale, bavector.cpp's VectorMult* (one issue for the four), RwMatrixRotateOneMinusCosineSine,
  _rpAtomicResyncInterpolatedSphere (all sa_modern#2487), RwTextureCreate (sa_modern#1893), RtSlerpGetMatrix (sa_modern#1936),
  CVehicleModelInfo::PreprocessHierarchy (sa_modern#2480) and ProcessCommands700To799's temp_float (sa_modern#1273). From the later
  PRs, sa_modern#2596 (CPlaceable::GetPosition's if/return after the class, sa_modern#2495) sa_modern#2597 (GenerateOneRandomCar's
  bracketed Dist product, sa_modern#2499) and sa_modern#2598 (CTaskComplexSequence's members after its methods, sa_modern#2493).
- Skipped: CTaskSimpleUseGun::ProcessPed (Android already has the set-then-clear form, from sa_modern#2436), CPed's
  `(fHitGround = Magnitude2D())` (sa_modern#2163: Android's own note calls the columns unconfirmed, and 3905 has an 18-column
  offset of the same kind), CBoat::PreRender's loop (sa_modern#877: clang unrolled it, and the PC tag is still open), and
  sa_modern#2478, sa_modern#2479, sa_modern#2481, sa_modern#2483, sa_modern#2485, sa_modern#2489 and sa_modern#2490-#2500 but sa_modern#2493/#2495/#2499 (no Android text against them, or a PC-only or cl-only form).
- 749f70 and 80f0d0 after zsrv's 12 hours: notes only, no change in code.

**Learned**
- libGTASA's p2dep.cpp columns that sit four deeper than their neighbours (530, and 541 by three) fit an aligned `=`
  (`cluster     = ...`, `cluster2    = ...`), with both `=` 13 columns in. So these are assignments of their own, not
  continuations. VC6 makes the same code either way.

**Next**
- 80f0d0: VC6's colour log gives an iospec range ebx and cluster edi, where the original keeps both in stack slots and
  node in ebx. Something that lowers their priorities without being a count is still to be found.
