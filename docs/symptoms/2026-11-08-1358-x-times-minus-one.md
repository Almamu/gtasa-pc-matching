# fmul by -1.0 for a negated parameter

Family: floats

**Symptom:** `fld [ScriptParams + 8]; fmul [-1.0]` where `-x` gives `fchs`. `ProcessCommands1600To1699`'s DETACH_OBJECT
and DETACH_CAR (493fe0, #70), where Android negates `TempVec.y` in the call.

**Try:** `TempVec.y = -1.0f * *(float *)&ScriptParams[2];`. Android's `-TempVec.y * PI / 180.0f` folds into one constant
and has no multiply by -1 at all.
