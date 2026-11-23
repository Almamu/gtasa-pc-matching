# cl 13 folds `x * PI / 180.0f` into one multiply, so the folded spelling is never PC evidence and libGTASA's columns decide

Family: floats

**Symptom:** PC multiplies an angle once by a PI/180 constant, so the draft writes `x * (PI / 180.0f)` as "what the
bytes show", where Android has `x * PI / 180.0f` or `DEGTORAD(x)`. Or a macro is left out because PC's code has no
divide for it.

**Try:** don't take the single multiply as a form. cl 13 folds `(x) * PI / 180.0f` into the same one multiply by
PI/180, so the folded spelling, the written-out one and Android's `DEGTORAD(x) ((x) * PI / 180.0f)` usually give the
same bytes, and PC can't choose. clang keeps both operations, so libGTASA's rows can: a multiply and a divide at one
column, the right-hand side's start, is a macro
([11-15-0912](2026-11-15-0912-sector-conversions-and-angle-conversions-are-macros-in-the-columns.md)); each at its own
operator's column is the expression written out. rsw8 (#3853) landed it in `CTaskComplexUseEntryExit::UseEntryExit`
(66c350): libGTASA's `vmul.f32` at 52610a and `vdiv.f32` at 526112 both have row 6789:28, so `pPed->m_fCurrentHeading =
DEGTORAD(m_pSpawnEE->spawnrot);` with the define above the function and #3299's marker (TaskGoTo.cpp:3984-3997), same
bytes, ratio 0.944 to 0.973. `Interior_c::PlaceObject`'s row 1135 is the other kind: `*` at 21 and `/` at 24, so cnm
(#3858) wrote it out, `rot * PI / 180.0f`. About 50 more sites spell the folded `(PI / 180.0f)` (script4, script10,
gamelogic, Camera, sprite2d, cargen, QuadBike, handlingMgr); each is a lead for libGTASA's rows. Still run try-func on
each: the macro's inner `(x)` can move the multiply in PC's schedule
([11-13-2310](2026-11-13-2310-degtorads-inner-brackets-delay-the-angles-fmul.md)), and a constant worked out at file
scope rounds differently from a literal
([11-21-0355](2026-11-21-0355-a-degree-constant-one-ulp-apart-in-pc-and-libgtasa-was-an-expression-cl-folds-in-double-and-clang-per-float-op.md)).
