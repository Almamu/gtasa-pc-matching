# A null test's spelling shows in where the pointer's load sits on the `if` line

Family: flow

**Symptom:** ours and libGTASA's text test the same pointer for NULL, cl gives the same bytes for `!p`, `p == NULL`
and `0 == p`, and the row's branch is at the condition's first column whichever was written, so the spelling looks
undecidable.

**Try:** look at the member load's column on the same line. clang puts a member load at the member name's column
([11-20-0048](2026-11-20-0048-a-products-member-load-columns-give-its-operand-order.md)), so the gap between the
branch (the condition's start) and the load is the text written before the name. In
`CTaskComplexWanderCop::ControlSubTask` (674d80, TaskGoTo.cpp) libGTASA has the load at 4907:13 and the branch at
4907:10, on a tabbed `\telse if(` line. An r15c splice of each spelling with the original's whitespace (aud7, #3606) gave:

| text | load column |
|-|-|
| `!m_pTaskToPerform` | 11 |
| `m_pTaskToPerform==NULL` | 10 |
| `NULL==m_pTaskToPerform` | 16 |
| `0==m_pTaskToPerform` | 13 (libGTASA's) |

so aud7 wrote `else if (0 == m_pTaskToPerform)`, same bytes. lds4 (#3612) read two more the same way, each with the
load one column after the test (the `!`'s one character): `CTaskComplexKillPedOnFoot::MakeAbortable` (compare at
5158:7, load at 5158:8) and `CTaskSimpleFightingControl::ProcessPed` (`cbz` at 1979:5, load at 1979:6, `\tif(!` at one
tab):

```cpp
bool CTaskSimpleFightingControl::ProcessPed(CPed *pPed)
{
    if (!m_pTargetEntity)
        return true;
```

Same bytes for both against ours' `== NULL`. A row with no column for the `!` at all is
[11-19-1233](2026-11-19-1233-a-test-with-no-not-column-in-libgtasas-row-is-x-equals-false.md)'s `== false`.
