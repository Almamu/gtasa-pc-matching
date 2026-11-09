#include "script.h"
#include "cheat.h"
#include "conversations.h"
#include "gamelogic.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/player.h"
#include "../Core/Pools.h"
#include "../Core/World.h"
#include "../FrontEnd/Frontend.h"
#include "../FrontEnd/hud.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskGoTo.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"

// Android's TaskPlayer.h: only what's used here
class CTaskSimpleSwim : public CTaskSimple
{
    uint8 _pad8[8];  // 0x8: not declared yet
public:
    float m_fControlSpeed;  // 0x10
    void SetSwimSpeed(float fSpeed) { m_fControlSpeed = fSpeed; }
};

class CTaskComplexProstituteSolicit
{
public:
    static void GetRidOfPlayerProstitute();
};

#ifdef NONMATCHING
// One difference: in case 2606 the original has the `new` temporary at [esp+0x14] and vTarget at [esp+0x20], where cl puts
// vTarget at [esp+0x14] and the temporary at [esp+0x20]. Declaring pTask first, building the vector in the call or using
// a function-scope vector don't give that. Everything else, the exception funclet aside, is the same.
Int8 CRunningScript::ProcessCommands2600To2699(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CPed *pPed;
    CVehicle *pVehicle;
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
        {
            CVector vec(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]);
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
        {
            CVector vec;
            vec.x = *(float *)&ScriptParams[0];
            vec.y = *(float *)&ScriptParams[1];
            vec.z = *(float *)&ScriptParams[2];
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
            CVector vec(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]);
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

            if (fMult > 0.0f)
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
#endif
