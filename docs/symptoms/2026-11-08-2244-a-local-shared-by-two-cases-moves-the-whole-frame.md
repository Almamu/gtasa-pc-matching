# A local shared by two switch cases moves the whole frame

Family: locals

**Symptom:** a big `ProcessCommands` switch has every instruction of the original but its frame is 0xc bytes larger and
the arrays, vectors and temporaries of a dozen unrelated cases sit at other `[esp + N]` offsets; the original puts
two cases' `CentreVec` at different offsets (0x4c in one, 0x30 in the other), where ours has one slot for both.

**Try:** give the case where the original's copy sits elsewhere its own variable. In
`CRunningScript::ProcessCommands1800To1899` (46d050, #29) a block-local `CVector CentreVec;` in
GET_RANDOM_CAR_IN_SPHERE_NO_SAVE (1854), with GET_RANDOM_CHAR_IN_SPHERE (1855) keeping the function's, took the frame
from 0xc4 to the original's 0xb8 and put every large local where the original has it (652 differing bytes down to
286). cl packs locals by where they are live, so which variables cases share decides the layout; the order of the
declarations, and declaring a variable in the case's block rather than at the top, changed nothing.
