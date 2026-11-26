// The game's precompiled header (#2746): build.py makes it with /Yc and compiles every cl 13 file of the game with /FI
// and /Yu of it, ahead of the file's own includes. Its name is ours (the original's is unknown). The list is the
// headers whose inlines' statics the original's .bss leaves among a file's own definitions (pchbss), with ColStore.h,
// whose case is the same, and without GenericGameStorage.h (its windows.h breaks MemoryMgr.h's MoveMemory), Camera.h,
// handlingMgr.h and what includes them (their dynamically initialised constants are in every unit that includes them)
// (docs/symptoms/2026-11-20-0421-*, 2026-11-20-0735-*). C files get none of it.
// The order is the function order's: a precompiled inline reaches a unit's back end only once the unit's own IL has
// caught up with the inline bodies ahead of it here (docs/symptoms/2026-11-23-0222-*). matrix.h (and through it
// rwplcore.h's math.h, Vector.h and Maths.h) comes before TxdStore.h and its RenderWare headers, not with specialfx.h
// (docs/journal/2026-11-24-*-ord2-*): its users then wait as little as the original's do.
// color.h comes right after matrix.h, Renderer.h before CutsceneMgr.h and shopping.h after entryexits.h, as the
// original's copies of their inlines come in a unit's run, the precompiled ones in the header's order (pco, #3750):
// script.cpp has CRGBA's 463360 and 463370 ahead of CStreaming::EnableStreaming 463520, and CEntryExitManager's
// DisableAllEntryExits 463700 ahead of CShopping::GetShopLoaded 463710; Camera.cpp has CRenderer::GetLodDistanceScale
// 5099b0 ahead of CCutsceneMgr::UsesLodMultiplier 5099f0, and streaming.cpp CRenderer's 407360-407380 ahead of
// CCutsceneMgr::IsCutsceneProcessing 407390. font.cpp's CFontDetails and CFontRenderState copies then come at the head
// of its run (7185c0-7185f0), as the original's.
#ifdef __cplusplus
#include "Game/Core/Timer.h"
#include "Game/Core/Clock.h"
#include "Game/Core/FileMgr.h"
#include "Game/Renderer/Draw.h"
#include "Game/Maths/matrix.h"
#include "Game/Renderer/color.h"
#include "Game/RwStuff/TxdStore.h"
#include "Game/Renderer/Streaming.h"
#include "Game/Animation/AnimManager.h"
#include "Game/Core/Renderer.h"
#include "Game/Animation/CutsceneMgr.h"
#include "Game/Renderer/specialfx.h"
#include "Game/Renderer/pointlights.h"
#include "Game/Renderer/weather.h"
#include "Game/Pipes/PC_PlantsMgr.h"
#include "Game/Pipes/MBR/CustomCarEnvMapPipeline.h"
#include "Game/Control/tag.h"
#include "Game/Control/entryexits.h"
#include "Game/Control/shopping.h"
#include "Game/Collision/ColStore.h"
#include "Game/Control/stuntjump.h"
#include "Game/FrontEnd/loadingscreen.h"
#endif
