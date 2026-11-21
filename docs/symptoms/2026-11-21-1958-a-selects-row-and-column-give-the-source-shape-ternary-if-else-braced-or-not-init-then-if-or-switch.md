# A select's row and column give its source shape: ternary, if/else (braced or not), init-then-if or switch

Family: flow

**Symptom:** cl 13 gives the same bytes for a ternary and an if/else (ours, Android's or both), so the binary can't
say which the original had. In libGTASA, clang (r15c) has folded the choice into a select (an IT-block `mov`/`vmov`
or a conditional store), and you want to know which text that select came from.

**Try:** read the select's row (`lines.py --cols`) and match it against what r15c gives each shape. lds9 (#3723)
found the return case, and sel (#3732) tested the rest on small cases (`fm/sel/toy/`) and in every splice it made:

| source shape | where r15c puts the select |
|---|---|
| `x = c ? A : B;` (a member) | the condition's column, plus a store at the `=` |
| `if (c) x = A; else x = B;` (a member), braced or not | the select and the store both at the `if`'s condition column |
| a local, `if (c) y = A; else y = B;` | the TRUE arm's line (unbraced), or that arm's closing `}` (braced, float) |
| `return c ? A : B;` | the condition's column |
| `if (c) { return A; } else { return B; }` | the TRUE arm's `return` row, at the `return` keyword's column |
| `y = B; if (c) y = A;` (a local) | the `if`'s condition column |
| `y = B; switch (c) { case K: y = A; break; }` | the `switch` statement's column |

So braces show in the rows: a braced if/else inside an `if` arm puts the select 4 lines below the outer test (`{`,
`if (bTop)`, `{`, `return`), where a ternary return would sit on the line after the test, at the `?` expression's
column. `CQuadTreeNode::FindSector(const CRect &)` (5525a0) has its selects at libGTASA's QuadTree.cpp:278:4 and
289:4, four lines after the tests at 274 and 285, at depth 3. Only braced nested if-returns give that, and they landed
with the same bytes (QuadTree.cpp:135-158). The `CVector2D` overload (552640) has 330:4 and 341:4 after the test at
326, and the brace at 348:1; the ternary, the unbraced if/else and a `!bTop` test each miss those rows, and the braced
form reproduces all of them. sel's eight functions all landed with the same bytes:

- `CGameLogic::SetUpSkip` (4423c0, gamelogic.cpp:1090): select and store at 1665:6, the if's condition column, braced;
- `CAERadioTrackManager::CheckForPause` (4ea590, AERadioTrackManager.cpp:1546): 3383:6, unbraced (an else-if 8 lines
  on rules out braces, which give +10);
- `CEntryExitManager::Update` (440d10, entryexits.cpp:1288): an if/else nested in a new block, 412:7;
- `CTaskSimpleGangDriveBy::PlayerTarget` (621960, TaskAttack.cpp:4242-4264): four unbraced if/elses at 8395, 8402, 8409
  and 8416, column 8, which is how Android writes its AI twin (Android's TaskAttack.cpp:5855ff);
- `CWeaponInfo::GetWeaponReloadTime` (743d70, WeaponInfo.cpp:102): the TRUE arm's return at 201:4;
- `CBmx::ProcessDrivingAnims` (6bfb50), `CBmx::PreRender` (6c0810, Bmx.cpp:600) and `CBike::PreRender` (6bd090,
  Bike.cpp:2112): a local's select on the TRUE arm's line.

A select at a bare statement column is a switch, as it was for an if-converted return
([11-14-0403](2026-11-14-0403-a-select-whose-row-is-at-a-keyword-column-is-a-switch.md)). `CDarkel::StartFrenzy`
(43d3b0) has `RealWeaponType`'s select at 718:2, and only `RealWeaponType = Arg; switch (Arg) { case
WEAPONTYPE_UZI_DRIVEBY: ...; break; }` reproduces it. That form gives other bytes under cl, so darkel.cpp:582 keeps
the ternary. `RenderWeaponPedsForPC` (732f30, 574:4) has the same shape and is a lead. `CAutomobile::UpdateWheelMatrix`'s
`fAckermanSteer` (Automobile.cpp:5684) fits an `else { if ... }` and matches under try-func, but the new block renames a
static
([11-16-2352](2026-11-16-2352-a-new-block-renumbers-a-functions-static-locals-and-only-the-full-link-sees-it.md)),
so it wasn't landed. Read the column against the line's real indentation: splice tab-indented candidates
([11-19-2311](2026-11-19-2311-the-splice-test-compiles-one-candidate-at-a-time-in-androids-file-and-reads-code-rows-and-dwarf.md)).
sel's other leads (WeaponReload, ReportBulletHit, GetSoundAndBankIDs, CreateConvoy, UpdateStatsWhenCycling,
nOppositeWheel, StartAnim's 4821:11) have select columns that no ternary at their depth fits.
