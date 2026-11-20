# A brace epilogue right after a block-scope object's destructor marks the scope's end, not a return count

Family: flow

**Symptom:** a function with one `return` in our text and Android's has libGTASA's epilogue on the closing brace,
column 1. Under the epilogue rule
([11-19-1233](2026-11-19-1233-a-ret-row-at-the-closing-brace-is-a-return-per-path-a-return-var-has-a-row-of-its-own.md))
that would mean a return per path.

**Try:** look at the rows just before the epilogue. If a destructor of a local object runs between the return's value and
the `pop`, the brace row belongs to the scope's end: the object is destroyed there, after the return value has been
computed. It says nothing about how many returns the function has. `CTaskComplexUseMobilePhone::CreateFirstSubTask`
(634c10, epi2 #3563) builds `CTaskSimpleStandStill taskStandStill` and ends with
`return new CTaskSimpleRunAnim(...);`. libGTASA's rows for its end:

```
; Task/TaskBasic.cpp:6081:13      the CTaskSimpleRunAnim constructor (the return's value, kept in r4)
; Task/TaskBasic.cpp:96:1         taskStandStill's destructor (CTaskSimple's D2)
; Task/TaskBasic.cpp:6082:1       mov r0, r4; add sp, #0x30; ...; pop {r4, r5, r6, r7, pc}
```

epi2 left that function alone, and epi4 (#3576) left `CTaskComplexKillAllThreats::GetNextThreatPed` alone too: its brace
epilogue comes right after its scanner object goes out of scope, and ours already has Android's single return.
