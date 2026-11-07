# A function-local static's guard and atexit thunk get renumbered as the file grows

Family: tools

**Symptom:** the link fails with `undefined reference to ..._?$S17@?1??AddWeaponStreak@CSpecialFX@@SAXH@Z@4IA` (and `_$E18`)
after adding functions to `specialfx.cpp`, though `CSpecialFX::AddWeaponStreak` was accepted and hasn't changed. Its
`static CMatrix MatLTM` has a guard (`$S<n>`) and a destructor thunk for `atexit` (`$E<n>`, placed at `856bc0` among the static
initializers), and `--accept` wrote alias rows with the numbers of that compile. Adding code elsewhere in the file moved them
from 11/12 to 15/16 to 17/18.

**Try:** after any change to the file, run `build.py --link-only`; if it reports these, run `try-func.py` on the function
(without `--accept`), read the new `$S`/`$E` names from its listing and fix the two rows in `config/aliases/<unit>.csv`. Do it
once more after the last merge of `main` before opening the pull request.
