# A case split off after its label group

Family: flow

**Symptom:** a switch whose cases share one body (`case A: case B: case C: p = f(); break;`) where the original keeps a
second copy of that body apart, with temporaries rotated one register through the whole function and one call fewer
than the original (cl merged a copy elsewhere into the shared block).

**Try:** give ONE of the labels its own copy of the body, placed AFTER the remaining group rather than before it
(`case B: case C: p = f(); break; case A: p = f(); break;`). In `CTaskComplexKillPedOnFoot::CreateNextSubTask`
(62b150) splitting `TASK_COMPLEX_DESTROY_CAR` off after `TASK_NONE`/`TASK_SIMPLE_STAND_STILL` matched it; the same
split placed before the group was 22 instructions off, Android's own layout 60, every label split 60. The case
generator in `helpers/gp3b/gen.py` tries each label split before and after its group.
