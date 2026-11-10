# A sum of two squares follows its locals' declaration order

Family: floats

**Symptom:** `CMaths::Sqr(fStopSpeedAlongRight) + CMaths::Sqr(fStopSpeedAlongForward)` in `CVehicle::ProcessBikeWheel`
(6d73b0, #22) squares the forward speed first (`fld [fwd]; fmul [fwd]; fld st(1); fmul st(2)`), where the original squares
the right one first (`fld st(0); fmul st(1); fld [fwd]; fmul [fwd]`). Swapping the two terms, or writing the products out,
gives the same code either way.

**Try:** the order the two locals are declared in. With `float fStopSpeedAlongRight = 0.0f; float fStopSpeedAlongForward
= 0.0f;` cl squares the forward one first; Android's `float fStopSpeedAlongForward = 0.0f, fStopSpeedAlongRight = 0.0f;`
gives the original's order, whatever the order of the terms in the sum. So for a commutative sum whose term order won't
move, try the declaration order of the variables in it before anything else.
