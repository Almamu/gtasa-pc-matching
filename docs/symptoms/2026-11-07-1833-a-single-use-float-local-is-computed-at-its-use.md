# A float computed once before a condition can be computed inside it

Family: calls

**Symptom:** a distance used only in one `&&` chain shows the vector subtraction stored before the chain and the
`fsqrt` of an inlined `Magnitude` only inside it (`... je skip; ... fld z; fmul z; fld y; fmul y; faddp; fld x; fmul x;
faddp; fsqrt; fcomp 5.0`). Writing it that way, with a `CVector` local and `vec.Magnitude() < 5.0f` in the test, left
`CVector::Magnitude` out of line: the logging compiler scored that call site at `weighted=636`, against `inlT=74`.
Seen in `CTaskComplexKillPedOnFoot::CreateNextSubTask` (`62b150`, #254).

**Try:** Android's `float fDistanceToTarget = (a - b).Magnitude();` before the test. The call is then scored where the
local is set (low enough to inline), and `cl` still moves the single-use `Magnitude` down into the condition.
