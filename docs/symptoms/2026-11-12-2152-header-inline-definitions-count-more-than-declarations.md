# A header inline counts more than a declaration in the symbol buckets

Family: tools

**Symptom:** an unreferenced inline copy needs a getter Android has inline in a widely included header (PedIntelligence.h,
Pad.h, Camera.h, BaseModelInfo.h, Entity.h), and writing it there flips the count-fragile functions (CCam::ProcessArrestCamOne
518500, CStats::ConstructStatLine 55a780, AllocateDefaultTasks 5f8180). Two inline bodies added to PedIntelligence.h
(GetTempTaskEventResponse, GetTaskSecondarySay) moved 518500 where the same two lines as plain declarations didn't, so an
in-class inline definition shifts the later symbols by more than one.

**Try:** declare the member in the header and define it `inline` in the one .cpp that has the copy (#1304's form): the copy
comes out the same (4b85d0, 4b8600, 53d490, 4c4310, 53ed40, 53ed50, 572da0). If the declarations still flip a function,
sweep the combinations of Android's other declarations of that class (`helpers/cntfrag/nsweep.py` for the window): adding
Android's unused `Init()` and `SetLeftAndRightInverted(bool)` to CMousePointerStateHelper fixed both 518500 and 55a780 at
one point, and dropping them again fixed both after two more declarations elsewhere. One more declaration in Entity.h
(SetTypeObject, 59f020) wanted one symbol fewer for both and was backed out.
