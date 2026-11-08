# A negated bool call returned in byte registers

Family: order

**Symptom:** a `bool` function returns the negation of a `bool` call with `neg al; sbb al, al; inc al`, where
`return !f();` gives `neg al; sbb eax, eax; inc eax`, one byte shorter. Seen in
`CTaskSimpleCarWaitForDoorNotToBeInUse::ProcessPed` (`646c90`, #255), which returns `!CCarEnterExit::IsCarDoorInUse(...)`
in Android.

**Try:** `return f() ? false : true;`, which matched there.
