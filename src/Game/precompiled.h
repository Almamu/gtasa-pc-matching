// The game's precompiled header (#2746): build.py makes it with /Yc and compiles every cl 13 file of the game with /FI
// and /Yu of it, ahead of the file's own includes. Its name is ours (the original's is unknown). The list is the
// headers whose inlines' statics the original's .bss leaves among a file's own definitions (pchbss), with ColStore.h,
// whose case is the same, and without GenericGameStorage.h (its windows.h breaks MemoryMgr.h's MoveMemory), Camera.h,
// handlingMgr.h and what includes them (their dynamically initialised constants are in every unit that includes them)
// (docs/symptoms/2026-11-20-0421-*, 2026-11-20-0735-*). C files get none of it.
#ifdef __cplusplus
#include "Game/Core/Timer.h"
#include "Game/Core/Clock.h"
#include "Game/Core/FileMgr.h"
#include "Game/Renderer/Draw.h"
#include "Game/RwStuff/TxdStore.h"
#include "Game/Renderer/Streaming.h"
#include "Game/Animation/AnimManager.h"
#include "Game/Animation/CutsceneMgr.h"
#include "Game/Core/Renderer.h"
#include "Game/Renderer/specialfx.h"
#include "Game/Renderer/pointlights.h"
#include "Game/Renderer/weather.h"
#include "Game/Pipes/PC_PlantsMgr.h"
#include "Game/Pipes/MBR/CustomCarEnvMapPipeline.h"
#include "Game/Control/shopping.h"
#include "Game/Control/tag.h"
#include "Game/Control/entryexits.h"
#include "Game/Collision/ColStore.h"
#include "Game/Control/stuntjump.h"
#include "Game/FrontEnd/loadingscreen.h"
#endif
