# A DWARF local our text lacks goes at its DIE's scope, and Android's assigned form of it often gives a range libGTASA lacks where an unused declaration doesn't

Family: locals

**Symptom:** libGTASA's DWARF declares a local in a function and our text has nothing by that name. Android's text
has it, often assigned from a call (`CPed *medic = ...;`), and cl 13 gives the same bytes with or without it.

**Try:** write the local at its DIE's lexical depth and line, then splice the exact text into Android's file with
r15c and compare the local's location list, or its lack of one, and the DIE's depth and order. Don't take Android's
form on trust. lcl (#4008) wrote 44 locals in 41 functions from rsw12's list of 169, all with the same cl 13 bytes and
the fragile functions' rooms unchanged. Each list below was re-read:

- **Unused declarations, where Android's assignment adds a range.** `CStreaming::StreamAmbulanceAndMedic` (40a2a0) has
  `medic` (5400) and `ambulance` (5401) with no location, after `level` (5399). Android's assigned form gives them
  ranges, and plain `int32 medic; int32 ambulance;` gives none (streaming.cpp:2933-2934, and the same in
  `StreamFireEngineAndFireman`). lcl found the same for `GetPrice`'s `price` and `CreateAnimAssocGroups`' `pObj`, which
  stay leads. About 30 of the 44 are unused declarations like these: the DIE is all the evidence, and it backs only a
  declaration.
- **A value the DWARF names, in its own statement.** `CCollision::ProcessLineSphere` (412aa0) has `fDistance` (2142)
  in D2 over [+0x90,+0xbc) and `b` (2145) with no location. `float fDistance = DotProduct(vecDirection, vec);` and then
  `float b = -fDistance;` give both. Android's `b = fDistance` gives `b` a range libGTASA lacks (Collision.cpp:477-479).
- **A single-expression location.** `SetMaterialAlphaCB` (6fe220) has `matCol` (687) at `DW_OP_reg0 R0,
  DW_OP_plus_uconst 0x4` for the whole function, with no list. `RwRGBA *matCol = RpMaterialGetColor(pMaterial); RwRGBA
  color = *matCol;` gives it (CustomRoadsignMgr.cpp:85-86).
- **An invented local replaced.** `CTaskComplexWaitForBackup::CreateNextSubTask` had `const float f2 =
  m_fWaitDistance;`, which libGTASA lacks. Android's `DistSquaredToDisPed = vDiff.MagnitudeSqr();` gives libGTASA's list
  (TaskThreatResponse.cpp:364-369).

An unused scalar, or a local whose class has an inline constructor, changed no cl 13 byte in any of these functions,
PedGroup.cpp's and shopping.cpp's fragile ones included. Two kinds don't land. A no-location DIE that comes before the
formal parameters is a function-local static clang removed (#3549): `GetCdErrorString`'s `cdErrors` and
`SetEnvironmentMapCB`'s `coeff`. aud40 (#4025) has since found one of lcl's own, `LoadCutsceneData`'s `cutsceneImageId`,
to be such a static, and declared it `static`. And where Android's form reproduces libGTASA under r15c but changes cl
13's bytes, ours stays and is tagged: `LoadStreamedScript`'s `pScript` form, FAKEMATCH (#3818). Check first that the
local is the function's own and not an inlined callee's: lcl walked libGTASA's DIEs including the inlined_subroutine
scopes, and all 44 are in the function's own scope
([11-19-2311](2026-11-19-2311-the-splice-test-compiles-one-candidate-at-a-time-in-androids-file-and-reads-code-rows-and-dwarf.md)).
The kit is `~/.cache/gtasa-pc/fm/lcl/kit/` (`cand.py` splices one candidate, `inl.py` walks the scopes), and the leads
are in `~/.cache/gtasa-pc/fm/lcl-result.txt`.
