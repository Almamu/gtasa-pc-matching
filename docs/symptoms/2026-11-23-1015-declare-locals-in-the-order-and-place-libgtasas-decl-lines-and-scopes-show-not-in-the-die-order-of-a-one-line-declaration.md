# Declare locals in the order and place libGTASA's decl lines and scopes show, not in the DIE order of a one-line declaration

Family: locals

**Symptom:** our function declares its locals in another order from libGTASA's DWARF `decl_line`s, or at another
place: in a block where the DIE is at function level, or at the top where the DIE's line is further down. The rows
on those lines are off by a `float ` or a `bool `. Or a DIE sequence seems to say which of `float a, b;` came first.

**Try:** take the order and position from the `decl_line`s mapped back through a fresh line-diff table, and from the
DIEs' lexical blocks. Check each one with an r15c splice of the whole function (dpos, #3925;
`~/.cache/gtasa-pc/fm/dpos/kit/dscan.py` and `spl.sh`). dpos moved locals in 14 functions in 12 files. cl 13 gave the
same bytes for every move: plain locals' order and position, with no statics and no constructors, reached neither its
frame nor its registers in any of them.

- `CVisibilityPlugins::RenderHeliRotorAlphaCB` (7340b0) has DIEs pClump 1109, pCarFrame 1110, `result` 1111,
  `dotProduct` 1112, pFrame 1113. So `RwV3d result; float dotProduct;` go between pCarFrame and pFrame
  (VisibilityPlugins.cpp:623-624), and `dotProduct = ...` is assigned later. Row 1119's column 16 was 15 with a
  `float ` in front of it. Its DIEs are listed pFrame first, which is not their line order, so the DIE order alone
  says little. The tail rotor's callback (734170) is the same at 1137/1138, row 1145.
- `CQuaternion::Slerp` (59c300) has `fAlpha` and `fBeta` both on line 258 at function level (Quaternion.cpp:65),
  before the `if (fTheta == 0.0f)` on 260.
- `CCurves::CalcSpeedVariationInBend` (43c660): `float DotProduct = StartDirX * EndDirX + ...;` sits at 247, two
  lines below ReturnVal, because row 247's first column, :31, is where that text puts the `*`
  (conversations.cpp:1042).
- `CEventGlobalGroup::GetSoundLevel` (4ab900) has `fEventNoise` (ren's lead for our `fLevel`) at function level
  (464), between fNoiseTotal and the `for`.
- The others are `PruneReferences`, `DeleteCP`, `TestRoomForDummyObject`, `RenderEntity`'s `bResetColours`,
  `AddReplacementUpgrade`, and four plain reorders. dpos's table is in `~/.cache/gtasa-pc/fm/dpos-result.txt`.

**One declaration's DIE order doesn't choose the declarator order.** libGTASA lists Slerp's `fAlpha` DIE ahead of
`fBeta`'s. r15c lists whichever local holds the end weight first: `fAlpha, fBeta` and `fBeta, fAlpha` give the same
DIE order, and so does Android's in-block `fStartWeight, fEndWeight`. So the order can't pick a declarator order,
and only the lines and the scopes count for that. It does follow the roles, though. dpos ran its splices with ren's
names (#3920), which were the wrong way round, so they listed `fBeta` first and seemed to reproduce nothing.
libGTASA's location lists have `fAlpha` in d0, the value that multiplies quatEnd, and `fBeta` in d1, the value that
multiplies quatStart. With those names, every r15c splice lists `fAlpha` first, as libGTASA does (aud32). Several locals on one
`decl_line` with no row there were one declaration
([11-20-0710](2026-11-20-0710-an-inlined-calls-call-line-places-an-assignment-and-locals-on-one-declaration-line-are-one-declaration.md)).

**Where the initialisers go, the code size can settle.** `CFormation::FindNearestAvailableDestination` (548b54 in
libGTASA, 184 bytes) has `Int32 NearestDest, Dest` on 635 and `float NearestDistance, Distance` on 636, two
declarations of two. With the initialisers inside those declarations, r15c gives 180 bytes. Android's text, which
ours has (formation.cpp:313-316: NearestDistance initialised first, four declarations), gives 184. So the size rules
the first spelling out, but no spelling that fits both the lines and the size was found, and it stays a lead. dpos's 62
other order candidates are in `~/.cache/gtasa-pc/fm/dpos/leads.txt`. A function-local static's order moves data
placement, so it's out of this rule's reach.

**Round 2: plain moves stayed free, and three initialisers didn't (dpos2, #3929).** dpos2 took dpos's leads on fresh
line-diff tables. All 12 of its moves that left every value where it was computed gave the same bytes, whether a bare
declaration moved or a declaration joined its assignment. They include `CStreaming::DeleteLeastUsedEntityRwObject`
(409760, `distV` on 4218 before `pLod` on 4220), `CPlantMgr::Shutdown` (5db940: `UInt32 grassTxdId =
CTxdStore::FindTxdSlot("grass_pc");` on 174, where the call's row is at :22, so the declaration moved down onto its
assignment), `C3dMarkers::LoadMarker` (722810, 3058-3063 with the blank 3061) and `CSprite2d::DrawCircleAtNearClip`
(727d60). Its `AngleWeAreAt` is a DIE at function level on 941, between `counter` (940) and `NumDegreesEachSection`
(942), and row 969 has one column, :16, for the whole computation, with no store. That column is the `=` of
`AngleWeAreAt = ...` two tabs deep (two tabs, 12 letters and a space). A row on the `=` with no type in front of the
name means the local is declared somewhere else, so our `float AngleWeAreAt;` went to the top and the assignment stayed
in the loop (sprite2d.cpp:561, 579; since cro's #3944 the declaration is `= 0.0f`, as the constant-0 range from
+0x28 shows). r15c puts an assignment's row at its `=` even when, as here, the row holds no store
([11-20-1318](2026-11-20-1318-a-parameter-that-shadows-a-member-is-written-this-arrow-member-and-the-equals-column-tells-the-spellings-apart.md)).

Three moves that would take an initialiser along gave other bytes, and dpos2 tagged them #3818 with the DWARF's lines in
the comment. aud32 (#3932) re-ran all three and got the same counts. `CAutomobile::SetupSuspensionLines` declares
`fMinMult` (737, its initialiser's row) before `fMaxMult` (738), and that order is 256 bytes off from +3cd
(Automobile.cpp:2485). `CWaterLevel::SetUpWaterFog` declares `case1, case2, case3 = 0` on 5185-5187, which is 6 bytes
off from +9c (WaterLevel.cpp:2022). Both tags stay. This is
[11-21-1958](2026-11-21-1958-reordering-plain-local-declarations-is-byte-neutral-under-cl-13-so-declare-where-the-dwarf-does-and-leave-the-assignment-in-place.md)'s
rule again: a constant or computed initialiser that moves with its declaration can cost cl 13 bytes, and a bare
declaration never did. The third, `CVehicle::DoTailLightEffect`, has `colR, colG, colB = 0` on 10777 before
`lightIntensity` on 10778. Android's initialisers there are 68 bytes off from +1a0. That tag is gone now, because the
location list picked a third form (next paragraph).

**Where a constant's range starts, the location list can settle (aud32, #3932).** dpos2 also put `float BestDist, Dist;`
on the DWARF's line in `CWeapon::DoTankDoomAiming` (73d1e0, DIE 3027) and `DoDriveByAutoAiming` (73d720, DIE 3106). It
tagged the `BestDist = 10000.0f;` assignment #3818, because Android's `float BestDist = 10000.0f, Dist;` was 64 and 133
bytes off. aud32 found those tags wrong. libGTASA's `BestDist` is `constu 0x461c4000` (10000.0f) from 5e1bd6, which is
+0x8a and the first instruction after row 3039's `FindObjectsInRange` call. In the drive-by function it's from 5dfc48,
+0xc8, right after the `nNum` sum on 3140. An r15c splice of the assignment gives +0x8a and +0xc8 exactly. Android's
initialiser gives +0x16 and +0x22. So the DWARF backs our assignment and rules out Android's initialiser, and the two
tags became plain notes (Weapon.cpp:1271-1274, 1344-1347). `DoDoomAiming`'s `BestDist` (DIE 2955) already had a note of
that kind (Weapon.cpp:1192). rck (#3935) used the same test on DoTailLightEffect. `colR` is constant 0 from 591006
(+0x1f2), the first instruction after the inlined Sqrt's `vsqrt`, and `colG`/`colB` are `const_value 0`. A splice of
initialisers on 10777 starts the range at +0x194, and our old ones, ahead of the Sqrt, at +0x1f8. A bare `int32 colR,
colG, colB;` with `colR = colG = colB = 0;` after the Sqrt gives +0x1f2, so rck landed that and removed the tag
(Vehicle.cpp:6148, 6164). Splice the landed text itself: rck's splice kept Android's `colG = 0; colB = 0;` in both
arms (and Android's else), which ours lacked, and without them the lists still match but the bytes are two `movs` off
at +0x236, so aud34 put the arm stores in as Android's. So when a constant range doesn't start at the declaration,
splice each form and compare where the range starts, counted from the function's start, before calling either form
invented. A range that starts at the declaration is an initialiser
([11-15-1519](2026-11-15-1519-what-libgtasas-location-lists-settle-and-what-they-dont.md)). One that starts after a call
or a statement is an assignment there
([11-20-0306](2026-11-20-0306-a-constant-range-that-starts-after-the-declarations-with-a-line-0-row-is-a-statement-not-initialisers.md)).
aud32 left two leads of this kind, and rck (#3935) landed both with the same bytes: `CShinyTexts::Render`'s
`Red`/`Green`/`Blue` (function level on 2247) and `CalculateFadingAtomicAlpha`'s `ratio` (852, function level).
