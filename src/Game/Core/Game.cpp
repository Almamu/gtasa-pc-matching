#include <string.h>
#include "Game.h"
#include "Camera.h"
#include "Clock.h"
#include "FileMgr.h"
#include "Fire.h"
#include "LoadMonitor.h"
#include "Pad.h"
#include "PtrList.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "World.h"
#include "localisation.h"
#include "player.h"
#include "../Audio/AudioEngine.h"
#include "../Animation/CutsceneMgr.h"
#include "../Collision/ColModel.h"
#include "../FrontEnd/Frontend.h"
#include "../ModelInfo/AtomicModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/PlayerPed.h"
#include "../Vehicles/Vehicle.h"
#include "../Renderer/color.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/setup.h"
#include "../Text/text.h"

// What Game.cpp only calls, for classes whose own headers don't have these yet
class CAudioZones { public: static void Update(bool bForceUpdate, CVector TestCoors); };
class CBirds { public: static void Shutdown(); static void Update(); };
class CBridge { public: static void Update(); };
class CCarCtrl
{
public:
    static void ReInit();
    static void GenerateRandomCars();
    static void PruneVehiclesOfInterest();
    static void RemoveCarsIfThePoolGetsFull();
    static void RemoveDistantCars();
};
class CCarFXRenderer { public: static void Shutdown(); };
class CCheat { public: static void DoCheats(); };
class CClouds { public: static void Shutdown(); static void Update(); };
class CColAccel { public: static void startCache(); static void endCache(); };
class CCollision { public: static void Shutdown(); static void Update(); static void SortOutCollisionAfterLoad(); };
class CConversations { public: static void Clear(); static void Update(); };
class CCoronas { public: static void DoSunAndMoon(); static void Shutdown(); static void Update(); };
class CCover
{
public:
    static CPtrListDoubleLink m_ListOfProcessedBuildings;
    static void Init();
    static void Update();
    static void CleanUpForShutdown() { m_ListOfProcessedBuildings.Flush(); }
};
class CCranes { public: static void InitCranes(); static void UpdateCranes(); };
class CCreepingFire { public: static void Update(); };
class CCullZones { public: static void Update(); };
class CCustomBuildingRenderer { public: static void Shutdown(); static void Update(); };
class CCustomCarPlateMgr { public: static void Shutdown(); };
class CCustomRoadsignMgr { public: static void Shutdown(); };
class CDarkel { public: static void Init(); static void Update(); };
class CDecisionMakerTypesFileLoader { public: static void ReStart(); };
class CDraw
{
public:
    static float ms_fLODDistance;
    static void SetFOV(float fFOV);
    static void SetLODDistance(float LODDistance) { ms_fLODDistance = LODDistance; }
};
class CEntryExitManager { public: static void Shutdown(); static void ShutdownForRestart(); static void Update(); };
class CEventScanner { public: static uint32 m_sDeadPedWalkingTimer; };
class CFileLoader { public: static void LoadLevel(const char *pDatFile); };
class CFont { public: static void InitPerFrame(); static void Shutdown(); };
class CGameLogic
{
public:
    static void InitAtStartOfGame();
    static void ClearSkip(bool bAfterMission);
    static void Update();
};
class CGangWars { public: static void InitAtStartOfGame(); static void Update(); };
class CGangs { public: static void Initialise(); };
class CGarages { public: static void Init_AfterRestart(); static void Shutdown(); static void Update(); };
class CGenericGameStorage
{
public:
    static void InitRadioStationPositionList();
    static bool RestoreForStartLoad();
    static bool GenericLoad(bool &bWrongVersion);
};
class CGlass { public: static void Init(); static void Update(); };
class CGrassRenderer { public: static void Shutdown(); };
class CHeli { public: static void InitHelis(); static void UpdateHelis(); };
class CHud { public: static void ReInitialise(); static void Shutdown(); };
class CInformFriendsEventQueue { public: static void Flush(); };
class CInformGroupEventQueue { public: static void Flush(); };
class CInterestingEvents
{
public:
    uint8 _pad000[0x12c];  // 0x000: not declared yet
    uint8 m_bIsActive : 1;  // 0x12c
    void ScanForNearbyEntities();
    bool IsActive() { return m_bIsActive; }
};
class CLoadingScreen { public: static void Shutdown(bool bFadeOut); };
class CMBlur { public: static RwBool MotionBlurClose(); };
class CMenuSystem { public: static void Initialise(); };
class CMessages { public: static void Init(); };
class CMovingThings { public: static void Init(); static void Shutdown(); static void Update(); };
// std::vector as this build lays it out, with an empty allocator at 0
template <class T>
class SArray
{
    char _alloc;
    T *m_pFirst;
    T *m_pLast;
    T *m_pEnd;

public:
    void Clear()
    {
        if (m_pFirst)
            operator delete(m_pFirst);
        m_pFirst = NULL;
        m_pLast = NULL;
        m_pEnd = NULL;
    }
};
class CTask;
class CPedAttractor
{
public:
    static SArray<const CTask *> ms_tasks;
    static void Shutdown() { ms_tasks.Clear(); }
};
class CPedGroups { public: static void CleanUpForShutDown(); };
class CPedStats { public: static void Shutdown(); };
class CPedToPlayerConversations { public: static void Clear(); static void Update(); };
class CPedType { public: static void Shutdown(); };
class CPickups { public: static void Update(); };
class CPlane { public: static void InitPlaneGenerationAndRemoval(); };
class CPlantMgr { public: static void Shutdown(); static void Update(const CVector &CamPos); };
class CPlayerSkin { public: static void Shutdown(); };
class CPools { public: static void ShutDown(); };
class CPopCycle { public: static void Initialise(); static void Update(); };
class CPopulation { public: static void Initialise(); static void Update(bool bGeneratePeds); };
class CPostEffects { public: static void Close(); static void ScriptResetForEffects(); static void Update(); };
class CRadar { public: static void Initialise(); static void RemoveRadarSections(); static void Shutdown(); };
class CRealTimeShadowManager { public: void Exit(); void Init(); };
class CRenderer { public: static void Shutdown(); };
class CReplay
{
public:
    static uint8 Mode;
    static void EmptyReplayBuffer();
    static void FinishPlayback();
    static void Update();
};
class CRestart { public: static void Initialise(); };
class CRoadBlocks { public: static void GenerateRoadBlocks(); static void Init(); };
class CRopes { public: static void Init(); static void Shutdown(); static void Update(); };
class CSetPieces { public: static void Init(); static void Update(); };
class CShadows { public: static void Shutdown(); static void UpdatePermanentShadows(); };
class CShopping { public: static void ShutdownForRestart(); };
class CSkidmarks { public: static void Clear(); static void Shutdown(); static void Update(); };
class CSpecialFX { public: static void Init(); static void Shutdown(); static void Update(); };
class CSprite2d { public: static void InitPerFrame(); static void SetRecipNearClip(); };
class CStats { public: static void Init(); };
class CStreaming
{
public:
    static void DisableCopBikes(bool bDisable);
    static void ReInit();
    static void RemoveBigBuildings();
    static void RemoveInappropriatePedModels();
    static void Shutdown();
    static void Update();
};
class CStuntJumpManager { public: static void Shutdown(); static void ShutdownForRestart(); static void Update(); };
class CTagManager { public: static void ShutdownForRestart(); };
class CTaskSimpleFight
{
public:
    static CColModel m_sStrikeColModel;
    static CCollisionData m_sStrikeColData;
    static void Shutdown()
    {
        m_sStrikeColData.m_pSphereArray = NULL;
        m_sStrikeColModel.m_pColData = NULL;
    }
};
class CTaskSequences { public: static void CleanUpForShutdown(); };
class CTaskSimpleClimb { public: static void Shutdown(); };
class CTempColModels { public: static void Shutdown(); };
class CTheCarGenerators { public: static void Init(); static void Process(); };
class CTheScripts
{
public:
    static void Init();
    static void Process();
    static void RemoveScriptTextureDictionary();
    static void StartTestScript();
    static void UndoBuildingSwaps();
    static void UndoEntityInvisibilitySettings();
};
class CTheZones
{
public:
    static bool8 ZonesVisited[10][10];
    static void ResetZonesRevealed();
    static void Update();
};
class CTrain { public: static void InitTrains(); static void Shutdown(); static void UpdateTrains(); };
class CTxdStore
{
public:
    static int32 FindTxdSlot(const char *pName);
    static void GameShutdown();
    static void RemoveTxdSlot(int32 nSlot);
    static void Shutdown();
};
class CUserDisplay { public: static void Init(); static void Process(); };
class CVehicleModelInfo
{
public:
    static void DeleteVehicleColourTextures();
    static void ShutdownEnvironmentMaps();
    static void ShutdownLightTexture();
};
class CVehicleRecording { public: static void Init(); static void ShutDown(); };
class CVisibilityPlugins { public: static void Shutdown(); };
class CWanted { public: static void InitialiseStaticVariables(); static void UpdateEachFrame(); };
class CWaterCannons { public: static void Init(); static void Update(); };
class CWaterLevel { public: static void PreRenderWater(); static void Shutdown(); };
class CWeaponEffects { public: static void Init(); static void Shutdown(); };
class CWeather { public: static void Init(); static void Update(); };
class CWindModifiers
{
public:
    static int32 Number;
    static void Update() { Number = 0; }
};

template <class T>
class CLink
{
public:
    T item;
};

class BoneNodeManager_c { public: void Exit(); void Reset(); };
class BreakManager_c { public: void Exit(); void ResetAll(); void Update(float fTimeStep); };
class Fx_c { public: void Exit(); void Reset(); void Update(RwCamera *pCamera, float fTimeStep); };
class InteriorManager_c { public: void Exit(); bool8 Init(); bool Update(); };
class IKChainManager_c { public: void Exit(); void Reset(); };
class ProcObjectMan_c { public: void Exit(); void Init(); void Update(); };
class WaterCreatureManager_c { public: void Exit(); void Init(); void Update(float fTimeStep); };

extern BoneNodeManager_c g_boneNodeMan;
extern BreakManager_c g_breakMan;
extern Fx_c g_fx;
extern CInterestingEvents g_InterestingEvents;
extern InteriorManager_c g_interiorMan;
extern IKChainManager_c g_ikChainMan;
extern ProcObjectMan_c g_procObjMan;
extern CRealTimeShadowManager g_realTimeShadowMan;
extern WaterCreatureManager_c g_waterCreatureMan;
extern bool gbLARiots;
extern bool gbLARiots_NoPoliceCars;

bool CdStreamInit(int32 numChannels);
void CdStreamShutdown();
void CdStreamRemoveImages();
void DestroyDebugFont();
RpWorld *LightsDestroy(RpWorld *pWorld);
void CameraDestroy(RwCamera *pCamera);
void LoadingScreen(const char *pMsg1, const char *pMsg2, const char *pMsg3);
void InitUnknownRenderingSubsystem();
void MessageLoop();
bool replayNotInProgress();
void dummy_730AC0(int32);
void sub_7305e0(int32);
void sub_730740(int32);
void sub_730900();
void sub_730a00();
void sub_711390();
void CStencilShadows__Process(const CVector &);
bool sub_710b50(const CVector &);

extern "C" int32 gameTxdSlot;
int32 gameTxdSlot;

int32 CGame::currArea;
eLevelName CGame::currLevel;
uint8 CGame::bMissionPackGame;
RwMatrix *CGame::m_pWorkingMatrix1;
RwMatrix *CGame::m_pWorkingMatrix2;

static int32 gNumMemMoved;

bool CGame::InitialiseOnceBeforeRW()
{
    CMemoryMgr::Init();
    CLocalisation::Initialise();
    CFileMgr::Initialise();
    CdStreamInit(5);
    CPad::Initialise();
    return true;
}

void CGame::ShutdownRenderWare()
{
    int32 i;

    RwMatrixDestroy(m_pWorkingMatrix1);
    RwMatrixDestroy(m_pWorkingMatrix2);

    CLoadingScreen::Shutdown(false);
    CHud::Shutdown();
    CFont::Shutdown();

    for (i = 0; i < 2; i++)
        CWorld::Players[i].DeletePlayerSkin();

    CPlayerSkin::Shutdown();
    DestroyDebugFont();
    LightsDestroy(Scene.world);

    CVisibilityPlugins::Shutdown();

    RpWorldRemoveCamera(Scene.world, Scene.camera);

    RpWorldDestroy(Scene.world);
    CameraDestroy(Scene.camera);
    Scene.world = NULL;
    Scene.camera = NULL;

    sub_730900();

    CPostEffects::Close();
}

void CGame::FinalShutdown()
{
    ThePaths.Shutdown();
    CTempColModels::Shutdown();
    CTxdStore::Shutdown();
    CPedStats::Shutdown();
    TheText.Unload(false);
    CdStreamShutdown();
}

void CGame::InitAfterLostFocus()
{
    if (!FrontEndMenuManager.m_MainMenu && !FrontEndMenuManager.m_field5c)
        FrontEndMenuManager.m_field33 = true;
}

bool CGame::Initialise(const char *pDatFile)
{
    Init1(pDatFile);

    CColAccel::startCache();

    CFileLoader::LoadLevel("DATA\\DEFAULT.DAT");
    CFileLoader::LoadLevel(pDatFile);

    CColAccel::endCache();

    Init2(pDatFile);

    InitUnknownRenderingSubsystem();

    LoadingScreen("Loading the Game", "Start script", NULL);

    CTheScripts::StartTestScript();
    CTheScripts::Process();

    TheCamera.Process();

    Init3(pDatFile);

    return true;
}

void CGame::ReInitGameObjectVariables()
{
    TheCamera.Init();

    CGameLogic::InitAtStartOfGame();
    CGangWars::InitAtStartOfGame();

    CWanted::InitialiseStaticVariables();

    TheCamera.Init();
    TheCamera.SetRwCamera(Scene.camera);

    CSkidmarks::Clear();
    CWeather::Init();
    CCover::Init();
    CUserDisplay::Init();
    CMessages::Init();

    CRestart::Initialise();
    CPostEffects::ScriptResetForEffects();

    CWorld::bDoingCarCollisions = false;

    CHud::ReInitialise();

    CRadar::Initialise();

    CCarCtrl::ReInit();
    ThePaths.ReInit();

    CTimeCycle::Initialise(false);

    CPopCycle::Initialise();

    CDraw::SetFOV(120.0f);

    CDraw::SetLODDistance(500.0f);
    currArea = 0;

    CPed::Initialise();

    CWeapon::InitialiseWeapons();

    CPopulation::Initialise();

    for (Int16 C = 0; C < 2; C++)
        CWorld::Players[C].Clear();

    CWorld::PlayerInFocus = 0;

    CGlass::Init();
    gbLARiots = gbLARiots_NoPoliceCars = false;

    CTheScripts::Init();

    CMenuSystem::Initialise();

    CGangs::Initialise();

    CTimer::Initialise();

    CClock::Initialise(1000);
    CTheCarGenerators::Init();

    CHeli::InitHelis();
    CMovingThings::Init();
    CDarkel::Init();

    CStats::Init();

    CGarages::Init_AfterRestart();
    CRoadBlocks::Init();
    CStreaming::DisableCopBikes(false);

    CSpecialFX::Init();
    CRopes::Init();
    CWaterCannons::Init();

    CDecisionMakerTypesFileLoader::ReStart();
    CVehicleRecording::Init();
    gFireManager.Init();
    g_interiorMan.Init();
    g_procObjMan.Init();
    g_waterCreatureMan.Init();
    g_realTimeShadowMan.Init();
    CStreaming::RemoveInappropriatePedModels();

    AudioEngine.ResetStatistics();

    if (!FrontEndMenuManager.WantsToLoad)
    {
        CCranes::InitCranes();

        CTheScripts::StartTestScript();
        CTheScripts::Process();

        TheCamera.Process();
        CTrain::InitTrains();
    }

    CPad::GetPad(0)->Clear(true, true);
    CPad::GetPad(1)->Clear(true, true);
}

void CGame::Process()
{
    uint32 millisecondTimer;

    CPad::UpdatePads();

    g_LoadMonitor.BeginFrame();

    millisecondTimer = CTimer::GetCurrentTimeInMilleseconds();
    CStreaming::Update();
    millisecondTimer = CTimer::GetCurrentTimeInMilleseconds() - millisecondTimer;

    CCutsceneMgr::Update();

    if (!CCutsceneMgr::IsCutsceneProcessing() && !CTimer::m_CodePause)
        FrontEndMenuManager.Process();

    CTheZones::Update();
    CCover::Update();
    CAudioZones::Update(false, TheCamera.GetPosition());

    CWindModifiers::Update();

    if (!CTimer::m_UserPause && !CTimer::m_CodePause)
    {
        CSprite2d::SetRecipNearClip();
        CSprite2d::InitPerFrame();
        CFont::InitPerFrame();

        CCheat::DoCheats();

        CClock::Update();

        CWeather::Update();

        CTheScripts::Process();

        CCollision::Update();

        ThePaths.UpdateStreaming(false);

        CTrain::UpdateTrains();

        CHeli::UpdateHelis();
        CDarkel::Update();

        CSkidmarks::Update();

        CGlass::Update();
        CWanted::UpdateEachFrame();
        CCreepingFire::Update();

        CSetPieces::Update();

        gFireManager.Update();

        if (millisecondTimer < 4)
        {
            millisecondTimer = CTimer::GetCurrentTimeInMilleseconds();
            CPopulation::Update(true);
            millisecondTimer = CTimer::GetCurrentTimeInMilleseconds() - millisecondTimer;
        }
        else
        {
            CPopulation::Update(false);
        }

        CWeapon::UpdateWeapons();

        if (!CCutsceneMgr::IsCutsceneRunning())
            CTheCarGenerators::Process();

        if (CReplay::Mode != 1)
            CCranes::UpdateCranes();

        CClouds::Update();

        CMovingThings::Update();
        CWaterCannons::Update();

        CUserDisplay::Process();

        CReplay::Update();

        CWorld::Process();

        g_LoadMonitor.EndFrame();

        if (!CTimer::bSkipProcessThisFrame)
        {
            CPickups::Update();
            CCarCtrl::PruneVehiclesOfInterest();

            CGarages::Update();
            CEntryExitManager::Update();
            CStuntJumpManager::Update();
            CBirds::Update();

            CSpecialFX::Update();
            CRopes::Update();
        }

        CPostEffects::Update();

        CTimeCycle::Update();
        CPopCycle::Update();

        if (g_InterestingEvents.IsActive())
            g_InterestingEvents.ScanForNearbyEntities();

        if (replayNotInProgress())
            TheCamera.Process();
        else
            TheCamera.ProcessFade();

        CCullZones::Update();

        if (CReplay::Mode != 1)
        {
            CGameLogic::Update();
            CGangWars::Update();
        }

        CConversations::Update();
        CPedToPlayerConversations::Update();

        CBridge::Update();

        CCoronas::DoSunAndMoon();
        CCoronas::Update();

        CShadows::UpdatePermanentShadows();

        CPlantMgr::Update(TheCamera.GetPosition());

        CCustomBuildingRenderer::Update();

        CVector vecShadowDir(CTimeCycle::m_fShadowFrontX[CTimeCycle::m_CurrentStoredValue] * 2.0f,
                             CTimeCycle::m_fShadowFrontY[CTimeCycle::m_CurrentStoredValue] * 2.0f, -1.5f);
        sub_710b50(vecShadowDir);

        CStencilShadows__Process(TheCamera.GetPosition());

        if (CReplay::Mode != 1)
        {
            if (millisecondTimer < 4)
                CCarCtrl::GenerateRandomCars();

            CRoadBlocks::GenerateRoadBlocks();
            CCarCtrl::RemoveDistantCars();
            CCarCtrl::RemoveCarsIfThePoolGetsFull();
        }

        g_fx.Update(TheCamera.m_pRwCamera, CTimer::GetTimeStepInSeconds());

        g_breakMan.Update(CTimer::ms_fTimeStep);

        g_interiorMan.Update();

        g_procObjMan.Update();

        g_waterCreatureMan.Update(CTimer::GetTimeStepInSeconds());
    }

    CWaterLevel::PreRenderWater();
}

bool MoveMem(void **ppMem)
{
    void *pNewMem;

    if (*ppMem)
    {
        gNumMemMoved++;
        pNewMem = CMemoryMgr::MoveMemory(*ppMem);
        if (pNewMem != *ppMem)
        {
            *ppMem = pNewMem;
            return true;
        }
    }
    return false;
}

bool MoveColModelMemory(CColModel &colModel, bool bQuit)
{
    CCollisionData *pColData = colModel.GetCollisionData();

    if (pColData == NULL)
        return false;

    if (colModel.m_useSingleAlloc)
    {
        CCollisionData *pNewColData = (CCollisionData *)CMemoryMgr::MoveMemory(pColData);
        if (pNewColData != pColData)
        {
            int32 offset = (uint8 *)pNewColData - (uint8 *)pColData;
            colModel.m_pColData = pNewColData;

            if (pNewColData->m_pSphereArray)
                pNewColData->m_pSphereArray = (CColSphere *)((uint8 *)pNewColData->m_pSphereArray + offset);
            if (pNewColData->m_pBoxArray)
                pNewColData->m_pBoxArray = (CColBox *)((uint8 *)pNewColData->m_pBoxArray + offset);
            if (pNewColData->m_pLineArray)
                pNewColData->m_pLineArray = (CColLine *)((uint8 *)pNewColData->m_pLineArray + offset);
            if (pNewColData->m_pTriCompressedVectorArray)
                pNewColData->m_pTriCompressedVectorArray =
                    (CollisionVector *)((uint8 *)pNewColData->m_pTriCompressedVectorArray + offset);
            if (pNewColData->m_pTriangleArray)
                pNewColData->m_pTriangleArray = (CColTriangle *)((uint8 *)pNewColData->m_pTriangleArray + offset);

            if (pNewColData->m_pTrianglePlaneArray)
            {
                CLink<CCollisionData *> *pLink = pNewColData->GetLinkPtr();
                pLink->item = pNewColData;
            }
            pColData = pNewColData;
            if (bQuit)
                return true;
        }
    }
    else
    {
        if (MoveMem((void **)&pColData->m_pSphereArray) && bQuit)
            return true;
        if (MoveMem((void **)&pColData->m_pLineArray) && bQuit)
            return true;
        if (MoveMem((void **)&pColData->m_pBoxArray) && bQuit)
            return true;
        if (MoveMem((void **)&pColData->m_pTriCompressedVectorArray) && bQuit)
            return true;
        if (MoveMem((void **)&pColData->m_pTriangleArray) && bQuit)
            return true;
    }

    if (MoveMem((void **)&pColData->m_pTrianglePlaneArray) && bQuit)
        return true;

    return false;
}

RpGeometry *MoveGeometryMemory(RpGeometry *pGeom)
{
    RpGeometry *pNewGeom = (RpGeometry *)CMemoryMgr::MoveMemory(pGeom);
    int32 offset;

    if (pNewGeom != pGeom)
    {
        offset = (int32)pNewGeom - (int32)pGeom;

        if (pNewGeom->triangles)
            pNewGeom->triangles = (RpTriangle *)((int32)pNewGeom->triangles + offset);
        if (pNewGeom->preLitLum)
            pNewGeom->preLitLum = (RwRGBA *)((int32)pNewGeom->preLitLum + offset);
        if (pNewGeom->texCoords[0])
            pNewGeom->texCoords[0] = (RwTexCoords *)((int32)pNewGeom->texCoords[0] + offset);
        if (pNewGeom->texCoords[1])
            pNewGeom->texCoords[1] = (RwTexCoords *)((int32)pNewGeom->texCoords[1] + offset);
        pNewGeom->morphTarget->parentGeom = pNewGeom;
        return pNewGeom;
    }
    return NULL;
}

bool TidyUpModelInfo2(CEntity *pEntity, bool bQuit)
{
    CAtomicModelInfo *pModelInfo = CModelInfo::GetModelInfo(pEntity->GetModelIndex())->AsAtomicModelInfoPtr();
    if (pModelInfo == NULL)
        return false;

    RpAtomic *pAtomic;
    RpAtomic *pLodAtomic = (RpAtomic *)pEntity->GetRwObject();
    if (pModelInfo->GetNumRefs() > 1)
        return false;

    pAtomic = pModelInfo->GetAtomic();
    RpGeometry *pGeom = MoveGeometryMemory(pAtomic->geometry);
    if (pGeom)
    {
        if (pLodAtomic->geometry == pAtomic->geometry)
            pLodAtomic->geometry = pGeom;
        pAtomic->geometry = pGeom;
        if (bQuit)
            return true;
    }
    return false;
}

bool CGame::CanSeeOutSideFromCurrArea()
{
    return currArea == 0;
}

bool CGame::CanSeeWaterFromCurrArea()
{
    return currArea == 0 || currArea == 5;
}

void CGame::TidyUpMemory(bool bMoveTextures, bool bWait)
{
    if (FindPlayerPed(0) && bWait)
    {
        sub_7305e0(100);
        sub_730740(200);
    }
}

void CGame::ShutDownForRestart()
{
    dummy_730AC0(0);

    CVehicleRecording::ShutDown();

    CReplay::FinishPlayback();
    CReplay::EmptyReplayBuffer();

    CMovingThings::Shutdown();

    for (Int16 C = 0; C < 2; C++)
        CWorld::Players[C].Clear();

    memset(CTheZones::ZonesVisited, 0, sizeof(CTheZones::ZonesVisited));

    CTheScripts::UndoBuildingSwaps();
    CTheScripts::UndoEntityInvisibilitySettings();

    g_interiorMan.Exit();

    g_procObjMan.Exit();

    g_waterCreatureMan.Exit();

    CRopes::Shutdown();
    CWorld::ClearForRestart();

    CGameLogic::ClearSkip(false);
    CTimer::Shutdown();

    CStreaming::ReInit();

    CRadar::RemoveRadarSections();

    FrontEndMenuManager.UnloadTextures();

    CSetPieces::Init();

    CConversations::Clear();
    CPedToPlayerConversations::Clear();

    CPedType::Shutdown();
    CSpecialFX::Shutdown();

    gFireManager.Shutdown();

    g_fx.Reset();
    g_breakMan.ResetAll();

    g_boneNodeMan.Reset();
    g_ikChainMan.Reset();

    g_realTimeShadowMan.Exit();

    CTheZones::ResetZonesRevealed();
    CEntryExitManager::ShutdownForRestart();
    CShopping::ShutdownForRestart();
    CTagManager::ShutdownForRestart();
    CStuntJumpManager::ShutdownForRestart();

    TidyUpMemory(false, false);

    CVehicle::ms_forceVehicleLightsOff = false;
}

void CGame::InitialiseWhenRestarting()
{
    CRGBA ScreenColor(255, 255, 255, 255);
    bool bWrongVersion;

    CTimer::Initialise();

    CEventScanner::m_sDeadPedWalkingTimer = 0;

    if (FrontEndMenuManager.WantsToLoad)
    {
        FrontEndMenuManager.MessageScreen("FELD_WR", true, false);

        if (FrontEndMenuManager.WantsToLoad)
        {
            CGenericGameStorage::RestoreForStartLoad();

            CStreaming::RemoveBigBuildings();
        }
    }

    ReInitGameObjectVariables();

    CTimeCycle::InitForRestart();

    CWeaponEffects::Init();

    CPlane::InitPlaneGenerationAndRemoval();

    if (FrontEndMenuManager.WantsToLoad)
    {
        FrontEndMenuManager.WantsToLoad = false;
        CGenericGameStorage::InitRadioStationPositionList();

        if (CGenericGameStorage::GenericLoad(bWrongVersion))
        {
            CTrain::InitTrains();
        }
        else
        {
            const int WaitLoopNumIterations = 50;
            for (int i = 0; i < WaitLoopNumIterations; i++)
            {
                MessageLoop();
                if (bWrongVersion)
                    FrontEndMenuManager.MessageScreen("FES_LOC", true, false);
                else
                    FrontEndMenuManager.MessageScreen("FED_LFL", true, false);
            }

            TheCamera.SetFadeColour(0, 0, 0);

            ShutDownForRestart();
            CTimer::Stop();
            CTimer::Initialise();
            FrontEndMenuManager.WantsToLoad = false;

            ReInitGameObjectVariables();
            currLevel = LEVEL_GENERIC;
            bMissionPackGame = 0;
            CCollision::SortOutCollisionAfterLoad();
        }
    }

    CTimer::Update();

    AudioEngine.ResetSoundEffects();
    AudioEngine.Restart();

    AudioEngine.SetMusicMasterVolume(FrontEndMenuManager.m_PrefsMusicVolume);
    AudioEngine.SetEffectsMasterVolume(FrontEndMenuManager.m_PrefsSfxVolume);
    AudioEngine.SetBassEnhanceOnOff(FrontEndMenuManager.m_PrefsUseBass);
    AudioEngine.SetRadioAutoRetuneOnOff(FrontEndMenuManager.m_PrefsAutoRetune);
    AudioEngine.InitialiseRadioStationID(FrontEndMenuManager.m_PrefsRadioStation);

    dummy_730AC0(1);
}

void CGame::DrasticTidyUpMemory(bool bWait)
{
    sub_7305e0(100);
    sub_730740(200);
}

bool CGame::Shutdown()
{
    g_breakMan.Exit();
    g_interiorMan.Exit();
    g_procObjMan.Exit();
    g_waterCreatureMan.Exit();

    dummy_730AC0(0);
    sub_711390();

    CPlantMgr::Shutdown();
    CGrassRenderer::Shutdown();

    CRopes::Shutdown();
    CVehicleRecording::ShutDown();

    CReplay::FinishPlayback();
    CReplay::EmptyReplayBuffer();

    CTrain::Shutdown();

    CBirds::Shutdown();

    CSpecialFX::Shutdown();
    CGarages::Shutdown();

    CStuntJumpManager::Shutdown();
    CMovingThings::Shutdown();

    CWeapon::ShutdownWeapons();
    CPedType::Shutdown();

    for (Int32 C = 0; C < 2; C++)
    {
        if (CWorld::Players[C].pPed)
        {
            CWorld::Remove(CWorld::Players[C].pPed);
            delete CWorld::Players[C].pPed;
            CWorld::Players[C].pPed = NULL;
        }
        CWorld::Players[C].Clear();
    }

    CRenderer::Shutdown();
    CWorld::ShutDown();

    CEntryExitManager::Shutdown();

    g_fx.Exit();

    g_boneNodeMan.Exit();
    g_ikChainMan.Exit();

    g_realTimeShadowMan.Exit();

    CModelInfo::ShutDown();
    CAnimManager::Shutdown();
    CCutsceneMgr::Shutdown();
    CVehicleModelInfo::DeleteVehicleColourTextures();
    CVehicleModelInfo::ShutdownEnvironmentMaps();
    CRadar::Shutdown();
    CStreaming::Shutdown();
    CTxdStore::GameShutdown();

    CCollision::Shutdown();

    CWaterLevel::Shutdown();

    CClouds::Shutdown();
    CShadows::Shutdown();
    CCoronas::Shutdown();
    CSkidmarks::Shutdown();
    CWeaponEffects::Shutdown();
    CTimeCycle::Shutdown();
    CCover::CleanUpForShutdown();

    CPedGroups::CleanUpForShutDown();
    CTaskSequences::CleanUpForShutdown();

    CInformGroupEventQueue::Flush();
    CInformFriendsEventQueue::Flush();

    CPools::ShutDown();

    CCarFXRenderer::Shutdown();

    CCustomBuildingRenderer::Shutdown();

    CVehicleModelInfo::ShutdownLightTexture();

    CVehicle::Shutdown();

    CCarFXRenderer::Shutdown();

    CCustomCarPlateMgr::Shutdown();
    CCustomRoadsignMgr::Shutdown();

    CHud::ReInitialise();

    CTxdStore::RemoveTxdSlot(gameTxdSlot);

    CTxdStore::RemoveTxdSlot(CTxdStore::FindTxdSlot("particle"));

    CTaskSimpleFight::Shutdown();
    CTaskSimpleClimb::Shutdown();
    CPedAttractor::Shutdown();
    CTheScripts::RemoveScriptTextureDictionary();

    CMBlur::MotionBlurClose();
    CdStreamRemoveImages();
    sub_730a00();

    return true;
}
