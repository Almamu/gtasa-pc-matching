# The `gravity` label is the 0.008f literal, not a global

Family: data

**Symptom:** a draft written with `extern float gravity;` (the label at `863984`) is off by a few bytes of scheduling around
the multiply by it: in `CPed::ProcessBuoyancy` (`5e1fa0`, #23) the original has `lea ecx; fmul [gravity]; push ecx` where
the global gave `lea ecx; push ecx; fmul`, and brackets were needed to keep the factor order at all.

**Try:** write Android's literal, `0.008f`, in Android's order: `m_fMass * 0.008f * fBuoyancyConstant` matched at once,
with the two other uses (`0.008f * CTimer::GetTimeStep()`, `m_fMass * 0.008f * CTimer::GetTimeStep()`). The data at
`863984` is `__real@3c03126f`; seven other files already alias it as `__real@3c03126f,gravity`. `ObjectData.cpp` still
declares `extern float gravity;`.
