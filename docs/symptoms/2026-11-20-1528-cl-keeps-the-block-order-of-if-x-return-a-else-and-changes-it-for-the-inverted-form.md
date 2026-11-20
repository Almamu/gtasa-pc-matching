# cl keeps the block order of `if (x) return a; else {...}` and changes it for the inverted form

Family: flow

**Symptom:** libGTASA's rows put the statements after an early return one level deeper (a block), with the epilogue
on the closing brace (a return per path), and Android's text writes that block under the opposite test
(`if (!x) {...; return b;} return a;`). Clang gives the same code for both, and Android's form is tens of bytes off
under cl.

**Try:** keep the early return's test and put the block in an `else`. cl 13 lays the then-arm first
([11-14-1140](2026-11-14-1140-both-exes-lay-out-the-then-arm-first.md)), so the test's sense decides the block order,
and the `else` gives the rows' depth without changing it. nst (#3602) landed three depth-only blocks, and each matched
only in this form:

- `CTaskSimpleInAir::MakeAbortable` (678dc0): 1055:6 at depth 2, 1058-1060 at depth 3, brace epilogue (1067:1).
  `if (bAbort) {...; return true;} return false;` is 68 bytes off at +11, and Android's `return bAbort` form differs
  too:

  ```cpp
  if (!bAbort)
      return false;
  else
  {
      if (m_pAnim)
      {
          ...
      }
      pPed->m_nPedFlags.bIsInTheAir = false;
      return true;
  }
  ```

- `CTaskSimpleClimb::TestForClimb` (6803a0): `if (!ScanToGrab(...)) return pGrabEnt; else { fGrabHeading = -9999.9f;
  return NULL; }`, fGrabHeading at depth 3 (3070:17). Android's `if (ScanToGrab(...)) {...}` is 21 bytes off at +114.
- `CTaskComplexGotoDoorAndOpen::CreateFirstSubTask` (66bd40): `else if (m_bDoor) return NULL; else { m_bOpenedDoor =
  true; ... return p; }` (6650:17/6651:12 at depth 2). Android's `else if (!m_bDoor) {...} return NULL;` fits the rows
  too, but is 132 bytes off at +84.

`CTaskComplexKillPedOnFoot::MakeAbortable` (625e40) is the same with two returns: `if (m_pSubTask == NULL) return
true; else return m_pSubTask->MakeAbortable(...);` puts the call's return at depth 2 (5161:22) and gives the same bytes
as ours, `if (m_pSubTask == NULL) return true; return ...;`, where Android's `if (m_pSubTask) return ...; return
true;` is 24 bytes off at +14. With a float test the sense also picks `jp` or `je`
([11-20-1052](2026-11-20-1052-cl-picks-between-row-fitting-forms-by-a-float-tests-sense-jp-or-je-after-test-ah-41h.md),
`CHeli::SearchLightCone` 6c58e0 here too). A bare block after the early return is the same `else`
([11-20-1048](2026-11-20-1048-a-bare-block-after-an-early-returning-if-was-the-ifs-else.md)).
