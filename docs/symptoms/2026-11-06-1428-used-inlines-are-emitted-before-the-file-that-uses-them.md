# Used inlines are emitted before the file that uses them

Family: calls

**Symptom:** a run of tiny placeholders between two files, each one the body of a header inline: `fld dword ptr [esp + 4] /
fcos / ret`, `mov eax, ecx / ret`, `lea eax, [ecx + 010h] / ret`, a static getter like `mov eax, dword ptr
ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]`. The thirteen after `CBridge::ThisIsABridgeObjectMovingUp` (`41bcc0` to
`41bdc0`, filed under `bridge.cpp`, #21) are like this, and so is what follows them up to `CCarAI::AddPoliceCarOccupants` at
`41c070`.

**Try:** look for the inlines that the next file uses, not the one before. `cl` here emits a copy of every inline function a
file uses, even when each call was inlined: a file with only `float test(float x, CMatrixT *m) { return CMathsT::Sin(x) +
CMathsT::Cos(x) + m->GetRight(); }` (with `Sin` as `return sinf(x);`) lists `?Sin@CMathsT@@SAMM@Z`, `?Cos@...`,
`?GetRight@...` and `_sinf` in `try-func.py`, beside `test`. Android's `carai.cpp` uses `CTimer::GetPreviousTimeInMilliseconds`,
`GetTimeElapsedInMilliseconds`, `GetTimeStep`, `SetStatus`, `CGeneral::GetRandomNumberInRange(float, float)`,
`GetMatrix().GetRight()` and `GetForward()`, which fit `sub_41BD20`, `sub_41BD30`, `sub_41bd50`, `sub_41BD60`, `randomf`,
`dummy_41BD80`, `dummy_41BD00` and `dummy_41BD10`, so they're likely `carai.cpp`'s (#24) and would come out of decompiling it.
That the link kept them because it had no `/OPT:REF` is still unconfirmed. Callers that are compiled without optimisation, like
`CAutomobile::ProcessCarWheelPair` (frame pointer, every value reloaded), call these copies instead of inlining them, and are
the best evidence for their names: there `fsin` and `fcos` are where Android has `CMaths::Sin` and `CMaths::Cos`.

They can sit inside a file too. `ColSphere.cpp` (#15) has `DotProduct`, `CVector::FromAdd`, `FromSubtract`, `operator+`,
`operator-`, both `operator*(float, CVector)` forms and `operator*=` at `40fdb0` to `40fef0`, between `CColDisk::Set` and
`IntersectRay`, the first function to use any of them, though `FromAdd` and `operator*=` are only used by `IntersectEdge`, the
file's last. All eight matched as `ColSphere.cpp`'s, with Android's `Vector.h` bodies, though the issues had seven of them
under `Vector.cpp` (#9). `MagnitudeSqr`, `Magnitude` and `CMaths::Sqrt`, which the compile lists as well, aren't there, and
why is unconfirmed.
