# A long je for a target a short one reaches

Family: flow

**Symptom:** `CRoadBlocks::RegisterScriptRoadBlock`'s scan is unrolled eight times, and only the first test is the long form
(`0f 84`) of `je`, for a target 0x64 bytes on, where `cl` emits the short form. The instructions are otherwise the same, and
the function comes out 4 bytes short of the original's.

**Try:** nothing found yet. `while` with the count first, `for` with a `break`, and `if (C == 16) return;` or `if (C >= 16) return;`
after the loop all leave the short form. `while` with the flag first, or the body inside the loop, stop the unrolling. It's a
draft, and the same long form is on the `jle` before `ClearSpaceForRoadBlockObject`'s loop, which matched.
