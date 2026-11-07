#include "script.h"
#include "restart.h"
#include "../Audio/AudioEngine.h"
#include "../Core/Camera.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Core/user.h"
#include "../Core/zones.h"
#include "../FrontEnd/Radar.h"
#include "../Maths/Maths.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/Ped.h"
#include "../Peds/copped.h"
#include "../Renderer/Shadows.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/cargen.h"
#include "../Weapons/WeaponInfo.h"
#include <string.h>

#ifdef NONMATCHING
// Android's, close but for the register allocation and block layout of a few cases: the original hoists
// &CUserDisplay::OnscnTimer above DISPLAY_ONSCREEN_TIMER's test, keeps the headings of GET_CHAR_HEADING and the others in
// memory between statements, passes some compare flags through a stack slot (mov [esp + 0xc], al, then a dword push)
// and lays out GET_CAR_HEADING's and IS_CHAR_IN_ZONE's blocks in another order
Int8 CRunningScript::ProcessCommands300To399(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle;
    CPed *pPed;
    CVector TempCoors;
    CObject *pObj;
    Char ZoneLabel[10];
    UInt64 FindZoneInt;
    Int32 BlipIndex;
    Int32 ActualIndex;
    float NewX, NewY, NewZ;
    float CosOfRot, SinOfRot;
    float fHeading;
    float NewHeading;

    switch (CurrCommand)
    {
    case 311:  // COMMAND_IS_CAR_MODEL
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = pVehicle->m_nModelIndex == ScriptParams[1];
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 331:  // COMMAND_CREATE_CAR_GENERATOR
    {
        Int32 CarGeneratorIndex;

        CollectParameters(12);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ > -100.0f)
            NewZ += 0.015f;
        CarGeneratorIndex = CTheCarGenerators::CreateCarGenerator(
            NewX, NewY, NewZ, *(float *)&ScriptParams[3], ScriptParams[4],
            ScriptParams[5], ScriptParams[6], ScriptParams[7], ScriptParams[8], ScriptParams[9], ScriptParams[10],
            ScriptParams[11], 0, true);
        ScriptParams[0] = CarGeneratorIndex;
        StoreParameters(1);
        return 0;
    }
    case 332:  // COMMAND_SWITCH_CAR_GENERATOR
    {
        CCarGenerator *CurrCarGen;

        CollectParameters(2);
        CurrCarGen = CTheCarGenerators::GetCarGenerator(ScriptParams[0]);
        if (ScriptParams[1] == 0)
            CurrCarGen->SwitchOff();
        else if (ScriptParams[1] > 100)
            CurrCarGen->SwitchOn();
        else
            CurrCarGen->GenerateNumber(ScriptParams[1]);
        return 0;
    }
    case 334:  // COMMAND_DISPLAY_ONSCREEN_TIMER
    {
        UInt16 VarIndex;

        VarIndex = GetIndexOfGlobalVariable();
        CollectParameters(1);
        if (ScriptParams[0])
            CUserDisplay::OnscnTimer.AddClock(VarIndex, NULL, true);
        else
            CUserDisplay::OnscnTimer.AddClock(VarIndex, NULL, false);
        return 0;
    }
    case 335:  // COMMAND_CLEAR_ONSCREEN_TIMER
    {
        UInt16 VarIndex;

        VarIndex = GetIndexOfGlobalVariable();
        CUserDisplay::OnscnTimer.ClearClock(VarIndex);
        return 0;
    }
    // an empty case (lines 977-1010 are free between 335 and 337): SimplifyCFG drops it and moves the last case (399)
    // into its slot, which gives the original's literal pool order; unconfirmed which value it was
    case 336:  // COMMAND_DISPLAY_ONSCREEN_COUNTER
        break;
    case 337:  // COMMAND_CLEAR_ONSCREEN_COUNTER
    {
        UInt16 VarIndex;

        VarIndex = GetIndexOfGlobalVariable();
        CUserDisplay::OnscnTimer.ClearCounter(VarIndex);
        return 0;
    }
    case 340:  // COMMAND_IS_CHAR_IN_ZONE
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(ZoneLabel, 8);
        FindZoneInt = 0;
        strcpy((Char *)&FindZoneInt, ZoneLabel);
        if (pPed->IsPlayer())
        {
        }
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            TempCoors = pPed->m_pMyVehicle->GetPosition();
        else
            TempCoors = pPed->GetPosition();
        LatestCmpFlagResult = CTheZones::DoesPointLieWithinZoneWithGivenName(&TempCoors, FindZoneInt, ZONE_NAVIGATION) !=
                          FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 344:  // COMMAND_POINT_CAMERA_AT_CAR
        CollectParameters(3);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle)
            TheCamera.TakeControl(pVehicle, ScriptParams[1], ScriptParams[2], 1);
        return 0;
    case 345:  // COMMAND_POINT_CAMERA_AT_CHAR
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed)
        {
            if (pPed->IsPlayer())
                TheCamera.TakeControl(NULL, ScriptParams[1], ScriptParams[2], 1);
            else
                TheCamera.TakeControl(pPed, ScriptParams[1], ScriptParams[2], 1);
        }
        return 0;
    case 346:  // COMMAND_RESTORE_CAMERA
        TheCamera.Restore();
        return 0;
    case 347:  // COMMAND_SHAKE_PAD
        CollectParameters(3);
        CPad::GetPad(ScriptParams[0])->StartShake(ScriptParams[1], ScriptParams[2], 0);
        return 0;
    case 349:  // COMMAND_SET_TIME_SCALE
        CollectParameters(1);
        CTimer::SetTimeScale(*(float *)&ScriptParams[0]);
        return 0;
    case 351:  // COMMAND_SET_FIXED_CAMERA_POSITION
        CollectParameters(6);
        TheCamera.SetCamPositionForFixedMode(
            CVector(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]),
            CVector(*(float *)&ScriptParams[3], *(float *)&ScriptParams[4], *(float *)&ScriptParams[5]));
        return 0;
    case 352:  // COMMAND_POINT_CAMERA_AT_POINT
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        TheCamera.TakeControlNoEntity(CVector(NewX, NewY, NewZ), ScriptParams[3], 1);
        return 0;
    case 353:  // COMMAND_ADD_BLIP_FOR_CAR_OLD
        CollectParameters(3);
        // the blip's old index is looked up but not used (also in the other ADD_BLIP commands)
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        ScriptParams[0] = CRadar::SetEntityBlip(BLIPTYPE_CAR, ScriptParams[0], ScriptParams[1],
                                                (eBlipDisplay)ScriptParams[2], ScriptName);
        StoreParameters(1);
        return 0;
    case 354:  // COMMAND_ADD_BLIP_FOR_CHAR_OLD
        return 0;
    case 356:  // COMMAND_REMOVE_BLIP
        CollectParameters(1);
        CRadar::ClearBlip(ScriptParams[0]);
        return 0;
    case 357:  // COMMAND_CHANGE_BLIP_COLOUR
        CollectParameters(2);
        CRadar::ChangeBlipColour(ScriptParams[0], ScriptParams[1]);
        return 0;
    case 358:  // COMMAND_DIM_BLIP
        return 0;
    case 359:  // COMMAND_ADD_BLIP_FOR_COORD_OLD
        CollectParameters(5);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        ScriptParams[0] = CRadar::SetCoordBlip(BLIPTYPE_COORDS, CVector(NewX, NewY, NewZ), ScriptParams[3],
                                               (eBlipDisplay)ScriptParams[4], ScriptName);
        StoreParameters(1);
        return 0;
    case 360:  // COMMAND_CHANGE_BLIP_SCALE
        CollectParameters(2);
        CRadar::ChangeBlipScale(ScriptParams[0], ScriptParams[1]);
        return 0;
    case 361:  // COMMAND_SET_FADING_COLOUR
        CollectParameters(3);
        TheCamera.SetFadeColour(ScriptParams[0], ScriptParams[1], ScriptParams[2]);
        return 0;
    case 362:  // COMMAND_DO_FADE
        CollectParameters(2);
        TheCamera.Fade(ScriptParams[0] / 1000.0f, ScriptParams[1]);
        if (ScriptParams[1] == CCamera::FADE_IN)
        {
            if (IsThisAMissionScript)
                CTheScripts::bScriptHasFadedOut = false;
        }
        else
        {
            if (IsThisAMissionScript)
                CTheScripts::bScriptHasFadedOut = true;
        }
        return 0;
    case 363:  // COMMAND_GET_FADING_STATUS
        LatestCmpFlagResult = TheCamera.GetFading() != FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 364:  // COMMAND_ADD_HOSPITAL_RESTART
        CollectParameters(5);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        NewHeading = *(float *)&ScriptParams[3];
        BlipIndex = ScriptParams[4];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        CRestart::AddHospitalRestartPoint(CVector(NewX, NewY, NewZ), NewHeading, BlipIndex);
        return 0;
    case 365:  // COMMAND_ADD_POLICE_RESTART
        CollectParameters(5);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        NewHeading = *(float *)&ScriptParams[3];
        BlipIndex = ScriptParams[4];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        CRestart::AddPoliceRestartPoint(CVector(NewX, NewY, NewZ), NewHeading, BlipIndex);
        return 0;
    case 366:  // COMMAND_OVERRIDE_NEXT_RESTART
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        NewHeading = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        CRestart::OverrideNextRestart(CVector(NewX, NewY, NewZ), NewHeading);
        return 0;
    case 367:  // COMMAND_DRAW_SHADOW
        CollectParameters(10);
        TempCoors.x = *(float *)&ScriptParams[1];
        TempCoors.y = *(float *)&ScriptParams[2];
        TempCoors.z = *(float *)&ScriptParams[3];

        if (*(float *)&ScriptParams[4] == 0.0f)
        {
            CosOfRot = *(float *)&ScriptParams[5];
            SinOfRot = 0.0f;
        }
        else
        {
            CosOfRot = CMaths::Cos(*(float *)&ScriptParams[4]) * *(float *)&ScriptParams[5];
            SinOfRot = CMaths::Sin(*(float *)&ScriptParams[4]) * *(float *)&ScriptParams[5];
        }
        CShadows::StoreShadowToBeRendered(ScriptParams[0], &TempCoors, -SinOfRot, CosOfRot, CosOfRot, SinOfRot,
                                          ScriptParams[6], ScriptParams[7], ScriptParams[8], ScriptParams[9]);
        return 0;
    case 370:  // COMMAND_GET_CHAR_HEADING
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (pVehicle)
            fHeading = pVehicle->GetHeading();
        else
            fHeading = pPed->GetHeading();
        fHeading = fHeading * 180.0f / PI;
        if (fHeading < 0.0f)
            fHeading += 360.0f;
        if (fHeading > 360.0f)
            fHeading -= 360.0f;
        *(float *)&ScriptParams[0] = fHeading;
        StoreParameters(1);
        return 0;
    case 371:  // COMMAND_SET_CHAR_HEADING
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        NewHeading = *(float *)&ScriptParams[1];
        if (NewHeading < 0.0f)
            NewHeading += 360.0f;
        if (NewHeading > 360.0f)
            NewHeading -= 360.0f;
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (!pVehicle)
        {
            pPed->m_fCurrentHeading = NewHeading * PI / 180.0f;
            pPed->m_fDesiredHeading = NewHeading * PI / 180.0f;
            pPed->SetHeading(NewHeading * PI / 180.0f);
            pPed->UpdateRwMatrix();
        }
        return 0;
    case 372:  // COMMAND_GET_CAR_HEADING
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        fHeading = pVehicle->GetHeading();
        fHeading = fHeading * 180.0f / PI;
        if (fHeading < 0.0f)
            fHeading += 360.0f;
        if (fHeading > 360.0f)
            fHeading -= 360.0f;
        *(float *)&ScriptParams[0] = fHeading;
        StoreParameters(1);
        return 0;
    case 373:  // COMMAND_SET_CAR_HEADING
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        NewHeading = *(float *)&ScriptParams[1];
        if (NewHeading < 0.0f)
            NewHeading += 360.0f;
        if (NewHeading > 360.0f)
            NewHeading -= 360.0f;
        pVehicle->SetHeading(NewHeading * PI / 180.0f);
        pVehicle->UpdateRwMatrix();
        return 0;
    case 374:  // COMMAND_GET_OBJECT_HEADING
        CollectParameters(1);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        fHeading = pObj->GetHeading();
        fHeading = fHeading * 180.0f / PI;
        if (fHeading < 0.0f)
            fHeading += 360.0f;
        if (fHeading > 360.0f)
            fHeading -= 360.0f;
        *(float *)&ScriptParams[0] = fHeading;
        StoreParameters(1);
        return 0;
    case 375:  // COMMAND_SET_OBJECT_HEADING
        CollectParameters(2);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[0]);
        CWorld::Remove(pObj);
        NewHeading = *(float *)&ScriptParams[1];
        if (NewHeading < 0.0f)
            NewHeading += 360.0f;
        if (NewHeading > 360.0f)
            NewHeading -= 360.0f;
        pObj->SetHeading(NewHeading * PI / 180.0f);
        pObj->UpdateRwMatrix();
        pObj->UpdateRwFrame();
        CWorld::Add(pObj);
        return 0;
    case 377:  // COMMAND_IS_CHAR_TOUCHING_OBJECT
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[1]);
        if (pPed->m_nPedFlags.bInVehicle)
            pVehicle = pPed->m_pMyVehicle;
        else
            pVehicle = NULL;
        if (pVehicle)
            LatestCmpFlagResult = pVehicle->GetHasCollidedWith(pObj);
        else
            LatestCmpFlagResult = pPed->GetHasCollidedWith(pObj);
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 379:  // COMMAND_SET_CHAR_AMMO
        CollectParameters(3);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pPed->SetAmmo((eWeaponType)ScriptParams[1], ScriptParams[2]);
        return 0;
    case 384:  // COMMAND_DECLARE_MISSION_FLAG
    {
        Int8 ArgType;
        UInt16 VarIndex;

        ArgType = CTheScripts::ReadInt8FromScript(PCPointer);
        VarIndex = CTheScripts::ReadUInt16FromScript(PCPointer);
        CTheScripts::OnAMissionFlag = VarIndex;
        return 0;
    }
    case 385:  // COMMAND_DECLARE_MISSION_FLAG_FOR_CONTACT
        return 0;
    case 388:  // COMMAND_IS_CHAR_HEALTH_GREATER
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = pPed->m_nHealth > ScriptParams[1];
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 389:  // COMMAND_IS_CAR_HEALTH_GREATER
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = pVehicle->m_nHealth > ScriptParams[1];
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 390:  // COMMAND_ADD_BLIP_FOR_CAR
        CollectParameters(1);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetEntityBlip(BLIPTYPE_CAR, ScriptParams[0], 0, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::ChangeBlipScale(BlipIndex, 3);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 391:  // COMMAND_ADD_BLIP_FOR_CHAR
        CollectParameters(1);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetEntityBlip(BLIPTYPE_CHAR, ScriptParams[0], 1, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::ChangeBlipScale(BlipIndex, 3);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 392:  // COMMAND_ADD_BLIP_FOR_OBJECT
        CollectParameters(1);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetEntityBlip(BLIPTYPE_OBJECT, ScriptParams[0], 6, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::ChangeBlipScale(BlipIndex, 3);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 393:  // COMMAND_ADD_BLIP_FOR_CONTACT_POINT
        return 0;
    case 394:  // COMMAND_ADD_BLIP_FOR_COORD
        CollectParameters(3);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetCoordBlip(BLIPTYPE_COORDS, CVector(NewX, NewY, NewZ), 5, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::ChangeBlipScale(BlipIndex, 3);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 395:  // COMMAND_CHANGE_BLIP_DISPLAY
        CollectParameters(2);
        CRadar::ChangeBlipDisplay(ScriptParams[0], (eBlipDisplay)ScriptParams[1]);
        return 0;
    case 396:  // COMMAND_ADD_ONE_OFF_SOUND
    {
        CVector vPosition;

        CollectParameters(4);
        vPosition.x = *(float *)&ScriptParams[0];
        vPosition.y = *(float *)&ScriptParams[1];
        vPosition.z = *(float *)&ScriptParams[2];
        AudioEngine.ReportMissionAudioEvent(ScriptParams[3], vPosition);
        return 0;
    }
    case 397:  // COMMAND_ADD_CONTINUOUS_SOUND
        CollectParameters(4);
        StoreParameters(1);
        return 0;
    case 398:  // COMMAND_REMOVE_SOUND
        CollectParameters(1);
        return 0;
    case 399:  // COMMAND_IS_CAR_STUCK_ON_ROOF
        CollectParameters(1);
        LatestCmpFlagResult = CTheScripts::UpsideDownCars.HasCarBeenUpsideDownForAWhile(ScriptParams[0]) != FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    return -1;
}
#endif
