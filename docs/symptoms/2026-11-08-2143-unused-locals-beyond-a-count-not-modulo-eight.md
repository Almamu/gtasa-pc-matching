# Unused locals change float operand order past a count, not only modulo 8

Family: locals

**Symptom:** a few `fld a; fmul b` operand orders or a reciprocal's copy differ from the original while everything else
matches, and source order doesn't reach them.

**Try:** unused `int` locals at the top, but read the counts. `CPhysical::ApplyCollision(CEntity *, ...)` (5435c0) matched
with exactly three (FAKEMATCH #1153). In `CPhysical::ProcessCollisionSectorList` (54ba60) four or more (4 to 16, all the
same) fixed `vecMoveSpeedIncrement / (float)nDone`'s reciprocal but flipped two `fAdhesiveLimit *= MULT * ...` products
that matched without them, so it isn't the modulo-8 tie-break the table describes there: count up past 8 before
concluding.
