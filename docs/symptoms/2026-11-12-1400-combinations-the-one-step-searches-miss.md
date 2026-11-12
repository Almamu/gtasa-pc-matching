# Fixes that need two moves at once

Family: order

**Symptom:** a draft where no single statement move, swap or bracket change helps (or helps a little), after the
one-step searches have been run.

**Try:** a greedy over statement-level variants that keeps the best of each round and regenerates from it: in
`CEscalator::AddThisOne` (717970) moving `StepMatrix.xz = 0.0f` between the `yx` and `xy` stores took 13 instructions
to 5, and only from there did brackets round the three `Magnitude()` calls match it (FAKEMATCH #1989; from the draft
they were no better). In `CRadar::ClipRadarPoly` (585040) `prevClip` set before `num++` (17 to 13) and the corners counted in
(`pClipVerts[num++] = radarCorners[i]` instead of `num = 4` after the loop; 17 to 4) match only together. `helpers/gp3b/gen.py --greedy N`.
