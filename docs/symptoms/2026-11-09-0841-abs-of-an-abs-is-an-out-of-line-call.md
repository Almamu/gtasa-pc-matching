# The forward speed's Abs again, out of line

Family: calls

**Symptom:** the original pushes a local that already holds `CMaths::Abs(...)` and calls 406d10 (`CMaths::Abs`'s copy)
before comparing it with 0.15, where yours compares the local. `CAutomobile::ProcessSuspension` (`6afb10`, #273), in the
hydraulics' force and damping tests.

**Try:** `CMaths::Abs(fForwardSpeed) < 0.15f` at those two tests: cl leaves that call out of line (the first Abs, in the
initialiser, stays inline). The alias row is `?Abs@CMaths@@SAMM@Z,_ZN6CMaths3AbsEf`.
