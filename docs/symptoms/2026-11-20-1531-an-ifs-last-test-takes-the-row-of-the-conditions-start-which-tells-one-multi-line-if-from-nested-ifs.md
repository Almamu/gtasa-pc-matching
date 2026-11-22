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

**The other way, an `&&` split (erf2, #3811).** When the second operand of ours has a row of its own, on a later line
and one tab deeper than the first test, with the body's rows one tab deeper again, the original had nested ifs.
`CTaskInteriorSitInChair::ProcessPed` (676d30) had two `&&` tests, and libGTASA's rows split both:
`m_taskTimer.IsSet() && m_taskTimer.IsOutOfTime()` at 1167:7 (its own `&&` at 1167:27), the anim test at 1170:8 and
the body from 1173:14; `!g_ikChainMan.IsLooking(pPed)` alone at 1207:7/1207:21 and the random test at 1209:8, with
the block after it from 1211:53. As nested ifs (TaskInterior.cpp:657-667 and 690-692), rows 1173-1178 and 1211-1224
went from one tab out to 0, and cl 13 gave the same bytes for `if (a && b) {}` and `if (a) { if (b) {} }` in both.

**The sweep, and where the outer braces go (and, #3819).** and swept every mapped cl 13 function's row table (tyc's
line-diff tables) for `if`/`while` lines with `&&`/`||` whose code libGTASA spreads over two or more lines, spliced
each top-level `&&` split tab-indented with r15c (746 variants), and kept a split only where the merged rows and the
body's +1 column shifts went away and nothing else in the region moved
(bar `if(`-spelling hunks, as the original writes `if(`). That landed 35 tests in 34 functions, all
the same bytes. The outer braces follow the rows' line gaps. Where the inner test's row is two lines after the outer
one, the outer `if` has Allman braces (the `{` takes the line between). Where it's on the very next line, the outer
`if` has no braces. CAETwinLoopSoundEntity::GetEmittedVolume (4f2a80, rows 337/339 and 342/344) is braced
(AETwinLoopSoundManager.cpp:93-102), and CPickups::Update's (458de0, rows 469/470) isn't (pickups.cpp:1850-1851):

```cpp
                if (aPickUps[Index].State == PUSTATE_ON)
                    if (!aPickUps[Index].pObject)
                    {
```

Three limits:

- **A new block isn't free in a count-fragile unit.** CCam::GetWeaponFirstPersonOn (509dc0, rows 1263/1264) splices
  clean, but its extra block moves Process_DW_HeliChaseCam (51a740) by 4 bytes, so it wasn't landed. A split also
  renumbers the statics after it, their `$S` guards included
  ([11-16-2352](2026-11-16-2352-a-new-block-renumbers-a-functions-static-locals-and-only-the-full-link-sees-it.md)).
- **A `wrap` hunk doesn't back a join.** Of 11 nested ifs that libGTASA puts on one line, none gave clean rows as a
  one-line `&&`. Six leave only a `wrap` hunk when written as `if (a &&\n b)`, but line-diff never compares a wrap's
  continuation columns
  ([11-16-0051](2026-11-16-0051-a-wrapped-statements-continuation-row-pins-its-brackets.md)), and the one checked by
  hand (4e49b0's, column 76) doesn't fit. Read the raw rows before calling a join backed.
- **No `||` sat at an `else if (` column.** No `||` merge had its second operand at the column an `else if (` would
  give. The `||` merges are wrapped continuation lines. 34 more split sites cut the hunk count but left other depth
  or merge hunks in their region (`~/.cache/gtasa-pc/fm/and/region1.txt`, `region2.txt`).
