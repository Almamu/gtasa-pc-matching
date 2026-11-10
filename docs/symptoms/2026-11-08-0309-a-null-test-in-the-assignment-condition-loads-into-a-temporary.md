# A null test in the assignment's condition loads into a temporary

Family: locals

**Symptom:** in a loop that takes the next entry when a pointer is NULL, the original loads the entry into `eax`, tests
it and only then moves it into the pointer's register (`mov eax, [esi+ebp*4+130h]; test eax, eax; je; mov edi, eax`),
and the function's other two registers are swapped against yours.

**Try:** fold the entry's null test into the condition of the assignment: `if (pTestPed == NULL && ppClosePeds[i])
pTestPed = (CPed *)ppClosePeds[i];` in place of Android's `if (pTestPed == NULL) pTestPed = ...; if (pTestPed)`.
`CTaskSimpleUseGun::RequirePistolWhip` (61e200) matched with it; moving the declarations around didn't help.
