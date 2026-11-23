# A row on a local's DWARF line with its value set there is an initialiser at the use, no row there is a bare declaration, and the columns decide

Family: locals

**Symptom:** an untagged local is declared one way in ours and the other way in libGTASA. Ours declares it bare and
assigns it some lines later, while libGTASA's DIE line holds a row and the local's first range starts there. Or ours
has `T x = e;`, while libGTASA's DIE line has no row and the range starts on a later line. cl 13 gives the same bytes
either way, so nothing in the build shows the difference.

**Try:** read the shape from two numbers. D is the DIE's `decl_line`. R is the row of the instruction just before the
local's first range starts, or the inlined call's `call_line` when that instruction is inlined. A row on D with R == D
means an initialiser. No row on D and R > D means a bare declaration and a later assignment. shp (#3960) ran this over
every accepted cl 13 function mapped to libGTASA, about 9,500 functions and 30,000 locals (kit and outputs in
`~/.cache/gtasa-pc/fm/shp/`). A candidate landed only when all four of these held:

1. Android's own r15c compile of the same shape misses libGTASA's pattern.
2. A tab-indented r15c splice of the other shape into Android's file reproduces it: the row on D, and R-D.
3. The splice's statement column on D or R is libGTASA's. `x = ` and `T x = ` start the expression at different
   columns.
4. Whole-file try-func is identical.

Eighteen locals in twelve functions changed, all with the same bytes. Some examples:

- **Initialiser at the use.** `BoneNode_c::Limit` (617650) has DIEs 308, 309, 340 and 341 for `fTempMinY`,
  `fTempMaxY`, `fTempMinZ` and `fTempMaxZ`, and each line has a row at :31. Ours assigned them after bare
  declarations, which would put the row at :25. They are now `float fTempMinY = m_minLimit.y;` and so on, each where
  it's used (BoneNode.cpp:352-361). `CClothesBuilder::CopyGeometry` (5a5340) has `pMT` and `pSkin` twice, as DIEs
  1570/1571 and 1629/1630 in two blocks, with rows 1570:24 and 1571:19. `pSkin = ` would give :11
  (ClothesBuilder.cpp:959-960, 1001-1002). `CColAccel::endCache` (5b2ad0) has rows 158:21 and 158:36 for `writeSize`,
  and 159:22 for `int32 outputSize = CFileMgr::Write(` (ColAccel.cpp:58-59).
- **Bare declaration, then an assignment.** `CVehicleModelInfo::GetWheelPosn` (4c7d20) has `pFrame` on 1569 with no
  row, and the call on 1570:11. Only `pFrame = CClumpModelInfo::GetFrameFromId(` puts the call at :11. The
  initialiser puts it at :20 on D. `GetOriginalCompPosition` (4c7dd0) is the same (VehicleModelInfo.cpp:1023-1024,
  1049-1050). `CVisibilityPlugins::IsAtomicVisible` (732990) has `sphere` on 1527 with no row, and 1528:9/:12, which
  is `sphere = *RpAtomicGetBoundingSphere(pAtomic);` exactly (VisibilityPlugins.cpp:929-930).
  `CCheat::EverybodyAttacksPlayerCheat` (439c70) has `i` on 1817 with no row and the inlined `GetSize` at 1818, so it
  is `int i;` and then `i = pool.GetSize();` (cheat.cpp:924-925). Android's initialiser puts the inline on D.
  `CProjectileInfo::AddProjectile` (737c80) has `TempActiveCam` on 307, `Right` on 308 and no row on either, then
  309:19/:29. So `int TempActiveCam; CVector Right; TempActiveCam = TheCamera.ActiveCam;` (ProjectileInfo.cpp:194-196).

Two limits came out of it:

- **A copy initialiser emits nothing on its own line.** `T x = y;`, and a cast of `y`, give no instruction on D, so a
  missing row on D says nothing about the form. `CClothesBuilder::PreprocessClothesDesc`'s `compToChange` (DIE 490)
  has no row on 490, and the next row is 491:7, an `if(`. Ours, `int32 compToChange = k;` (ClothesBuilder.cpp:489),
  already fits. So the "no row on D" reading needs check 1: aud36 (#3969) confirmed that for cheat's `i`,
  IsAtomicVisible's `sphere` and AddProjectile's `TempActiveCam`, Android's initialisers do put a row on D under r15c,
  so the missing row there is evidence.
- **R-D from a splice is necessary but not sufficient.** The columns decide. Three `AffectsPed` functions in Events.cpp
  fit R-D for `pTask`/`pTask2`, but libGTASA's D+1 holds two calls: 1340:9 and :117 in
  `CEventPedCollisionWithPed::AffectsPed`, and :8 and :114 on the same line in the sexy-ped and walk-into-ped ones
  (4295, 4028). That's one statement holding both lookups, a control-flow form and not a local's shape. 31 more splits
  reproduce "no row on D, later range" but not libGTASA's R-D. Placing those means reading each row between D and R, and
  they are left as leads in `~/.cache/gtasa-pc/fm/shp/out/splice.jsonl`.

This is the tree-wide form of vlt's first rule, which found a separate assignment from an expression-only row
([11-23-1635](2026-11-23-1635-libgtasas-ranges-rows-and-die-orders-give-a-locals-statement-shape-a-separate-assignment-the-order-first-set-a-copy-in-an-else-arm-or-an-if-not-a-ternary.md)).
Declaration order and place are in
[11-23-1015](2026-11-23-1015-declare-locals-in-the-order-and-place-libgtasas-decl-lines-and-scopes-show-not-in-the-die-order-of-a-one-line-declaration.md).
