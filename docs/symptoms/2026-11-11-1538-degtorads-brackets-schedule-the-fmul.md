# DEGTORAD's brackets schedule the fmul

Family: floats

**Symptom:** a script command converts a parameter from degrees (`*(float *)&ScriptParams[n] * PI / 180.0f`, one
`fmul` by `0x8595ec`), and the original's `fld`/`fmul` sit one or two instructions away from ours among the integer
loads and stores around them: `fld; fmul` straight together where cl puts a `mov` between them, the `fld` ahead of
the next test's `mov`, or the `fmul` after two `mov`s. Brackets inside the product (`(PI / 180.0f)`, `(x * PI) /
180.0f`), statement orders and other variables don't move it (the latter gives two `fmul`s).

**Try:** Android's macro, `#define DEGTORAD(x) ((x) * PI / 180.0f)`: its outer brackets round the whole product are
what cl schedules by. It matched `CRunningScript::ProcessCommands1600To1699` (493fe0; DETACH_OBJECT and DETACH_CAR's
y only), `ProcessCommands2300To2399` (4762d0; ATTACH_CAR_TO_OBJECT, and GET_POSITION_OF_ENTRY_EXIT_CHAR_USED, which
needs the macro's inner `(x)` too), and fixed TASK_CHAR_SLIDE_TO_COORD_AND_PLAY_ANIM (2052), ATTACH_CHAR_TO_BIKE and
TASK_GOTO_CHAR_OFFSET (1703, 1704). Plain brackets round arithmetic did the same elsewhere: `ClosestDist = (Radius *
2.0f);` matched `ProcessCommands2100To2199` (470a90), and `(XDiff * XDiff) + (YDiff * YDiff)` matched
`CTheScripts::MoveSearchLightBetweenTwoPoints` (493360). Other script switches with an x87 tie around a degree
conversion are worth the same try.
