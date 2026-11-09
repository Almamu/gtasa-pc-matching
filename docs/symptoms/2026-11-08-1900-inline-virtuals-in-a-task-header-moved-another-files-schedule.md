# Inline virtuals added to a task header changed another file's schedule

Family: tools

**Symptom:** after adding Android's `CTaskComplexFollowPatrolRoute` and `CTaskSimpleSlideToCoord` to `TaskGoTo.h`, with
their inline `Clone` and `GetTaskType`, the full build differed by 4 bytes in
`CEventHandler::ComputePotentialPedCollideResponse` (4c27d4): two `mov` loads in the other order. Moving the classes to
the end of the header didn't help.

**Try:** declare such inline virtuals without bodies when nothing calls them (here only the constructors are used), and
say so next to the class; then rerun the full `build.py`. Seen in #60.

The same 4 bytes came back in #69 with no inline bodies at all: a `CTaskComplexWanderCriminal` declaration (constructor
and virtuals all out of line) in `TaskGoTo.h` together with four new member declarations in `PedGroup.h` (either alone
didn't). It looks like the number of declarations EventHandler.cpp sees, not their content. Declaring the class in the
one .cpp that uses it (script8.cpp) fixed it.
