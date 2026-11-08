# The seek radii at 86fc28 aren't the ones TaskSeekEntity.cpp's Standard seeks read

Family: data

**Symptom:** `try-func.py --all` fails functions of another file with `?ms_fSlowDownDistance@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@2MB goes to 859e30, and to 86fc28 from another function`
after a new file passes `TTaskComplexSeekEntityStandard::ms_fTargetRadius` and the other two to a seek's constructor. Seen with
`CTaskGangHasslePed::CreateNextSubTask` and `CreateFirstSubTask` (`6642c0`, `664380`, #259), which build a
`CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>` (`CTaskComplexMoveSeekEntity__ctor`) with radii read from
`86fc2c * distMult`, `86fc28` and `86fc30` (1.0, 2.0, 2.0), while `TaskSeekEntity.cpp` and `TaskPolice.cpp` read the Standard
statics at `85bacc`, `859e30` and `859e34`.

**Try:** name them `TTaskComplexSeekEntityXYOffset::ms_fTargetRadius`, `ms_fSlowDownDistance` and
`ms_fFollowNodeThresholdHeightChange`, as `TaskPartner.cpp` already maps `86fc2c` and `86fc30` to the XYOffset ones. One symbol can
only go to one address. Which class these three really belong to is open: `86fc28`..`86fc30` sit in `TaskGangs.cpp`'s `.rdata`
after `"TaskHassleVehicle"`, and `train.cpp` (`sub_6f8170`) and `CTaskComplexGangFollower` read them too.
