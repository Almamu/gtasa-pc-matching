# A case's place in the source decides which identical tail it merges into

Family: flow

**Symptom:** a `switch` case that is one call, `pNextSubTask = CreateSubTask(TASK_SIMPLE_CAR_SET_PED_OUT, pPed); break;`, has a
block of its own near the end of the function in ours, while the original's jump table sends it into the identical tail of
another case. Seen in `CTaskComplexLeaveCar::CreateNextSubTask` (`6419f0`, #31): `TASK_SIMPLE_CAR_FORCE_PED_OUT` goes to the
end of the get-out case in the original, and ours came out 0x2 to 0x1e bytes long.

**Try:** move the case. Written before `TASK_COMPLEX_GET_UP_AND_STAND_STILL`, `TASK_SIMPLE_CAR_CLOSE_DOOR_FROM_OUTSIDE` or
`TASK_COMPLEX_CAR_SLOW_BE_DRAGGED_OUT` it matched; at any of the ten other places (Android's included) it kept its own copy. A
script that writes the case at each place and runs `try-func.py` finds it in a minute. Mark it as a FAKEMATCH when it moves away
from Android's order (#983).
