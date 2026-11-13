#include "script.h"
#include "cheat.h"
#include "conversations.h"
#include "entryexits.h"
#include "gamelogic.h"
#include "gangwars.h"
#include "garages.h"
#include "pickups.h"
#include "restart.h"
#include "../Audio/AEPedSpeechAudioEntity.h"
#include "../Audio/AudioEngine.h"
#include "../Core/Camera.h"
#include "../Core/LoadMonitor.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../FrontEnd/Frontend.h"
#include "../FrontEnd/hud.h"
#include "../FrontEnd/menusystem.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/PedAttractor.h"
#include "../Peds/copped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/population.h"
#include "../Renderer/PostEffects.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/font.h"
#include "../Renderer/pointlights.h"
#include "../Renderer/zonecull.h"
#include "../Core/Renderer.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskBasic.h"
#include "../Task/TaskCarAccessories.h"
#include "../Task/TaskCarUtils.h"
#include "../Task/TaskGangs.h"
#include "../Task/TaskGoTo.h"
#include "../Task/TaskTypes.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/cargen.h"
#include "../Vehicles/handlingMgr.h"
#include "../Vehicles/train.h"
#include "../Weapons/Weapon.h"
#include "../skeleton/skeleton.h"

// Camera.cpp
extern "C" bool gAllowScriptedFixedCameraCollision;

// Android's Ped.h inline
inline bool CPed::IsWearingGoggles()
{
    return m_pGogglesClump != NULL;
}

// Android declares it in PedIntelligence.h with GetDecisionMakerTypes inline; PC calls it out of line (004684f0)
class CDecisionMakerTypes
{
public:
    enum
    {
        MAX_NUM_DECISION_MAKER_TYPES = 20,
    };
    static bool m_bIsActive[MAX_NUM_DECISION_MAKER_TYPES];
    static CDecisionMakerTypes *GetDecisionMakerTypes();
};

// Android's TaskPlayer.h: only what's used here
class CTaskSimpleSwim : public CTaskSimple
{
    uint8 _pad8[8];  // 0x8: not declared yet
public:
    float m_fControlSpeed;  // 0x10
    void SetSwimSpeed(float fSpeed) { m_fControlSpeed = fSpeed; }
};


Int8 CRunningScript::ProcessCommands2600To2699(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CPed *pPed;
    CVehicle *pVehicle;
    CVector vec;
    CPlayerInfo *pPlayer;
    Char *pString;

    Char TextLabel[10];
    Char TextLabel1[10];
    Char TextLabel2[10];

    Int32 ModelIndex, ArrayIndex;

    float temp_float;

    switch (CurrCommand)
    {
    case 2600:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        {
            float fSpeed = *(float *)&ScriptParams[1];

            if (pPed && pPed->GetPedIntelligence()->GetTaskSwim())
            {
                pPed->GetPedIntelligence()->GetTaskSwim()->SetSwimSpeed(fSpeed);
            }
        }
        return 0;
    case 2601:
        CollectParameters(1);
        pPed = CWorld::Players[ScriptParams[0]].pPed;

        LatestCmpFlagResult = pPed->GetPedIntelligence()->GetTaskClimb() != NULL;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2602:
    {
        Char TestMessage[400];

        ReadTextLabelFromScript(TextLabel, 8);
        Char *pString = TheText.Get(TextLabel);

        LatestCmpFlagResult = FALSE;
        if (CHud::HelpMessageShown())
        {
            CMessages::GxtStringCopy(TestMessage, pString, 400);
            CMessages::InsertPlayerControlKeysInString(TestMessage);
            LatestCmpFlagResult = CMessages::GxtStringCompare(TestMessage, CHud::m_HelpMessageToPrint,
                                                              CMessages::GetGxtStringLength(TestMessage));
        }
        UpdateCompareFlag(LatestCmpFlagResult);
    }
        return 0;
    case 2603:
        UpdateCompareFlag(FrontEndMenuManager.m_PrefsUseWideScreen);
        return 0;
    case 2604:
        CollectParameters(1);
        CTheScripts::bDrawSubtitlesBeforeFade = ScriptParams[0];
        return 0;
    case 2605:
        CollectParameters(1);
        CTheScripts::bDrawOddJobTitleBeforeFade = ScriptParams[0];
        return 0;
    case 2606:
        CollectParameters(7);
        {
            const int iPedID = ScriptParams[0];
            const float x = *(float *)&ScriptParams[1];
            const float y = *(float *)&ScriptParams[2];
            const float z = *(float *)&ScriptParams[3];
            CVector vTarget(x, y, z);
            const int iMoveState = ScriptParams[4];
            int iTime = ScriptParams[5];
            const float fRadius = *(float *)&ScriptParams[6];
            if (iTime == -1)
                iTime = CTaskComplexFollowNodeRoute::ms_iDefaultTime;
            else if (iTime == -2)
                iTime = -1;

            CTask *pTask = new CTaskComplexFollowNodeRoute(
                iMoveState, vTarget, fRadius, CTaskComplexFollowNodeRoute::ms_fSlowDownDistance,
                CTaskComplexFollowNodeRoute::ms_fFollowNodeThresholdHeightChange, true, iTime, true);

            GivePedScriptedTask(iPedID, pTask, CurrCommand);
        }
        return 0;
    case 2607:
        CollectParameters(1);
        CTheScripts::bDrawCrossHair = ScriptParams[0] ? SCRIPT_CROSSHAIR_CAMERA : SCRIPT_CROSSHAIR_OFF;
        return 0;
    case 2608:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        pVehicle->Fix();
        pVehicle->m_nHealth = 1000.0f;
        return 0;
    case 2609:
        CollectParameters(2);
        FindPlayerPed(ScriptParams[0])->ForceGroupToNeverFollow(ScriptParams[1]);
        return 0;
    case 2610:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = FALSE;
        if (pPed->m_pAttachToEntity && pPed->m_pAttachToEntity->GetType() == ENTITY_TYPE_VEHICLE)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2611:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        {
            int32 nIndex = -1;
            if (pPed->m_pAttachToEntity && pPed->m_pAttachToEntity->GetType() == ENTITY_TYPE_VEHICLE)
            {
                nIndex = CPools::GetVehiclePool().GetIndex((CVehicle *)pPed->m_pAttachToEntity);
            }

            ScriptParams[0] = nIndex;
        }
        StoreParameters(1);
        return 0;
    case 2612:
        return 0;
    case 2613:
        CollectParameters(5);
        vec.x = *(float *)&ScriptParams[0];
        vec.y = *(float *)&ScriptParams[1];
        vec.z = *(float *)&ScriptParams[2];
        {
            float fTemp = *(float *)&ScriptParams[3];

            pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[4]);

            CGameLogic::SetUpSkip(vec, fTemp, false, pVehicle, true);
        }
        return 0;
    case 2614:
        LatestCmpFlagResult = CGameLogic::IsSkipWaitingForScriptToFadeIn();
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2615:
        CollectParameters(1);
        CVehicle::ms_forceVehicleLightsOff = ScriptParams[0];
        return 0;
    case 2616:
        return 0;
    case 2617:
        ScriptParams[0] = TheCamera.m_nCarZoom;
        StoreParameters(1);
        return 0;
    case 2618:
        CollectParameters(2);

        pPlayer = &CWorld::Players[ScriptParams[0]];
        ModelIndex = ScriptParams[1];

        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;

            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }

        LatestCmpFlagResult = FALSE;
        if (pPlayer->PlayerPedData.m_nModelIndexOfLastBuildingShot == ModelIndex)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2619:
        CollectParameters(1);
        pPlayer = &CWorld::Players[ScriptParams[0]];

        pPlayer->PlayerPedData.m_nModelIndexOfLastBuildingShot = -1;
        return 0;
    case 2620:
    {
        char ThisNode[8];
        ReadTextLabelFromScript(ThisNode, 8);

        CollectParameters(1);
        CConversations::SetUpConversationNode(ThisNode, NULL, NULL, -ScriptParams[0], 0, 0);
    }
        return 0;
    case 2621:
        CollectParameters(1);
        if (ScriptParams[0])
            CCheat::ActivateCheat(CCheat::PIMP_CHEAT);
        else
            CCheat::ClearCheat(CCheat::PIMP_CHEAT);
        return 0;
    case 2622:
        CollectParameters(6);
        vec.x = *(float *)&ScriptParams[0];
        vec.y = *(float *)&ScriptParams[1];
        vec.z = *(float *)&ScriptParams[2];
        {
            CVector vec2;
            vec2.x = *(float *)&ScriptParams[3];
            vec2.y = *(float *)&ScriptParams[4];
            vec2.z = *(float *)&ScriptParams[5];

            CVector vecTemp = vec;
            vecTemp -= vec2;
            vec2 += vec;

            int32 PedPoolIndex;

            int32 RandomPedIndex = -1;

            PedPoolIndex = CPools::GetPedPool().GetSize();
            while (PedPoolIndex--)
            {
                pPed = CPools::GetPedPool().GetSlot(PedPoolIndex);
                if (pPed)
                {
                    if (pPed->GetCharCreatedBy() == RANDOM_CHAR && !pPed->m_nFlags.bRemoveFromWorld &&
                        !pPed->m_nPedFlags.bFadeOut && !IsPedDead(pPed) && !pPed->m_nPedFlags.bInVehicle)
                    {
                        if (CPedGroups::GetPedsGroup(pPed) == NULL)
                        {
                            vec = pPed->GetPosition();

                            if (vec.x >= vecTemp.x && vec.x <= vec2.x && vec.y >= vecTemp.y && vec.y <= vec2.y &&
                                vec.z >= vecTemp.z && vec.z <= vec2.z)
                            {
                                RandomPedIndex = CPools::GetPedPool().GetIndex(pPed);
                                break;
                            }
                        }
                    }
                }
            }

            ScriptParams[0] = RandomPedIndex;
        }
        StoreParameters(1);
        return 0;
    case 2623:
        CollectParameters(1);
        CGameLogic::bScriptCoopGameGoingOn = ScriptParams[0];
        return 0;
    case 2624:
        CollectParameters(4);
        {
            vec.x = *(float *)&ScriptParams[0];
            vec.y = *(float *)&ScriptParams[1];
            vec.z = *(float *)&ScriptParams[2];

            int32 nColID = ScriptParams[3];
            int32 nMarkerIndex = C3dMarkers::User3dMarkerSet(vec.x, vec.y, vec.z, nColID);

            ScriptParams[0] = nMarkerIndex;
        }
        StoreParameters(1);
        return 0;
    case 2625:
        CollectParameters(1);
        C3dMarkers::User3dMarkerDelete(ScriptParams[0]);
        return 0;
    case 2626:
        return 0;
    case 2627:
        CTaskComplexProstituteSolicit::GetRidOfPlayerProstitute();
        return 0;
    case 2628:
        CollectParameters(1);
        CTheScripts::bDisplayNonMiniGameHelpMessages = (ScriptParams[0] != 0);
        return 0;
    case 2629:
        CollectParameters(1);
        {
            float fMult = *(float *)&ScriptParams[0];

            if (fMult > 0.0)
            {
                CVehicle::ms_fRailTrackResistance = fMult * CVehicle::ms_fRailTrackResistanceDefault;
            }
            else
            {
                CVehicle::ms_fRailTrackResistance = CVehicle::ms_fRailTrackResistanceDefault;
            }
        }
        return 0;
    case 2630:
        CollectParameters(2);

        if (ScriptParams[1])
        {
            CTheScripts::ScriptsForBrains.SwitchAllObjectBrainsWithThisID(ScriptParams[0], true);
        }
        else
        {
            CTheScripts::ScriptsForBrains.SwitchAllObjectBrainsWithThisID(ScriptParams[0], false);
        }
        return 0;
    case 2631:
        CConversations::DoneSettingUpConversation(true);
        return 0;
    case 2632:
        CollectParameters(1);
        FrontEndMenuManager.m_field34 = (ScriptParams[0] != 0);
        return 0;
    case 2633:
        UpdateCompareFlag(FALSE);
        return 0;
    case 2634:
        *(float *)&ScriptParams[0] = CPad::GetPad(0)->GetAmountMouseMoved().x;

        *(float *)&ScriptParams[1] = CPad::GetPad(0)->GetAmountMouseMoved().y;
        StoreParameters(2);
        return 0;
    case 2635:
        LatestCmpFlagResult = TRUE;
        if (!FrontEndMenuManager.m_ControlMethod)
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2636:
        LatestCmpFlagResult = FALSE;
        if (MousePointerStateHelper.m_bUpAndDownInverted)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2637:
        UpdateCompareFlag(FALSE);
        return 0;
    case 2638:
        static int32 nDebugInt32;
        nDebugInt32++;
        return 0;
    }
    return -1;
}

// (tri5, 2026-11-13: slots) No single or paired reference-count change gives the original's frame in frame-model.py's
// packing: it needs liveness changes. ZoneLabel alone in its slot means it is live with every variable (an address-
// taken local at function scope; 8 of 11 slot groups in the model), and the 12-byte group (CustomPlateString, the
// TextLabels, vStartPos, vecDiff) must open a slot of its own where ours joins NewX's 8-byte slot.
// A draft, compiled outside NONMATCHING as it is what emits this file's copies of
// CLoadMonitor::DisableAmbientCrime, CCarGenerator::SetPlayerHasAlreadyOwnedCar, CTheCarGenerators::GetCarGenerator and
// AddSpecialPlate (479d30-479d70).
// Its asm is still what's linked.
// Every case's code is the original's but for the frame: ours is 0x164 bytes against the original's 0x168. The
// original keeps vecDiff (2522) with vStartPos, CustomPlateString and the TextLabels at [esp+0x24], NoNode, NewX,
// fHeading and the `new` temporaries at 0x30, YesNode and NewY at 0x38 and ZoneLabel alone at 0x40, so the task of
// 2505 is at 0x48 and GxtString at 0x78. Ours puts NoNode, NewX, fHeading and the temporaries at 0x24 and vecDiff with
// ZoneLabel at 0x30, which moves everything above it by 4 and changes case 2533's x87 scheduling. The order of
// 2584's arrays, the `new`s through locals or not, fHeading and ZoneLabel at other scopes didn't change it.
// (n3a) Converting the blue int to float in its own statement (a1_1's lead) fixes 2533's x87 order but for one fmul,
// 93 -> 48 bytes, all the 4-byte frame now. Unchanged: 2584 without its braces and ZoneLabel at switch scope (frame
// 0x170), ZoneLabel without pZoneName, dropping 2571's unused vecDiff, pVehicle without `= NULL` (far worse), 1-5
// valued dummy locals.
// Also tried (nslot, 2026-11-12): class-type locals declared at the function's top or declared and then assigned, each
// function-scope local moved into the innermost block that holds its uses or into a block of its own, and chained
// assignments split: no change.
Int8 CRunningScript::ProcessCommands2500To2599(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle = NULL;
    CPed *pPed;
    CObject *pObject;
    CVector vec;

    UInt8 new_car_colour;

    Int32 iDecisionMakerIndex;

    switch (CurrCommand)
    {
    case 2500:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        pVehicle->m_nVehicleFlags.bPetrolTankIsWeakPoint = ScriptParams[1];
        return 0;
    case 2501:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = GetPedAttractorManager()->IsPedRegisteredWithEffect(pPed);
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2502:
        return 0;
    case 2503:
        CollectParameters(2);
        pPed = CWorld::Players[ScriptParams[0]].pPed;
        {
            int32 modelID = ScriptParams[1];

            int32 animGrp = pPed->m_motionAnimGroup;

            pPed->DeleteRwObject();
            pPed->m_nModelIndex = -1;
            pPed->SetModelIndex(modelID);
            pPed->m_motionAnimGroup = (AssocGroupId)animGrp;
        }
        return 0;
    case 2504:
        UpdateCompareFlag(FrontEndMenuManager.m_PrefsShowSubtitles);
        return 0;
    case 2505:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
        {
            const CVector vStartPos = pPed->GetPosition();
            const int iTargetDoor = CCarEnterExit::ComputeTargetDoorToExit(*pVehicle, *pPed);

            CTaskSimpleCarSetPedOut task(pVehicle, iTargetDoor, false);
            task.ProcessPed(pPed);

            pPed->SetPosition(vStartPos);
        }
        return 0;
    case 2506:
        CollectParameters(6);
        pObject = CPools::GetObjectPool().GetAt(ScriptParams[0]);

        pObject->m_nPhysicalFlags.bNotDamagedByBullets = ScriptParams[1];
        pObject->m_nPhysicalFlags.bNotDamagedByFlames = ScriptParams[2];
        pObject->m_nPhysicalFlags.bIgnoresExplosions = ScriptParams[3];

        pObject->m_nPhysicalFlags.bNotDamagedByCollisions = ScriptParams[4];
        pObject->m_nPhysicalFlags.bNotDamagedByMelee = ScriptParams[5];
        return 0;
    case 2507:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        {
            CVehicle *pVehicle2 = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
            LatestCmpFlagResult = pVehicle->GetHasCollidedWith(pVehicle2);
            UpdateCompareFlag(LatestCmpFlagResult);
        }
        return 0;
    case 2508:
        CollectParameters(2);
        pObject = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        {
            int32 ModelIndex = ScriptParams[1];
            if (ModelIndex < 0)
            {
                int32 ArrayIndex = -ModelIndex;

                ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
            }

            UpdateCompareFlag(pObject->GetModelIndex() == ModelIndex);
        }
        return 0;
    case 2511:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        ((CTrain *)pVehicle)->m_nTrainFlags.bIsForcedToSlowDown = (ScriptParams[1] != 0);
        return 0;
    case 2512:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = FALSE;
        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE && ((CBike *)pVehicle)->nNoOfContactWheels == 4)
            LatestCmpFlagResult = TRUE;
        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR && ((CAutomobile *)pVehicle)->nNoOfContactWheels == 4)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2513:
        CollectParameters(1);
        if (CPickups::GetActualPickupIndex(ScriptParams[0]) == -1)
            LatestCmpFlagResult = FALSE;
        else
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2514:
        CollectParameters(1);
        if (ScriptParams[0])
            g_LoadMonitor.EnableAmbientCrime();
        else
            g_LoadMonitor.DisableAmbientCrime();
        return 0;
    case 2515:
        return 0;
    case 2516:
        FindPlayerWanted(-1)->ClearWantedLevelAndGoOnParole();
        return 0;
    case 2517:
        CollectParameters(5);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        ScriptParams[0] = pPed->Say(ScriptParams[1], 0, 1.0f, ScriptParams[2], ScriptParams[3], ScriptParams[4]);
        StoreParameters(1);
        return 0;
    case 2518:
        CollectParameters(5);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        pPed->SayScript(ScriptParams[1], ScriptParams[2], ScriptParams[3], ScriptParams[4]);
        return 0;
    case 2519:
        CollectParameters(2);
        pPed = CWorld::Players[ScriptParams[0]].pPed;

        pPed->GetPlayerData()->m_bForceInteriorLighting = (ScriptParams[1] != 0);
        return 0;
    case 2520:
        CollectParameters(1);
        return 0;
    case 2521:
        CWorld::UseDetonator(FindPlayerPed(-1));
        return 0;
    case 2522:
        CollectParameters(3);
        {
            CVector vecDiff;
            vec.x = *(float *)&ScriptParams[0];
            vec.y = *(float *)&ScriptParams[1];
            vec.z = *(float *)&ScriptParams[2];

            Bool8 bPickupFound = FALSE;
            UInt32 PickupIndex = 0;

            while (PickupIndex < NUMPICKUPS && !bPickupFound)
            {
                if (CPickups::aPickUps[PickupIndex].Type == PICKUP_MONEY)
                {
                    vecDiff = CPickups::aPickUps[PickupIndex].GetCoors() - vec;

                    if (vecDiff.Magnitude() < 0.5f)
                    {
                        bPickupFound = TRUE;
                    }
                }

                PickupIndex++;
            }
            UpdateCompareFlag(bPickupFound);
        }
        return 0;
    case 2523:
        CollectParameters(3);
        {
            uint16 width = ScriptParams[2];

            width = width * (RsGlobal.screenWidth / 640.0f);

            CMenuSystem::SetColumnWidth(ScriptParams[0], ScriptParams[1], width);
        }
        return 0;
    case 2524:
        return 0;
    case 2525:
        CollectParameters(1);
        {
            Int32 PlayerGroup = FindPlayerPed(-1)->GetPlayerData()->m_PlayerGroup;
            Int32 ToBeRemoved = CPedGroups::ms_groups[PlayerGroup].GetGroupMembership()->CountMembersExcludingLeader() -
                                FindPlayerPed(-1)->GetPlayerData()->m_nScriptLimitToGangSize - ScriptParams[0];
            if (ToBeRemoved > 0)
            {
                CPedGroups::ms_groups[PlayerGroup].GetGroupMembership()->RemoveNFollowers(ToBeRemoved);
            }
        }
        return 0;
    case 2526:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = FALSE;
        if (pPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_DRIVER) ||
            pPed->GetPedIntelligence()->FindTaskActiveByType(CTaskTypes::TASK_COMPLEX_ENTER_CAR_AS_PASSENGER))
        {
            if (pPed->GetPedIntelligence()->FindTaskActiveByType(
                    CTaskTypes::TASK_COMPLEX_GO_TO_CAR_DOOR_AND_STAND_STILL) == NULL)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2528:
        CollectParameters(5);
        vec.x = *(float *)&ScriptParams[0];
        vec.y = *(float *)&ScriptParams[1];
        vec.z = *(float *)&ScriptParams[2];
        {
            float fTemp = *(float *)&ScriptParams[3];

            pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[4]);

            CGameLogic::SetUpSkip(vec, fTemp, false, pVehicle, false);
        }
        return 0;
    case 2529:
        CollectParameters(1);
        {
            CVehicleModelInfo *pModelInfo = (CVehicleModelInfo *)CModelInfo::GetModelInfo(ScriptParams[0]);
            int32 nHandlingIndex = pModelInfo->GetHandlingId();
            tHandlingData *pHandling = mod_HandlingManager.GetPointer(nHandlingIndex);

            ScriptParams[0] = pHandling->nMonetaryValue;
        }
        StoreParameters(1);
        return 0;
    case 2530:
        CollectParameters(12);
        {
            Int32 CarGeneratorIndex;

            float NewX = *(float *)&ScriptParams[0];
            float NewY = *(float *)&ScriptParams[1];
            float NewZ = *(float *)&ScriptParams[2];

            if (NewZ > -100.0f)
            {
                NewZ += 0.015f;
            }

            CarGeneratorIndex = CTheCarGenerators::CreateCarGenerator(
                NewX, NewY, NewZ, *(float *)&ScriptParams[3], ScriptParams[4], ScriptParams[5], ScriptParams[6],
                ScriptParams[7], ScriptParams[8], ScriptParams[9], ScriptParams[10], ScriptParams[11], 0, 1);

            Char CustomPlateString[9];

            ReadTextLabelFromScript(CustomPlateString, 9);

            for (int32 loop = 0; loop < 8; loop++)
            {
                if (CustomPlateString[loop] == '_' || CustomPlateString[loop] == 0)
                {
                    CustomPlateString[loop] = ' ';
                }
            }
            CustomPlateString[8] = 0;

            CTheCarGenerators::AddSpecialPlate(CarGeneratorIndex, CustomPlateString);

            ScriptParams[0] = CarGeneratorIndex;
        }
        StoreParameters(1);
        return 0;
    case 2531:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        UpdateCompareFlag(((CTrain *)pVehicle)->m_nTrainFlags.bDirection);
        return 0;
    case 2532:
        CollectParameters(1);
        if (ScriptParams[0])
            CObject::bAircraftCarrierSamSiteDisabled = false;
        else
            CObject::bAircraftCarrierSamSiteDisabled = true;
        return 0;
    case 2533:
        CollectParameters(7);
        vec.x = *(float *)&ScriptParams[0];
        vec.y = *(float *)&ScriptParams[1];
        vec.z = *(float *)&ScriptParams[2];
        {
            float RedFloat = ScriptParams[3] / 255.0f;
            float GreenFloat = ScriptParams[4] / 255.0f;
            float BlueFloat = ScriptParams[5];
            BlueFloat /= 255.0f;

            float fRange = *(float *)&ScriptParams[6];

            CPointLights::AddLight(CPointLights::PLTYPE_POINTLIGHT, vec, CVector(0.0f, 0.0f, 0.0f), fRange, RedFloat,
                                   GreenFloat, BlueFloat, CPointLights::FOGEFF_OFF, true, NULL);
        }
        return 0;
    case 2534:
        CollectParameters(1);
        CEntryExitManager::EnableBurglaryHouses(ScriptParams[0]);
        return 0;
    case 2535:
        CollectParameters(1);
        {
            CPlayerInfo *pPlayer = &CWorld::Players[ScriptParams[0]];

            CPad *pPad = CPad::GetPad(ScriptParams[0]);

            // 0x20: the script's own lock (CPad::DisableControlsScript)
            if (pPad->DisablePlayerControls & 0x20)
                LatestCmpFlagResult = FALSE;
            else
                LatestCmpFlagResult = TRUE;
            UpdateCompareFlag(LatestCmpFlagResult);
        }
        return 0;
    case 2536:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        ScriptParams[0] = pPed->GetAreaCode();
        StoreParameters(1);
        return 0;
    case 2537:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        ((CAutomobile *)pVehicle)->NitrousControl(1);
        return 0;
    case 2538:
        return 0;
    case 2539:
        CollectParameters(2);
        pPed = CWorld::Players[ScriptParams[0]].pPed;

        if (ScriptParams[1])
        {
            if (pPed->IsWearingGoggles())
            {
                if (pPed->GetPedIntelligence()->GetTaskPrimary() == NULL)
                {
                    pPed->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexUseGoggles(), false);
                    if (pPed->GetPlayerData())
                    {
                        pPed->GetPlayerData()->m_bDontAllowWeaponChange = true;
                    }
                }
            }
        }
        else
        {
            pPed->TakeOffGoggles();
        }
        return 0;
    case 2540:
        CollectParameters(1);
        gAllowScriptedFixedCameraCollision = ScriptParams[0];
        return 0;
    case 2541:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        {
            CPed *pSecondPed = CPools::GetPedPool().GetAt(ScriptParams[1]);

            LatestCmpFlagResult = pPed->OurPedCanSeeThisEntity(pSecondPed, false);
            UpdateCompareFlag(LatestCmpFlagResult);
        }
        return 0;
    case 2542:
        CollectParameters(1);
        CHud::bScriptForceDisplayWithCounters = ScriptParams[0];
        return 0;
    case 2543:
        CollectParameters(4);
        {
            int32 nModelId = ScriptParams[0];

            float fLen = *(float *)&ScriptParams[1];

            float fHeight = *(float *)&ScriptParams[2];

            float fPitch = *(float *)&ScriptParams[3];

            TheCamera.m_VehicleTweaks[4].Set(nModelId, fLen, fHeight, fPitch);
        }
        return 0;
    case 2544:
        TheCamera.m_VehicleTweaks[4].Reset();
        return 0;
    case 2545:
        CollectParameters(2);
        {
            CPed *pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

            AudioEngine.ReportMissionAudioEvent(ScriptParams[1], pPed);
        }
        return 0;
    case 2546:
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        iDecisionMakerIndex = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], 7);
        if (iDecisionMakerIndex >= 0 && iDecisionMakerIndex < CDecisionMakerTypes::MAX_NUM_DECISION_MAKER_TYPES &&
            CDecisionMakerTypes::GetDecisionMakerTypes()->m_bIsActive[iDecisionMakerIndex])
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2547:
        return 0;
    case 2548:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        pPed->m_nPedFlags.bIgnoreHeightDifferenceFollowingNodes = (bool)ScriptParams[1];
        return 0;
    case 2549:
        CollectParameters(1);
        if (ScriptParams[0])
            CAEPedSpeechAudioEntity::DisableAllPedSpeech();
        else
            CAEPedSpeechAudioEntity::EnableAllPedSpeech();
        return 0;
    case 2550:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        pPed->m_nPedFlags.bGetOutUpsideDownCar = (bool)ScriptParams[1];
        return 0;
    case 2551:
        CollectParameters(2);
        {
            CVehicle *pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

            AudioEngine.ReportMissionAudioEvent(ScriptParams[1], pVehicle);
        }
        return 0;
    case 2552:
        CGameLogic::DoWeaponStuffAtStartOf2PlayerGame(true);
        return 0;
    case 2553:
        return 0;
    case 2554:
        if (CPad::GetPad(0)->JustOutOfFrontEnd == true)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2555:
        ScriptParams[0] = FrontEndMenuManager.m_PrefsLanguage;
        StoreParameters(1);
        return 0;
    case 2556:
        CollectParameters(1);
        {
            CObject *pObject = CPools::GetObjectPool().GetAt(ScriptParams[0]);

            LatestCmpFlagResult = pObject->TestCollision(false);
            UpdateCompareFlag(LatestCmpFlagResult);
        }
        return 0;
    case 2557:
    {
        char TextLabel[10];
        ReadTextLabelFromScript(TextLabel, 8);

        Char *pString = TheText.Get(TextLabel);

        ScriptParams[0] = CFont::GetStringWidth(pString, true, true);
    }
        StoreParameters(1);
        return 0;
    case 2558:
        CollectParameters(1);
        {
            CVehicle *pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

            if ((pVehicle->hFlagsLocal & HF_HYDRAULICS_INSTALLED) && pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR)
            {
                ((CAutomobile *)pVehicle)->m_nSuspensionHydraulics = 0;
            }
        }
        return 0;
    case 2559:
        CollectParameters(3);
        {
            CVector vecDiff;
            vec.x = *(float *)&ScriptParams[0];
            vec.y = *(float *)&ScriptParams[1];
            vec.z = *(float *)&ScriptParams[2];

            CRestart::SetRespawnPointForDurationOfMission(vec);
        }
        return 0;
    case 2560:
        return 0;
    case 2561:
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CModelInfo::IsCarModel(ScriptParams[0]))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2562:
        CollectParameters(2);
        {
            int32 ActualSearchlightIndex = CTheScripts::GetActualScriptThingIndex(ScriptParams[0], 2);

            if (ActualSearchlightIndex >= 0)
            {
                CTheScripts::ScriptSearchLightArray[ActualSearchlightIndex].bRenderGroundLight = ScriptParams[1];
            }
        }
        return 0;
    case 2563:
        LatestCmpFlagResult = FALSE;
        if (CGangWars::GangWarFightingGoingOn())
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2564:
        return 0;
    case 2565:
        return 0;
    case 2566:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = CTrain::IsNextStationAllowed((CTrain *)pVehicle);
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2567:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        CTrain::SkipToNextAllowedStation((CTrain *)pVehicle);
        return 0;
    case 2568:
    {
        char TextLabel[10];
        ReadTextLabelFromScript(TextLabel, 8);

        Char *pString = TheText.Get(TextLabel);

        CollectParameters(1);
        int32 nNum = ScriptParams[0];

        Char GxtString[256];
        CMessages::InsertNumberInString(pString, nNum, -1, -1, -1, -1, -1, GxtString);

        ScriptParams[0] = CFont::GetStringWidth(GxtString, true, true);
    }
        StoreParameters(1);
        return 0;
    case 2569:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        if (ScriptParams[1])
        {
            if (pPed)
            {
                pPed->DisablePedSpeechForScriptSpeech(false);
            }
        }
        else
        {
            if (pPed)
            {
                pPed->EnablePedSpeechForScriptSpeech();
            }
        }
        return 0;
    case 2570:
        CollectParameters(2);
        pObject = CPools::GetObjectPool().GetAt(ScriptParams[0]);

        pObject->m_nObjectFlags.bEnableDisabledAttractors = ScriptParams[1];
        return 0;
    case 2571:
        CollectParameters(4);
        {
            CVector vecDiff;
            vec.x = *(float *)&ScriptParams[0];
            vec.y = *(float *)&ScriptParams[1];
            vec.z = *(float *)&ScriptParams[2];

            float fHeading = *(float *)&ScriptParams[3];

            CTimer::Stop();
            CRenderer::RequestObjectsInDirection(vec, fHeading * PI / 180.0f, STRFLAG_LOADSCENE);
            CStreaming::LoadScene(vec);
            CTimer::Update();
        }
        return 0;
    case 2572:
        CollectParameters(1);
        pPed = CWorld::Players[ScriptParams[0]].pPed;

        LatestCmpFlagResult = pPed->GetPedIntelligence()->GetTaskJetPack() != NULL;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2573:
        return 0;
    case 2574:
        CollectParameters(1);
        {
            uint32 nBigMessageRow = ScriptParams[0];

            CMessages::ClearThisBigPrintNow(nBigMessageRow - 1);
        }
        return 0;
    case 2575:
        LatestCmpFlagResult = FrontEndMenuManager.HasLanguageChanged();
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2576:
        CollectParameters(2);
        CStats::IncrementStat(ScriptParams[0], ScriptParams[1]);
        return 0;
    case 2577:
        CollectParameters(3);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        pVehicle->m_colour3 = ScriptParams[1];
        pVehicle->m_colour4 = ScriptParams[2];
        return 0;
    case 2578:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        ScriptParams[0] = pVehicle->m_colour3;
        ScriptParams[1] = pVehicle->m_colour4;
        StoreParameters(2);
        return 0;
    case 2579:
        CPopulation::ManageAllPopulation();
        return 0;
    case 2580:
        CollectParameters(1);
        CGarages::NoResprays = ScriptParams[0];
        CGarages::AllRespraysCloseOrOpen(!CGarages::NoResprays);
        return 0;
    case 2581:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        LatestCmpFlagResult = FALSE;
        if (pVehicle->m_nVehicleFlags.bHasBeenResprayed)
        {
            LatestCmpFlagResult = TRUE;
            pVehicle->m_nVehicleFlags.bHasBeenResprayed = false;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 2582:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);

        AudioEngine.AttachMissionAudioToPhysical(ScriptParams[0] - 1, pVehicle);
        return 0;
    case 2583:
        CollectParameters(2);
        {
            CCarGenerator *CurrCarGen = CTheCarGenerators::GetCarGenerator(ScriptParams[0]);

            CurrCarGen->SetPlayerHasAlreadyOwnedCar(ScriptParams[1]);
        }
        return 0;
    case 2584:
    {
        char ThisNode[8], YesNode[8], NoNode[8];

        ReadTextLabelFromScript(ThisNode, 8);
        ReadTextLabelFromScript(YesNode, 8);
        ReadTextLabelFromScript(NoNode, 8);

        CollectParameters(3);

        CConversations::SetUpConversationNode(ThisNode, YesNode, NoNode, -ScriptParams[0], -ScriptParams[1],
                                              -ScriptParams[2]);
    }
        return 0;
    case 2585:
    {
        char ZoneLabel[8];
        ReadTextLabelFromScript(ZoneLabel, 8);

        Char *pZoneName = TheText.Get(ZoneLabel);

        CHud::SetZoneName(pZoneName, true);
    }
        return 0;
    case 2586:
        PlayAnimScriptCommand(CurrCommand);
        return 0;
    case 2587:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        {
            CPed *pPed2 = CPools::GetPedPool().GetAt(ScriptParams[1]);
            CVehicle *pVehicle2 = NULL;
            LatestCmpFlagResult = FALSE;

            if (pPed->m_nPedFlags.bInVehicle)
                pVehicle = pPed->m_pMyVehicle;

            if (pPed2->m_nPedFlags.bInVehicle)
                pVehicle2 = pPed2->m_pMyVehicle;

            if (pVehicle && pVehicle2)
            {
                if (pVehicle->GetHasCollidedWith(pVehicle2) || pVehicle2->GetHasCollidedWith(pVehicle))
                    LatestCmpFlagResult = TRUE;
            }
            else if (pVehicle)
            {
                if (pPed2->GetHasCollidedWith(pVehicle))
                    LatestCmpFlagResult = TRUE;
            }
            else if (pVehicle2)
            {
                if (pPed->GetHasCollidedWith(pVehicle2))
                    LatestCmpFlagResult = TRUE;
            }
            else if (pPed->GetHasCollidedWith(pPed2))
                LatestCmpFlagResult = TRUE;
            UpdateCompareFlag(LatestCmpFlagResult);
        }
        return 0;
    case 2588:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        if (ScriptParams[1])
        {
            pVehicle->m_VehicleAudioEntity.EnableHelicoptor();
        }
        else
        {
            pVehicle->m_VehicleAudioEntity.DisableHelicoptor();
        }
        return 0;
    case 2589:
        CollectParameters(2);
        {
            const int nPedID = ScriptParams[0];
            pPed = CPools::GetPedPool().GetAt(ScriptParams[1]);

            CTask *pTask = new CTaskComplexSignalAtPed(pPed, -1, false);
            GivePedScriptedTask(nPedID, pTask, CurrCommand);
        }
        return 0;
    case 2590:
        CollectParameters(1);
        CWeapon::ms_bTakePhoto = true;

        CPostEffects::m_bSavePhotoFromScript = ScriptParams[0];
        return 0;
    case 2591:
        CollectParameters(2);
        {
            const float fInc = *(float *)&ScriptParams[1];

            CStats::IncrementStat(ScriptParams[0], fInc);
        }
        return 0;
    case 2592:
        CollectParameters(2);

        FindPlayerPed(ScriptParams[0])->ForceGroupToAlwaysFollow(ScriptParams[1]);
        return 0;
    case 2593:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);

        pVehicle->m_nVehicleFlags.bUseCarCheats = ScriptParams[1];
        return 0;
    case 2594:
        CollectParameters(4);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);

        new_car_colour = CMenuSystem::GetCarColourFromGrid(ScriptParams[0], ScriptParams[3]);
        if (ScriptParams[2] == 1)
        {
            pVehicle->m_colour1 = new_car_colour;
        }
        else
        {
            pVehicle->m_colour2 = new_car_colour;
        }
        return 0;
    case 2595:
        CollectParameters(3);
        {
            int32 nMenuID = ScriptParams[0];
            int32 nItemNum = ScriptParams[1];
            bool8 bHighlight = ScriptParams[2];

            CMenuSystem::HighlightOneItem(nMenuID, nItemNum, bHighlight);
        }
        return 0;
    case 2596:
        CollectParameters(1);
        CCullZones::bMilitaryZonesDisabled = ScriptParams[0];
        return 0;
    case 2597:
        CollectParameters(2);
        {
            float fAlpha = *(float *)&ScriptParams[0];
            float fBeta = *(float *)&ScriptParams[1];

            TheCamera.Cams[TheCamera.ActiveCam].Alpha = fAlpha;
            TheCamera.Cams[TheCamera.ActiveCam].Beta = fBeta;

            if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FOLLOWPED)
            {
                TheCamera.Cams[TheCamera.ActiveCam].Process_FollowPed_SA(FindPlayerPed(-1)->GetPosition(), 0.0f, 0.0f,
                                                                         0.0f, true);
            }
            else if (FindPlayerVehicle(-1, false) &&
                     (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_CAM_ON_A_STRING ||
                      TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_BEHINDBOAT ||
                      TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_BEHINDCAR))
            {
                TheCamera.Cams[TheCamera.ActiveCam].Process_FollowCar_SA(FindPlayerVehicle(-1, false)->GetPosition(),
                                                                         0.0f, 0.0f, 0.0f, true);
            }
        }
        return 0;
    case 2598:
        AudioEngine.RetuneRadio(CStats::FindMostFavoriteRadioStation());
        return 0;
    case 2599:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);

        pPed->m_nPedFlags.bDeathPickupsPersist = (bool)ScriptParams[1];
        return 0;
    }
    return -1;
}
