# sete al then test al is a bool set by the first test

Family: flow

**Symptom:** a chain of tests starts with `cmp ebp, 2`, `sete al`, `test al, al` and `jne`, where ours has `cmp` and `je`.
`CTaskSimpleGiveCPR::MakeAbortable` (`6589b0`) and `CTaskComplexUseSwatRope::MakeAbortable` (`659530`) both do it. `if (iPriority ==
ABORT_PRIORITY_IMMEDIATE || ...)`, the same with `? true : false`, and `bool abort = ...; if (abort || ...)` all fold it away.

**Try:** give the rest of the chain an `if` of its own, and test the local after it:

```cpp
bool abort = iPriority == ABORT_PRIORITY_IMMEDIATE;
if (!abort)
{
    abort = pEvent->GetEventType() == CEventTypes::EVENT_DEATH || ...;
}
if (abort)
```

Both functions matched this way, with no other change to the chain.
