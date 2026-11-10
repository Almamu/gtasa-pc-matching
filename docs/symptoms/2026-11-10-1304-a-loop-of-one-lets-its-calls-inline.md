# A loop of one iteration lets the calls in it inline

Family: calls

**Symptom:** a member function called once outside any loop, inside an `if`, stays a `call` where the original (and
Steam's VC10 build) inline it. `COnscreenTimer::ProcessForDisplay` (`44cc20`, #45) inlines `ProcessForDisplayClock` for
its one timer and `ProcessForDisplayCounter` in its loop over the four counters. With the timer written as
`pTempTimer = &TimerEntry[0];` the logging compiler gave the two calls `early=62 weighted=88` and `early=102 weighted=95`,
against `inlT=74`: both called.

**Try:** process the one timer in a loop, `for (loop = 0; loop < 1; loop++) { pTempTimer = &TimerEntry[loop]; ... }`, the
way `COnscreenTimer::Process` and `ClearClock` in the same file walk `TimerEntry`. cl drops the loop, and the weights go
to 57 and 73, so both inline at the default limits, in cl 13 and VC10 alike. Where a file walks a one-element array with
`loop < 1` elsewhere, look for the same loop around a call that should inline.
