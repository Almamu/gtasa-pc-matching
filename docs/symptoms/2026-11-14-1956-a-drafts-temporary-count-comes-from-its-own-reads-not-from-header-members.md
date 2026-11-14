# A draft's temporary count comes from what it reads, not from header members ahead of it

Family: order

**Symptom:** a draft is "one or three symbols short": an initialised dummy local at its top (`float x = 1.0f;`)
fixes some commutative orders (C2 temporaries' ranks, 2026-11-14-1747), and header members the DWARF declares look
like the natural source. In `CCarCtrl::GenerateOneRandomCar` (430050) and `CBulletTraces::AddTrace` (723750) they
can't be: through `try-func.py ... --flags '/DNONMATCHING /FIZ:<file>'`, 0 to 5 file-scope declarations ahead of the
unit (externs, statics, structs with members and static data members, inline functions with an `if`; up to 32 for
723750) leave the function's code byte for byte as it is. The C2 temporaries and the camera rows' memory-operand
numbers are per function, so only the function's own trees move them.

**Try:** measure with a `/FI` sweep before adding header members for a draft. If nothing moves, look in the
function for a read the original makes another way. In 430050 it was `TestColPoint.m_vecPosition.z` where the draft
called `TestColPoint.GetPosition().z` (three times): Android's text reads the member, and libGTASA's DWARF lists no
CColPoint accessor among the function's inlined calls (`../gtasa-android/tools/locals.py`, `inlined` lines). With
the member read (ColPoint.h makes CCarCtrl a friend, as Android's does) the Density loads and both
`FindNodePointer(FromNode)` sums are the original's, the same as near4's probe: 9 masked to 1 instruction. Compare
the DWARF's inlined-call list with the draft's getters before counting symbols. File-scope members still matter for
the count-fragile functions whose windows are front-end symbol numbers (string literals, globals; 2026-11-12-1349).
