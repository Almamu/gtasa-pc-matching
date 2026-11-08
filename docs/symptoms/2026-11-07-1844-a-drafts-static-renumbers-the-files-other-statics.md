# A draft's function-local static renumbers the file's other statics

Family: tools

**Symptom:** `build.py` matches, but `build.py --nonmatching` stops on `undefined reference to
..._?$S5@?1??ProcessLineOfSight@CCollision@@...@4IA` and `_$E6`, though the alias rows `--accept` wrote are there with
`$S3` and `$E4`. A draft defined above the accepted function (`TestLineOfSight`, `417730`, before `ProcessLineOfSight` in
`Collision.cpp`) has a `static CMatrix` of its own, which only the non-matching build compiles, so every guard and
`atexit` thunk after it is numbered two higher there.

**Try:** define the draft after the functions whose statics it would renumber, with a comment saying why (`TestLineOfSight`
now follows `ProcessVerticalLine`), and give its own `$S`, `$E` and static the rows the non-matching build needs. Adding
rows for both numberings doesn't work, as the same `$E4` would then have to go to two thunks (#17).
