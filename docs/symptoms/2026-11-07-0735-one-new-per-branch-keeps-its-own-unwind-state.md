# One `new` per branch shows in the unwind states

Family: classes

**Symptom:** a function around one shared `new` differs all over, and the original's `[esp + N]` unwind state goes up by one
at each branch, while it shares only the tail of the code after the `new`. `CTaskComplexPartner::CreateNextSubTask` has eleven
states for one `new CTaskSimpleStandStill(50, false, false, 8.0f)` in Android.

**Try:** count the original's states and write a `return new` in each branch that has one. cl merges the tails on its own,
and a register that held a constant for the shared block goes away. That function went from 1,237 differing bytes to 12.
