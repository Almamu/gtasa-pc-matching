// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

// CStreamingInfo's flags
enum
{
    STRFLAG_ONHARDDRIVE = 0x1,
    STRFLAG_DONTDELETE = 0x2,
    STRFLAG_MISSION_REQUIRED = 0x4,
    STRFLAG_FORCE_LOAD = 0x8,
    STRFLAG_PRIORITY_LOAD = 0x10,
    STRFLAG_LOADSCENE = 0x20,
    STRFLAG_READFROMHD = 0x40,
    STRFLAG_CPU_TEXTURE = 0x80,
};

#define STREAMING_GAME_REQUIRED 0x2
#define STREAMING_MISSION_REQUIRED 0x4
#define STREAMING_KEEP_IN_MEMORY 0x8
#define STREAMING_PRIORITY_REQUEST 0x10

#define RESOURCE_ID_TXD 20000
#define RESOURCE_ID_COL 25000
#define RESOURCE_ID_IPL 25255
#define RESOURCE_ID_DAT 25511
#define RESOURCE_ID_IFP 25575
#define RESOURCE_ID_RRR 25755
#define RESOURCE_ID_SCM 26230
#define RESOURCE_ID_LISTS 26312
#define NUM_RESOURCE_IDS 26316

// CStreamingInfo::m_status
enum
{
    STREAMING_NOTLOADED,
    STREAMING_LOADED,
};

// 0x14 bytes: LoadEverythingBecauseCutsceneDeletedAllOfIt indexes ms_aInfoForModel with that stride, and reads m_flags at 6
class CVector;

class CEntity;
template <class T>
class CLink;

class CStreamingInfo
{
    int16 m_nextIndex;
    int16 m_prevIndex;
    int16 m_nextModelOnCd;
    uint8 m_flags;  // 0x06
    uint8 m_image;
    uint32 m_cdPosn;
    uint32 m_cdSize;
    uint8 m_status;
public:
    uint8 GetFlags() { return m_flags; }
    uint8 GetStatus() { return m_status; }
};

class CStreaming
{
public:
    static CLink<CEntity *> *AddEntity(CEntity *pEntity);
    static void RemoveEntity(CLink<CEntity *> *pLink);
    static void RenderEntity(CLink<CEntity *> *pLink);
    static void MakeSpaceFor(int32 size);
    static void SetMissionDoesntRequireSpecialChar(int32 index);
    static void ImGonnaUseStreamingMemory();
    static void IHaveUsedStreamingMemory();
    static Bool8 IsVeryBusy();
    static void RemoveModel(int32 index);
    static bool ms_disableStreaming;
    static bool IsStreamingDisabled() { return ms_disableStreaming; }
    static void RequestIpl(int32 index, int32 flags) { RequestModel(index + RESOURCE_ID_IPL, flags); }
    static void RemoveIpl(int32 index) { RemoveModel(index + RESOURCE_ID_IPL); }
    static uint32 GetIplFlags(int32 index) { return GetModelFlags(index + RESOURCE_ID_IPL); }
    static bool HasModelLoaded(int32 index) { return ms_aInfoForModel[index].GetStatus() == STREAMING_LOADED; }
    static void RequestCollisionModels(int32 index, int32 flags) { RequestModel(index + RESOURCE_ID_COL, flags); }
    static void RemoveCollisionModels(int32 index) { RemoveModel(index + RESOURCE_ID_COL); }
    static uint32 GetCollisionFlags(int32 index) { return GetModelFlags(index + RESOURCE_ID_COL); }
    static uint32 GetModelFlags(int32 index) { return ms_aInfoForModel[index].GetFlags(); }
    static void RequestModel(int32 index, int32 flags);
    static void LoadAllRequestedModels(bool bPriorityRequestsOnly);
    static void RequestTxd(int32 index, int32 flags) { RequestModel(index + RESOURCE_ID_TXD, flags); }
    static void RemoveTxd(int32 index) { RemoveModel(index + RESOURCE_ID_TXD); }
    static void RequestAnimations(int32 index, int32 flags) { RequestModel(index + RESOURCE_ID_IFP, flags); }
    static void StreamPedsForInterior(Int32 InteriorType);
    static Int32 FindMIPedSlotForInterior(Int32 Slot);
    static void LoadRequestedModels();
    static void RequestFile(int32 index, int32 posn, int32 size, int32 image, int32 flags);
    static void FlushChannels();
    static void *ms_pStreamingBuffer;
    static uint32 ms_streamingBufferSize;
    static void SetModelIsDeletable(int32 index);
    static void SetMissionDoesntRequireScript(int32 index) { SetMissionDoesntRequireModel(index + RESOURCE_ID_SCM); }
    static int32 AddImageToList(const char *pImageName, bool bRegisterFiles);
    static void RemoveAnimations(int32 index) { RemoveModel(index + RESOURCE_ID_IFP); }
    static void SetAnimationsAreDeletable(int32 index) { SetModelIsDeletable(index + RESOURCE_ID_IFP); }
    static void SetModelTxdIsDeletable(int32 index);
    static void SetMissionDoesntRequireModel(int32 index);
    static void LoadInitialPeds();
    static int32 GetDefaultCopCarModel(Bool bNoBikes);
    static int32 GetDefaultCabDriverModel();
    static void RequestVehicleUpgrade(int32 modelId, int32 flags);
    static void FlushRequestList();
    static void DeleteRwObjectsAfterDeath(const CVector &vecPosition);
    static void RemoveUnusedModelsInLoadedList();
    static void LoadSceneCollision(const CVector &vecPosition);
    static void LoadScene(const CVector &vecPosition);
    static void EnableStreaming() { ms_disableStreaming = false; }
    static void RequestSpecialModel(int32 index, const char *pName, int32 flags);
    static void StreamZoneModels(const CVector &posn);
    static void LoadInitialVehicles();
    static void SetLoadVehiclesInLoadScene(bool bLoad);
    static void ForceLayerToRead(int32 layer);
    static void RemoveCurrentZonesModels();
    static bool RemoveLoadedVehicle();
    static void LoadInitialWeapons();
    static void StreamPedsIntoRandomSlots(Int32 *pMI);
    static void RemoveDodgyPedsFromRandomSlots();
    static CStreamingInfo ms_aInfoForModel[NUM_RESOURCE_IDS];
    static Int32 ms_NextPedToLoadFromGroup[18];
    static Int32 ms_pedsLoaded[8];
    static void DeleteAllRwObjects();
    static void RemoveInappropriatePedModels();
    static bool Save();
    static bool Load();
    static Int32 ms_numModelsRequested;
    static void StartRenderEntities();
};
