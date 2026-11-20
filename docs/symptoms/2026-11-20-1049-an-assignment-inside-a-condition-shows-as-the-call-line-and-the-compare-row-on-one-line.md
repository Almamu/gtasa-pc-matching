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
