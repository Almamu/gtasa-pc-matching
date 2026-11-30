// The game's eighth precompiled header: precompiled_short.h's headers without FileMgr.h, Renderer.h, specialfx.h and
// ColStore.h, and with math.h, Draw.h, Maths.h and Vector.h after Clock.h, then Timer.h (#3751). build.py makes it with
// /Yc of PCH_UNIT, as it does the empty one, and compiles build.VTIMER_PCH_UNITS with /FI and /Yu of it. Its units'
// copies of those four headers' inlines come where the original's copy runs have them only once the unit parses the
// header itself, at the include line the run places (Frontend's SetLodDistanceScale, PostEffects' TriggerCameraFlash,
// AEUserRadioTrackManager's GetCurrentDirectory), and Entity.obj's CTimer copy
// (GetTimeStepInSecondsNonClipped, 5328a0) after Camera.h's frustum getters wants Timer.h's records between theirs and
// CBaseModelInfo's, which Timer.h after Vector.h gives (fpc, docs/journal/2026-11-30-*-fpc-*). Same bytes and .bss. Its
// name is ours (the original's is unknown).
#ifdef __cplusplus
#include "Game/Core/Clock.h"
#include <math.h>
#include "Game/Renderer/Draw.h"
#include "Game/Maths/Maths.h"
#include "Game/Maths/Vector.h"
#include "Game/Core/Timer.h"
#include "Game/Maths/matrix.h"
#include "Game/Renderer/color.h"
#include "Game/Maths/Quaternion.h"
#include "Game/RwStuff/TxdStore.h"
#include "Game/Animation/AnimManager.h"
#include "Game/Renderer/pointlights.h"
#include "Game/Pipes/PC_PlantsMgr.h"
#include "Game/Pipes/MBR/CustomCarEnvMapPipeline.h"
#include "Game/Control/stuntjump.h"
#include "Game/FrontEnd/loadingscreen.h"
#endif
