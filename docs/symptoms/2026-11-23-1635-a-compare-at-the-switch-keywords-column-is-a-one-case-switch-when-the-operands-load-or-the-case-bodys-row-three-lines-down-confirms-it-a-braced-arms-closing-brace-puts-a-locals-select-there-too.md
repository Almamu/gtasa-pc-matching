# A compare at the switch keyword's column is a one-case switch when the operand's load or the case body's row three lines down confirms it; a braced arm's closing brace puts a local's select there too

Family: flow

**Symptom:** ours tests `if (x == k)`, and libGTASA's row has the compare at a bare statement column, d+1 at tab depth
d. Or ours has a `switch`, and libGTASA has the compare and the operand's load together at a condition's start.

**Try:** write the form the compare's column gives. aud33's rule
([11-20-1528](2026-11-20-1528-a-one-case-switch-that-returns-is-if-x-ne-k-return-b-return-a-under-cl.md),
[11-20-1052](2026-11-20-1052-a-switchs-compare-chain-takes-the-switch-statements-column-an-if-chains-the-conditions.md))
is that a `switch` puts its compare at the keyword and the operand's load at the operand, 7 to the right for `switch(`
or 8 for `switch (`. An `if` puts the load and the compare together at the condition's start, d+4 for `if(` and d+5
for `if (`. swi (#3956) ran an instruction-column test over every line cov's tables pair with libGTASA: 9,139 `if (..
==/!= ..)` lines and 999 `switch` lines (`~/.cache/gtasa-pc/fm/swi/kit/scan2.py`, then `filt.py`). It found 30 `if`s
with the compare left of the condition's start, and one `switch` with an `if`'s layout. Seven tests landed in seven
files, all with the same bytes. A tab-indented r15c splice of each form showed that only the landed one gives libGTASA's
columns. The sweep added four rules to aud33's:

- **With no load in the main file, the compare's column decides alone.** In `CBoat::PreRender` (6f1180), row 415:2 is
  `cmp.w r0, #0x1e4`, and the model index's load is on `Core/Entity.h:239:40`, because `GetModelIndex()` is inlined. The
  splice puts the compare at :2 for a switch, :6 for `if (` and :5 for `if(` (boat.cpp:234). But neither check below
  confirms it: there's no operand load to place, and the first body row, `if(m_aBoatNodes[BOAT_FLAP_LEFT])` at 417:6
  (depth 2), is two lines below the test, where the landed `switch` / `{` / `case` layout puts it three below and
  `CBoat::Render`'s one-case switch in the same file has its body three below (694, 697). The column rules the `if` out,
  so the switch stays, with its layout undetermined (aud36).
- **An if-converted compare at the keyword can be a braced arm's closing brace (aud36 corrected this).** Under r15c an
  `if (x == k) y = K;` keeps its compare at the condition's start even when it becomes `cmp`/`it`/a conditional move.
  But a local set in both arms of a braced if/else gets its select, compare included, on the true arm's closing `}`, at
  the statement column
  ([11-21-1958](2026-11-21-1958-a-selects-row-and-column-give-the-source-shape-ternary-if-else-braced-or-not-init-then-if-or-switch.md)'s
  table). `CDarkel::DealWithWeaponChangeAtEndOfFrenzy` (43d7a0) has `cmp r4, #0x34; it eq; moveq r4, #0x1c` on 903:2,
  which swi read as a switch. Two more facts rule that out: `WeaponType`'s load is on 900:6, three lines above (`if (`
  one tab in; a switch puts it at the keyword's line, 7 or 8 right), and `RealWeaponType`'s range is [+1e,+10e) in r4,
  starting after the select. An r15c splice of the switch (on either operand) or Android's `= WeaponType` then `if`
  gives [+16,+1e). `eWeaponType RealWeaponType;` then `if (WeaponType == WEAPONTYPE_UZI_DRIVEBY) { RealWeaponType =
  WEAPONTYPE_MICRO_UZI; } else { RealWeaponType = WeaponType; }` gives 900:6, 903:2 and [+1e,+10e) exactly, and cl 13
  gives the same bytes (darkel.cpp:344-353; the else arm's braces have no row either way). So check the operand's load
  and the local's range before reading an if-converted keyword-column compare as a switch. `CDarkel::StartFrenzy`'s
  select at 718:2 is the same shape: the braced if/else splice gives it and `RealWeaponType`'s [+32,+80) exactly (a lead
  against its RV note).
- **The case body's row is a second check.** A one-case switch adds `{` and `case k:` lines, so its body's first row
  is three lines below the test, where an `if`'s is two. In `CEventScanner::ScanForEventsNow` (6053d0), the compare is
  on 3711:2 and the timer reset's code starts on 3714:5 (PedIntelligence.cpp:2831-2834). In
  `CTaskComplexDiveFromAttachedEntityAndGetUp::CreateNextSubTask` (6577f0), row 2653 has :2, :9 and :21, and the call
  is on 2656 (TaskCollisionResponse.cpp:1690-1693). A braced case adds one more line. In
  `CTaskComplexFallAndGetUp::SetDownTime` (6787a0), the test is on 597 (:2, :9, :21) and the cast's row is 601. In
  `FxSystem_c::UpdateBoundingBoxCB` (4aa9a0), the compare is on 1085:2 and the first inner test is on 1089:8, a depth 3
  `if (` (TaskJumpFall.cpp:681-689, fxSystem.cpp:549-553).
- **A pair 7 or 8 apart can be chance, so require the compare at the keyword.** In
  `CTaskComplexExtinguishFires::CreateNextSubTask` (698110), row 570 has the compare at :7 and `m_pFire`'s load at :14.
  That is 7 apart, but three tabs in, `if(pFire==m_pFire)` puts the condition's start at 7 and `m_pFire` at 14, and a
  switch would put its compare at :4. Ours stays an `if` (TaskThreatResponse.cpp:409).

The rule works the other way too. `CTaskComplexInWater::CreateNextSubTask` (635110) has the `m_pSubTask` load and the
`cmp.w` together on 6248:5, which is `if(` one tab in. `GetTaskType` is at :17, and `pTaskSwim`'s declaration is two
lines down (6250:51). A splice of Android's switch gives :2, :10 and :22, so it became an `if` (TaskBasic.cpp:2896). A
load at the keyword can't be read the same way. In 70 of the scanner's `switch` hits it came from a jump table, whose
`ldr` also sits at the keyword. The leads swi didn't land are in `~/.cache/gtasa-pc/fm/swi-result.txt`. Among them are
two-value tests at a keyword (`CObject::Explode`'s `orr; cmp; bne` on 1893:2, a two-case switch), `!=` tests at a
keyword that need a `default:`, and `CCarCtrl::GenerateOneRandomCar`'s two tests, which wait because that function is
count-fragile.
