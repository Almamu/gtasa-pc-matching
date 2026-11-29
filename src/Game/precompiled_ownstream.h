// The game's sixth precompiled header: precompiled_tlate.h's headers without entryexits.h, Streaming.h and shopping.h,
// which its units then parse themselves (#3751). build.py makes it with /Yc of PCH_UNIT, as it does the empty one, and
// compiles build.OWNSTREAM_PCH_UNITS with /FI and /Yu of it instead of precompiled.h or precompiled_tlate.h: their
// copies of those three headers' inlines then come at the include lines where the original's copy runs have them
// (script.obj's EnableStreaming 463520 after nullsub_236, DisableAllEntryExits and GetShopLoaded 463700/463710 after
// TaskCarAccessories.h's copies; gamelogic.obj's ClearEntryExitStack 441200 after CPostEffects::EffectsOff; script10.obj's
// RequestScript, HasScriptLoaded, GetNumItemsInShop and GetItemInShop 46a570-46a5c0 after TaskCarAccessories.h's),
// with the same bytes and .bss (fpa, docs/journal/2026-11-30-*-fpa-*). Its name is ours (the original's is unknown).
// Keep the rest of the list as precompiled_tlate.h's.
#ifdef __cplusplus
#include "Game/Core/Clock.h"
#include "Game/Core/FileMgr.h"
#include "Game/Renderer/Draw.h"
#include "Game/Maths/matrix.h"
#include "Game/Renderer/color.h"
#include "Game/Maths/Quaternion.h"
#include "Game/RwStuff/TxdStore.h"
#include "Game/Animation/AnimManager.h"
#include "Game/Core/Renderer.h"
#include "Game/Animation/CutsceneMgr.h"
#include "Game/Renderer/specialfx.h"
#include "Game/Renderer/pointlights.h"
#include "Game/Renderer/weather.h"
#include "Game/Pipes/PC_PlantsMgr.h"
#include "Game/Pipes/MBR/CustomCarEnvMapPipeline.h"
#include "Game/Control/tag.h"
#include "Game/Core/Timer.h"
#include "Game/Collision/ColStore.h"
#include "Game/Control/stuntjump.h"
#include "Game/FrontEnd/loadingscreen.h"
#endif
