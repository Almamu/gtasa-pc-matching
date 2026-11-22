# A located DWARF local holding a call result our text indexes with directly is a named copy PC folded

Family: locals

**Symptom:** ours writes a call's result straight into an expression, as `return
gMedicList[CTheZones::GetLevelPlayerIsIn()];`, and libGTASA's DWARF has a located local of a plain name on the line
before the one that uses it, and our text has no local of that name. Android's text names the result.

**Try:** name it as the DWARF does, on its own line, and use the name. nol6 (#3814) did that in streaming.cpp's five
`CStreaming::GetDefault*Model` functions (Cop, Medic, Ambulance, Fireman and FireEngine; streaming.cpp:2801, 2894,
2900, 2906 and 2927):

```cpp
    int32 level = CTheZones::GetLevelPlayerIsIn();
    return gMedicList[level];
```

libGTASA has `int32 level` located at 5201, 5340, 5349, 5358 and 5390, one line above each use. In GetDefaultCopModel
the inlined zones.h:169 load is interleaved with the 5202:21 rows, the array read in `\tint32 desiredCop =
gCopList[level];`, and 5201 has no row of its own, as the call is inlined. Android has the same copies
(its streaming.cpp:2689, 2776, 2782, 2788 and 2810). cl 13 gave the same bytes in all five, as a copy it folds
back. Look for these in
nol6's located missing items whose name Android declares and uses once
([11-22-1543](2026-11-22-1543-a-dwarf-local-with-a-constant-that-our-text-lacks-entirely-is-byte-neutral-almost-always-so-sort-a-scans-hits-by-androids-use-count.md)),
and check every one with its rows and try-func.

**What a named copy costs (nol7, #3823).** nol7 took nol6's located missing items whose name Android
declares and uses at most three times, outside the count-fragile units and mobile-only code (143 of 219), and kept a
local only when whole-file try-func was identical and libGTASA backed it: the located DIE at that line and scope, plus a
row at the declaration line or a use row whose columns fit the name. 20 landed in 17 functions, all the same bytes. A
named copy of a call's result or a load folds away under cl 13, in tiny functions (`void *mem =
CPools::GetEventPool().New(); return mem;`, Events.cpp:4030-4031, DWARF 73, `return mem;` on its own row 74:2;
HasRecordingFileBeenLoaded's `Index`, record.cpp:370-371, whose `!=` is at row 1298:47) and in a big one
(DoPathSearch's four, iRegionIndex, pNodeAddress, iNeighbourIndex and pLinkAddress, DWARF 1841-1861). Three kinds of
backed declaration changed the bytes, at every position the DWARF scope allows, and were tagged `FAKEMATCH (#3818)`:

- **a float copy takes a stack slot.** CEntity::SetupLighting's `float LightMult` (553dc0, DWARF 1028, rows 1028:24 and
  1029:3) is 56 bytes off from +0 with `push ecx` for the slot, also written as a declaration then an assignment
  (Renderer.cpp:652);
- **a ternary written as Android's `if` block** is other code: EnsureIplsAreInMemory's `pPlayer` (4053f0, DWARF 1026,
  rows 1026:21, 1027:5, 1028:14) with `if (pPlayer) { ... }` is 177 bytes off from +c (IplStore.cpp:753), and
  GetObjectsInFrustum's `pFrame` (554c60, DWARF 2621) with `if (pMatrix == NULL) { ... }` is 378 bytes off from +37
  (Renderer.cpp:1181). Our one-line ternaries stay;
- **two float operands of one compare as named copies:** CTaskComplexDiveFromAttachedEntityAndGetUp::
  CreateFirstSubTask's `const float fDistLeft = ABS(...)` and `fDistRight` (657820, DWARF 2686/2687, the if's row
  2688:11) are 151 bytes off from +1a, where ours compares the two `CMaths::Abs` calls directly
  (TaskCollisionResponse.cpp:1716).

The opposite case is a DWARF local with no location: DoPathSearch's `CandidateLink` (1714) has none, so libGTASA never
kept it, but Android's form without it is 522 bytes off from +1d8, and our copy stays, tagged (pathfind.cpp:2293).
Six unused CRGBA constants nol7 found aren't named copies. PC's bytes rule them out
([11-22-1800](2026-11-22-1800-pcs-bytes-rule-a-dwarf-local-out-only-when-cl-13-would-keep-it-at-every-place-its-scope-allows.md)).
nol7's leads (PreRenderAfterTest's pTaskLeaveCar/pTaskDragPedFromCar, PlantsMgr's pAtomicModelInfo, TaskGoTo's two
`gtp`, the 110 no-location items) are in `~/.cache/gtasa-pc/fm/nol7-result.txt`.
