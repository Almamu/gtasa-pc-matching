# The 9044 compiler folds a load from a local table of constants

Family: data

**Symptom:** `D3D9DeviceSystemStandards` (#341) builds its 27 `{nStandard, fpStandard}` pairs on the stack and, filling the
caller's table from the last one down, tests `cmp esi, 1` / `jle` (`numStandardsFunctions > 1`) each time round instead of
loading the entry's `nStandard`.

**Try:** `if (rwStandards[0].nStandard < numStandardsFunctions)` matched: it's that test with the first entry's
`rwSTANDARDCAMERABEGINUPDATE` (1) folded in, which `cl` folds too. Whether the original read the first entry by mistake
isn't known, so it's tagged FAKEMATCH (#993).
