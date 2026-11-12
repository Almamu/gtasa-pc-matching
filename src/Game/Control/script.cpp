#include "script.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/AudioEngine.h"
#include "carctrl.h"
#include "entryexits.h"
#include "gamelogic.h"
#include "gangwars.h"
#include "garages.h"
#include "pathfind.h"
#include "pickups.h"
#include "record.h"
#include "replay.h"
#include "restart.h"
#include "roadblocks.h"
#include "../Buildings/IplStore.h"
#include "../Collision/ColStore.h"
#include "../Core/Camera.h"
#include "../Core/Debug.h"
#include "../Core/Fire.h"
#include "../Core/FileMgr.h"
#include "../Core/Game.h"
#include "../Core/Clock.h"
#include "../Core/General.h"
#include "../Core/LoadMonitor.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/TimeCycle.h"
#include "../Core/Timer.h"
#include "../Core/user.h"
#include "../Core/World.h"
#include "../Core/zones.h"
#include "../FrontEnd/Frontend.h"
#include "../FrontEnd/hud.h"
#include "../FrontEnd/loadingscreen.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedTaskRecord.h"
#include "../Peds/PedType.h"
#include "../Peds/PlayerPed.h"
#include "../Effects/fxSystem.h"
#include "../Event/Events.h"
#include "../Peds/PedIntelligence.h"
#include "../Renderer/2DEffect.h"
#include "../Renderer/font.h"
#include "../Renderer/PostEffects.h"
#include "../Renderer/specialfx.h"
#include "../Renderer/sprite2d.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/weather.h"
#include "../Renderer/zonecull.h"
#include "../RwStuff/TxdStore.h"
#include "../Text/text.h"
#include "../skeleton/skeleton.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCarAccessories.h"
#include "../Task/TaskManager.h"
#include "../Task/TaskPlayer.h"
#include "../Text/messages.h"
#include "../Peds/CivilianPed.h"
#include "../Peds/EmergencyPed.h"
#include "../Peds/population.h"
#include "../Vehicles/handlingMgr.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/train.h"
#include "../Vehicles/Vehicle.h"
#include <stdio.h>
#include <string.h>

// Camera.cpp
extern "C" bool gAllowScriptedFixedCameraCollision;
extern float gCurDistForCam;
// hud.cpp
extern float textBoxWidth;

class CDecisionMakerTypesFileLoader
{
public:
    static void UnloadDecisionMaker(const int iDecisionMakerIndex);
};

// These belong in PedIntelligence.h (PedIntelligence.cpp has them in full)
class CDecision
{
    int m_tasks[6];  // 0x00
    uint8 m_probs[6][4];  // 0x18
    bool m_bools[6][2];  // 0x30
public:
    CDecision();
    void SetDefault();
};

class CDecisionMaker
{
public:
    enum
    {
        MAX_NUM_DECISIONS = 41
    };
private:
    CDecision m_decisions[MAX_NUM_DECISIONS];
public:
    CDecisionMaker() { SetDefault(); }
    // PC has one (004634c0, an empty function), as CDecisionMakerTypes's constructor hands it to the vector constructor
    ~CDecisionMaker() {}
    void SetDefault()
    {
        for (int i = 0; i < MAX_NUM_DECISIONS; i++)
        {
            m_decisions[i].SetDefault();
        }
    }
};

// Android declares it in PedIntelligence.h with GetDecisionMakerTypes inline; PC calls it out of line (004684f0)
class CDecisionMakerTypes
{
public:
    enum
    {
        MAX_NUM_DECISION_MAKER_TYPES = 20
    };
    enum
    {
        DEFAULT_DECISION_MAKER = -1,
    };
    int m_iNoOfDecisionMakers;  // 0x0000
    CDecisionMaker m_decisionMakers[MAX_NUM_DECISION_MAKER_TYPES];  // 0x0004
    static bool m_bIsActive[MAX_NUM_DECISION_MAKER_TYPES];
    static UInt16 ScriptReferenceIndex[MAX_NUM_DECISION_MAKER_TYPES];
    static uint8 m_types[MAX_NUM_DECISION_MAKER_TYPES];
private:
    int m_eventIndices[96];  // 0xc034
    CDecisionMaker m_defaultRandomPedDecisionMaker;  // 0xc1b4
    CDecisionMaker m_defaultMissionPedDecisionMaker;  // 0xcb50
    CDecisionMaker m_defaultPlayerPedDecisionMaker;  // 0xd4ec
    CDecisionMaker m_defaultRandomPedGroupDecisionMaker;  // 0xde88
    CDecisionMaker m_defaultMissionPedGroupDecisionMaker;  // 0xe824
    static CDecisionMakerTypes *m_pPedDecisionTypes;
public:
    static CDecisionMakerTypes *GetDecisionMakerTypes();
    ~CDecisionMakerTypes();
private:
    CDecisionMakerTypes()
        : m_iNoOfDecisionMakers(0)
    {
        // Android's sets ScriptReferenceIndex first; PC's stores come out in this order
        for (int i = 0; i < MAX_NUM_DECISION_MAKER_TYPES; i++)
        {
            m_bIsActive[i] = false;
            ScriptReferenceIndex[i] = 1;
            m_types[i] = 0;
        }
    }
};

inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetModelInfo(m_nModelIndex)->GetColModel().GetBoundRadius();
}

typedef Int8 (CRunningScript::*ScriptFunction)(Int32);

static ScriptFunction processCommandFuncs[] = {
    &CRunningScript::ProcessCommands0To99,      &CRunningScript::ProcessCommands100To199,
    &CRunningScript::ProcessCommands200To299,   &CRunningScript::ProcessCommands300To399,
    &CRunningScript::ProcessCommands400To499,   &CRunningScript::ProcessCommands500To599,
    &CRunningScript::ProcessCommands600To699,   &CRunningScript::ProcessCommands700To799,
    &CRunningScript::ProcessCommands800To899,   &CRunningScript::ProcessCommands900To999,
    &CRunningScript::ProcessCommands1000To1099, &CRunningScript::ProcessCommands1100To1199,
    &CRunningScript::ProcessCommands1200To1299, &CRunningScript::ProcessCommands1300To1399,
    &CRunningScript::ProcessCommands1400To1499, &CRunningScript::ProcessCommands1500To1599,
    &CRunningScript::ProcessCommands1600To1699, &CRunningScript::ProcessCommands1700To1799,
    &CRunningScript::ProcessCommands1800To1899, &CRunningScript::ProcessCommands1900To1999,
    &CRunningScript::ProcessCommands2000To2099, &CRunningScript::ProcessCommands2100To2199,
    &CRunningScript::ProcessCommands2200To2299, &CRunningScript::ProcessCommands2300To2399,
    &CRunningScript::ProcessCommands2400To2499, &CRunningScript::ProcessCommands2500To2599,
    &CRunningScript::ProcessCommands2600To2699,
};

CMissionCleanup CTheScripts::MissionCleanUp;
CScriptsForBrains CTheScripts::ScriptsForBrains;
intro_text_line CTheScripts::IntroTextLines[96];
intro_script_rectangle CTheScripts::IntroRectangles[128];
CSprite2d CTheScripts::ScriptSprites[128];

CMissionCleanup::CMissionCleanup()
{
    Init();
}

void CMissionCleanup::Init()
{
    UInt16 loop;

    Count = 0;

    for (loop = 0; loop < 75; loop++)
    {
        cleanup_entities[loop].Type = CLEANUP_UNUSED;
        cleanup_entities[loop].Id = 0;
    }
}

cleanup_entity_struct *CMissionCleanup::FindFree()
{
    UInt16 Index = 0;
    cleanup_entity_struct *Curr = cleanup_entities;

    while (Index < 75)
    {
        if (Curr->Type == CLEANUP_UNUSED)
        {
            return Curr;
        }
        Curr++;
        Index++;
    }

    return NULL;
}

// Equivalent: the protection moved this one (the cracked exe starts it with a jmp into .HOODLUM) and rewrote it: the 6-byte `lea
// ebx, [ebx]` padding before the loop is a 2-byte one, with junk after the `ret`, and each pool's flag test is `cmp byte
// ptr [edx + esi], al` with base and index swapped from cl's `[esi + edx]`. Everything else is the same, the
// out-of-line GetIsStatic calls included. The test of CLEANUP_UNUSED before the switch, where Android has a case, is
// what gives the original's `test al, al` ahead of the switch's `dec` chain.
void CMissionCleanup::CheckIfCollisionHasLoadedForMissionObjects()
{
    UInt16 loop;
    cleanup_entity_struct *Curr;
    CVehicle *pVehicle;
    CPed *pPed;
    CObject *pObject;

    Curr = cleanup_entities;
    for (loop = 0; loop < 75; loop++, Curr++)
    {
        if (Curr->Type != CLEANUP_UNUSED)
        switch (Curr->Type)
        {
        case CLEANUP_CAR:
            pVehicle = CPools::GetVehiclePool().GetAt(Curr->Id);
            if (pVehicle)
            {
                if (pVehicle->m_nFlags.bIsStaticWaitingForCollision)
                {
                    if (CColStore::HasCollisionLoaded(pVehicle->GetPosition(), pVehicle->GetAreaCode()) &&
                        CIplStore::HaveIplsLoaded(pVehicle->GetPosition(), pVehicle->GetAreaCode()))
                    {
                        pVehicle->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pVehicle->GetIsStatic())
                        {
                            pVehicle->AddToMovingList();
                        }
                        switch (pVehicle->GetBaseVehicleType())
                        {
                        case VEHICLE_TYPE_CAR:
                        case VEHICLE_TYPE_TRAILER:
                            ((CAutomobile *)pVehicle)->PlaceOnRoadProperly();
                            break;
                        case VEHICLE_TYPE_BIKE:
                            ((CBike *)pVehicle)->PlaceOnRoadProperly();
                            break;
                        }
                    }
                }
            }
            break;
        case CLEANUP_CHAR:
            pPed = CPools::GetPedPool().GetAt(Curr->Id);
            if (pPed)
            {
                if (pPed->m_nFlags.bIsStaticWaitingForCollision)
                {
                    if (CColStore::HasCollisionLoaded(pPed->GetPosition(), pPed->GetAreaCode()) &&
                        CIplStore::HaveIplsLoaded(pPed->GetPosition(), pPed->GetAreaCode()))
                    {
                        pPed->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pPed->GetIsStatic())
                        {
                            pPed->AddToMovingList();
                        }
                    }
                }
            }
            break;
        case CLEANUP_OBJECT:
            pObject = CPools::GetObjectPool().GetAt(Curr->Id);
            if (pObject)
            {
                if (pObject->m_nFlags.bIsStaticWaitingForCollision)
                {
                    if (CColStore::HasCollisionLoaded(pObject->GetPosition(), pObject->GetAreaCode()) &&
                        CIplStore::HaveIplsLoaded(pObject->GetPosition(), pObject->GetAreaCode()))
                    {
                        pObject->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pObject->GetIsStatic())
                        {
                            pObject->AddToMovingList();
                        }
                    }
                }
            }
            break;
        }
    }
}

void CMissionCleanup::AddEntityToList(Int32 Id, UInt8 Type)
{
    cleanup_entity_struct *Curr = FindFree();

    if (Curr)
    {
        Curr->Id = Id;
        Curr->Type = Type;
        Count++;
    }
}

// Equivalent: the protection moved this one (the cracked exe starts it with a jmp into .HOODLUM) and rewrote it: the object pool's
// flag test is `cmp byte ptr [esi + eax], cl` with base and index swapped from cl's `[eax + esi]`. Everything else is the
// same. The test of CLEANUP_UNUSED before the switch, where Android has a case, gives the original's `test al, al`, and
// with it the out-of-line GetIsStatic calls.
void CMissionCleanup::RemoveEntityFromList(Int32 Id, UInt8 Type)
{
    UInt16 loop;
    cleanup_entity_struct *Curr;
    CVehicle *pVehicle;
    CPed *pPed;
    CObject *pObject;

    Curr = cleanup_entities;
    for (loop = 0; loop < 75; loop++, Curr++)
    {
        if (Curr->Type == Type && Curr->Id == Id)
        {
            if (Curr->Type != CLEANUP_UNUSED)
            switch (Curr->Type)
            {
            case CLEANUP_CAR:
                pVehicle = CPools::GetVehiclePool().GetAt(Curr->Id);
                if (pVehicle)
                {
                    if (pVehicle->m_nFlags.bIsStaticWaitingForCollision)
                    {
                        pVehicle->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pVehicle->GetIsStatic())
                        {
                            pVehicle->AddToMovingList();
                        }
                    }
                }
                break;
            case CLEANUP_CHAR:
                pPed = CPools::GetPedPool().GetAt(Curr->Id);
                if (pPed)
                {
                    if (pPed->m_nFlags.bIsStaticWaitingForCollision)
                    {
                        pPed->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pPed->GetIsStatic())
                        {
                            pPed->AddToMovingList();
                        }
                    }
                }
                break;
            case CLEANUP_OBJECT:
                pObject = CPools::GetObjectPool().GetAt(Curr->Id);
                if (pObject)
                {
                    if (pObject->m_nFlags.bIsStaticWaitingForCollision)
                    {
                        pObject->m_nFlags.bIsStaticWaitingForCollision = false;
                        if (!pObject->GetIsStatic())
                        {
                            pObject->AddToMovingList();
                        }
                    }
                }
                break;
            }
            Curr->Id = 0;
            Curr->Type = CLEANUP_UNUSED;
            Count--;
        }
    }
}

void CMissionCleanup::Process()
{
    UInt16 loop;
    cleanup_entity_struct *Curr;
    CVehicle *pVehicle;
    CPed *pPed;
    CObject *pObject;
    CPlayerInfo *pPlayer;
    Int32 PlayersGroup;
    Int32 ActualIndex;

    DoFadeScrewUpCheck();

    CTrain::DisableRandomTrains(false);
    CTrain::ReleaseMissionTrains();

    CPlane::SwitchAmbientPlanes(true);

    CPopulation::PedDensityMultiplier = 1.0f;
    CCarCtrl::CarDensityMultiplier = 1.0f;
    if (CGangWars::bTrainingMission)
    {
        CGangWars::bTrainingMission = false;
        CTheZones::FillZonesWithGangColours(!CGangWars::bGangWarsActive);
    }

    CPopulation::m_AllRandomPedsThisType = -1;

    CGangWars::bCanTriggerGangWarWhenOnAMission = false;
    CGangWars::ClearSpecificZonesToTriggerGangWar();
    CPopulation::m_bDontCreateRandomGangMembers = false;
    CPopulation::m_bOnlyCreateRandomGangMembers = false;
    CPopulation::m_bDontCreateRandomCops = false;
    CGarages::NoResprays = false;
    CGarages::AllRespraysCloseOrOpen(true);
    CCullZones::bMilitaryZonesDisabled = false;

    FindPlayerWanted(-1)->m_fMultiplier = 1.0f;
    CPickups::RemoveMissionPickUps();

    CRoadBlocks::ClearScriptRoadBlocks();

    CStreaming::DisableCopBikes(false);

    g_LoadMonitor.EnableAmbientCrime();
    CObject::bArea51SamSiteDisabled = false;
    CObject::bAircraftCarrierSamSiteDisabled = true;

    ThePaths.ReleaseRequestedNodes();
    ThePaths.UnMarkAllRoadNodesAsDontWander();
    ThePaths.TidyUpNodeSwitchesAfterMission();

    CVehicleRecording::RemoveAllRecordingsThatArentUsed();

    TheCamera.SetWideScreenOff();
    TheCamera.m_ModeForTwoPlayersSeparateCars = CCam::MODE_TWOPLAYER_SEPARATE_CARS;
    TheCamera.m_ModeForTwoPlayersSameCarShootingAllowed = CCam::MODE_TWOPLAYER_IN_CAR_AND_SHOOTING;
    TheCamera.m_ModeForTwoPlayersSameCarShootingNotAllowed = CCam::MODE_BEHINDCAR;
    TheCamera.m_ModeForTwoPlayersNotBothInCar = CCam::MODE_TWOPLAYER;
    TheCamera.m_bDisableFirstPersonInCar = false;
    TheCamera.ForceCinemaCam(false);
    TheCamera.InitialiseScriptableComponents();
    TheCamera.ResetDuckingSystem(NULL);
    gCurDistForCam = 1.0f;
    gAllowScriptedFixedCameraCollision = false;
    CGameLogic::bScriptCoopGameGoingOn = false;

    CTheScripts::bDrawCrossHair = SCRIPT_CROSSHAIR_OFF;
    CSpecialFX::bVideoCam = false;
    CSpecialFX::bLiftCam = false;

    CPostEffects::ScriptResetForEffects();

    CEntryExitManager::DisableAllEntryExits(false);

    if (CGame::currArea == AREA_MAIN_MAP)
    {
        CTimeCycle::StopExtraColour(false);
    }

    for (loop = 0; loop < 4; loop++)
        AudioEngine.ClearMissionAudio(loop);

    CWeather::ReleaseWeather();

    gFireManager.m_nMaxGenerationsAllowed = 99999;

    for (loop = 0; loop < 10; loop++)
        CStreaming::SetMissionDoesntRequireSpecialChar(loop);

    CTheScripts::ClearAllSuppressedCarModels();

    CTheScripts::ForceRandomCarModel = -1;

    CStreaming::EnableStreaming();

    CHud::m_ItemToFlash = -1;
    CHud::bScriptDontDisplayRadar = false;
    CHud::bScriptDontDisplayVehicleName = false;
    CHud::bScriptDontDisplayAreaName = false;
    CHud::bScriptForceDisplayWithCounters = false;

    FrontEndMenuManager.m_field34 = false;

    CTheScripts::RadarZoomValue = 0;
    CTheScripts::RadarShowBlipOnAllLevels = false;
    CTheScripts::HideAllFrontEndMapBlips = false;

    C3dMarkers::ForceRender(false);

    CTheScripts::bDisplayHud = true;
    CTheScripts::fCameraHeadingWhenPlayerIsAttached = 0.0f;
    CTheScripts::fCameraHeadingStepWhenPlayerIsAttached = 0.0f;

    CTheScripts::bEnableCraneRaise = true;
    CTheScripts::bEnableCraneLower = true;
    CTheScripts::bEnableCraneRelease = true;

    CUserDisplay::OnscnTimer.FreezeTimers = false;

    CTheScripts::bUseMessageFormatting = false;
    CTheScripts::MessageCentre = 0;
    CTheScripts::MessageWidth = 0;

    CTheScripts::bDrawOddJobTitleBeforeFade = true;
    CTheScripts::bDrawSubtitlesBeforeFade = true;

    pPlayer = &CWorld::Players[0];
    PlayersGroup = pPlayer->pPed->GetPlayerData()->m_PlayerGroup;
    CPedGroups::ms_groups[PlayersGroup].GetGroupIntelligence()->SetDefaultTaskAllocatorType(
        CPedGroupDefaultTaskAllocatorTypes::DEFAULT_TASK_ALLOCATOR_FOLLOW_LIMITED);
    CPedGroups::ms_groups[PlayersGroup].GetGroupIntelligence()->SetGroupDecisionMakerType(
        CDecisionMakerTypes::DEFAULT_DECISION_MAKER);
    CPedGroups::ms_groups[PlayersGroup].GetGroupMembership()->SetMaxSeparation(
        CPedGroupMembership::ms_fPlayerGroupMaxSeparation);
    pPlayer->pPed->GetPlayerData()->m_GroupStuffDisabled = false;
    pPlayer->pPed->ForceGroupToAlwaysFollow(false);
    pPlayer->pPed->ForceGroupToNeverFollow(false);
    pPlayer->pPed->MakePlayerGroupReappear();

    pPlayer->pPed->GetPlayerData()->m_nScriptLimitToGangSize = 99;

    pPlayer->pPed->FireDamageMultiplier = 1.0f;

    pPlayer->PlayerPedData.m_bFadeDrunkenness = true;
    pPlayer->PlayerPedData.m_nDrugLevel = 0;

    pPlayer->pPed->EnablePedSpeech();
    pPlayer->pPed->EnablePedSpeechForScriptSpeech();

    CPad::GetPad(0)->SetDrunkInputDelay(0);
    CPad::GetPad(0)->bApplyBrakes = false;
    CPad::GetPad(0)->bDisablePlayerEnterCar = false;
    CPad::GetPad(0)->bDisablePlayerDuck = false;
    CPad::GetPad(0)->bDisablePlayerFireWeapon = false;
    CPad::GetPad(0)->bDisablePlayerFireWeaponWithL1 = false;
    CPad::GetPad(0)->bDisablePlayerCycleWeapon = false;
    CPad::GetPad(0)->bDisablePlayerJump = false;
    CPad::GetPad(0)->bDisablePlayerDisplayVitalStats = false;
    pPlayer->bCanDoDriveBy = true;

    CTask *pTaskPrimary =
        pPlayer->pPed->GetPedIntelligence()->FindTaskPrimaryByType(CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE);
    if (pTaskPrimary && pTaskPrimary->GetTaskType() == CTaskTypes::TASK_COMPLEX_USE_MOBILE_PHONE)
    {
        CTaskComplexUseMobilePhone *pTaskPhone = (CTaskComplexUseMobilePhone *)pTaskPrimary;
        pTaskPhone->Stop(CWorld::Players[0].pPed);
    }

    CVehicle::bDisableRemoteDetonation = false;
    CVehicle::bDisableRemoteDetonationOnContact = false;

    CGameLogic::ClearSkip(true);

    if (CGameLogic::GameState != CGameLogic::GAMESTATE_ARREST && CGameLogic::GameState != CGameLogic::GAMESTATE_DEATH &&
        FindPlayerPed(-1)->GetPedState() != PED_DEAD && FindPlayerPed(-1)->GetPedState() != PED_DIE)
    {
        CRestart::ClearRespawnPointForDurationOfMission();
    }

    CTheScripts::RiotIntensity = 0;

    gFireManager.ClearAllScriptFireFlags();

    CTheScripts::StoreVehicleIndex = -1;
    CTheScripts::StoreVehicleWasRandom = true;

    CTheScripts::UpsideDownCars.Init();
    CTheScripts::StuckCars.Init();

    CStats::bShowUpdateStats = true;

    CEventGunShot::ms_fGunShotSenseRangeForRiot2 = -1.0f;

    textBoxWidth = 200.0f;

    CVehicle::ms_forceVehicleLightsOff = false;

    if (!CTheScripts::bMiniGameInProgress)
    {
        if (CWorld::Players[CWorld::PlayerInFocus].pRemoteVehicle == NULL)
        {
            TheCamera.Restore();
        }
        CWorld::Players[0].pPed->GetPlayerWanted()->m_PoliceBackOff = false;
        CWorld::Players[0].pPed->GetPlayerWanted()->m_EverybodyBackOff = false;

        CWorld::Players[0].MakePlayerSafe(false, 10000.0f);

        CHud::SetHelpMessage(NULL, true, false, false);
    }

    Curr = cleanup_entities;
    for (loop = 0; loop < 75; loop++)
    {
        if (Curr->Type != CLEANUP_UNUSED)
        {
            switch (Curr->Type)
            {
            case CLEANUP_CAR:
                pVehicle = CPools::GetVehiclePool().GetAt(Curr->Id);
                if (pVehicle)
                {
                    CTheScripts::CleanUpThisVehicle(pVehicle);
                }
                break;
            case CLEANUP_CHAR:
                pPed = CPools::GetPedPool().GetAt(Curr->Id);
                if (pPed)
                {
                    CTheScripts::CleanUpThisPed(pPed);
                }
                break;
            case CLEANUP_OBJECT:
                pObject = CPools::GetObjectPool().GetAt(Curr->Id);
                if (pObject)
                {
                    CTheScripts::CleanUpThisObject(pObject);
                }
                break;
            case CLEANUP_EFFECT_SYSTEM:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_EFFECT_SYSTEM);
                if (ActualIndex >= 0)
                {
                    if (CTheScripts::ScriptEffectSystemArray[ActualIndex].pFXSystem)
                    {
                        CTheScripts::ScriptEffectSystemArray[ActualIndex].pFXSystem->Kill();
                        CTheScripts::RemoveScriptEffectSystem(Curr->Id);
                    }
                }
                break;
            case CLEANUP_DECISION_MAKER:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_DECISION_MAKER);
                if (ActualIndex >= 0)
                {
                    CDecisionMakerTypesFileLoader::UnloadDecisionMaker(ActualIndex);
                }
                break;
            case CLEANUP_PEDGROUP:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_PED_GROUP);
                if (ActualIndex >= 0)
                {
                    CPedGroups::RemoveGroup(ActualIndex);
                }
                break;
            case CLEANUP_SEQUENCE_TASK:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_SEQUENCE_TASK);
                if (ActualIndex >= 0)
                {
                    CTaskSequences::ms_taskSequence[ActualIndex].SetCanBeEmptied(true);
                    CTaskSequences::ms_bIsOpened[ActualIndex] = false;
                    CTheScripts::ScriptSequenceTaskArray[ActualIndex].bUsed = false;
                }
                break;
            case CLEANUP_ATTRACTOR:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_2D_EFFECT);
                if (ActualIndex >= 0)
                {
                    CScripted2dEffects::ms_activated[ActualIndex] = false;
                }
                break;
            case CLEANUP_SEARCHLIGHT:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_SEARCHLIGHT);
                if (ActualIndex >= 0)
                {
                    CTheScripts::RemoveScriptSearchLight(Curr->Id);
                }
                break;
            case CLEANUP_CHECKPOINT:
                ActualIndex = CTheScripts::GetActualScriptThingIndex(Curr->Id, SCRIPT_THING_CHECKPOINT);
                if (ActualIndex >= 0)
                {
                    CTheScripts::RemoveScriptCheckpoint(Curr->Id);
                }
                break;
            case CLEANUP_TEXTURE_DICTIONARY:
                CTheScripts::RemoveScriptTextureDictionary();
                break;
            }
            RemoveEntityFromList(Curr->Id, Curr->Type);
        }
        Curr++;
    }

    int pedtype;
    for (pedtype = PEDTYPE_PLAYER1; pedtype < PEDTYPE_MISSION1; pedtype++)
    {
        for (int otherpedtype = PEDTYPE_MISSION1; otherpedtype <= PEDTYPE_MISSION8; otherpedtype++)
        {
            for (int acquaintancetype = 0; acquaintancetype < MAX_NUM_ACQUAINTANCE_TYPES; acquaintancetype++)
            {
                CPedType::ClearPedTypeAsAcquaintance(acquaintancetype, pedtype, CPedType::GetPedFlag(otherpedtype));
            }
        }
    }

    for (pedtype = PEDTYPE_MISSION1; pedtype <= PEDTYPE_MISSION8; pedtype++)
    {
        for (int acquaintancetype = 0; acquaintancetype < MAX_NUM_ACQUAINTANCE_TYPES; acquaintancetype++)
        {
            CPedType::ClearPedTypeAcquaintances(acquaintancetype, pedtype);
        }
    }
}

void CUpsideDownCarCheck::Init()
{
    UInt16 loop;

    for (loop = 0; loop < 6; loop++)
    {
        Cars[loop].CarID = -1;
        Cars[loop].UpsideDownTimer = 0;
    }
}

Bool8 CUpsideDownCarCheck::IsCarUpsideDown(Int32 CarToCheckID)
{
    CVehicle *pVehicleToCheck = CPools::GetVehiclePool().GetAt(CarToCheckID);

    return IsCarUpsideDown(pVehicleToCheck);
}

Bool8 CUpsideDownCarCheck::IsCarUpsideDown(const CVehicle *pVehicleToCheck)
{
    uint32 nNumWheelsOnGround = 0;

    if (pVehicleToCheck->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
        nNumWheelsOnGround = ((const CAutomobile *)pVehicleToCheck)->nNoOfContactWheels;
    else if (pVehicleToCheck->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        nNumWheelsOnGround = ((const CBike *)pVehicleToCheck)->nNoOfContactWheels;

    if ((pVehicleToCheck->GetMatrix().GetUp().z < 0.3f && nNumWheelsOnGround < 4) ||
        pVehicleToCheck->GetMatrix().GetUp().z < 0.0f)
    {
        if (pVehicleToCheck->CanPedStepOutCar(false))
            return true;
    }
    return false;
}

void CUpsideDownCarCheck::UpdateTimers()
{
    UInt16 loop;
    UInt32 TimeStep = CTimer::GetTimeElapsedInMilliseconds();
    CVehicle *pVehicle;

    for (loop = 0; loop < 6; loop++)
    {
        pVehicle = CPools::GetVehiclePool().GetAt(Cars[loop].CarID);

        if (pVehicle)
        {
            if (IsCarUpsideDown(Cars[loop].CarID))
                Cars[loop].UpsideDownTimer += TimeStep;
            else
                Cars[loop].UpsideDownTimer = 0;
        }
        else
        {
            Cars[loop].CarID = -1;
            Cars[loop].UpsideDownTimer = 0;
        }
    }
}

Bool8 CUpsideDownCarCheck::AreAnyCarsUpsideDown()
{
    UInt16 loop;

    for (loop = 0; loop < 6; loop++)
    {
        if (Cars[loop].CarID >= 0)
        {
            if (Cars[loop].UpsideDownTimer > 2000)
                return true;
        }
    }
    return false;
}

// Equivalent: the protection rewrote the original: its `cmp ax, 6` is `66 83 F8 06` where cl gives `66 3D 06 00` (docs/decompiling.md,
// CDarkel's drafts), and the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same.
void CUpsideDownCarCheck::AddCarToCheck(Int32 NewCarID)
{
    UInt16 loop = 0;

    while (loop < 6 && Cars[loop].CarID >= 0)
        loop++;

    if (loop < 6)
    {
        Cars[loop].CarID = NewCarID;
        Cars[loop].UpsideDownTimer = 0;
    }
}

// Equivalent: the protection rewrote the original: the 7-byte `lea esp, [esp]` padding before the loop is a 3-byte one, and the 4
// bytes saved are junk after the `ret`; the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same,
// 4 bytes earlier.
void CUpsideDownCarCheck::RemoveCarFromCheck(Int32 RemoveCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 6; loop++)
    {
        if (Cars[loop].CarID == RemoveCarID)
        {
            Cars[loop].CarID = -1;
            Cars[loop].UpsideDownTimer = 0;
        }
    }
}

// Equivalent: the protection rewrote the original: its `cmp ax, 6` is `66 83 F8 06` where cl gives `66 3D 06 00` (docs/decompiling.md,
// CDarkel's drafts), and the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same.
Bool8 CUpsideDownCarCheck::HasCarBeenUpsideDownForAWhile(Int32 CheckCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 6; loop++)
    {
        if (Cars[loop].CarID == CheckCarID)
        {
            if (Cars[loop].UpsideDownTimer > 2000)
                return true;
            return false;
        }
    }
    return false;
}

// Equivalent, and compiled as Init and RemoveCarFromCheck inline it. The protection rewrote the original: its `mov dword
// ptr [esp], ...` and `mov edx, dword ptr [esp]` have no displacement byte where cl writes `[esp + 0]`, the bytes saved
// are junk after the `ret`, and the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same.
void CStuckCarCheck::ResetArrayElement(UInt16 Index)
{
    Cars[Index].CarID = -1;
    Cars[Index].LastPos = CVector(-5000.0f, -5000.0f, -5000.0f);
    Cars[Index].LastChecked = -1;
    Cars[Index].StuckRadius = 0.0f;
    Cars[Index].CheckTime = 0;
    Cars[Index].bStuck = false;
    Cars[Index].bWarpCar = false;
    Cars[Index].bWarpIfStuckFlag = false;
    Cars[Index].bWarpIfUpsideDownFlag = false;
    Cars[Index].bWarpIfInWaterFlag = false;
    Cars[Index].NumberOfNodesToCheck = 0;
}

void CStuckCarCheck::Init()
{
    UInt16 loop;

    for (loop = 0; loop < 16; loop++)
        ResetArrayElement(loop);
}

bool CStuckCarCheck::AttemptToWarpVehicle(CVehicle *pVehicle, CVector &NewCoords, float NewHeading)
{
    float fRadiusForOffScreenChecks = 4.0f;
    float MinX, MinY, MinZ;
    float MaxX, MaxY, MaxZ;
    Int16 NumberOfEnts;

    if (TheCamera.IsSphereVisible(NewCoords, fRadiusForOffScreenChecks))
        return false;

    MinX = NewCoords.x - fRadiusForOffScreenChecks;
    MaxX = NewCoords.x + fRadiusForOffScreenChecks;

    MinY = NewCoords.y - fRadiusForOffScreenChecks;
    MaxY = NewCoords.y + fRadiusForOffScreenChecks;

    MinZ = NewCoords.z - fRadiusForOffScreenChecks;
    MaxZ = NewCoords.z + fRadiusForOffScreenChecks;

    CWorld::FindMissionEntitiesIntersectingCube(CVector(MinX, MinY, MinZ), CVector(MaxX, MaxY, MaxZ), &NumberOfEnts, 2,
                                                NULL, true, true, true);

    // FAKEMATCH (#1883): the last test turned round, where Android returns false early, so that the inlined
    // IsSphereVisible's return false shares the copy at the end as in the original
    if (NumberOfEnts == 0)
    {
        CCarCtrl::SetCoordsOfScriptCar(pVehicle, NewCoords.x, NewCoords.y, NewCoords.z, true, true);
        pVehicle->SetHeading(NewHeading * PI / 180.0f);
        return true;
    }
    return false;
}

// Equivalent: the protection rewrote the original: the pool's flag test is `cmp byte ptr [edx + eax], bl` with base and index
// swapped from cl's `[eax + edx]`, and the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same.
void CStuckCarCheck::AddCarToCheck(Int32 NewCarID, float StuckRad, UInt32 CheckEvery, Bool8 bWarpCar, Bool8 bStuckFlag,
                                   Bool8 bUpsideDownFlag, Bool8 bInWaterFlag, Int8 NumberOfNodesToCheck)
{
    UInt16 loop;
    CVehicle *pVehicle = CPools::GetVehiclePool().GetAt(NewCarID);

    if (pVehicle == NULL)
        return;

    loop = 0;
    while (loop < 16 && Cars[loop].CarID >= 0)
        loop++;

    if (loop < 16)
    {
        Cars[loop].CarID = NewCarID;
        Cars[loop].LastPos = pVehicle->GetPosition();
        Cars[loop].LastChecked = CTimer::GetTimeInMilliseconds();
        Cars[loop].StuckRadius = StuckRad;
        Cars[loop].CheckTime = CheckEvery;
        Cars[loop].bStuck = false;

        Cars[loop].bWarpCar = bWarpCar;
        Cars[loop].bWarpIfStuckFlag = bStuckFlag;
        Cars[loop].bWarpIfUpsideDownFlag = bUpsideDownFlag;
        Cars[loop].bWarpIfInWaterFlag = bInWaterFlag;
        Cars[loop].NumberOfNodesToCheck = NumberOfNodesToCheck;
    }
}

#ifdef NONMATCHING
// (na5, 2026-11-12) Why: in scratch files cl only loads all three members before storing them when the destination's
// address never reaches an unknown function. `NewCoords = Find(n, &ok); if (ok) Warp(v, NewCoords, h);` gives this
// draft's interleaved copy with Warp declared only (by reference or const reference), and the original's order, z
// stored first and x and y after the test of ok, when Warp is defined earlier in the same file and passes on only the
// members. Here AttemptToWarpVehicle, defined above, hands NewCoords to TheCamera.IsSphereVisible, which is in
// Camera.cpp, as the original's 463a60 does (push esi), so it isn't clear how the original's compile knew better. Also
// interleaved, in scratch: the destination a POD, an RwV3d or a ctor-less CVector, the result through `CVector(...)`,
// `ok == true`.
// The original loads all three members of each CVector FindNodeCoorsForScript returns before storing them, z first,
// and keeps x and y in ecx/edx across the read of bSuccess; cl stores each member as it loads it, before the read.
// Everything else is the same (with ClosestNodeIndex zeroed before bFound, which the original stores from bl). A
// local for the result, member-wise or RwV3d copies, bSuccess at function scope and `== true` didn't change it, nor
// did (2026-11-11) NewCoords declared in each block, an RwV3d NewCoords, the parentheses search, or leaving out the
// file's other drafts. cl seems to treat the returned pointer as possibly aliasing NewCoords (whose address escapes).
// Also tried (2026-11-12): passing CVector(NewCoords) to AttemptToWarpVehicle (frame 12 bytes bigger, copies unchanged)
// and brackets round every call of each inline in turn: no change.
void CStuckCarCheck::Process()
{
    UInt32 TimeStep = CTimer::GetTimeInMilliseconds();
    UInt32 loop;
    CVehicle *pVehicle;
    CVector DiffVec;
    float DistanceMoved;
    Bool8 bAttemptToWarpThisCarNow;
    CVector NewCoords;
    float NewHeading;
    Bool8 bFound;
    UInt8 ClosestNodeIndex;
    CNodeAddress ResultNode;

    for (loop = 0; loop < 16; loop++)
    {
        if (Cars[loop].CarID >= 0)
        {
            pVehicle = CPools::GetVehiclePool().GetAt(Cars[loop].CarID);

            if (pVehicle)
            {
                if (pVehicle->pDriver)
                {
                    if (TimeStep > Cars[loop].LastChecked + Cars[loop].CheckTime)
                    {
                        const CVector &NewPos = pVehicle->GetPosition();
                        DiffVec = NewPos - Cars[loop].LastPos;
                        DistanceMoved = DiffVec.Magnitude();

                        if (DistanceMoved < Cars[loop].StuckRadius)
                            Cars[loop].bStuck = true;
                        else
                            Cars[loop].bStuck = false;

                        Cars[loop].LastPos = NewPos;
                        Cars[loop].LastChecked = TimeStep;
                    }

                    if (Cars[loop].bWarpCar)
                    {
                        bAttemptToWarpThisCarNow = false;

                        if (Cars[loop].bWarpIfStuckFlag)
                        {
                            if (Cars[loop].bStuck)
                                bAttemptToWarpThisCarNow = true;
                        }

                        if (Cars[loop].bWarpIfUpsideDownFlag)
                        {
                            if (CTheScripts::UpsideDownCars.IsCarUpsideDown(pVehicle))
                                bAttemptToWarpThisCarNow = true;
                        }

                        if (Cars[loop].bWarpIfInWaterFlag)
                        {
                            if (pVehicle->m_nPhysicalFlags.bIsInWater)
                                bAttemptToWarpThisCarNow = true;
                        }

                        if (bAttemptToWarpThisCarNow)
                        {
                            if (!TheCamera.IsSphereVisible(pVehicle->GetBoundCentre(), pVehicle->GetBoundRadius()))
                            {
                                if (Cars[loop].NumberOfNodesToCheck < 0)
                                {
                                    CNodeAddress OldNode, NewNode;

                                    OldNode = pVehicle->AutoPilot.OldNode;
                                    NewNode = pVehicle->AutoPilot.NewNode;

                                    bool bSuccess;
                                    NewCoords =
                                        ThePaths.FindNodeCoorsForScript(OldNode, NewNode, &NewHeading, &bSuccess);

                                    if (bSuccess)
                                    {
                                        AttemptToWarpVehicle(pVehicle, NewCoords, NewHeading);
                                    }
                                }
                                else
                                {
                                    ClosestNodeIndex = 0;
                                    bFound = false;
                                    while (ClosestNodeIndex < Cars[loop].NumberOfNodesToCheck && !bFound)
                                    {
                                        ResultNode = ThePaths.FindNthNodeClosestToCoors(
                                            pVehicle->GetPosition(), 0, 999999.9f, false, true, ClosestNodeIndex, false,
                                            false, NULL);

                                        bool bSuccess;
                                        NewCoords = ThePaths.FindNodeCoorsForScript(ResultNode, &bSuccess);

                                        if (bSuccess)
                                        {
                                            NewHeading = ThePaths.FindNodeOrientationForCarPlacement(ResultNode);

                                            if (AttemptToWarpVehicle(pVehicle, NewCoords, NewHeading))
                                            {
                                                bFound = true;
                                            }
                                            else
                                            {
                                                ClosestNodeIndex++;
                                            }
                                        }
                                        else
                                        {
                                            ClosestNodeIndex++;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                else
                {
                    Cars[loop].LastPos = pVehicle->GetPosition();
                    Cars[loop].LastChecked = TimeStep;
                }
            }
            else
            {
                ResetArrayElement(loop);
            }
        }
    }
}
#endif

void CStuckCarCheck::RemoveCarFromCheck(Int32 RemoveCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (Cars[loop].CarID == RemoveCarID)
            ResetArrayElement(loop);
    }
}

Bool8 CStuckCarCheck::HasCarBeenStuckForAWhile(Int32 CheckCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (Cars[loop].CarID == CheckCarID)
        {
            if (Cars[loop].bStuck)
                return true;
            return false;
        }
    }
    return false;
}

// Equivalent: the protection rewrote the original: the 7-byte `lea esp, [esp]` padding before the loop is a 3-byte one, and the 4
// bytes saved are junk after the `ret`; the cracked exe starts it with a jmp into .HOODLUM. Everything else is the same,
// 4 bytes earlier.
void CStuckCarCheck::ClearStuckFlagForCar(Int32 CheckCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (Cars[loop].CarID == CheckCarID)
            Cars[loop].bStuck = false;
    }
}

Bool8 CStuckCarCheck::IsCarInStuckCarArray(Int32 CheckCarID)
{
    UInt16 loop;

    for (loop = 0; loop < 16; loop++)
    {
        if (Cars[loop].CarID == CheckCarID)
            return true;
    }
    return false;
}

Int32 *CRunningScript::GetPointerToLocalVariable(UInt32 VarIndex)
{
    if (ThisMustBeTheOnlyMissionRunning)
    {
        return &CTheScripts::LocalVariablesForCurrentMission[VarIndex];
    }
    else
    {
        return &Locals[VarIndex];
    }
}

Int32 *CRunningScript::GetPointerToLocalArrayElement(UInt32 BaseAddress, UInt16 ElementNumber, UInt8 SizeOfEachElement)
{
    UInt32 VarIndex = BaseAddress + ElementNumber * SizeOfEachElement;

    if (ThisMustBeTheOnlyMissionRunning)
    {
        return &CTheScripts::LocalVariablesForCurrentMission[VarIndex];
    }
    else
    {
        return &Locals[VarIndex];
    }
}

void CRunningScript::ReadArrayInformation(Int32 bUpdatePC, UInt16 *pReturnArrayBaseAddress, Int32 *pReturnArrayIndex)
{
    UInt8 *TempPCPointer = PCPointer;
    UInt16 VarIndex;
    UInt16 ArrayInfo;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    *pReturnArrayBaseAddress = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    VarIndex = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    ArrayInfo = CTheScripts::ReadUInt16FromScript(TempPCPointer);
    if (ArrayInfo & 0x8000)
    {
        ArrayIndex = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
    }
    else
    {
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        ArrayIndex = *pLocalVariable;
    }
    *pReturnArrayIndex = ArrayIndex;

    if (bUpdatePC)
    {
        PCPointer = TempPCPointer;
    }
}

void CRunningScript::ReadTextLabelFromScript(Char *pStringToFill, UInt8 MaxStringLength)
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int16 LengthOfString;
    UInt8 CharLoop;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 9:
        for (CharLoop = 0; CharLoop < 8; CharLoop++)
        {
            pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
        }
        break;
    case 10:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], 8);
        break;
    case 11:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        strncpy(pStringToFill, (Char *)GetPointerToLocalVariable(VarIndex), 8);
        break;
    case 12:
    case 18:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 12)
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 8 * ArrayIndex], 8);
        }
        else
        {
            if (MaxStringLength < 16)
            {
                strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex],
                        MaxStringLength);
            }
            else
            {
                strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex], 16);
            }
        }
        break;
    case 13:
    case 19:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 13)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 2);
            strncpy(pStringToFill, (Char *)pLocalVariable, 8);
        }
        else
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 4);
            if (MaxStringLength < 16)
            {
                strncpy(pStringToFill, (Char *)pLocalVariable, MaxStringLength);
            }
            else
            {
                strncpy(pStringToFill, (Char *)pLocalVariable, 16);
            }
        }
        break;
    case 14:
        LengthOfString = CTheScripts::ReadInt8FromScript(PCPointer);
        for (CharLoop = 0; CharLoop < LengthOfString; CharLoop++)
        {
            pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
        }
        for (CharLoop = LengthOfString; CharLoop < MaxStringLength; CharLoop++)
        {
            pStringToFill[CharLoop] = 0;
        }
        break;
    case 15:
        if (MaxStringLength < 16)
        {
            for (CharLoop = 0; CharLoop < MaxStringLength; CharLoop++)
            {
                pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
            }
            for (; CharLoop < 16; CharLoop++)
            {
                PCPointer++;
            }
        }
        else
        {
            for (CharLoop = 0; CharLoop < 16; CharLoop++)
            {
                pStringToFill[CharLoop] = CTheScripts::ReadInt8FromScript(PCPointer);
            }
        }
        break;
    case 16:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        if (MaxStringLength < 16)
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], MaxStringLength);
        }
        else
        {
            strncpy(pStringToFill, (Char *)&CTheScripts::ScriptSpace[VarIndex], 16);
        }
        break;
    case 17:
        pLocalVariable = GetPointerToLocalVariable(CTheScripts::ReadUInt16FromScript(PCPointer));
        if (MaxStringLength < 16)
        {
            strncpy(pStringToFill, (Char *)pLocalVariable, MaxStringLength);
        }
        else
        {
            strncpy(pStringToFill, (Char *)pLocalVariable, 16);
        }
        break;
    }
}

void CRunningScript::CollectParameters(Int16 Number)
{
    Int8 ArgType;
    UInt16 VarIndex;
    Int32 *pScriptParams = ScriptParams;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    while (Number--)
    {
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
        switch (ArgType)
        {
        case 1:
            *pScriptParams = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *pScriptParams = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pScriptParams = *pLocalVariable;
            break;
        case 4:
            *pScriptParams = CTheScripts::ReadInt8FromScript(PCPointer);
            break;
        case 5:
            *pScriptParams = CTheScripts::ReadInt16FromScript(PCPointer);
            break;
        case 6:
            *pScriptParams = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *pScriptParams = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pScriptParams = *pLocalVariable;
            break;
        }
        pScriptParams++;
    }
}

Int32 CRunningScript::CollectNextParameterWithoutIncreasingPC()
{
    Int8 ArgType;
    UInt16 VarIndex;
    Int32 ArgValue = -1;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;
    UInt8 *TempPCPointer = PCPointer;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 1:
    case 6:
        ArgValue = CTheScripts::ReadInt32FromScript(PCPointer);
        break;
    case 2:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        ArgValue = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
        break;
    case 3:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        ArgValue = *pLocalVariable;
        break;
    case 4:
        ArgValue = CTheScripts::ReadInt8FromScript(PCPointer);
        break;
    case 5:
        ArgValue = CTheScripts::ReadInt16FromScript(PCPointer);
        break;
    case 7:
        ReadArrayInformation(false, &ArrayBaseAddress, &ArrayIndex);
        ArgValue = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
        break;
    case 8:
        ReadArrayInformation(false, &ArrayBaseAddress, &ArrayIndex);
        pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
        ArgValue = *pLocalVariable;
        break;
    }

    PCPointer = TempPCPointer;

    return ArgValue;
}

void CRunningScript::StoreParameters(Int16 Number)
{
    Int16 C;
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    for (C = 0; C < Number; C++)
    {
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
        switch (ArgType)
        {
        case 1:
        case 4:
        case 5:
        case 6:
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *(Int32 *)&CTheScripts::ScriptSpace[VarIndex] = ScriptParams[C];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pLocalVariable = ScriptParams[C];
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex] = ScriptParams[C];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pLocalVariable = ScriptParams[C];
            break;
        }
    }
}

void CRunningScript::ReadParametersForNewlyStartedScript(CRunningScript *pNewScript)
{
    Int32 *pLocals = pNewScript->Locals;
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    while (ArgType != 0)
    {
        switch (ArgType)
        {
        case 1:
            *pLocals = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 2:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            *pLocals = *(Int32 *)&CTheScripts::ScriptSpace[VarIndex];
            break;
        case 3:
            VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
            pLocalVariable = GetPointerToLocalVariable(VarIndex);
            *pLocals = *pLocalVariable;
            break;
        case 4:
            *pLocals = CTheScripts::ReadInt8FromScript(PCPointer);
            break;
        case 5:
            *pLocals = CTheScripts::ReadInt16FromScript(PCPointer);
            break;
        case 6:
            *pLocals = CTheScripts::ReadInt32FromScript(PCPointer);
            break;
        case 7:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            *pLocals = *(Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
            break;
        case 8:
            ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
            *pLocals = *pLocalVariable;
            break;
        }
        pLocals++;
        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    }
}

void CTheScripts::PrintListSizes()
{
    Int16 Actives = 0;
    Int16 Idles = 0;
    CRunningScript *pNode;

    pNode = pActiveScripts;
    while (pNode)
    {
        Actives++;
        pNode = pNode->pNext;
    }

    pNode = pIdleScripts;
    while (pNode)
    {
        Idles++;
        pNode = pNode->pNext;
    }
}

// Equivalent: the protection rewrote the original: reading the uninitialised VarIndex is `mov ax, [esp]` with no displacement there,
// where cl writes [esp+0], and the byte it saved is filled with junk after the `ret`. Everything else is the same.
UInt16 CRunningScript::GetIndexOfGlobalVariable()
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 2:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        break;
    case 7:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        VarIndex = ArrayBaseAddress + 4 * ArrayIndex;
        break;
    }

    return VarIndex;
}

Int32 *CRunningScript::GetPointerToScriptVariable(UInt8 VariableScope)
{
    Int8 ArgType;
    UInt16 VarIndex;
    UInt16 ArrayBaseAddress;
    Int32 ArrayIndex;
    Int32 *pLocalVariable;

    ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
    switch (ArgType)
    {
    case 2:
    case 10:
    case 16:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        return (Int32 *)&CTheScripts::ScriptSpace[VarIndex];
    case 3:
    case 11:
    case 17:
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        pLocalVariable = GetPointerToLocalVariable(VarIndex);
        return pLocalVariable;
    case 7:
    case 12:
    case 18:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 18)
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 16 * ArrayIndex];
        }
        else if (ArgType == 12)
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 8 * ArrayIndex];
        }
        else
        {
            return (Int32 *)&CTheScripts::ScriptSpace[ArrayBaseAddress + 4 * ArrayIndex];
        }
    case 8:
    case 13:
    case 19:
        ReadArrayInformation(true, &ArrayBaseAddress, &ArrayIndex);
        if (ArgType == 19)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 4);
        }
        else if (ArgType == 13)
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 2);
        }
        else
        {
            pLocalVariable = GetPointerToLocalArrayElement(ArrayBaseAddress, ArrayIndex, 1);
        }
        return pLocalVariable;
    }

    return NULL;
}

void CRunningScript::Init()
{
    UInt16 loop;

    strcpy(ScriptName, "noname");

    BaseAddressOfThisScript = NULL;

    pNext = pPrevious = NULL;
    PCPointer = NULL;
    for (loop = 0; loop < 8; loop++)
    {
        PCStack[loop] = NULL;
    }
    StackDepth = 0;

    ActivateTime = 0;

    bActive = false;
    CmpFlag = false;
    IsThisAMissionScript = false;
    bIsThisAStreamedScript = false;
    bIsThisAMiniGameScript = false;

    ScriptBrainType = -1;

    for (loop = 0; loop < 34; loop++)
    {
        Locals[loop] = 0;
    }

    AndOrState = 0;
    NotForLatestExpression = false;
    DeatharrestCheckEnabled = true;
    DoneDeatharrest = false;
    EndOfScriptedCutscenePC = 0;

    ThisMustBeTheOnlyMissionRunning = false;
}

void CTheScripts::RemoveScriptTextureDictionary()
{
    UInt16 loop;
    Int32 txdIndex;

    for (loop = 0; loop < 128; loop++)
    {
        ScriptSprites[loop].Delete();
    }

    txdIndex = CTxdStore::FindTxdSlot("script");

    if (txdIndex != -1)
    {
        if (CTxdStore::GetTxd(txdIndex))
        {
            CTxdStore::RemoveTxd(txdIndex);
        }
    }
}

void CTheScripts::DrawScriptSpritesAndRectangles(Bool8 bBeforeFade)
{
    UInt16 loop;
    float CentreX, CentreY, Width, Height;
    float x1, y1, x2, y2, x3, y3, x4, y4;
    float sin_float, cos_float;

    for (loop = 0; loop < 128; loop++)
    {
        if (IntroRectangles[loop].ScriptRectBeforeFade == bBeforeFade)
        {
            switch (IntroRectangles[loop].eWindowType)
            {
            case WINDOW_NONE:
                break;

            case WINDOW_HEADER_AND_TEXT:
                FrontEndMenuManager.DrawWindowedText(IntroRectangles[loop].ScriptRectMinX,
                                                     IntroRectangles[loop].ScriptRectMinY,
                                                     IntroRectangles[loop].ScriptRectMaxX, IntroRectangles[loop].pTitle,
                                                     IntroRectangles[loop].pMessage, IntroRectangles[loop].nAlignment);
                break;

            case WINDOW_HEADER_NO_TEXT:
                FrontEndMenuManager.DrawWindow(
                    CRect(IntroRectangles[loop].ScriptRectMinX, IntroRectangles[loop].ScriptRectMinY,
                          IntroRectangles[loop].ScriptRectMaxX, IntroRectangles[loop].ScriptRectMaxY),
                    IntroRectangles[loop].pTitle, 0, CRGBA(0, 0, 0, 190), IntroRectangles[loop].nSwirl, true);
                break;

            case WINDOW_SOLID_COLOUR:
                CSprite2d::DrawRect(CRect(IntroRectangles[loop].ScriptRectMinX, IntroRectangles[loop].ScriptRectMinY,
                                          IntroRectangles[loop].ScriptRectMaxX, IntroRectangles[loop].ScriptRectMaxY),
                                    IntroRectangles[loop].ScriptRectColour);
                break;

            case WINDOW_SPRITE_NO_ROTATION:
                ScriptSprites[IntroRectangles[loop].ScriptSpriteIndex].Draw(
                    CRect(IntroRectangles[loop].ScriptRectMinX, IntroRectangles[loop].ScriptRectMinY,
                          IntroRectangles[loop].ScriptRectMaxX, IntroRectangles[loop].ScriptRectMaxY),
                    IntroRectangles[loop].ScriptRectColour);
                break;

            case WINDOW_SPRITE_WITH_ROTATION:
                CentreX = (IntroRectangles[loop].ScriptRectMinX + IntroRectangles[loop].ScriptRectMaxX) * 0.5f;
                CentreY = (IntroRectangles[loop].ScriptRectMinY + IntroRectangles[loop].ScriptRectMaxY) * 0.5f;
                Width = CentreX - IntroRectangles[loop].ScriptRectMinX;
                Height = CentreY - IntroRectangles[loop].ScriptRectMinY;

                cos_float = CMaths::Cos(IntroRectangles[loop].ScriptRectRotation);
                sin_float = CMaths::Sin(IntroRectangles[loop].ScriptRectRotation);

                // the parentheses keep -Width * cos_float and -Width * sin_float whole, so each is worked out once and
                // added, as the original does: without them cl turns the additions into subtractions
                x1 = (-Width * cos_float) + Height * sin_float;
                y1 = (-Width * sin_float) - Height * cos_float;
                x1 += CentreX;
                y1 += CentreY;

                x2 = Width * cos_float + Height * sin_float;
                y2 = Width * sin_float - Height * cos_float;
                x2 += CentreX;
                y2 += CentreY;

                x3 = (-Width * cos_float) - Height * sin_float;
                y3 = (-Width * sin_float) + Height * cos_float;
                x3 += CentreX;
                y3 += CentreY;

                x4 = Width * cos_float - Height * sin_float;
                y4 = Width * sin_float + Height * cos_float;
                x4 += CentreX;
                y4 += CentreY;

                ScriptSprites[IntroRectangles[loop].ScriptSpriteIndex].Draw(x1, y1, x2, y2, x3, y3, x4, y4,
                                                                            IntroRectangles[loop].ScriptRectColour);
                break;
            }
        }
    }
}

void CTheScripts::Init()
{
    Int32 Counter, Counter2;

    for (Counter = 0; Counter < 269000; Counter++)
    {
        ScriptSpace[Counter] = 0;
    }

    WipeLocalVariableMemoryForMissionScript();

    pActiveScripts = pIdleScripts = NULL;

    for (Counter = 0; Counter < 96; Counter++)
    {
        ScriptsArray[Counter].Init();
        ScriptsArray[Counter].AddScriptToList(&pIdleScripts);
    }

    MissionCleanUp.Init();
    UpsideDownCars.Init();
    StuckCars.Init();

    ScriptsForBrains.Init();

    ScriptResourceManager.Initialise();

    for (Counter = 0; Counter < 150; Counter++)
    {
        EntitiesWaitingForScriptBrain[Counter].pEntity = NULL;
        EntitiesWaitingForScriptBrain[Counter].ScriptBrainIndex = -1;
    }

    if (CGame::bMissionPackGame)
    {
        Int32 SizeRead = 0;

        while (SizeRead < 1 && FrontEndMenuManager.CheckMissionPackValidMenu())
        {
            CFileMgr::SetDirMyDocuments();

            sprintf(gString, "MPACK//MPACK%d//SCR.SCM", CGame::bMissionPackGame);
            Int32 gFileId = CFileMgr::OpenFile(gString, "rb");

            if (gFileId > 0)
            {
                SizeRead = CFileMgr::Read(gFileId, (char *)ScriptSpace, 200000);
                CFileMgr::CloseFile(gFileId);
            }

            if (SizeRead >= 1)
            {
                TheText.Load(false);
            }
        }

        CFileMgr::SetDir("");
    }

    if (!CGame::bMissionPackGame)
    {
        CFileMgr::SetDir("data\\script");
        Int32 id = CFileMgr::OpenFile("main.scm", "rb");
        CFileMgr::Read(id, (char *)ScriptSpace, 200000);
        CFileMgr::CloseFile(id);
    }

    CFileMgr::SetDir("");

    StoreVehicleIndex = -1;
    StoreVehicleWasRandom = true;
    OnAMissionFlag = 0;
    LastMissionPassedTime = -1;
    LastRandomPedId = -1;

    for (Counter = 0; Counter < 395; Counter++)
    {
        for (Counter2 = 0; Counter2 < 24; Counter2++)
        {
            UsedObjectArray[Counter].Name[Counter2] = 0;
        }
        UsedObjectArray[Counter].Index = 0;
    }

    NumberOfUsedObjects = 0;

    ReadObjectNamesFromScript();
    UpdateObjectIndices();

    bAlreadyRunningAMissionScript = false;
    bUsingAMultiScriptFile = true;

    for (Counter = 0; Counter < 200; Counter++)
    {
        MultiScriptArray[Counter].StartOfScriptIndex = 0;
    }

    MainScriptSize = 0;
    LargestMissionScriptSize = 0;
    NumberOfMissionScripts = 0;
    NumberOfExclusiveMissionScripts = 0;
    LargestNumberOfMissionScriptLocalVariables = 0;

    ReadMultiScriptFileOffsetsFromScript();

    if (!CGame::bMissionPackGame)
    {
        StreamedScripts.ReadStreamedScriptData();
    }

    FailCurrentMission = 0;
    ScriptPickupCycleIndex = 0;

    bMiniGameInProgress = false;
    bDisplayNonMiniGameHelpMessages = true;

    bPlayerHasMetDebbieHarry = false;
    RiotIntensity = 0;
    bPlayerIsOffTheMap = false;
    RadarZoomValue = 0;
    RadarShowBlipOnAllLevels = false;
    HideAllFrontEndMapBlips = false;
    bDisplayHud = true;
    fCameraHeadingWhenPlayerIsAttached = 0.0f;
    fCameraHeadingStepWhenPlayerIsAttached = 0.0f;

    bEnableCraneRaise = true;
    bEnableCraneLower = true;
    bEnableCraneRelease = true;

    bDrawCrossHair = SCRIPT_CROSSHAIR_OFF;

    gAllowScriptedFixedCameraCollision = false;

    ForceRandomCarModel = -1;

    bAddNextMessageToPreviousBriefs = true;
    bScriptHasFadedOut = false;

    bDrawOddJobTitleBeforeFade = true;
    bDrawSubtitlesBeforeFade = true;

    for (Counter = 0; Counter < 16; Counter++)
    {
        ScriptSphereArray[Counter].bUsed = false;
        ScriptSphereArray[Counter].ReferenceIndex = 1;
        ScriptSphereArray[Counter].UniqueId = 0;
        ScriptSphereArray[Counter].Centre = CVector(0.0f, 0.0f, 0.0f);
        ScriptSphereArray[Counter].Radius = 0.0f;
    }

    for (Counter = 0; Counter < 96; Counter++)
    {
        IntroTextLines[Counter].ScriptTextXScale = 0.48f;
        IntroTextLines[Counter].ScriptTextYScale = 1.12f;
        IntroTextLines[Counter].ScriptTextColor = CRGBA(225, 225, 225, 255);
        IntroTextLines[Counter].ScriptTextJustify = false;
        IntroTextLines[Counter].ScriptTextRightJustify = false;
        IntroTextLines[Counter].ScriptTextCentre = false;
        IntroTextLines[Counter].ScriptTextBackgrnd = false;
        IntroTextLines[Counter].ScriptTextBackgrndOnlyText = false;
        IntroTextLines[Counter].ScriptTextWrapX = (float)RsGlobal.screenWidth;
        IntroTextLines[Counter].ScriptTextCentreSize = (float)RsGlobal.screenWidth;
        IntroTextLines[Counter].ScriptTextBackgrndColor = CRGBA(128, 128, 128, 128);
        IntroTextLines[Counter].ScriptTextProportional = true;
        IntroTextLines[Counter].ScriptTextDropShadowColour = CRGBA(0, 0, 0, 255);
        IntroTextLines[Counter].ScriptTextDropShadow = 2;
        IntroTextLines[Counter].ScriptTextEdge = 0;
        IntroTextLines[Counter].ScriptTextBeforeFade = false;
        IntroTextLines[Counter].ScriptTextFontStyle = FO_FONT_STYLE_STANDARD;
        IntroTextLines[Counter].ScriptTextAtX = 0.0f;
        IntroTextLines[Counter].ScriptTextAtY = 0.0f;
        for (Counter2 = 0; Counter2 < 8; Counter2++)
        {
            IntroTextLines[Counter].ScriptTextLabel[Counter2] = 0;
        }
        IntroTextLines[Counter].NumberToInsert1 = -1;
        IntroTextLines[Counter].NumberToInsert2 = -1;
    }

    NumberOfIntroTextLinesThisFrame = 0;

    UseTextCommands = 0;

    bUseMessageFormatting = false;
    MessageCentre = 0;
    MessageWidth = 0;

    for (Counter = 0; Counter < 128; Counter++)
    {
        IntroRectangles[Counter].eWindowType = WINDOW_NONE;
        IntroRectangles[Counter].ScriptRectBeforeFade = false;
        IntroRectangles[Counter].ScriptSpriteIndex = -1;
        IntroRectangles[Counter].ScriptRectMinX = 0.0f;
        IntroRectangles[Counter].ScriptRectMinY = 0.0f;
        IntroRectangles[Counter].ScriptRectMaxX = 0.0f;
        IntroRectangles[Counter].ScriptRectMaxY = 0.0f;
        IntroRectangles[Counter].ScriptRectRotation = 0.0f;
        IntroRectangles[Counter].ScriptRectColour = CRGBA(255, 255, 255, 255);
        IntroRectangles[Counter].pTitle[0] = 0;
        IntroRectangles[Counter].nSwirl = 3;
    }

    NumberOfIntroRectanglesThisFrame = 0;

    RemoveScriptTextureDictionary();

    for (Counter = 0; Counter < 25; Counter++)
    {
        BuildingSwapArray[Counter].pBuilding = NULL;
        BuildingSwapArray[Counter].NewModelIndex = -1;
        BuildingSwapArray[Counter].OldModelIndex = -1;
    }

    for (Counter = 0; Counter < 20; Counter++)
    {
        InvisibilitySettingArray[Counter].pEntity = NULL;
    }

    ClearAllSuppressedCarModels();
    ClearAllVehicleModelsBlockedByScript();

    InitialiseAllConnectLodObjects();
    InitialiseSpecialAnimGroupsAttachedToCharModels();

    for (Counter = 0; Counter < 32; Counter++)
    {
        ScriptEffectSystemArray[Counter].bUsed = false;
        ScriptEffectSystemArray[Counter].ReferenceIndex = 1;
        ScriptEffectSystemArray[Counter].pFXSystem = NULL;
    }

    for (Counter = 0; Counter < 8; Counter++)
    {
        ScriptSearchLightArray[Counter].bUsed = false;
        ScriptSearchLightArray[Counter].bClipIfColliding = false;
        ScriptSearchLightArray[Counter].bRenderGroundLight = true;
        ScriptSearchLightArray[Counter].SearchLightState = SEARCHLIGHT_STATIONARY;
        ScriptSearchLightArray[Counter].ReferenceIndex = 1;
        ScriptSearchLightArray[Counter].SearchLightSource.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[Counter].SearchLightPointAt.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[Counter].Radius = 0.0f;
        ScriptSearchLightArray[Counter].SourceRadius = 0.0f;
        ScriptSearchLightArray[Counter].SearchLightPoint1.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[Counter].SearchLightPoint2.Set(0.0f, 0.0f, 0.0f);
        ScriptSearchLightArray[Counter].MoveSpeed = 0.0f;
        ScriptSearchLightArray[Counter].pSearchLightSourceEntity = NULL;
        ScriptSearchLightArray[Counter].pSearchLightTargetEntity = NULL;
        ScriptSearchLightArray[Counter].pSearchLightBase = NULL;
        ScriptSearchLightArray[Counter].pSearchLightHousing = NULL;
        ScriptSearchLightArray[Counter].pSearchLightBulb = NULL;
    }

    NumberOfScriptSearchLights = 0;

    for (Counter = 0; Counter < 20; Counter++)
    {
        ScriptCheckpointArray[Counter].bUsed = false;
        ScriptCheckpointArray[Counter].ReferenceIndex = 1;
        ScriptCheckpointArray[Counter].pCheckpoint = NULL;
    }

    NumberOfScriptCheckpoints = 0;

    for (Counter = 0; Counter < CTaskSequences::MAX_NUM_SEQUENCE_TASKS; Counter++)
    {
        ScriptSequenceTaskArray[Counter].bUsed = false;
        ScriptSequenceTaskArray[Counter].ReferenceIndex = 1;
    }

    CScripted2dEffects::Init();
    CTaskSequences::Init();
    CPedGroups::Init();
    CInformFriendsEventQueue::Init();
    CInformGroupEventQueue::Init();

    CDecisionMakerTypes::GetDecisionMakerTypes();
}

void CTheScripts::WipeLocalVariableMemoryForMissionScript()
{
    UInt32 loop;

    for (loop = 0; loop < 1024; loop++)
    {
        LocalVariablesForCurrentMission[loop] = 0;
    }
}

void CRunningScript::RemoveScriptFromList(CRunningScript **ppList)
{
    if (pPrevious)
        pPrevious->pNext = pNext;
    else
        *ppList = pNext;

    if (pNext)
        pNext->pPrevious = pPrevious;
}

void CRunningScript::AddScriptToList(CRunningScript **ppList)
{
    pNext = *ppList;
    pPrevious = NULL;

    if (*ppList)
        (*ppList)->pPrevious = this;

    *ppList = this;
}

void CRunningScript::GivePedScriptedTask(int32 iPedID, CTask *pTask, int32 CurrCommand)
{
    if (iPedID != -1)
    {
        CPed *pPed = CPools::GetPedPool().GetAt(iPedID);
        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
        CPed *pPedForBrain = NULL;
        if (ScriptBrainType == CScriptsForBrains::CODE_ATTRACTOR_PED ||
            ScriptBrainType == CScriptsForBrains::PED_GENERATOR_STREAMED ||
            ScriptBrainType == CScriptsForBrains::PED_STREAMED || ScriptBrainType == CScriptsForBrains::CODE_PED)
        {
            int32 *pLocalVariable = GetPointerToLocalVariable(0);
            pPedForBrain = CPools::GetPedPool().GetAt(*pLocalVariable);
        }

        if (pPed->m_nPedFlags.bHasAScriptBrain && pPedForBrain != pPed)
        {
            delete pTask;
            return;
        }

        if (pPedForBrain && ScriptBrainType == CScriptsForBrains::CODE_ATTRACTOR_PED)
        {
            if (CScriptedBrainTaskStore::SetTask(pPed, pTask))
            {
                const int iVacantSlot = CPedScriptedTaskRecord::GetVacantSlot();
                CPedScriptedTaskRecord::ms_scriptedTasks[iVacantSlot].SetAsAttractorScriptTask(pPed, CurrCommand,
                                                                                               pTask);
            }
        }
        else if (pPedGroup && !pPed->IsPlayer())
        {
            pPedGroup->GetGroupIntelligence()->SetScriptCommandTask(pPed, *pTask);
            const CTask *pTaskInGroup = pPedGroup->GetGroupIntelligence()->GetTaskScriptCommand(pPed);
            const int iVacantSlot = CPedScriptedTaskRecord::GetVacantSlot();
            CPedScriptedTaskRecord::ms_scriptedTasks[iVacantSlot].SetAsGroupTask(pPed, CurrCommand, pTaskInGroup);
            delete pTask;
        }
        else
        {
            CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTask, false);
            CEvent *pEvent = pPed->GetPedIntelligence()->AddEvent(event, false);
            if (pEvent)
            {
                const int iVacantSlot = CPedScriptedTaskRecord::GetVacantSlot();
                CPedScriptedTaskRecord::ms_scriptedTasks[iVacantSlot].Set(pPed, CurrCommand,
                                                                          (CEventScriptCommand *)pEvent);
            }
        }
    }
    else
    {
        CTaskSequences::ms_taskSequence[CTaskSequences::ms_iActiveSequence].AddTask(pTask);
    }
}

CRunningScript *CTheScripts::StartNewScript(UInt8 *pStartPC)
{
    CRunningScript *pNewOne;

    pNewOne = pIdleScripts;
    pNewOne->RemoveScriptFromList(&pIdleScripts);
    pNewOne->Init();
    pNewOne->PCPointer = pStartPC;
    pNewOne->AddScriptToList(&pActiveScripts);
    pNewOne->bActive = TRUE;
    return pNewOne;
}

// Equivalent: the protection rewrote the original: the 3-byte padding before the loop is gone, leaving its `jmp` going nowhere, and
// the 3 bytes saved are junk after the `ret`. Everything else is the same, 3 bytes earlier.
CRunningScript *CTheScripts::StartNewScript(UInt8 *pStartPC, UInt16 ScriptIndex)
{
    CRunningScript *pNewOne, *pScriptToUse;

    pScriptToUse = &ScriptsArray[ScriptIndex];
    pNewOne = pIdleScripts;
    while (pNewOne && pNewOne != pScriptToUse)
        pNewOne = pNewOne->pNext;

    if (pNewOne)
    {
        pNewOne->RemoveScriptFromList(&pIdleScripts);
        pNewOne->Init();
        pNewOne->PCPointer = pStartPC;
        pNewOne->AddScriptToList(&pActiveScripts);
        pNewOne->bActive = TRUE;
    }
    return pNewOne;
}

UInt16 CTheScripts::GetScriptIndexFromPointer(CRunningScript *pScript)
{
    UInt16 ScriptIndex = pScript - ScriptsArray;

    return ScriptIndex;
}

void CTheScripts::StartTestScript()
{
    StartNewScript(ScriptSpace);
}

bool8 CTheScripts::IsPlayerOnAMission()
{
    if (OnAMissionFlag && *(Int32 *)&ScriptSpace[OnAMissionFlag] == 1)
        return TRUE;

    return FALSE;
}

void CRunningScript::UpdatePC(Int32 NewPCValue)
{
    if (NewPCValue < 0)
        PCPointer = BaseAddressOfThisScript - NewPCValue;
    else
        PCPointer = &CTheScripts::ScriptSpace[NewPCValue];
}

bool CTheScripts::CheckScriptVersion(int32 nFileID, char *strFileName)
{
    return true;
}

bool CTheScripts::CheckStreamedScriptVersion(RwStream *pStream, char *strFileName)
{
    return true;
}

Bool8 CRunningScript::IsPedDead(CPed *pPed)
{
    if (pPed->GetPedState() == PED_DEAD || pPed->GetPedState() == PED_DIE || pPed->GetPedState() == PED_DIE_BY_STEALTH)
        return TRUE;

    return FALSE;
}

void CRunningScript::ShutdownThisScript()
{
    Int32 StreamedScriptIndex;
    UInt8 CurrentNumberOfUsers;
    int32 *pLocalVariable;

    bActive = FALSE;
    if (bIsThisAStreamedScript)
    {
        StreamedScriptIndex =
            CTheScripts::StreamedScripts.GetStreamedScriptWithThisStartAddress(BaseAddressOfThisScript);
        CurrentNumberOfUsers = CTheScripts::StreamedScripts.GetNumUsersOfStreamedScript(StreamedScriptIndex);
        CTheScripts::StreamedScripts.SetNumUsersOfStreamedScript(StreamedScriptIndex, CurrentNumberOfUsers - 1);
    }

    switch (ScriptBrainType)
    {
    case 0:
    case 2:
    case 3:
    case 5:
    {
        CPed *pPed;

        pLocalVariable = GetPointerToLocalVariable(0);
        pPed = CPools::GetPedPool().GetAt(*pLocalVariable);
        if (pPed)
        {
            pPed->m_nPedFlags.bHasAScriptBrain = false;
            if (ScriptBrainType == 5)
                CScriptedBrainTaskStore::SetTask(pPed, new CTaskSimpleFinishBrain());
        }
        break;
    }
    case 1:
    case 4:
    {
        CObject *pObject;

        pLocalVariable = GetPointerToLocalVariable(0);
        pObject = CPools::GetObjectPool().GetAt(*pLocalVariable);
        if (pObject)
            pObject->m_nObjectFlags.ScriptBrainStatus = CObject::OBJECT_SCRIPT_BRAIN_NOT_LOADED;
        break;
    }
    }
}

Bool8 CRunningScript::Process()
{
    if (EndOfScriptedCutscenePC)
    {
        if (CCutsceneMgr::IsCutsceneSkipButtonBeingPressed())
        {
            CHud::m_BigMessage[1][0] = 0;
            UpdatePC(EndOfScriptedCutscenePC);
            EndOfScriptedCutscenePC = 0;
            ActivateTime = 0;
        }
    }

    if (IsThisAMissionScript)
        DoDeatharrestCheck();

    if (ThisMustBeTheOnlyMissionRunning && CTheScripts::FailCurrentMission == 1)
    {
        while (StackDepth > 1)
            StackDepth--;

        if (StackDepth == 1)
        {
            StackDepth--;
            PCPointer = PCStack[StackDepth];
        }
    }

    CTheScripts::ReinitialiseSwitchStatementData();

    if (CTimer::GetTimeInMilliseconds() >= ActivateTime)
    {
        while (!ProcessOneCommand())
            ;
    }
    return FALSE;
}

Int8 CRunningScript::ProcessOneCommand()
{
    Int16 CurrentCommand;
    ScriptFunction fn;

    CTheScripts::CommandsExecuted++;
    CurrentCommand = CTheScripts::ReadInt16FromScript(PCPointer);
    NotForLatestExpression = (CurrentCommand & 0x8000) ? TRUE : FALSE;
    CurrentCommand &= 0x7FFF;

    fn = processCommandFuncs[CurrentCommand / 100];
    return (this->*fn)(CurrentCommand);
}

// PC has no 1234 test in WAIT, no mission replay in TERMINATE_THIS_SCRIPT, and START_NEW_SCRIPT only takes a
// non-negative address. Its float compares go through LatestCmpFlagResult, set by an if/else, where the int ones
// pass the compare straight to UpdateCompareFlag.
Int8 CRunningScript::ProcessCommands0To99(Int32 CurrCommand)
{
    Int32 PlayerIndex;
    Bool8 LatestCmpFlagResult;
    CVector TempCoors;
    float NewX, NewY, NewZ;
    Int32 *pGlobalVar, *pGlobalVar2;
    Int32 *pLocalVar, *pLocalVar2;

    switch (CurrCommand)
    {
    case 0:  // COMMAND_NOP
        return 0;
    case 1:  // COMMAND_WAIT
        CollectParameters(1);
        ActivateTime = CTimer::GetTimeInMilliseconds() + ScriptParams[0];
        return 1;
    case 2:  // COMMAND_GOTO
        CollectParameters(1);
        UpdatePC(ScriptParams[0]);
        return 0;
    case 3:  // COMMAND_SHAKE_CAM
        CollectParameters(1);
        CamShakeNoPos(&TheCamera, ScriptParams[0] * 0.001f);
        return 0;
    case 4:  // COMMAND_SET_VAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar = ScriptParams[0];
        return 0;
    case 5:  // COMMAND_SET_VAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar = *(float *)&ScriptParams[0];
        return 0;
    case 6:  // COMMAND_SET_LVAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar = ScriptParams[0];
        return 0;
    case 7:  // COMMAND_SET_LVAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar = *(float *)&ScriptParams[0];
        return 0;
    case 8:  // COMMAND_ADD_VAL_TO_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar += ScriptParams[0];
        return 0;
    case 9:  // COMMAND_ADD_VAL_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar += *(float *)&ScriptParams[0];
        return 0;
    case 10:  // COMMAND_ADD_VAL_TO_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar += ScriptParams[0];
        return 0;
    case 11:  // COMMAND_ADD_VAL_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar += *(float *)&ScriptParams[0];
        return 0;
    case 12:  // COMMAND_SUB_VAL_FROM_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar -= ScriptParams[0];
        return 0;
    case 13:  // COMMAND_SUB_VAL_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar -= *(float *)&ScriptParams[0];
        return 0;
    case 14:  // COMMAND_SUB_VAL_FROM_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar -= ScriptParams[0];
        return 0;
    case 15:  // COMMAND_SUB_VAL_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar -= *(float *)&ScriptParams[0];
        return 0;
    case 16:  // COMMAND_MULT_INT_VAR_BY_VAL
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar *= ScriptParams[0];
        return 0;
    case 17:  // COMMAND_MULT_FLOAT_VAR_BY_VAL
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar *= *(float *)&ScriptParams[0];
        return 0;
    case 18:  // COMMAND_MULT_INT_LVAR_BY_VAL
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar *= ScriptParams[0];
        return 0;
    case 19:  // COMMAND_MULT_FLOAT_LVAR_BY_VAL
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar *= *(float *)&ScriptParams[0];
        return 0;
    case 20:  // COMMAND_DIV_INT_VAR_BY_VAL
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar /= ScriptParams[0];
        return 0;
    case 21:  // COMMAND_DIV_FLOAT_VAR_BY_VAL
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar /= *(float *)&ScriptParams[0];
        return 0;
    case 22:  // COMMAND_DIV_INT_LVAR_BY_VAL
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar /= ScriptParams[0];
        return 0;
    case 23:  // COMMAND_DIV_FLOAT_LVAR_BY_VAL
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar /= *(float *)&ScriptParams[0];
        return 0;
    case 24:  // COMMAND_IS_INT_VAR_GREATER_THAN_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        UpdateCompareFlag(*pGlobalVar > ScriptParams[0]);
        return 0;
    case 25:  // COMMAND_IS_INT_LVAR_GREATER_THAN_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        UpdateCompareFlag(*pLocalVar > ScriptParams[0]);
        return 0;
    case 26:  // COMMAND_IS_NUMBER_GREATER_THAN_INT_VAR
        CollectParameters(1);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(ScriptParams[0] > *pGlobalVar);
        return 0;
    case 27:  // COMMAND_IS_NUMBER_GREATER_THAN_INT_LVAR
        CollectParameters(1);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(ScriptParams[0] > *pLocalVar);
        return 0;
    case 28:  // COMMAND_IS_INT_VAR_GREATER_THAN_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pGlobalVar > *pGlobalVar2);
        return 0;
    case 29:  // COMMAND_IS_INT_LVAR_GREATER_THAN_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pLocalVar > *pLocalVar2);
        return 0;
    case 30:  // COMMAND_IS_INT_VAR_GREATER_THAN_INT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pGlobalVar > *pLocalVar);
        return 0;
    case 31:  // COMMAND_IS_INT_LVAR_GREATER_THAN_INT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pLocalVar > *pGlobalVar);
        return 0;
    case 32:  // COMMAND_IS_FLOAT_VAR_GREATER_THAN_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        if (*(float *)pGlobalVar > *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 33:  // COMMAND_IS_FLOAT_LVAR_GREATER_THAN_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        if (*(float *)pLocalVar > *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 34:  // COMMAND_IS_NUMBER_GREATER_THAN_FLOAT_VAR
        CollectParameters(1);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)&ScriptParams[0] > *(float *)pGlobalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 35:  // COMMAND_IS_NUMBER_GREATER_THAN_FLOAT_LVAR
        CollectParameters(1);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)&ScriptParams[0] > *(float *)pLocalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 36:  // COMMAND_IS_FLOAT_VAR_GREATER_THAN_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)pGlobalVar > *(float *)pGlobalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 37:  // COMMAND_IS_FLOAT_LVAR_GREATER_THAN_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pLocalVar > *(float *)pLocalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 38:  // COMMAND_IS_FLOAT_VAR_GREATER_THAN_FLOAT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pGlobalVar > *(float *)pLocalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 39:  // COMMAND_IS_FLOAT_LVAR_GREATER_THAN_FLOAT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)pLocalVar > *(float *)pGlobalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 40:  // COMMAND_IS_INT_VAR_GREATER_OR_EQUAL_TO_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        UpdateCompareFlag(*pGlobalVar >= ScriptParams[0]);
        return 0;
    case 41:  // COMMAND_IS_INT_LVAR_GREATER_OR_EQUAL_TO_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        UpdateCompareFlag(*pLocalVar >= ScriptParams[0]);
        return 0;
    case 42:  // COMMAND_IS_NUMBER_GREATER_OR_EQUAL_TO_INT_VAR
        CollectParameters(1);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(ScriptParams[0] >= *pGlobalVar);
        return 0;
    case 43:  // COMMAND_IS_NUMBER_GREATER_OR_EQUAL_TO_INT_LVAR
        CollectParameters(1);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(ScriptParams[0] >= *pLocalVar);
        return 0;
    case 44:  // COMMAND_IS_INT_VAR_GREATER_OR_EQUAL_TO_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pGlobalVar >= *pGlobalVar2);
        return 0;
    case 45:  // COMMAND_IS_INT_LVAR_GREATER_OR_EQUAL_TO_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pLocalVar >= *pLocalVar2);
        return 0;
    case 46:  // COMMAND_IS_INT_VAR_GREATER_OR_EQUAL_TO_INT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pGlobalVar >= *pLocalVar);
        return 0;
    case 47:  // COMMAND_IS_INT_LVAR_GREATER_OR_EQUAL_TO_INT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pLocalVar >= *pGlobalVar);
        return 0;
    case 48:  // COMMAND_IS_FLOAT_VAR_GREATER_OR_EQUAL_TO_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        if (*(float *)pGlobalVar >= *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 49:  // COMMAND_IS_FLOAT_LVAR_GREATER_OR_EQUAL_TO_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        if (*(float *)pLocalVar >= *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 50:  // COMMAND_IS_NUMBER_GREATER_OR_EQUAL_TO_FLOAT_VAR
        CollectParameters(1);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)&ScriptParams[0] >= *(float *)pGlobalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 51:  // COMMAND_IS_NUMBER_GREATER_OR_EQUAL_TO_FLOAT_LVAR
        CollectParameters(1);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)&ScriptParams[0] >= *(float *)pLocalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 52:  // COMMAND_IS_FLOAT_VAR_GREATER_OR_EQUAL_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)pGlobalVar >= *(float *)pGlobalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 53:  // COMMAND_IS_FLOAT_LVAR_GREATER_OR_EQUAL_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pLocalVar >= *(float *)pLocalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 54:  // COMMAND_IS_FLOAT_VAR_GREATER_OR_EQUAL_TO_FLOAT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pGlobalVar >= *(float *)pLocalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 55:  // COMMAND_IS_FLOAT_LVAR_GREATER_OR_EQUAL_TO_FLOAT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)pLocalVar >= *(float *)pGlobalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 56:  // COMMAND_IS_INT_VAR_EQUAL_TO_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        UpdateCompareFlag(*pGlobalVar == ScriptParams[0]);
        return 0;
    case 57:  // COMMAND_IS_INT_LVAR_EQUAL_TO_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        UpdateCompareFlag(*pLocalVar == ScriptParams[0]);
        return 0;
    case 58:  // COMMAND_IS_INT_VAR_EQUAL_TO_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        UpdateCompareFlag(*pGlobalVar == *pGlobalVar2);
        return 0;
    case 59:  // COMMAND_IS_INT_LVAR_EQUAL_TO_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pLocalVar == *pLocalVar2);
        return 0;
    case 60:  // COMMAND_IS_INT_VAR_EQUAL_TO_INT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        UpdateCompareFlag(*pGlobalVar == *pLocalVar);
        return 0;
    case 66:  // COMMAND_IS_FLOAT_VAR_EQUAL_TO_NUMBER
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        if (*(float *)pGlobalVar == *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 67:  // COMMAND_IS_FLOAT_LVAR_EQUAL_TO_NUMBER
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        if (*(float *)pLocalVar == *(float *)&ScriptParams[0])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 68:  // COMMAND_IS_FLOAT_VAR_EQUAL_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        if (*(float *)pGlobalVar == *(float *)pGlobalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 69:  // COMMAND_IS_FLOAT_LVAR_EQUAL_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pLocalVar == *(float *)pLocalVar2)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 70:  // COMMAND_IS_FLOAT_VAR_EQUAL_TO_FLOAT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        if (*(float *)pGlobalVar == *(float *)pLocalVar)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 77:  // COMMAND_GOTO_IF_FALSE
        CollectParameters(1);
        if (!CmpFlag)
            UpdatePC(ScriptParams[0]);
        return 0;
    case 78:  // COMMAND_TERMINATE_THIS_SCRIPT
        if (ThisMustBeTheOnlyMissionRunning)
            CTheScripts::bAlreadyRunningAMissionScript = FALSE;
        RemoveScriptFromList(&CTheScripts::pActiveScripts);
        AddScriptToList(&CTheScripts::pIdleScripts);
        ShutdownThisScript();
        return 1;
    case 79:  // COMMAND_START_NEW_SCRIPT
    {
        CRunningScript *pNewOne;
        Int32 NewScriptStartIndex;

        CollectParameters(1);
        if (ScriptParams[0] >= 0)
            NewScriptStartIndex = ScriptParams[0];
        pNewOne = CTheScripts::StartNewScript(&CTheScripts::ScriptSpace[NewScriptStartIndex]);
        ReadParametersForNewlyStartedScript(pNewOne);
        return 0;
    }
    case 80:  // COMMAND_GOSUB
        CollectParameters(1);
        PCStack[StackDepth++] = PCPointer;
        UpdatePC(ScriptParams[0]);
        return 0;
    case 81:  // COMMAND_RETURN
        PCPointer = PCStack[--StackDepth];
        return 0;
    case 82:  // COMMAND_LINE
        CollectParameters(6);
        return 0;
    case 83:  // COMMAND_CREATE_PLAYER
        CollectParameters(4);
        PlayerIndex = ScriptParams[0];
        if (!CStreaming::HasModelLoaded(0))
        {
            CStreaming::RequestSpecialModel(0, "player",
                                            STRFLAG_DONTDELETE | STRFLAG_FORCE_LOAD | STRFLAG_PRIORITY_LOAD);
            CStreaming::LoadAllRequestedModels(true);
        }
        CPlayerPed::SetupPlayerPed(PlayerIndex);
        CWorld::Players[PlayerIndex].pPed->SetCharCreatedBy(MISSION_CHAR);
        CPlayerPed::DeactivatePlayerPed(PlayerIndex);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        NewZ += CWorld::Players[PlayerIndex].pPed->GetDistanceFromCentreOfMassToBaseOfModel();
        CWorld::Players[PlayerIndex].pPed->SetPosition(NewX, NewY, NewZ);
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), CWorld::Players[PlayerIndex].pPed);
        CPlayerPed::ReactivatePlayerPed(PlayerIndex);
        ScriptParams[0] = PlayerIndex;
        StoreParameters(1);
        CWorld::Players[PlayerIndex].pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimplePlayerOnFoot(), false);
        return 0;
    case 88:  // COMMAND_ADD_INT_VAR_TO_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar += *pGlobalVar2;
        return 0;
    case 89:  // COMMAND_ADD_FLOAT_VAR_TO_FLOAT_VAR
        // FAKEMATCH (#1118): Android's pGlobalVar and pGlobalVar2 load the source first, the other way round from the original
        pLocalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar += *(float *)pLocalVar2;
        return 0;
    case 90:  // COMMAND_ADD_INT_LVAR_TO_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar += *pLocalVar2;
        return 0;
    case 91:  // COMMAND_ADD_FLOAT_LVAR_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar += *(float *)pLocalVar2;
        return 0;
    case 92:  // COMMAND_ADD_INT_VAR_TO_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar += *pGlobalVar;
        return 0;
    case 93:  // COMMAND_ADD_FLOAT_VAR_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar += *(float *)pGlobalVar;
        return 0;
    case 94:  // COMMAND_ADD_INT_LVAR_TO_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar += *pLocalVar;
        return 0;
    case 95:  // COMMAND_ADD_FLOAT_LVAR_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar += *(float *)pLocalVar;
        return 0;
    case 96:  // COMMAND_SUB_INT_VAR_FROM_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar -= *pGlobalVar2;
        return 0;
    case 97:  // COMMAND_SUB_FLOAT_VAR_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar -= *(float *)pGlobalVar2;
        return 0;
    case 98:  // COMMAND_SUB_INT_LVAR_FROM_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar -= *pLocalVar2;
        return 0;
    case 99:  // COMMAND_SUB_FLOAT_LVAR_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar -= *(float *)pLocalVar2;
        return 0;
    }
    return -1;
}


#ifdef NONMATCHING
// The same instructions but for registers and one frame slot. The original's frame is 0x38 bytes, ours 0x44: IS_POINT_ON_SCREEN's
// CVector temporary shares CREATE_CHAR's and CREATE_CAR's slot in the original, where cl gives it one of its own
// (a block, an if/else, a named local or a plain assignment changed nothing). From GET_CHAR_COORDINATES on the scratch
// registers are rotated: the original copies the position once after the join, x, y and z in ecx, edx and eax, and stores
// ScriptParams from them, where Android's if/else copies it on each path and reloads (a ternary of the two positions
// gives the single copy, but loads x into edx and reloads it). PC has no division-by-zero test in DIV_INT_LVAR_BY_INT_LVAR,
// no SaveGameStateType test in CREATE_CAR, no mission replay or WUZ1_DA/GAR2_10 tests in the PRINT commands, and its
// subtitle test reads FrontEndMenuManager.
// Also tried (nslot, 2026-11-12): braces round CREATE_CHAR's or CREATE_CAR's case, TempCoors set by component, the
// compare flag assigned straight from IsSphereVisible: the frame stays 0x44. The extra 12 bytes are
// IS_POINT_ON_SCREEN's temporary: passing TempCoors there (assigned first) gives the original's 0x38 frame, but then
// CREATE_CHAR's NewX and NewY change slots and the copies differ, so the original's temporary is a different one.
Int8 CRunningScript::ProcessCommands100To199(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CPed *pPed;
    CVehicle *pVehicle;
    CVector TempCoors;
    char *pString;
    Char TextLabel[10];
    CVehicle *pNewVehicle;
    float NewX, NewY, NewZ;
    float CentreZ;
    Int32 *pGlobalVar, *pGlobalVar2;
    Int32 *pLocalVar, *pLocalVar2;

    switch (CurrCommand)
    {
    case 100:  // COMMAND_SUB_INT_VAR_FROM_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar -= *pGlobalVar;
        return 0;
    case 101:  // COMMAND_SUB_FLOAT_VAR_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar -= *(float *)pGlobalVar;
        return 0;
    case 102:  // COMMAND_SUB_INT_LVAR_FROM_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar -= *pLocalVar;
        return 0;
    case 103:  // COMMAND_SUB_FLOAT_LVAR_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar -= *(float *)pLocalVar;
        return 0;
    case 104:  // COMMAND_MULT_INT_VAR_BY_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar *= *pGlobalVar2;
        return 0;
    case 105:  // COMMAND_MULT_FLOAT_VAR_BY_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar *= *(float *)pGlobalVar2;
        return 0;
    case 106:  // COMMAND_MULT_INT_LVAR_BY_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar *= *pLocalVar2;
        return 0;
    case 107:  // COMMAND_MULT_FLOAT_LVAR_BY_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar *= *(float *)pLocalVar2;
        return 0;
    case 108:  // COMMAND_MULT_INT_VAR_BY_INT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar *= *pLocalVar;
        return 0;
    case 109:  // COMMAND_MULT_FLOAT_VAR_BY_FLOAT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar *= *(float *)pLocalVar;
        return 0;
    case 110:  // COMMAND_MULT_INT_LVAR_BY_INT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar *= *pGlobalVar;
        return 0;
    case 111:  // COMMAND_MULT_FLOAT_LVAR_BY_FLOAT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar *= *(float *)pGlobalVar;
        return 0;
    case 112:  // COMMAND_DIV_INT_VAR_BY_INT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar /= *pGlobalVar2;
        return 0;
    case 113:  // COMMAND_DIV_FLOAT_VAR_BY_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar /= *(float *)pGlobalVar2;
        return 0;
    case 114:  // COMMAND_DIV_INT_LVAR_BY_INT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar /= *pLocalVar2;
        return 0;
    case 115:  // COMMAND_DIV_FLOAT_LVAR_BY_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar /= *(float *)pLocalVar2;
        return 0;
    case 116:  // COMMAND_DIV_INT_VAR_BY_INT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar /= *pLocalVar;
        return 0;
    case 117:  // COMMAND_DIV_FLOAT_VAR_BY_FLOAT_LVAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar /= *(float *)pLocalVar;
        return 0;
    case 118:  // COMMAND_DIV_INT_LVAR_BY_INT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar /= *pGlobalVar;
        return 0;
    case 119:  // COMMAND_DIV_FLOAT_LVAR_BY_FLOAT_VAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar /= *(float *)pGlobalVar;
        return 0;
    case 120:  // COMMAND_ADD_TIMED_VAL_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar += *(float *)&ScriptParams[0] * CTimer::GetTimeStep();
        return 0;
    case 121:  // COMMAND_ADD_TIMED_VAL_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar += *(float *)&ScriptParams[0] * CTimer::GetTimeStep();
        return 0;
    case 122:  // COMMAND_ADD_TIMED_FLOAT_VAR_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar += *(float *)pGlobalVar2 * CTimer::GetTimeStep();
        return 0;
    case 123:  // COMMAND_ADD_TIMED_FLOAT_LVAR_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar += *(float *)pLocalVar2 * CTimer::GetTimeStep();
        return 0;
    case 124:  // COMMAND_ADD_TIMED_FLOAT_VAR_TO_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar += *(float *)pGlobalVar * CTimer::GetTimeStep();
        return 0;
    case 125:  // COMMAND_ADD_TIMED_FLOAT_LVAR_TO_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar += *(float *)pLocalVar * CTimer::GetTimeStep();
        return 0;
    case 126:  // COMMAND_SUB_TIMED_VAL_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *(float *)pGlobalVar -= *(float *)&ScriptParams[0] * CTimer::GetTimeStep();
        return 0;
    case 127:  // COMMAND_SUB_TIMED_VAL_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *(float *)pLocalVar -= *(float *)&ScriptParams[0] * CTimer::GetTimeStep();
        return 0;
    case 128:  // COMMAND_SUB_TIMED_FLOAT_VAR_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar -= *(float *)pGlobalVar2 * CTimer::GetTimeStep();
        return 0;
    case 129:  // COMMAND_SUB_TIMED_FLOAT_LVAR_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar -= *(float *)pLocalVar2 * CTimer::GetTimeStep();
        return 0;
    case 130:  // COMMAND_SUB_TIMED_FLOAT_VAR_FROM_FLOAT_LVAR
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar -= *(float *)pGlobalVar * CTimer::GetTimeStep();
        return 0;
    case 131:  // COMMAND_SUB_TIMED_FLOAT_LVAR_FROM_FLOAT_VAR
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar -= *(float *)pLocalVar * CTimer::GetTimeStep();
        return 0;
    case 132:  // COMMAND_SET_VAR_INT_TO_VAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar = *pGlobalVar2;
        return 0;
    case 133:  // COMMAND_SET_LVAR_INT_TO_LVAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar = *pLocalVar2;
        return 0;
    case 134:  // COMMAND_SET_VAR_FLOAT_TO_VAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar = *pGlobalVar2;
        return 0;
    case 135:  // COMMAND_SET_LVAR_FLOAT_TO_LVAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar = *pLocalVar2;
        return 0;
    case 136:  // COMMAND_SET_VAR_FLOAT_TO_LVAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar = *pLocalVar;
        return 0;
    case 137:  // COMMAND_SET_LVAR_FLOAT_TO_VAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar = *pGlobalVar;
        return 0;
    case 138:  // COMMAND_SET_VAR_INT_TO_LVAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar = *pLocalVar;
        return 0;
    case 139:  // COMMAND_SET_LVAR_INT_TO_VAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar = *pGlobalVar;
        return 0;
    case 140:  // COMMAND_CSET_VAR_INT_TO_VAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar = (Int32) * (float *)pGlobalVar2;
        return 0;
    case 141:  // COMMAND_CSET_VAR_FLOAT_TO_VAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pGlobalVar2 = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar = (float)*pGlobalVar2;
        return 0;
    case 142:  // COMMAND_CSET_LVAR_INT_TO_VAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pLocalVar = (Int32) * (float *)pGlobalVar;
        return 0;
    case 143:  // COMMAND_CSET_LVAR_FLOAT_TO_VAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pLocalVar = (float)*pGlobalVar;
        return 0;
    case 144:  // COMMAND_CSET_VAR_INT_TO_LVAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pGlobalVar = (Int32) * (float *)pLocalVar;
        return 0;
    case 145:  // COMMAND_CSET_VAR_FLOAT_TO_LVAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pGlobalVar = (float)*pLocalVar;
        return 0;
    case 146:  // COMMAND_CSET_LVAR_INT_TO_LVAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar = (Int32) * (float *)pLocalVar2;
        return 0;
    case 147:  // COMMAND_CSET_LVAR_FLOAT_TO_LVAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        pLocalVar2 = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar = (float)*pLocalVar2;
        return 0;
    case 148:  // COMMAND_ABS_VAR_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar = ABS(*pGlobalVar);
        return 0;
    case 149:  // COMMAND_ABS_LVAR_INT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *pLocalVar = ABS(*pLocalVar);
        return 0;
    case 150:  // COMMAND_ABS_VAR_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *(float *)pGlobalVar = ABS(*(float *)pGlobalVar);
        return 0;
    case 151:  // COMMAND_ABS_LVAR_FLOAT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        *(float *)pLocalVar = ABS(*(float *)pLocalVar);
        return 0;
    case 152:  // COMMAND_GENERATE_RANDOM_FLOAT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        // three numbers are drawn and thrown away first
        CGeneral::GetRandomNumber();
        CGeneral::GetRandomNumber();
        CGeneral::GetRandomNumber();
        *(float *)pGlobalVar = CGeneral::GetRandomNumber() / 65536.0f;
        return 0;
    case 153:  // COMMAND_GENERATE_RANDOM_INT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        *pGlobalVar = CGeneral::GetRandomNumber();
        return 0;
    case 154:  // COMMAND_CREATE_CHAR
        CollectParameters(5);
        GetCorrectPedModelIndexForEmergencyServiceType(ScriptParams[0], &ScriptParams[1]);
        if (ScriptParams[0] == PEDTYPE_COP)
            pPed = new CCopPed((eCopType)ScriptParams[1]);
        else if (ScriptParams[0] == PEDTYPE_MEDIC || ScriptParams[0] == PEDTYPE_FIRE)
            pPed = new CEmergencyPed(ScriptParams[0], ScriptParams[1]);
        else
            pPed = new CCivilianPed((ePedType)ScriptParams[0], ScriptParams[1]);
        pPed->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleStandStill(999999, true, false, 8.0f), false);
        pPed->SetCharCreatedBy(MISSION_CHAR);
        pPed->m_nPedFlags.bAllowMedicsToReviveMe = false;
        NewX = *(float *)&ScriptParams[2];
        NewY = *(float *)&ScriptParams[3];
        NewZ = *(float *)&ScriptParams[4];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        NewZ += 1.0f;
        TempCoors = CVector(NewX, NewY, NewZ);
        pPed->SetPosition(TempCoors);
        pPed->SetOrientation(0.0f, 0.0f, 0.0f);
        CTheScripts::ClearSpaceForMissionEntity(TempCoors, pPed);
        if (IsThisAMissionScript)
            pPed->m_nFlags.bIsStaticWaitingForCollision = true;
        CWorld::Add(pPed);
        CPopulation::ms_nTotalMissionPeds++;
        ScriptParams[0] = CPools::GetPedPool().GetIndex(pPed);
        StoreParameters(1);
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_CHAR);
        return 0;
    case 155:  // COMMAND_DELETE_CHAR
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        CTheScripts::RemoveThisPed(pPed);
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.RemoveEntityFromList(ScriptParams[0], CLEANUP_CHAR);
        return 0;
    case 160:  // COMMAND_GET_CHAR_COORDINATES
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            TempCoors = pPed->m_pMyVehicle->GetPosition();
        else
            TempCoors = pPed->GetPosition();
        *(float *)&ScriptParams[0] = TempCoors.x;
        *(float *)&ScriptParams[1] = TempCoors.y;
        *(float *)&ScriptParams[2] = TempCoors.z;
        StoreParameters(3);
        return 0;
    case 161:  // COMMAND_SET_CHAR_COORDINATES
        CollectParameters(4);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        SetCharCoordinates(pPed, NewX, NewY, NewZ, true, true);
        return 0;
    case 163:  // COMMAND_IS_CHAR_IN_AREA_2D
        CollectParameters(6);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (pVehicle)
            LatestCmpFlagResult =
                pVehicle->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2],
                                       *(float *)&ScriptParams[3], *(float *)&ScriptParams[4]) != FALSE;
        else
            LatestCmpFlagResult = pPed->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2],
                                                     *(float *)&ScriptParams[3], *(float *)&ScriptParams[4]) != FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        // the last parameter highlights the area; this script's address plus the command's identifies it
        if (ScriptParams[5])
            CTheScripts::HighlightImportantArea((UInt32)this + (UInt32)PCPointer, *(float *)&ScriptParams[1],
                                                *(float *)&ScriptParams[2], *(float *)&ScriptParams[3],
                                                *(float *)&ScriptParams[4], -100.0f);
        return 0;
    case 164:  // COMMAND_IS_CHAR_IN_AREA_3D
        CollectParameters(8);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (pVehicle)
            LatestCmpFlagResult =
                pVehicle->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2],
                                                 *(float *)&ScriptParams[3], *(float *)&ScriptParams[4],
                                                 *(float *)&ScriptParams[5], *(float *)&ScriptParams[6]) != FALSE;
        else
            LatestCmpFlagResult = pPed->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2],
                                                     *(float *)&ScriptParams[3], *(float *)&ScriptParams[4],
                                                     *(float *)&ScriptParams[5], *(float *)&ScriptParams[6]) != FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        if (ScriptParams[7])
        {
            CentreZ = (*(float *)&ScriptParams[3] + *(float *)&ScriptParams[6]) * 0.5f;
            CTheScripts::HighlightImportantArea((UInt32)this + (UInt32)PCPointer, *(float *)&ScriptParams[1],
                                                *(float *)&ScriptParams[2], *(float *)&ScriptParams[4],
                                                *(float *)&ScriptParams[5], CentreZ);
        }
        return 0;
    case 165:  // COMMAND_CREATE_CAR
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        pNewVehicle = CCarCtrl::CreateCarForScript(ScriptParams[0], CVector(NewX, NewY, NewZ), IsThisAMissionScript);
        ScriptParams[0] = CPools::GetVehiclePool().GetIndex(pNewVehicle);
        StoreParameters(1);
        return 0;
    case 166:  // COMMAND_DELETE_CAR
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle)
        {
            CWorld::Remove(pVehicle);
            CWorld::RemoveReferencesToDeletedObject(pVehicle);
            delete pVehicle;
        }
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.RemoveEntityFromList(ScriptParams[0], CLEANUP_CAR);
        return 0;
    case 167:  // COMMAND_CAR_GOTO_COORDINATES
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        NewZ += pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
        if (CCarCtrl::JoinCarWithRoadSystemGotoCoors(pVehicle, CVector(NewX, NewY, NewZ), false, false))
            pVehicle->AutoPilot.SetMission(CAutoPilot::MISSION_GOTOCOORDINATES_STRAIGHTLINE);
        else
            pVehicle->AutoPilot.SetMission(CAutoPilot::MISSION_GOTOCOORDINATES);
        pVehicle->SetStatus(STATUS_PHYSICS);
        pVehicle->SetEngineOn(true);
        pVehicle->AutoPilot.CruiseSpeed = MAX(pVehicle->AutoPilot.CruiseSpeed, 1);
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        return 0;
    case 168:  // COMMAND_CAR_WANDER_RANDOMLY
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        CCarCtrl::JoinCarWithRoadSystem(pVehicle);
        pVehicle->AutoPilot.SetMission(CAutoPilot::MISSION_CRUISE);
        pVehicle->SetEngineOn(true);
        pVehicle->AutoPilot.CruiseSpeed = MAX(pVehicle->AutoPilot.CruiseSpeed, 1);
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        return 0;
    case 169:  // COMMAND_CAR_SET_IDLE
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.SetMission(CAutoPilot::MISSION_NONE);
        return 0;
    case 170:  // COMMAND_GET_CAR_COORDINATES
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        TempCoors = pVehicle->GetPosition();
        *(float *)&ScriptParams[0] = TempCoors.x;
        *(float *)&ScriptParams[1] = TempCoors.y;
        *(float *)&ScriptParams[2] = TempCoors.z;
        StoreParameters(3);
        return 0;
    case 171:  // COMMAND_SET_CAR_COORDINATES
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        CCarCtrl::SetCoordsOfScriptCar(pVehicle, NewX, NewY, NewZ, false, true);
        return 0;
    case 173:  // COMMAND_SET_CAR_CRUISE_SPEED
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.CruiseSpeed = *(float *)&ScriptParams[1];
        pVehicle->AutoPilot.CruiseSpeed =
            MIN((float)pVehicle->AutoPilot.CruiseSpeed, pVehicle->pHandling->Transmission.m_fMaxFlatVelocity * 60.0f);
        return 0;
    case 174:  // COMMAND_SET_CAR_DRIVING_STYLE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.DrivingMode = ScriptParams[1];
        return 0;
    case 175:  // COMMAND_SET_CAR_MISSION
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.SetMission(ScriptParams[1]);
        pVehicle->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds();
        pVehicle->SetEngineOn(true);
        return 0;
    case 176:  // COMMAND_IS_CAR_IN_AREA_2D
        CollectParameters(6);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2], *(float *)&ScriptParams[3],
                                   *(float *)&ScriptParams[4]))
            LatestCmpFlagResult = true;
        else
            LatestCmpFlagResult = false;
        UpdateCompareFlag(LatestCmpFlagResult);
        if (ScriptParams[5])
            CTheScripts::HighlightImportantArea((UInt32)this + (UInt32)PCPointer, *(float *)&ScriptParams[1],
                                                *(float *)&ScriptParams[2], *(float *)&ScriptParams[3],
                                                *(float *)&ScriptParams[4], -100.0f);
        return 0;
    case 177:  // COMMAND_IS_CAR_IN_AREA_3D
        CollectParameters(8);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle->IsWithinArea(*(float *)&ScriptParams[1], *(float *)&ScriptParams[2], *(float *)&ScriptParams[3],
                                   *(float *)&ScriptParams[4], *(float *)&ScriptParams[5], *(float *)&ScriptParams[6]))
            LatestCmpFlagResult = true;
        else
            LatestCmpFlagResult = false;
        UpdateCompareFlag(LatestCmpFlagResult);
        if (ScriptParams[7])
        {
            CentreZ = (*(float *)&ScriptParams[3] + *(float *)&ScriptParams[6]) * 0.5f;
            CTheScripts::HighlightImportantArea((UInt32)this + (UInt32)PCPointer, *(float *)&ScriptParams[1],
                                                *(float *)&ScriptParams[2], *(float *)&ScriptParams[4],
                                                *(float *)&ScriptParams[5], CentreZ);
        }
        return 0;
    case 186:  // COMMAND_PRINT_BIG
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CollectParameters(2);
        CMessages::AddBigMessage(pString, ScriptParams[0], ScriptParams[1] - 1);
        return 0;
    case 187:  // COMMAND_PRINT
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CollectParameters(2);
        // "~z~" lines are subtitles: shown only when they're switched on
        if (!pString || pString[0] != '~' || pString[1] != 'z' || pString[2] != '~' ||
            FrontEndMenuManager.m_PrefsShowSubtitles)
            CMessages::AddMessage(pString, ScriptParams[0], ScriptParams[1],
                                  CTheScripts::bAddNextMessageToPreviousBriefs != FALSE);
        CTheScripts::bAddNextMessageToPreviousBriefs = true;
        return 0;
    case 188:  // COMMAND_PRINT_NOW
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CollectParameters(2);
        // "~z~" lines are subtitles: shown only when they're switched on
        if (!pString || pString[0] != '~' || pString[1] != 'z' || pString[2] != '~' ||
            FrontEndMenuManager.m_PrefsShowSubtitles)
            CMessages::AddMessageJumpQ(pString, ScriptParams[0], ScriptParams[1],
                                       CTheScripts::bAddNextMessageToPreviousBriefs != FALSE);
        CTheScripts::bAddNextMessageToPreviousBriefs = true;
        return 0;
    case 190:  // COMMAND_CLEAR_PRINTS
        CMessages::ClearMessages(false);
        return 0;
    case 191:  // COMMAND_GET_TIME_OF_DAY
        ScriptParams[0] = CClock::GetGameClockHours();
        ScriptParams[1] = CClock::GetGameClockMinutes();
        StoreParameters(2);
        return 0;
    case 192:  // COMMAND_SET_TIME_OF_DAY
        CollectParameters(2);
        CClock::SetGameClock(ScriptParams[0], ScriptParams[1], 0);
        return 0;
    case 193:  // COMMAND_GET_MINUTES_TO_TIME_OF_DAY
        CollectParameters(2);
        ScriptParams[0] = CClock::GetGameClockMinutesUntil(ScriptParams[0], ScriptParams[1]);
        StoreParameters(1);
        return 0;
    case 194:  // COMMAND_IS_POINT_ON_SCREEN
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        LatestCmpFlagResult = FALSE;
        if (TheCamera.IsSphereVisible(CVector(NewX, NewY, NewZ), *(float *)&ScriptParams[3]))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 195:  // COMMAND_DEBUG_ON
        return 0;
    case 196:  // COMMAND_DEBUG_OFF
        return 0;
    }
    return -1;
}
#endif


#ifdef NONMATCHING
// 0xadc bytes against the original's 0xb20, the same code but for registers and tails. STORE_CAR_CHAR_IS_IN's vehicle
// and new index (ebp and ebx in the original) and CREATE_CHAR_INSIDE_CAR's vehicle and -1 (ebx and ebp) come out the
// other way round, whatever variable or declaration order holds them. The original keeps its own copy of the
// `mov [esp + 0x50]; push; call UpdateCompareFlag` tail in IS_CHAR_IN_CAR, IS_CHAR_IN_MODEL, IS_SCORE_GREATER,
// IS_CHAR_DEAD and IS_CAR_DEAD, where cl merges them into other cases' tails, and IS_WANTED_LEVEL_GREATER and
// IS_PLAYER_PRESSING_HORN store the flag and then push ecx without loading it (an if/else, an assignment and Android's
// direct UpdateCompareFlag all reload it). ADD_SCORE goes through pPlayer, which Android declares and never uses. The
// crack also rewrote the shared epilogue's `mov fs:[0], ecx` (469dc7). PC's LAUNCH_MISSION keeps no pointer to the
// script, and SetVehicleCreatedBy takes one argument.
Int8 CRunningScript::ProcessCommands200To299(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle;
    CVehicle *pVehicle2;
    CPlayerInfo *pPlayer;
    CVector TempCoors;
    CPed *pPed;
    CObject *pObj;
    Int16 ButtonState;
    float NewX, NewY, NewZ;
    Int32 ArrayIndex;
    Int32 NewStoreVehicleIndex;
    CVehicle *pOldStoreVehicle;

    switch (CurrCommand)
    {
    case 214:  // COMMAND_AND_OR
        // 0: a single condition follows; 1-8: two to nine conditions, all of which must hold; 21-28: two to nine, any
        // of which must hold. CmpFlag starts at the identity of the operation
        CollectParameters(1);
        AndOrState = ScriptParams[0];
        if (AndOrState == 0)
        {
            CmpFlag = FALSE;
        }
        else if (AndOrState >= 1 && AndOrState <= 8)
        {
            CmpFlag = TRUE;
            AndOrState += 1;
        }
        else if (AndOrState >= 21 && AndOrState <= 28)
        {
            CmpFlag = FALSE;
            AndOrState += 1;
        }
        return 0;
    case 215:  // COMMAND_LAUNCH_MISSION
        CollectParameters(1);
        CTheScripts::StartNewScript(&CTheScripts::ScriptSpace[ScriptParams[0]]);
        return 0;
    case 216:  // COMMAND_MISSION_HAS_FINISHED
        if (IsThisAMissionScript)
        {
            CTheScripts::MissionCleanUp.Process();
        }
        return 0;
    case 217:  // COMMAND_STORE_CAR_CHAR_IS_IN
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        NewStoreVehicleIndex = CPools::GetVehiclePool().GetIndex(pVehicle);
        if (NewStoreVehicleIndex != CTheScripts::StoreVehicleIndex)
        {
            if (IsThisAMissionScript)
            {
                pOldStoreVehicle = CPools::GetVehiclePool().GetAt(CTheScripts::StoreVehicleIndex);
                if (pOldStoreVehicle)
                {
                    CCarCtrl::RemoveFromInterestingVehicleList(pOldStoreVehicle);
                    if (pOldStoreVehicle->GetVehicleCreatedBy() == MISSION_VEHICLE &&
                        CTheScripts::StoreVehicleWasRandom)
                    {
                        pOldStoreVehicle->SetVehicleCreatedBy(RANDOM_VEHICLE);
                        pOldStoreVehicle->m_nVehicleFlags.bIsLocked = false;
                        CTheScripts::MissionCleanUp.RemoveEntityFromList(CTheScripts::StoreVehicleIndex, CLEANUP_CAR);
                    }
                }
                CTheScripts::StoreVehicleIndex = NewStoreVehicleIndex;
                switch (pVehicle->GetVehicleCreatedBy())
                {
                case RANDOM_VEHICLE:
                    pVehicle->SetVehicleCreatedBy(MISSION_VEHICLE);
                    CTheScripts::StoreVehicleWasRandom = TRUE;
                    CTheScripts::MissionCleanUp.AddEntityToList(CTheScripts::StoreVehicleIndex, CLEANUP_CAR);
                    break;
                case PARKED_VEHICLE:
                    pVehicle->SetVehicleCreatedBy(MISSION_VEHICLE);
                    CTheScripts::StoreVehicleWasRandom = TRUE;
                    CTheScripts::MissionCleanUp.AddEntityToList(CTheScripts::StoreVehicleIndex, CLEANUP_CAR);
                    break;
                case MISSION_VEHICLE:
                case PERMANENT_VEHICLE:
                    CTheScripts::StoreVehicleWasRandom = FALSE;
                    break;
                }
            }
        }
        ScriptParams[0] = CTheScripts::StoreVehicleIndex;
        StoreParameters(1);
        return 0;
    case 219:  // COMMAND_IS_CHAR_IN_CAR
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle2 = pPed->m_pMyVehicle;
        else
            pVehicle2 = NULL;
        if (pVehicle2 && pVehicle2 == pVehicle)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 221:  // COMMAND_IS_CHAR_IN_MODEL
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (pVehicle && pVehicle->m_nModelIndex == ScriptParams[1])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 223:  // COMMAND_IS_CHAR_IN_ANY_CAR
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 225:  // COMMAND_IS_BUTTON_PRESSED
        CollectParameters(2);
        if (GetPadState(ScriptParams[0], ScriptParams[1]) && !CPad::GetPad(0)->JustOutOfFrontEnd)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 226:  // COMMAND_GET_PAD_STATE
        CollectParameters(2);
        ButtonState = GetPadState(ScriptParams[0], ScriptParams[1]);
        ScriptParams[0] = ButtonState;
        StoreParameters(1);
        return 0;
    case 236:  // COMMAND_LOCATE_CHAR_ANY_MEANS_2D
    case 237:  // COMMAND_LOCATE_CHAR_ON_FOOT_2D
    case 238:  // COMMAND_LOCATE_CHAR_IN_CAR_2D
    case 239:  // COMMAND_LOCATE_STOPPED_CHAR_ANY_MEANS_2D
    case 240:  // COMMAND_LOCATE_STOPPED_CHAR_ON_FOOT_2D
    case 241:  // COMMAND_LOCATE_STOPPED_CHAR_IN_CAR_2D
        LocateCharCommand(CurrCommand);
        return 0;
    case 242:  // COMMAND_LOCATE_CHAR_ANY_MEANS_CHAR_2D
    case 243:  // COMMAND_LOCATE_CHAR_ON_FOOT_CHAR_2D
    case 244:  // COMMAND_LOCATE_CHAR_IN_CAR_CHAR_2D
        LocateCharCharCommand(CurrCommand);
        return 0;
    case 254:  // COMMAND_LOCATE_CHAR_ANY_MEANS_3D
    case 255:  // COMMAND_LOCATE_CHAR_ON_FOOT_3D
    case 256:  // COMMAND_LOCATE_CHAR_IN_CAR_3D
    case 257:  // COMMAND_LOCATE_STOPPED_CHAR_ANY_MEANS_3D
    case 258:  // COMMAND_LOCATE_STOPPED_CHAR_ON_FOOT_3D
    case 259:  // COMMAND_LOCATE_STOPPED_CHAR_IN_CAR_3D
        LocateCharCommand(CurrCommand);
        return 0;
    case 260:  // COMMAND_LOCATE_CHAR_ANY_MEANS_CHAR_3D
    case 261:  // COMMAND_LOCATE_CHAR_ON_FOOT_CHAR_3D
    case 262:  // COMMAND_LOCATE_CHAR_IN_CAR_CHAR_3D
        LocateCharCharCommand(CurrCommand);
        return 0;
    case 263:  // COMMAND_CREATE_OBJECT
    {
        CollectParameters(4);
        Int32 ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        CBaseModelInfo *pModel = CModelInfo::GetModelInfo(ModelIndex);
        pModel->SetAlpha(255);
        CObject *pObject = CObject::Create(ModelIndex, false);
        if (bIsThisAStreamedScript || ScriptBrainType != -1)
            pObject->ObjectCreatedBy = MISSION_BRAIN_OBJECT;
        else
            pObject->ObjectCreatedBy = MISSION_OBJECT;
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        NewZ += pObject->GetDistanceFromCentreOfMassToBaseOfModel();
        pObject->SetPosition(NewX, NewY, NewZ);
        pObject->SetOrientation(0.0f, 0.0f, 0.0f);
        pObject->UpdateRwMatrix();
        pObject->UpdateRwFrame();
        if (pModel->AsLodAtomicModelInfoPtr())
            pObject->SetupBigBuilding();
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pObject);
        CWorld::Add(pObject);
        ScriptParams[0] = CPools::GetObjectPool().GetIndex(pObject);
        StoreParameters(1);
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_OBJECT);
        return 0;
    }
    case 264:  // COMMAND_DELETE_OBJECT
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        if (pObj)
        {
            CWorld::Remove(pObj);
            CWorld::RemoveReferencesToDeletedObject(pObj);
            delete pObj;
        }
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.RemoveEntityFromList(ScriptParams[0], CLEANUP_OBJECT);
        return 0;
    case 265:  // COMMAND_ADD_SCORE
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        pPlayer->Score += ScriptParams[1];
        return 0;
    case 266:  // COMMAND_IS_SCORE_GREATER
    {
        Int32 PlayerScore;

        CollectParameters(2);
        PlayerScore = CWorld::Players[ScriptParams[0]].Score;
        if (PlayerScore > ScriptParams[1])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 267:  // COMMAND_STORE_SCORE
        CollectParameters(1);
        ScriptParams[0] = CWorld::Players[ScriptParams[0]].Score;
        StoreParameters(1);
        return 0;
    case 268:  // COMMAND_GIVE_REMOTE_CONTROLLED_CAR_TO_PLAYER
        return 0;
    case 269:  // COMMAND_ALTER_WANTED_LEVEL
        CollectParameters(2);
        CWorld::Players[ScriptParams[0]].pPed->SetWantedLevel(ScriptParams[1]);
        return 0;
    case 270:  // COMMAND_ALTER_WANTED_LEVEL_NO_DROP
        CollectParameters(2);
        CWorld::Players[ScriptParams[0]].pPed->SetWantedLevelNoDrop(ScriptParams[1]);
        return 0;
    case 271:  // COMMAND_IS_WANTED_LEVEL_GREATER
        CollectParameters(2);
        if (FindPlayerWanted(ScriptParams[0])->m_WantedLevel > ScriptParams[1])
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 272:  // COMMAND_CLEAR_WANTED_LEVEL
        CollectParameters(1);
        CWorld::Players[ScriptParams[0]].pPed->SetWantedLevel(0);
        return 0;
    case 273:  // COMMAND_SET_DEATHARREST_STATE
        CollectParameters(1);
        DeatharrestCheckEnabled = (ScriptParams[0] == 1);
        return 0;
    case 274:  // COMMAND_HAS_DEATHARREST_BEEN_EXECUTED
        if (DoneDeatharrest)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 276:  // COMMAND_ADD_AMMO_TO_CHAR
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->GrantAmmo((eWeaponType)ScriptParams[1], ScriptParams[2]);
        return 0;
    case 279:  // COMMAND_IS_PLAYER_DEAD
        CollectParameters(1);
        if (CWorld::Players[ScriptParams[0]].PlayerState == CPlayerInfo::PLAYERSTATE_HASDIED)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 280:  // COMMAND_IS_CHAR_DEAD
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed)
        {
            if (IsPedDead(pPed))
                LatestCmpFlagResult = TRUE;
            else
                LatestCmpFlagResult = FALSE;
        }
        else
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 281:  // COMMAND_IS_CAR_DEAD
        CollectParameters(1);
        LatestCmpFlagResult = TRUE;
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle)
        {
            if (pVehicle->GetStatus() != STATUS_WRECKED)
                LatestCmpFlagResult = pVehicle->m_nVehicleFlags.bIsDrowning;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 290:  // COMMAND_IS_PLAYER_PRESSING_HORN
        CollectParameters(1);
        if (CWorld::Players[ScriptParams[0]].pPed->GetPedState() == PED_DRIVING)
        {
            if (CPad::GetPad(ScriptParams[0])->GetHorn())
                LatestCmpFlagResult = TRUE;
            else
                LatestCmpFlagResult = FALSE;
        }
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 297:  // COMMAND_CREATE_CHAR_INSIDE_CAR
        CollectParameters(3);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        GetCorrectPedModelIndexForEmergencyServiceType(ScriptParams[1], &ScriptParams[2]);
        if (ScriptParams[1] == PEDTYPE_COP)
            pPed = new CCopPed((eCopType)ScriptParams[2]);
        else if (ScriptParams[1] == PEDTYPE_MEDIC || ScriptParams[1] == PEDTYPE_FIRE)
            pPed = new CEmergencyPed(ScriptParams[1], ScriptParams[2]);
        else
            pPed = new CCivilianPed((ePedType)ScriptParams[1], ScriptParams[2]);
        pPed->SetCharCreatedBy(MISSION_CHAR);
        pPed->m_nPedFlags.bAllowMedicsToReviveMe = false;
        {
            CTaskSimpleCarSetPedInAsDriver task(pVehicle, NULL);
            task.SetIsWarpingPedIntoCar();
            task.ProcessPed(pPed);
        }
        CWorld::Add(pPed);
        CPopulation::ms_nTotalMissionPeds++;
        ScriptParams[0] = CPools::GetPedPool().GetIndex(pPed);
        StoreParameters(1);
        if (IsThisAMissionScript)
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], CLEANUP_CHAR);
        return 0;
    }
    return -1;
}
#endif

// Android's switch has three identical cases. As an if chain cl drops both compares and keeps one read of the type, as
// the original does
void CRunningScript::SetCharCoordinates(CPed *pPed, float NewX, float NewY, float NewZ, bool bWarpGang, bool bOffset)
{
    CVehicle *pVehicle;

    if (pPed->m_nPedFlags.bInVehicle)
        pVehicle = pPed->m_pMyVehicle;
    else
        pVehicle = NULL;

    if (NewZ <= -100.0f)
        NewZ = CWorld::FindGroundZForCoord(NewX, NewY);

    if (pVehicle)
    {
        NewZ += pVehicle->GetDistanceFromCentreOfMassToBaseOfModel();
        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BOAT)
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);
        else if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);
        else
            pVehicle->Teleport(CVector(NewX, NewY, NewZ), false);

        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pVehicle);
    }
    else
    {
        if (bOffset)
            NewZ += pPed->GetDistanceFromCentreOfMassToBaseOfModel();
        CTheScripts::ClearSpaceForMissionEntity(CVector(NewX, NewY, NewZ), pPed);

        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
        if (pPedGroup && pPedGroup->GetGroupMembership()->IsLeader(pPed) && bWarpGang)
            pPedGroup->Teleport(CVector(NewX, NewY, NewZ));
        else
            pPed->Teleport(CVector(NewX, NewY, NewZ), false);
    }
}

void CRunningScript::GetCorrectPedModelIndexForEmergencyServiceType(Int32 PedType, Int32 *pPedModelIndex)
{
    switch (*pPedModelIndex)
    {
    case 280:
    case 281:
    case 282:
    case 284:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 0;
        break;
    case 285:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 2;
        break;
    case 286:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 4;
        break;
    case 287:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 5;
        break;
    case 283:
        if (PedType == PEDTYPE_COP)
            *pPedModelIndex = 7;
        break;
    }
}

void CMissionCleanup::DoFadeScrewUpCheck()
{
    CPlayerInfo *pPlayer;

    if (CTheScripts::bScriptHasFadedOut)
    {
        CTheScripts::bScriptHasFadedOut = false;

        pPlayer = &CWorld::Players[0];
        if (pPlayer->PlayerState != CPlayerInfo::PLAYERSTATE_HASBEENARRESTED &&
            pPlayer->PlayerState != CPlayerInfo::PLAYERSTATE_HASDIED)
        {
            TheCamera.Fade(0.5f, CCamera::FADE_IN);
            CPad::GetPad(0)->EnableControlsScript();
        }
    }
}

void CTheScripts::Process()
{
    CRunningScript *pCurrent, *pNextOne;
    UInt32 TimeStep;
    UInt16 loop, loop2;

    if (CReplay::Mode == 1)
        return;

    CommandsExecuted = 0;
    ScriptsUpdated = 0;
    TimeStep = CTimer::GetTimeElapsedInMillisecondsNonClipped();

    UpsideDownCars.UpdateTimers();

    StuckCars.Process();

    MissionCleanUp.CheckIfCollisionHasLoadedForMissionObjects();

    DrawScriptSpheres();

    ProcessAllSearchLights();

    ProcessWaitingForScriptBrainArray();

    if (FailCurrentMission > 0)
        FailCurrentMission--;

    if (UseTextCommands)
    {
        for (loop = 0; loop < 96; loop++)
        {
            IntroTextLines[loop].ScriptTextXScale = 0.48f;
            IntroTextLines[loop].ScriptTextYScale = 1.12f;
            IntroTextLines[loop].ScriptTextColor = CRGBA(225, 225, 225, 255);
            IntroTextLines[loop].ScriptTextJustify = FALSE;
            IntroTextLines[loop].ScriptTextRightJustify = FALSE;
            IntroTextLines[loop].ScriptTextCentre = FALSE;
            IntroTextLines[loop].ScriptTextBackgrnd = FALSE;
            IntroTextLines[loop].ScriptTextBackgrndOnlyText = FALSE;
            IntroTextLines[loop].ScriptTextWrapX = 182.0f;
            IntroTextLines[loop].ScriptTextCentreSize = 640.0f;
            IntroTextLines[loop].ScriptTextBackgrndColor = CRGBA(128, 128, 128, 128);
            IntroTextLines[loop].ScriptTextProportional = TRUE;
            IntroTextLines[loop].ScriptTextDropShadowColour = CRGBA(0, 0, 0, 255);
            IntroTextLines[loop].ScriptTextDropShadow = 2;
            IntroTextLines[loop].ScriptTextEdge = 0;
            IntroTextLines[loop].ScriptTextBeforeFade = FALSE;
            IntroTextLines[loop].ScriptTextFontStyle = FO_FONT_STYLE_STANDARD;
            IntroTextLines[loop].ScriptTextAtX = 0.0f;
            IntroTextLines[loop].ScriptTextAtY = 0.0f;
            for (loop2 = 0; loop2 < 8; loop2++)
                IntroTextLines[loop].ScriptTextLabel[loop2] = 0;
            IntroTextLines[loop].NumberToInsert1 = -1;
            IntroTextLines[loop].NumberToInsert2 = -1;
        }
        NumberOfIntroTextLinesThisFrame = 0;

        for (loop = 0; loop < 128; loop++)
        {
            IntroRectangles[loop].eWindowType = WINDOW_NONE;
            IntroRectangles[loop].ScriptRectBeforeFade = FALSE;
        }
        NumberOfIntroRectanglesThisFrame = 0;

        if (UseTextCommands == 1)
            UseTextCommands = 0;
    }

    LocalVariablesForCurrentMission[32] += TimeStep;
    LocalVariablesForCurrentMission[33] += TimeStep;

    pCurrent = pActiveScripts;

    CLoadingScreen::NewChunkLoaded();

    while (pCurrent != NULL)
    {
        ScriptsUpdated++;
        pNextOne = pCurrent->pNext;
        pCurrent->Locals[32] += TimeStep;
        pCurrent->Locals[33] += TimeStep;

        pCurrent->Process();

        pCurrent = pNextOne;
        if (pCurrent && !pCurrent->bActive)
            break;
    }

    CLoadingScreen::NewChunkLoaded();

    CPedPool &pool = CPools::GetPedPool();
    CPed *pPed;
    int32 i = pool.GetSize();
    while (i--)
    {
        pPed = pool.GetSlot(i);
        if (pPed && pPed->GetCharCreatedBy() == MISSION_CHAR)
            pPed->GetPedIntelligence()->RecordEventForScript(0, 0);
    }
}

CDecisionMakerTypes *CDecisionMakerTypes::GetDecisionMakerTypes()
{
    if (!m_pPedDecisionTypes)
        m_pPedDecisionTypes = new CDecisionMakerTypes;
    return m_pPedDecisionTypes;
}
