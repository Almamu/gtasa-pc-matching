# CTaskComplexGoToPointAndStandStill::SetTarget compares the radius with itself

Family: game

**Symptom:** `fld dword ptr [ecx + 1Ch] / fcomp st(0)` in `SetTarget`'s out-of-line copy (`46fe60`) and in its inlined
copy in the constructor (`668120`): the target radius is tested against itself, never against the new one, where
Android's `SetTarget` has no radius test at all.

**Try:** `m_fTargetRadius != m_fTargetRadius` between the vector test and the slow-down test, as `TaskGoTo.h` has it. The
vector test there is a call to `operator!=` (`509760`), which matched once `Vector.h` had Android's `!(v1 == v2)`.
