# A loop whose second test is true on the way in

Family: loops

**Symptom:** the original's loop tests one thing at its head and another at its bottom, which jumps back to the head, and
recomputes a value that doesn't change in the loop on every pass. Android's `while (fSpeed > 0.0f && fDrag > fThrust)`,
with `fThrust` 0 and `fDrag` 100 on the way in, compiled to both tests on the way in (cl doesn't fold the float
comparison), and `while (fSpeed > 0.0f) { ...; if (!(fThrust < fDrag)) break; }` was rotated, with `fThrust` moved out.

**Try:** `do { if (!(fSpeed > 0.0f)) break; ... } while (fThrust < fDrag);` matched in
`cHandlingDataMgr::ConvertDataToGameUnits` (#290), and so did `while (fSpeed > 0.0f) { ...; if (fThrust < fDrag) continue;
break; }`.
