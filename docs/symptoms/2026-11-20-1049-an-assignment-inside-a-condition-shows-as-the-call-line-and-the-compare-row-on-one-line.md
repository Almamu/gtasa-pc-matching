# An assignment inside a condition shows as the call line and the compare row on one line

Family: order

**Symptom:** a local is declared early in libGTASA's DWARF and has no assignment row of its own. The call that gives
it its value (an inlined record's `call_line`) is on the same line as the `if` that tests it, at the same column as
the compare.

**Try:** write the assignment inside the condition. A separate assignment statement puts the compare a line later.
`CAEExplosionAudioEntity::UpdateParameters` (dcl2 #3569) declares `fOldEmittedVolume` at function scope (121), and
the `GetEmittedVolume` call line and the compare row share 126:6. r15c reproduces both with this form, and cl gives
the same bytes:

```cpp
float fOldEmittedVolume;

if (PlayTime > 0)
{
    if ((fOldEmittedVolume = pSound->GetEmittedVolume()) > 0.0f)
    {
        pSound->SetEmittedVolume(MAX(fOldEmittedVolume - 1.0f, 0.0f));
    }
}
```

aud5 (#3575) found the same shape in `CPedIntelligence::IsInACarOrEnteringOne`: each `FindTaskActiveByType` call
shares a test row at column 6, a depth-1 `if (` condition. That fits `if (pTask = FindTaskActiveByType(X)) return
...;` three times and then `return NULL;`. afx (#3582) landed it with the same bytes (the `!= NULL` and bare spellings
both fit the rows).

**It also explains a declaration line with no code (lds16, #3885).** In `CVehicle::SpecialEntityCalcCollisionSteps`
(6d0e90) the DWARF declares `fStepDistSqr` at Vehicle.cpp:1118, and libGTASA has no row on 1118. Row 1119 holds
everything: MagnitudeSqr's inlined call, both time-step multiplies (1119:50 and 1119:72), the `>=` (1119:96) and the
branch (1119:5, the condition's first bracket). The local's location starts at the second product. Declared on its own line and assigned inside the
test, the line fits these columns exactly:
`if((fStepDistSqr = m_vecMoveSpeed.MagnitudeSqr()*CTimer::GetTimeStep()*CTimer::GetTimeStep()) >= ...` with one tab.
So the code is now (Vehicle.cpp:3034-3035):

```cpp
float fStepDistSqr;
if ((fStepDistSqr = m_vecMoveSpeed.MagnitudeSqr() * CTimer::GetTimeStep() * CTimer::GetTimeStep()) >= 0.4f * 0.4f)
```

cl gives the same bytes. The function's #1162 tag stays: with `GetMatrix()` for the tagged line as well it is still 8
bytes from +fd.
