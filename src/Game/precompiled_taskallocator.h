// A precompiled header of taskallocator.cpp's own (FAKEMATCH #4426): precompiled.h's headers, then some of the headers
// the unit reads that don't reach Camera.h or handlingMgr.h (rule E1), Pad.h and TaskGoTo.h, then taskallocator.h and
// Pools.h, then TaskCar.h and formation.h. build.py makes it with /Yc of PCH_UNIT, as it does the empty one, and
// compiles build.TASKALLOCATOR_PCH_UNITS with /FI and /Yu of it. A precompiled inline's copy comes out where the unit's
// own IL passes the inline's offset in the .pch (docs/symptoms/2026-11-25-1428-*): the original's taskallocator.obj
// starts with CPedGroupIntelligence::GetPedGroup (69bb30, PedGroup.h, which reaches Camera.h, so the unit parses it),
// then ~CTaskAllocator, ProcessGroup, CTaskAllocator() and CPools::GetTaskAllocatorPool (69bb40-69bb70). Here those four
// are .pch records past GetPedGroup's unit offset (P 149479 against U 147021) and short of the first own function's,
// with PedGroup.h read at Android's place. The headers ahead of taskallocator.h both lower the unit's offsets and raise
// the records'; TaskCar.h and formation.h go after it, where they don't hold the unit's AllocateTasks bodies (ahead of
// it they do). The order is a search's (one-unit compiles), not a known original list. Same bytes and .bss. Its name is
// ours (the original's is unknown).
#ifdef __cplusplus
#include "Game/Core/Timer.h"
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
#include "Game/Control/entryexits.h"
#include "Game/Renderer/Streaming.h"
#include "Game/Control/shopping.h"
#include "Game/Collision/ColStore.h"
#include "Game/Control/stuntjump.h"
#include "Game/FrontEnd/loadingscreen.h"
#include "Game/Audio/AEPedSpeechAudioEntity.h"
#include "Game/Audio/AEPedWeaponAudioEntity.h"
#include "Game/Core/Placeable.h"
#include "Game/Collision/ColModel.h"
#include "Game/Peds/PedType.h"
#include "Game/Peds/PedIK.h"
#include "Game/Audio/AEPedAudioEntity.h"
#include "Game/Core/Pad.h"
#include "Game/Task/TaskGoTo.h"
#include "Game/Task/TaskAllocator/taskallocator.h"
#include "Game/Core/Pools.h"
#include "Game/Task/TaskCar.h"
#include "Game/Task/TaskAllocator/formation.h"
#endif
