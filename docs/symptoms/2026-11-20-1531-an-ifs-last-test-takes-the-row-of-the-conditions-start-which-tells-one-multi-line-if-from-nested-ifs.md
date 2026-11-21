# An if's last test takes the row of the condition's start, which tells one multi-line `if` from nested ifs

Family: flow

**Symptom:** a condition is spread over several lines in libGTASA's rows, and both one `if` with a multi-line
condition and an outer `if` with an inner one fit most columns. Ours had the area test in an inner `if`, and Android's
text has early returns inside the outer one.

**Try:** find the row of the final branch (the last test, whose branch goes to the statement). Under r15c it takes the
line and column where the whole condition starts, not the line of its own operand. In nested ifs it sits on the inner
`if`'s line instead. `SetIfIplIsRequiredReducedBB` (404690, IplStore.cpp; nst #3602): the condition spans 869-871,
the final test's row is 869:5, the area tests are at 870:5 and 870:37 (the outer `if`'s depth), and the store is at
depth 2 (872:21; ours had it a level deeper). An r15c splice of this reproduces the rows, and nested ifs put the test
on 870:

```cpp
if (pIplDef->bb.DoesIntersect(posn, -160.0f) &&
    ((entityAreaCode != AREA_MAIN_MAP && pIplDef->interior) ||
     (entityAreaCode == AREA_MAIN_MAP && !pIplDef->interior)))
    pIplDef->required = true;
```

cl gave the same bytes. `SetIfCollisionIsRequiredReducedBB` (410470, ColStore.cpp) is the same (330:5, 331:5/37,
333:21). Where the line break itself sits is read from the short-circuit rows
([11-20-1052](2026-11-20-1052-a-logical-operator-starting-a-continuation-line-takes-the-short-circuit-branchs-row-so-the-line-break-shows.md)).

lds5 (#3637) found it in a two-line `&&` too. `CEventGroup::Flush` (4ab370, EventGroup.cpp) had a `pTask` local and
nested ifs; libGTASA has no `pTask` DIE, GetTask's only inlined record and its null test on line 35, and the final
compare (`#0xf3`, the task type) at 34:16, on the first line. Nested ifs put it on the second line in the r15c splice;
one condition gives every row but the closing brace (160 of 160 bytes), and cl's bytes are the same:

```cpp
            if (pEvent->GetEventType() == CEventTypes::EVENT_SCRIPT_COMMAND &&
                ((CEventScriptCommand *)pEvent)->GetTask() && ((CEventScriptCommand *)pEvent)->GetTask()->GetTaskType() == CTaskTypes::TASK_COMPLEX_BE_IN_GROUP)
```
