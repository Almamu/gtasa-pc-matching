# The final return test's sense picks a register inside the loop

Family: locals

**Symptom:** one register differs inside a loop (a parameter loaded into `edx` where the original uses `ecx`), and
nothing in the loop moves it: locals, loop forms, `for`/`do`/`while`, dead locals, declarations above the function.

**Try:** the test after the loop the other way round. `cHandlingDataMgr::FindExactWord` (6f4f30) ended
`if (bFound) return nCount; return nMaxCount;` and gave `nWidth` edx; `if (!bFound) return nMaxCount; return nCount;`
matches. Which return block falls through decides the register colouring of the loop above it.
