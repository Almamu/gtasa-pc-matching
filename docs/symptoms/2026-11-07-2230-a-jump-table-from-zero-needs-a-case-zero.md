# A jump table that starts at 0 needs a case 0

Family: flow

**Symptom:** the original's switch is a jump table over 0..7 (`cmp eax, 7; ja default`) whose first entries all go to
the default, where ours is a `sub`/`dec` chain or a table from the lowest case. `CTaskSimpleGoToPointFine::BaseRatio`
(65ef30, #259) has cases `PEDMOVE_WALK`, `RUN` and `SPRINT` (4, 6, 7) and a default returning `0.0f` in Android.

**Try:** a case at 0 with the default's body: `case PEDMOVE_NONE: return 0.0f;` matched (a case at 1 gave a `dec eax`
table from 1). Three cases alone are too few for `cl` to build a table at all.
