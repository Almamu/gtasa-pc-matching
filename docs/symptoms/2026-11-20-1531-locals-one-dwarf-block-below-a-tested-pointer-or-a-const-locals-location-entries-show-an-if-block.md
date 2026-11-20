# Locals one DWARF block below a tested pointer, or a const local's location entries, show an `if` block

Family: flow

**Symptom:** ours (or Android's text) returns early on a NULL pointer or a flag and leaves the rest at the same level,
and libGTASA's DWARF puts the locals that follow in a lexical block one level deeper than the pointer's, or the rows
are a tab deeper than ours. It is [11-14-0233](2026-11-14-0233-a-dwarf-lexical-block-round-the-rest-of-a-body-is-an-if-not-an-early-return.md)'s
case inside a `switch` case, and with `const` locals.

**Try:** put the rest in `if (p) { ... }` (or `if (!flag) { ... }`), and check the locals' location lists under an
r15c splice of each form (lds2 #3598):

- `CCover::FindCoordinatesCoverPoint` (cover.cpp), the object case: the DWARF's `CObject *pObj` (956:45) is in the
  case's block and Radius/Diff one block deeper; the splice of the block form reproduces every row offset, the
  null-return form leaves them in pObj's block and shifts the rows:

  ```cpp
  case COVTYPE_OBJECT:
  {
      CObject *pObj = (CObject *)pCoverPoint->m_pEntity;
      if (pObj)
      {
          float Radius = 0.4f + MAX(CModelInfo::GetColModel(pObj->GetModelIndex()).GetBoundBoxMax().x,
                                    CModelInfo::GetColModel(pObj->GetModelIndex()).GetBoundBoxMax().y);
          ...
          return true;
      }
      return false;
  }
  ```

  How the case exits after the block (`return false` or `break`) isn't shown.
- `CCover::Update` (6997e0): the rows have `!` at 197:7 and the call at 197:8, and the DWARF puts `const float`
  Left..Top and `const int32` nLeft..nTop one block deeper (201:23, three tabs). Under r15c only
  `if (!FindPlayerVehicle()) { const float Left = ...; ... }` gives Left, Bottom, Right and Top their location
  entries; Android's `if (FindPlayerVehicle()) return;` with the floats at the outer level leaves them without
  locations.

Both gave the same bytes under cl. The scan inside Update's block then took the DWARF's `CSector &Sector`,
`CPtrList &List`, `CPtrNode *pNode` and `while (pNode)` in place of our `for` over the building list (lds3 #3604).
