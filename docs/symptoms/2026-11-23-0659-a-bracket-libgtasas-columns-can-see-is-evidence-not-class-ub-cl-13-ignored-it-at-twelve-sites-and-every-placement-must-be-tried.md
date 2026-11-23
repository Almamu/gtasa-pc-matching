# A bracket libGTASA's columns can see is evidence, not class UB: cl 13 ignored it at twelve sites, and every placement must be tried

Family: order

**Symptom:** we have a bracket and libGTASA's row has no room for it. Or the row's columns sit one and then two to
the right of ours, starting partway along the line. Is it a FAKEMATCH, a plain class UB note, or an edit that costs
nothing?

**Try:** read what the columns show, and land that form if cl 13 gives the same bytes with it.

**Which brackets are class UB.** Only a bracket that no column can see. Examples are a float getter's
`return (x);` ([11-22-1156](2026-11-22-1156-a-float-getters-return-bracket-is-a-header-form-that-turns-its-callers-x87-code-round.md))
and a bracket round the second operand of `&&` (below). Those get a plain note under the maintainer's 2026-11-20
ruling ([#3296](https://github.com/Almamu/gtasa-pc-matching/issues/3296#issuecomment-7048409660)). A bracket that
moves a column is evidence either way (lds17, #3899). If the form the columns show changes the bytes, the bracket is a
`FAKEMATCH (#3818)` tag
([11-22-1800](2026-11-22-1800-a-kept-form-that-libgtasas-rows-or-dwarf-contradict-gets-a-fakematch-tag-unless-pcs-original-plausibly-differs.md)).

`CShadows::StoreRealTimeShadow` (707ca0) is one of those tags. Its x line is
`ShadowPos.x -= (ShadowDisplacementX * 2.5f);` (Shadows.cpp:720). In libGTASA's row Shadows.cpp:1336, the
`vsub`/`vstr` (5ba2c8, 5ba2d0) are at :16, the `-=`, and the `vmul` (5ba2bc) is at :39. Row 1337, the y line, has
the same columns 16 and 39. Its names are the same length, and both libGTASA and we write it without a bracket. A
bracket on the x line would put 1336's `vmul` at 40. This is
[11-21-0406](2026-11-21-0406-to-tell-whether-a-bracket-was-there-compare-the-rows-first-operator-column-with-a-never-bracketed-sister-row.md)'s
sister-row test. Without the bracket, cl 13 gives 9 other bytes.

**What cl 13 does with a redundant bracket (brk, #3907).** brk swept every accepted cl 13 function in cov's line-diff
tables, in both directions. It changed 12 lines in 8 files, all with the same bytes (whole-file try-func):

| site | function | change | libGTASA's row |
|---|---|---|---|
| fxSystem.cpp:63 | `FxFrustumInfo_c::IsCollision` 4aa030 | removed: `... + i & 3` | 152: `add` (36deae) at :45, `and` at :49 |
| InteriorLounge.cpp:279, 313 | `Interior_c::Lounge_AddChairInfo` 5974e0, `Lounge_AddSofaInfo` 5975c0 | removed: `wallId + 2 & 3` | 430, 468: `+` at :21, `&` at :25 |
| carctrl.cpp:3045 | `CCarCtrl::GenerateCarCreationCoors2` 424210 | added: `((CGeneral::GetRandomNumber() & 15) == 4) && !bNoWater` | 385: `and` (2e7a94) at :36, `cmp r0, #0x4` (2e7a98) at :48 |
| script.cpp:1022-1023 | `CTheScripts::DrawScriptSpritesAndRectangles` 464980 | added: `(Width * cos_float) + ...` | 3063, 3064: `vmul` at :18, `vadd`/`vsub` at :31, one and two after the bare form's |
| EventHandler.cpp:1005-1006 | `CEventHandler::ComputeWaterCannonResponse` 4bae30 | added: `(... + (vVel.x * 0.6f)) * 0.5f` | 6059, 6060: the last three columns +1, +1, +2 |
| AEWeaponAudioEntity.cpp:697 | `CAEWeaponAudioEntity::PlayGunSounds` 503ce0 | added: `(TailID != -1) && ...` | 980: `!=` at :14, `&&` at :21 |
| Vehicle.cpp:2432, 2461 | `CVehicle::ProcessOpenDoor` 6d56c0 | added: `(fCurrTime > fTimeToBeginOpenDoor) && ...` | 11358, 11402: first test +1, `&&` +2 |
| train.cpp:1226 | `CTrainNode::GetLightingFromCollision` 6f5f80 | added: `(CoorZ / 8.0f) + 1.0f` | 110: `vmul` (57c4dc) at :23, `vadd` at :31 |

So cl 13 made the same code with and without each of these brackets. They cover int and float code: `(a * b) + c`,
`a + (b * c)`, `(a + i) & 3`, `((x & 15) == 4) && y`, `(a > b) && c` and `(a / k) + c`. StoreRealTimeShadow's
`x -= (a * k)` is the only redundant bracket seen so far that changes the bytes. A float bracket is still a paren node
([11-21-0004](2026-11-21-0004-a-redundant-float-bracket-is-one-paren-node-plus-one-on-every-later-tv-and-four-other-forms-give-the-same.md)),
and it matters only where something later depends on the count. So try-func the whole file after each one. The tags
whose invented part is a bracket stay tags: CastShadowEntityXY (#2735, rows 2812/2904) and FightHitCar (#2055, rows
1164/1168). Their rows agree that the original had no bracket there.

**How a bracket moves the columns.** Removing one moves the columns inside it by -1 and those after it by -2. Adding
one moves them by +1 and +2. In `a OP b && c`, the `&&` column holds the compare and branch of the test the code
runs first, which is usually the first test. The code
inside `a OP b` keeps its own columns. In PlayGunSounds, row 980 has the `uxth` of `TailID` (3ba618) at :14, and
`cmp r0, r8` / `beq.w` (3ba61a) at :21, the `&&`. The later tests' compares (3ba620-3ba62a) have no column of their
own, so they sit at :21 too. ProcessOpenDoor's `vcmpe`/`ble` (591afc) are at 11358:42, its `&&`. A loop condition
does the same
([11-14-1155](2026-11-14-1155-a-search-loops-exit-at-its-keywords-column-is-a-test-in-its-condition.md)). The
instructions put the first test's compare at the `&&`, though brk's PR says the second test's. ProcessSphereSphere
(below) is the exception: both its tests are free of side effects, and the code runs our second one first, so its
`vcmpe` takes the `&&` column. Either way, a bracket
round the first test shows as +1 at its operator and +2 at the `&&`. A bracket round the second operand has no column
of its own unless that operand has columns, so it's class UB. Don't add it, as room isn't evidence (#3418).

**Try every placement.** A bracketed expression's start column can be read as the bracket's or as its first
token's. In `CCollision::ProcessSphereSphere` (416450, Collision.cpp:1821), libGTASA's row 1056 has the `vcmpe`
(2d9a8c) of our second test, `fMagnitude < sphereA.m_fRadius`, at :37, the `&&`: the code runs that test first and
squares `fMagnitude` only when it passes. Its other column, :23, holds our first test's `vldrlt`/`vcmpelt` (2d9a9a,
2d9a9e) and is one past where our text starts `fDistanceSqr`.
`(fMagnitudeSqr < fDistanceSqr) && ...` and `fMagnitudeSqr < (fDistanceSqr) && ...` both move that column by one
and the `&&` by two, so the row can't choose between them. brk's `altplace.py` lists every single-bracket placement
that fits, round any node. Only sites with exactly one placement landed. brk left 42 leads:

- 22 where two to five placements fit, such as ColModel.cpp:201 and the `*(Int32 *)&CTheScripts::ScriptSpace[...] =`
  stores;
- 16 where renaming one identifier fits as well;
- 4 where one length change does.

brk also left 825 insertion candidates unverified, because one length change explains the row as well. The kit and
lists are in `~/.cache/gtasa-pc/fm/brk/` (`README.txt`, `leads.txt`).
