#include "script.h"
#include "../Peds/PedType.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84ade0-84ae80, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"
#include "cheat.h"
#include "gamelogic.h"
#include "pickups.h"
#include "remote.h"
#include "../Animation/CutsceneMgr.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/RadioStations.h"
#include "../Core/Debug.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Stats.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/FileMgr.h"
#include "../Core/localisation.h"
#include "../Core/player.h"
#include "../FrontEnd/Frontend.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/copped.h"
#include "../Peds/PedGeometryAnalyser.h"
#include "../Peds/PedGroup.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/credits.h"
#include "../Renderer/specialfx.h"
#include "../Task/TaskCarAccessories.h"
#include "../Task/TaskCarUtils.h"
#include "../Task/TaskTypes.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Planes.h"
#include "../Vehicles/Vehicle.h"
#include "../skeleton/skeleton.h"
#include <stdio.h>
#include <string.h>

// MiamiViceFlag is unused: San Andreas has no Miami Vice cops
bool CRunningScript::ThisIsAValidRandomCop(uint32 PedModelIndex, Int32 CopFlag, Int32 SwatFlag, Int32 FBIFlag,
                                           Int32 ArmyFlag, Int32 MiamiViceFlag)
{
    // ped model ids: 280-282 the city cops, 284 the bike cop, 285 SWAT, 286 FBI, 287 army (the rural cop, 283,
    // isn't a random cop)
    switch (PedModelIndex)
    {
    case 280:
    case 281:
    case 282:
    case 284:
        if (CopFlag)
            return true;
        break;
    case 285:
        if (SwatFlag)
            return true;
        break;
    case 286:
        if (FBIFlag)
            return true;
        break;
    case 287:
        if (ArmyFlag)
            return true;
        break;
    }
    return false;
}

bool CRunningScript::ThisIsAValidRandomPed(uint32 PedType, Int32 CivilianFlag, Int32 GangFlag, Int32 CriminalFlag)
{
    switch (PedType)
    {
    case PEDTYPE_CIVMALE:
    case PEDTYPE_CIVFEMALE:
        if (CivilianFlag)
            return true;
        break;
    case PEDTYPE_GANG1:
    case PEDTYPE_GANG2:
    case PEDTYPE_GANG3:
    case PEDTYPE_GANG4:
    case PEDTYPE_GANG5:
    case PEDTYPE_GANG6:
    case PEDTYPE_GANG7:
    case PEDTYPE_GANG8:
    case PEDTYPE_GANG9:
        if (GangFlag)
            return true;
        break;
    case PEDTYPE_CRIMINAL:
    case PEDTYPE_PROSTITUTE:
        if (CriminalFlag)
            return true;
        break;
    }
    return false;
}

#ifdef NONMATCHING
// Android's, the same size as the original's. IS_ANY_PICKUP_AT_COORDS only inlines operator- with the pickup's
// position in a local, so it subtracts from the stack where the original reads through GetCoors's pointer (fld [eax])
// and puts its vectors one slot higher. ATTACH_CHAR_TO_CAR pushes the weapon type before storing the vector's x, not
// after, and the loop padding after both moves with them
Int8 CRunningScript::ProcessCommands1100To1199(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CPed *pPed;
    CVehicle *pVehicle;
    CObject *pObj;
    CPlayerInfo *pPlayer;
    CVector TempCoors;
    CVector TempVec;
    float temp_float;
    float NewX, NewY, NewZ;
    Char FileName[50];
    UInt8 CharLoop;
    char *pString;
    Char TextLabel[10];
    UInt32 loop;
    float HeadingLimit;
    CRunningScript *pCurrent, *pNextOne;
    float PercentageToStopMoving, PercentageToCatchUp;
    UInt8 NumberOfFollowers;
    CBaseModelInfo *pBaseInfo;
    Bool8 bPickupFound;
    CPad *pPad;
    Int32 *pGlobalVar, *pLocalVar;
    Int32 ActualIndex, PickupIndex;
    float fLowestFlightHeight, fMinHeightAboveTerrain;

    switch (CurrCommand)
    {
    case 1101:  // COMMAND_LOAD_SPLASH_SCREEN
        return 0;
    case 1104:  // COMMAND_SET_JAMES_CAR_ON_PATH_TO_PLAYER
        return 0;
    case 1105:  // COMMAND_LOAD_END_OF_GAME_TUNE
        return 0;
    case 1107:  // COMMAND_SET_OBJECT_ROTATION
        CollectParameters(4);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        CWorld::Remove(pObj);
        pObj->SetOrientation(*(float *)&ScriptParams[1] * PI / 180.0f, *(float *)&ScriptParams[2] * PI / 180.0f,
                             *(float *)&ScriptParams[3] * PI / 180.0f);
        pObj->UpdateRwMatrix();
        pObj->UpdateRwFrame();
        CWorld::Add(pObj);
        return 0;
    case 1108:  // COMMAND_GET_DEBUG_CAMERA_COORDINATES
        *(float *)&ScriptParams[0] = TheCamera.Cams[2].Source.x;
        *(float *)&ScriptParams[1] = TheCamera.Cams[2].Source.y;
        *(float *)&ScriptParams[2] = TheCamera.Cams[2].Source.z;
        StoreParameters(3);
        return 0;
    case 1111:  // COMMAND_IS_PLAYER_TARGETTING_CHAR
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        pPed = CPools::GetPedPool().GetAt(ScriptParams[1]);
        LatestCmpFlagResult = FALSE;
        if (pPlayer->pPed->GetWeaponLockOnTarget())
        {
            if (pPlayer->pPed->GetWeaponLockOnTarget()->GetIsTypePed())
            {
                if (pPlayer->pPed->GetWeaponLockOnTarget() == pPed)
                    LatestCmpFlagResult = TRUE;
            }
        }
        if (TheCamera.m_bUseMouse3rdPerson && pPlayer->pPed->GetPadFromPlayer()->GetTarget())
        {
            if (pPlayer->pPed->m_pMouseLockOnRecruitPed && pPlayer->pPed->m_pMouseLockOnRecruitPed == pPed)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1112:  // COMMAND_IS_PLAYER_TARGETTING_OBJECT
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[1]);
        LatestCmpFlagResult = FALSE;
        if (pPlayer->pPed->GetWeaponLockOnTarget())
        {
            if (pPlayer->pPed->GetWeaponLockOnTarget()->GetIsTypeObject())
            {
                if (pPlayer->pPed->GetWeaponLockOnTarget() == pObj)
                    LatestCmpFlagResult = TRUE;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1113:  // COMMAND_TERMINATE_ALL_SCRIPTS_WITH_THIS_NAME
        ReadTextLabelFromScript(FileName, 8);
        for (CharLoop = 0; CharLoop < 8; CharLoop++)
        {
            // FAKEMATCH (#900): the original compares the characters unsigned
            if ((UInt8)FileName[CharLoop] >= 'A' && (UInt8)FileName[CharLoop] <= 'Z')
                FileName[CharLoop] += 'a' - 'A';
        }
        pCurrent = CTheScripts::pActiveScripts;
        while (pCurrent)
        {
            pNextOne = pCurrent->pNext;
            if (strcmp(pCurrent->ScriptName, FileName) == 0)
            {
                pCurrent->RemoveScriptFromList(&CTheScripts::pActiveScripts);
                pCurrent->AddScriptToList(&CTheScripts::pIdleScripts);
                pCurrent->ShutdownThisScript();
            }
            pCurrent = pNextOne;
        }
        return 0;
    case 1114:  // COMMAND_DISPLAY_TEXT_WITH_NUMBER
        CollectParameters(2);
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtX =
            *(float *)&ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtY =
            *(float *)&ScriptParams[1];
        CollectParameters(1);
        strncpy(CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextLabel, TextLabel,
                8);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert1 = ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert2 = -1;
        CTheScripts::NumberOfIntroTextLinesThisFrame++;
        return 0;
    case 1115:  // COMMAND_DISPLAY_TEXT_WITH_2_NUMBERS
        CollectParameters(2);
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtX =
            *(float *)&ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextAtY =
            *(float *)&ScriptParams[1];
        CollectParameters(2);
        strncpy(CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].ScriptTextLabel, TextLabel,
                8);
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert1 = ScriptParams[0];
        CTheScripts::IntroTextLines[CTheScripts::NumberOfIntroTextLinesThisFrame].NumberToInsert2 = ScriptParams[1];
        CTheScripts::NumberOfIntroTextLinesThisFrame++;
        return 0;
    case 1116:  // COMMAND_FAIL_CURRENT_MISSION
        CTheScripts::FailCurrentMission = 2;
        return 0;
    case 1117:  // COMMAND_GET_CLOSEST_OBJECT_OF_TYPE
        return 0;
    case 1120:  // COMMAND_SET_INTERPOLATION_PARAMETERS
        CollectParameters(2);
        PercentageToStopMoving = *(float *)&ScriptParams[0];
        PercentageToCatchUp = 100.0f - PercentageToStopMoving;
        TheCamera.SetParametersForScriptInterpolation(PercentageToStopMoving, PercentageToCatchUp, ScriptParams[1]);
        return 0;
    case 1123:  // COMMAND_GET_DEBUG_CAMERA_POINT_AT
        TempCoors.x = TheCamera.Cams[2].Source.x + TheCamera.Cams[2].Front.x;
        *(float *)&ScriptParams[0] = TempCoors.x;
        TempCoors.y = TheCamera.Cams[2].Source.y + TheCamera.Cams[2].Front.y;
        *(float *)&ScriptParams[1] = TempCoors.y;
        TempCoors.z = TheCamera.Cams[2].Source.z + TheCamera.Cams[2].Front.z;
        *(float *)&ScriptParams[2] = TempCoors.z;
        StoreParameters(3);
        return 0;
    case 1124:  // COMMAND_ATTACH_CHAR_TO_CAR
        CollectParameters(8);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[1]);
        NewX = *(float *)&ScriptParams[2];
        NewY = *(float *)&ScriptParams[3];
        NewZ = *(float *)&ScriptParams[4];
        HeadingLimit = *(float *)&ScriptParams[6] * PI / 180.0f;
        pPed->AttachPedToEntity(pVehicle, CVector(NewX, NewY, NewZ), ScriptParams[5], HeadingLimit,
                                (eWeaponType)ScriptParams[7]);
        return 0;
    case 1125:  // COMMAND_DETACH_CHAR_FROM_CAR
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed)
        {
            if (pPed->m_pAttachToEntity)
                pPed->DettachPedFromEntity();
        }
        return 0;
    case 1126:  // COMMAND_SET_CAR_STAY_IN_FAST_LANE
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pVehicle->AutoPilot.bAlwaysInFastLane = true;
        else
            pVehicle->AutoPilot.bAlwaysInFastLane = false;
        return 0;
    case 1127:  // COMMAND_CLEAR_CHAR_LAST_WEAPON_DAMAGE
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed)
            pPed->LastDamagedWeaponType = -1;
        return 0;
    case 1128:  // COMMAND_CLEAR_CAR_LAST_WEAPON_DAMAGE
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle)
            pVehicle->LastDamagedWeaponType = -1;
        return 0;
    case 1129:  // COMMAND_GET_RANDOM_COP_IN_AREA
        return 0;
    case 1132:  // COMMAND_GET_DRIVER_OF_CAR
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle->pDriver)
            ScriptParams[0] = CPools::GetPedPool().GetIndex(pVehicle->pDriver);
        else
            ScriptParams[0] = -1;
        StoreParameters(1);
        return 0;
    case 1133:  // COMMAND_GET_NUMBER_OF_FOLLOWERS
    {
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        NumberOfFollowers = 0;
        CPedGroup *pPedGroup = CPedGroups::GetPedsGroup(pPed);
        if (pPedGroup && pPedGroup->GetGroupMembership()->IsLeader(pPed))
            NumberOfFollowers = pPedGroup->GetGroupMembership()->CountMembersExcludingLeader();
        ScriptParams[0] = NumberOfFollowers;
        StoreParameters(1);
        return 0;
    }
    case 1134:  // COMMAND_GIVE_REMOTE_CONTROLLED_MODEL_TO_PLAYER
        CollectParameters(6);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        CRemote::GivePlayerRemoteControlledCar(NewX, NewY, NewZ, *(float *)&ScriptParams[4] * PI / 180.0f,
                                               ScriptParams[5]);
        return 0;
    case 1136:  // COMMAND_GET_CURRENT_CHAR_WEAPON
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        ScriptParams[0] = pPed->GetWeapon()->m_eWeaponType;
        StoreParameters(1);
        return 0;
    case 1137:  // COMMAND_LOCATE_CHAR_ANY_MEANS_OBJECT_2D
    case 1138:  // COMMAND_LOCATE_CHAR_ON_FOOT_OBJECT_2D
    case 1139:  // COMMAND_LOCATE_CHAR_IN_CAR_OBJECT_2D
    case 1140:  // COMMAND_LOCATE_CHAR_ANY_MEANS_OBJECT_3D
    case 1141:  // COMMAND_LOCATE_CHAR_ON_FOOT_OBJECT_3D
    case 1142:  // COMMAND_LOCATE_CHAR_IN_CAR_OBJECT_3D
        LocateCharObjectCommand(CurrCommand);
        return 0;
    case 1143:  // COMMAND_SET_CAR_TEMP_ACTION
        CollectParameters(3);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->AutoPilot.TempAction = ScriptParams[1];
        pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + ScriptParams[2];
        return 0;
    case 1146:  // COMMAND_IS_CHAR_ON_ANY_BIKE
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
        {
            if (pPed->m_pMyVehicle->GetVehicleAppearance() == APR_BIKE)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1152:  // COMMAND_CAN_CHAR_SEE_DEAD_CHAR
    {
        ePedType PedType;
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        PedType = (ePedType)ScriptParams[1];
        const int N = CEntityScanner::MAX_NUM_ENTITIES;
        CEntity **ppNearbyEntities = pPed->GetPedIntelligence()->GetNearbyPeds();
        LatestCmpFlagResult = FALSE;
        for (loop = 0; loop < N; loop++)
        {
            CEntity *pNearbyEntity = ppNearbyEntities[loop];
            if (pNearbyEntity)
            {
                CPed *pNearbyPed = (CPed *)pNearbyEntity;
                if (!pNearbyPed->IsAlive() && CPedGeometryAnalyser::CanPedTargetPed(*pPed, *pNearbyPed, true))
                {
                    LatestCmpFlagResult = TRUE;
                    break;
                }
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 1153:  // COMMAND_SET_ENTER_CAR_RANGE_MULTIPLIER
        return 0;
    case 1154:  // COMMAND_SET_THREAT_REACTION_RANGE_MULTIPLIER
        return 0;
    case 1156:  // COMMAND_GET_REMOTE_CONTROLLED_CAR
        CollectParameters(1);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (pPlayer->pRemoteVehicle)
            ScriptParams[0] = CPools::GetVehiclePool().GetIndex(pPlayer->pRemoteVehicle);
        else
            ScriptParams[0] = -1;
        StoreParameters(1);
        return 0;
    case 1157:  // COMMAND_IS_PC_VERSION
        UpdateCompareFlag(TRUE);
        return 0;
    case 1160:  // COMMAND_IS_MODEL_AVAILABLE
        CollectParameters(1);
        pBaseInfo = CModelInfo::GetModelInfo(ScriptParams[0]);
        if (pBaseInfo)
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1161:  // COMMAND_SHUT_CHAR_UP
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
        {
            if (pPed)
                pPed->DisablePedSpeech(false);
        }
        else
        {
            if (pPed)
                pPed->EnablePedSpeech();
        }
        return 0;
    case 1162:  // COMMAND_SET_ENABLE_RC_DETONATE
        CollectParameters(1);
        if (ScriptParams[0])
            CVehicle::bDisableRemoteDetonation = false;
        else
            CVehicle::bDisableRemoteDetonation = true;
        return 0;
    case 1163:  // COMMAND_SET_CAR_RANDOM_ROUTE_SEED
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->ForcedRandomSeed = ScriptParams[1];
        return 0;
    case 1164:  // COMMAND_IS_ANY_PICKUP_AT_COORDS
    {
        CVector vecFirst, vecDiff;
        UInt32 PickupIndex;

        CollectParameters(3);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];

        vecFirst = CVector(NewX, NewY, NewZ);

        bPickupFound = FALSE;
        LatestCmpFlagResult = FALSE;
        for (PickupIndex = 0; PickupIndex < NUMPICKUPS && !bPickupFound; PickupIndex++)
        {
            if (CPickups::aPickUps[PickupIndex].Type != PICKUP_NONE)
            {
                CVector Coors = CPickups::aPickUps[PickupIndex].GetCoors();
                vecDiff = Coors - vecFirst;
                if (vecDiff.Magnitude() < 0.5f)
                    bPickupFound = TRUE;
            }
        }
        if (bPickupFound)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    case 1167:  // COMMAND_REMOVE_ALL_CHAR_WEAPONS
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->ClearWeapons();
        return 0;
    case 1169:  // COMMAND_HAS_CHAR_GOT_WEAPON
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        for (loop = 0; loop < 13; loop++)
        {
            if (pPed->m_WeaponSlots[loop].m_eWeaponType == ScriptParams[1])
            {
                LatestCmpFlagResult = TRUE;
                break;
            }
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1171:  // COMMAND_SET_TANK_DETONATE_CARS
        return 0;
    case 1172:  // COMMAND_GET_POSITION_OF_ANALOGUE_STICKS
        CollectParameters(1);
        pPad = CPad::GetPad(ScriptParams[0]);
        ScriptParams[0] = pPad->NewState.LeftStickX;
        ScriptParams[1] = pPad->NewState.LeftStickY;
        ScriptParams[2] = pPad->NewState.RightStickX;
        ScriptParams[3] = pPad->NewState.RightStickY;
        StoreParameters(4);
        return 0;
    case 1173:  // COMMAND_IS_CAR_ON_FIRE
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        // on fire: a fire attached, a car's engine damaged past 224 (burning, as in Fire.cpp's >= 225) or health
        // under 250 (where bikes and boats catch fire)
        LatestCmpFlagResult = FALSE;
        if (pVehicle->m_pFire)
            LatestCmpFlagResult = TRUE;
        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR &&
            ((CAutomobile *)pVehicle)->Damage.GetEngineStatus() >= 225)
            LatestCmpFlagResult = TRUE;
        if (pVehicle->m_nHealth < 250.0f)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1174:  // COMMAND_IS_CAR_TYRE_BURST
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        // the script names a car's wheel (0-3) or 4 for any of them
        if (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
        {
            if (ScriptParams[1] == 4)
            {
                for (loop = 0; loop < 2; loop++)
                {
                    if (((CBike *)pVehicle)->m_nWheelStatus[loop] == DT_WHEEL_BURST)
                        LatestCmpFlagResult = TRUE;
                }
            }
            else
            {
                // a bike has two wheels, front (0) and rear (1): the car's wheels 2 and 3 fold onto them
                if (ScriptParams[1] == 2)
                    ScriptParams[1] = 0;
                else if (ScriptParams[1] == 3)
                    ScriptParams[1] = 1;
                if (((CBike *)pVehicle)->m_nWheelStatus[ScriptParams[1]] == DT_WHEEL_BURST)
                    LatestCmpFlagResult = TRUE;
            }
        }
        else
        {
            if (ScriptParams[1] == 4)
            {
                for (loop = 0; loop < 4; loop++)
                {
                    if (((CAutomobile *)pVehicle)->Damage.GetWheelStatus(loop) == DT_WHEEL_BURST)
                        LatestCmpFlagResult = TRUE;
                }
            }
            else if (((CAutomobile *)pVehicle)->Damage.GetWheelStatus(ScriptParams[1]) == DT_WHEEL_BURST)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1180:  // COMMAND_INITIALISE_OBJECT_PATH
        return 0;
    case 1182:  // COMMAND_SET_OBJECT_PATH_SPEED
        return 0;
    case 1183:  // COMMAND_SET_OBJECT_PATH_POSITION
        return 0;
    case 1185:  // COMMAND_CLEAR_OBJECT_PATH
        return 0;
    case 1186:  // COMMAND_HELI_GOTO_COORDS
        CollectParameters(6);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        fMinHeightAboveTerrain = *(float *)&ScriptParams[4];
        fLowestFlightHeight = *(float *)&ScriptParams[5];
        ((CAutomobile *)pVehicle)->TellHeliToGoToCoors(NewX, NewY, NewZ, fMinHeightAboveTerrain, fLowestFlightHeight);
        return 0;
    case 1187:  // COMMAND_IS_INT_VAR_EQUAL_TO_CONSTANT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        UpdateCompareFlag(*pGlobalVar == ScriptParams[0]);
        return 0;
    case 1188:  // COMMAND_IS_INT_LVAR_EQUAL_TO_CONSTANT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        UpdateCompareFlag(*pLocalVar == ScriptParams[0]);
        return 0;
    case 1189:  // COMMAND_GET_DEAD_CHAR_PICKUP_COORDS
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->CreateDeadPedPickupCoors(&NewX, &NewY, &NewZ);
        *(float *)&ScriptParams[0] = NewX;
        *(float *)&ScriptParams[1] = NewY;
        *(float *)&ScriptParams[2] = NewZ;
        StoreParameters(3);
        return 0;
    case 1190:  // COMMAND_CREATE_PROTECTION_PICKUP
        CollectParameters(5);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
        {
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
            NewZ += 0.5f;
        }
        PickupIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CPickups::GetActualPickupIndex(PickupIndex);
        ScriptParams[0] =
            CPickups::GenerateNewOne(CVector(NewX, NewY, NewZ), MI_PICKUP_REVENUE, PICKUP_ASSET_REVENUE,
                                     ScriptParams[3], ScriptParams[4], false, NULL);
        StoreParameters(1);
        return 0;
    case 1191:  // COMMAND_IS_CHAR_IN_ANY_BOAT
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bInVehicle)
        {
            if (pPed->m_pMyVehicle->GetVehicleAppearance() == APR_BOAT)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1193:  // COMMAND_IS_CHAR_IN_ANY_HELI
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bInVehicle)
        {
            if (pPed->m_pMyVehicle->GetVehicleAppearance() == APR_HELI)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1195:  // COMMAND_IS_CHAR_IN_ANY_PLANE
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bInVehicle)
        {
            if (pPed->m_pMyVehicle->GetVehicleAppearance() == APR_PLANE)
                LatestCmpFlagResult = TRUE;
        }
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1197:  // COMMAND_IS_CHAR_IN_WATER
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = FALSE;
        if (pPed && pPed->m_nPhysicalFlags.bIsInWater)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 1198:  // COMMAND_SET_VAR_INT_TO_CONSTANT
        pGlobalVar = GetPointerToScriptVariable(SCOPE_GLOBAL);
        CollectParameters(1);
        *pGlobalVar = ScriptParams[0];
        return 0;
    case 1199:  // COMMAND_SET_LVAR_INT_TO_CONSTANT
        pLocalVar = GetPointerToScriptVariable(SCOPE_LOCAL);
        CollectParameters(1);
        *pLocalVar = ScriptParams[0];
        return 0;
    }
    return -1;
}
#endif
