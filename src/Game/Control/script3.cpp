#include "script.h"
#include "darkel.h"
#include "garages.h"
#include "pathfind.h"
#include "pickups.h"
#include "restart.h"
#include "../Animation/AnimManager.h"
#include "../Animation/CutsceneMgr.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/General.h"
#include "../Core/Pad.h"
#include "../Core/Pools.h"
#include "../Core/World.h"
#include "../Event/Events.h"
#include "../FrontEnd/Radar.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Peds/Gangs.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Coronas.h"
#include "../Renderer/Streaming.h"
#include "../Task/TaskBasic.h"
#include "../Text/messages.h"
#include "../Text/text.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Weapons/explosion.h"

#define strcasecmp _stricmp

Int8 CRunningScript::ProcessCommands500To599(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle;
    CPlayerInfo *pPlayer;
    CPed *pPed;
    CObject *pObj;
    Int32 PlayerSlot;
    Char *pString;
    Char TextLabel[10];
    Char ModelFilename[15];
    CVector vCarUp;
    Int32 ActualIndex, PickupIndex;
    Int16 GarageIndex;
    Char GarageName[10];
    float NumberToSquareRoot, FloatResult;
    float NewX, NewY, NewZ;
    float MinX, MinY, MinZ;
    float MaxX, MaxY, MaxZ;
    float temp_float;
    float RandomFloat;
    Int32 RandomInt;
    UInt8 CharLoop;
    UInt16 loop;
    Int32 ModelIndex, ArrayIndex;
    Bool8 bFound;
    UInt32 UniqueID;

    switch (CurrCommand)
    {
    case 500:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        vCarUp = pVehicle->GetMatrix().GetUp();
        if (vCarUp.z <= 0.3f)
            LatestCmpFlagResult = true;
        else
            LatestCmpFlagResult = false;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 501:
        CollectParameters(1);
        ScriptParams[0] = CPools::GetPedPool().GetIndex(CWorld::Players[ScriptParams[0]].pPed);
        StoreParameters(1);
        return 0;
    case 502:
        CRestart::CancelOverrideRestart();
        return 0;
    case 503:
        CollectParameters(2);
        pPlayer = &CWorld::Players[ScriptParams[0]];
        if (ScriptParams[1])
        {
            pPlayer->pPed->GetPlayerWanted()->m_PoliceBackOff = true;
            CWorld::StopAllLawEnforcersInTheirTracks();
        }
        else
        {
            pPlayer->pPed->GetPlayerWanted()->m_PoliceBackOff = false;
        }
        return 0;
    case 505:
        ReadTextLabelFromScript(TextLabel, 8);
        if (!strcasecmp(TextLabel, "DUMMY"))
            pString = NULL;
        else
            pString = TheText.Get(TextLabel);
        CollectParameters(8);
        CDarkel::StartFrenzy((eWeaponType)ScriptParams[0], ScriptParams[1], ScriptParams[2], ScriptParams[3], (GxtChar *)pString,
                             ScriptParams[4], ScriptParams[5], ScriptParams[6], ScriptParams[7] != 0, false);
        return 0;
    case 506:
        ScriptParams[0] = CDarkel::ReadStatus();
        StoreParameters(1);
        return 0;
    case 507:
        CollectParameters(1);
        NumberToSquareRoot = *(float *)&ScriptParams[0];
        FloatResult = CMaths::Sqrt(NumberToSquareRoot);
        *(float *)&ScriptParams[0] = FloatResult;
        StoreParameters(1);
        return 0;
    case 514:
    case 515:
    case 516:
    case 517:
    case 518:
    case 519:
        LocateCharCarCommand(CurrCommand);
        return 0;
    case 520:
        CollectParameters(2);
        RandomFloat = CGeneral::GetRandomNumberInRange(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1]);
        *(float *)&ScriptParams[0] = RandomFloat;
        StoreParameters(1);
        return 0;
    case 521:
        CollectParameters(2);
        RandomInt = CGeneral::GetRandomNumberInRange(ScriptParams[0], ScriptParams[1]);
        ScriptParams[0] = RandomInt;
        StoreParameters(1);
        return 0;
    case 522:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (pVehicle)
            pVehicle->SetCarDoorLocks((eCarLockState)ScriptParams[1]);
        return 0;
    case 523:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->BlowUpCar(NULL, false);
        return 0;
    case 524:
        CollectParameters(4);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        CExplosion::AddExplosion(NULL, NULL, (eExplosionType)ScriptParams[3], CVector(NewX, NewY, NewZ), 0, true, -1.0f,
                                 false);
        return 0;
    case 525:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        vCarUp = pVehicle->GetMatrix().GetUp();
        if (vCarUp.z >= 0.0f)
            LatestCmpFlagResult = true;
        else
            LatestCmpFlagResult = false;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 531:
        CollectParameters(5);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        NewX = *(float *)&ScriptParams[2];
        NewY = *(float *)&ScriptParams[3];
        NewZ = *(float *)&ScriptParams[4];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY) + 0.5f;
        PickupIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CPickups::GetActualPickupIndex(PickupIndex);
        ScriptParams[0] =
            CPickups::GenerateNewOne(CVector(NewX, NewY, NewZ), ModelIndex, ScriptParams[1], 0, 0, false, NULL);
        StoreParameters(1);
        return 0;
    case 532:
        CollectParameters(1);
        if (CPickups::IsPickUpPickedUp(ScriptParams[0]))
            LatestCmpFlagResult = TRUE;
        else
            LatestCmpFlagResult = FALSE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 533:
        CollectParameters(1);
        CPickups::RemovePickUp(ScriptParams[0]);
        return 0;
    case 534:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            ((CAutomobile *)pVehicle)->SetTaxiLight(true);
        else
            ((CAutomobile *)pVehicle)->SetTaxiLight(false);
        return 0;
    case 535:
        ReadTextLabelFromScript(TextLabel, 8);
        pString = TheText.Get(TextLabel);
        CollectParameters(2);
        CMessages::AddBigMessageQ(pString, ScriptParams[0], ScriptParams[1] - 1);
        return 0;
    case 539:
        ReadTextLabelFromScript(GarageName, 8);
        GarageIndex = CGarages::FindGarageIndex(GarageName);
        CollectParameters(1);
        if (GarageIndex >= 0)
        {
            if (ScriptParams[0] < 0)
            {
                CGarages::SetTargetCarForMissionGarage(GarageIndex, NULL);
            }
            else
            {
                pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
                CGarages::SetTargetCarForMissionGarage(GarageIndex, (CAutomobile *)pVehicle);
            }
        }
        return 0;
    case 540:
        return 0;
    case 545:
        CollectParameters(2);
        if (ScriptParams[1])
            CPad::GetPad(ScriptParams[0])->bApplyBrakes = true;
        else
            CPad::GetPad(ScriptParams[0])->bApplyBrakes = false;
        return 0;
    case 547:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1] == 0)
        {
            CTask *pTask = new CTaskComplexDie(WEAPONTYPE_UNARMED, ANIM_STD_PED, ANIM_STD_KO_FRONT, 4.0f, 0.0f, false,
                                               false, 0, false);
            CEventScriptCommand event(TASK_PRIMARY_PRIMARY, pTask, false);
            pPed->GetPedIntelligence()->AddEvent(event, false);
        }
        else if (pPed->IsPlayer())
        {
            PlayerSlot = CWorld::FindPlayerSlotWithPedPointer(pPed);
            pPed->m_nHealth = MIN(CWorld::Players[PlayerSlot].MaxHealth, ScriptParams[1]);
        }
        else
        {
            pPed->m_nHealth = ScriptParams[1];
            if (pPed->m_nMaxHealth == 100.0f)
                pPed->m_nMaxHealth = ScriptParams[1];
        }
        return 0;
    case 548:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->m_nHealth = ScriptParams[1];
        return 0;
    case 550:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        ScriptParams[0] = pPed->m_nHealth;
        StoreParameters(1);
        return 0;
    case 551:
        CollectParameters(1);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        ScriptParams[0] = pVehicle->m_nHealth;
        StoreParameters(1);
        return 0;
    case 553:
        CollectParameters(3);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        pVehicle->m_colour1 = ScriptParams[1];
        pVehicle->m_colour2 = ScriptParams[2];
        return 0;
    case 554:
        CollectParameters(6);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MinZ = *(float *)&ScriptParams[2];
        MaxX = *(float *)&ScriptParams[3];
        MaxY = *(float *)&ScriptParams[4];
        MaxZ = *(float *)&ScriptParams[5];
        if (MinX > MaxX)
        {
            temp_float = MinX;
            MinX = MaxX;
            MaxX = temp_float;
        }
        if (MinY > MaxY)
        {
            temp_float = MinY;
            MinY = MaxY;
            MaxY = temp_float;
        }
        if (MinZ > MaxZ)
        {
            temp_float = MinZ;
            MinZ = MaxZ;
            MaxZ = temp_float;
        }
        ThePaths.SwitchPedRoadsOffInArea(MinX, MaxX, MinY, MaxY, MinZ, MaxZ, false, false);
        return 0;
    case 555:
        CollectParameters(6);
        MinX = *(float *)&ScriptParams[0];
        MinY = *(float *)&ScriptParams[1];
        MinZ = *(float *)&ScriptParams[2];
        MaxX = *(float *)&ScriptParams[3];
        MaxY = *(float *)&ScriptParams[4];
        MaxZ = *(float *)&ScriptParams[5];
        if (MinX > MaxX)
        {
            temp_float = MinX;
            MinX = MaxX;
            MaxX = temp_float;
        }
        if (MinY > MaxY)
        {
            temp_float = MinY;
            MinY = MaxY;
            MaxY = temp_float;
        }
        if (MinZ > MaxZ)
        {
            temp_float = MinZ;
            MinZ = MaxZ;
            MaxZ = temp_float;
        }
        ThePaths.SwitchPedRoadsOffInArea(MinX, MaxX, MinY, MaxY, MinZ, MaxZ, true, false);
        return 0;
    case 561:
        return 0;
    case 565:
        CollectParameters(3);
        return 0;
    case 566:
        CollectParameters(2);
        return 0;
    case 567:
        CollectParameters(4);
        CGangs::SetGangWeapons(ScriptParams[0], ScriptParams[1], ScriptParams[2], ScriptParams[3]);
        return 0;
    case 571:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        pObj = CPools::GetObjectPool().GetAt(ScriptParams[1]);
        LatestCmpFlagResult = FALSE;
        if (pPed->m_nPedFlags.bInVehicle && pPed->m_pMyVehicle)
            LatestCmpFlagResult = FALSE;
        else if (pPed->GetHasCollidedWith(pObj))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 572:
        CollectParameters(1);
        ScriptParams[0]--;
        ReadTextLabelFromScript(ModelFilename, 8);
        for (CharLoop = 0; CharLoop < 8; CharLoop++)
        {
            // FAKEMATCH (#900): the original compares unsigned
            if ((UInt8)ModelFilename[CharLoop] >= 'A' && (UInt8)ModelFilename[CharLoop] <= 'Z')
                ModelFilename[CharLoop] += 'a' - 'A';
        }
        CStreaming::RequestSpecialChar(ScriptParams[0], ModelFilename, STRFLAG_MISSION_REQUIRED | STRFLAG_FORCE_LOAD);
        CTheScripts::ScriptResourceManager.AddToResourceManager(ScriptParams[0] + 290, 2, this);
        return 0;
    case 573:
        CollectParameters(1);
        ScriptParams[0]--;
        LatestCmpFlagResult = FALSE;
        if (CStreaming::HasSpecialCharLoaded(ScriptParams[0]))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 577:
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CWorld::Players[ScriptParams[0]].IsPlayerInRemoteMode())
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 580:
        CollectParameters(3);
        CCutsceneMgr::SetCutsceneOffset(
            CVector(*(float *)&ScriptParams[0], *(float *)&ScriptParams[1], *(float *)&ScriptParams[2]));
        return 0;
    case 581:
    {
        Char AnimGroupName[16];

        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        ReadTextLabelFromScript(AnimGroupName, 16);
        loop = 0;
        bFound = false;
        while (loop < CAnimManager::GetNumAnimAssocDefinitions() && !bFound)
        {
            if (!strcasecmp(AnimGroupName, CAnimManager::GetAnimGroupName((AssocGroupId)loop)))
                bFound = true;
            else
                loop++;
        }
        pPed->m_motionAnimGroup = (AssocGroupId)loop;
        return 0;
    }
    case 583:
        CollectParameters(1);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        CStreaming::RequestModel(ModelIndex, STRFLAG_MISSION_REQUIRED | STRFLAG_FORCE_LOAD);
        CTheScripts::ScriptResourceManager.AddToResourceManager(ModelIndex, 2, this);
        return 0;
    case 584:
        CollectParameters(1);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        LatestCmpFlagResult = FALSE;
        if (CStreaming::HasModelLoaded(ModelIndex))
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 585:
        CollectParameters(1);
        ModelIndex = ScriptParams[0];
        if (ModelIndex < 0)
        {
            ArrayIndex = -ModelIndex;
            ModelIndex = CTheScripts::UsedObjectArray[ArrayIndex].Index;
        }
        if (CTheScripts::ScriptResourceManager.RemoveFromResourceManager(ModelIndex, 2, this))
            CStreaming::SetMissionDoesntRequireModel(ModelIndex);
        return 0;
    case 591:
        CollectParameters(9);
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        NewZ = *(float *)&ScriptParams[2];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        // the map's lower bound is subtracted, where Android adds 3000
        UniqueID = (UInt32)((NewY - -3000.0f) * 12001.0f);
        UniqueID += NewX - -3000.0f;
        UniqueID += (UInt32)this + (UInt32)PCPointer;
        CCoronas::RegisterCorona(UniqueID, NULL, ScriptParams[6], ScriptParams[7], ScriptParams[8], 255,
                                 CVector(NewX, NewY, NewZ), *(float *)&ScriptParams[3], 450.0f, ScriptParams[4],
                                 ScriptParams[5], CCoronas::CORREFL_SIMPLE, CCoronas::LOSCHECK_OFF, 0, 0.0f, false,
                                 1.5f, false, 15.0f, false, false);
        return 0;
    case 592:
        return 0;
    case 595:
        CClock::StoreClock();
        return 0;
    case 596:
        CClock::RestoreClock();
        return 0;
    case 598:
        CollectParameters(1);
        LatestCmpFlagResult = FALSE;
        if (CWorld::Players[ScriptParams[0]].PlayerState == CPlayerInfo::PLAYERSTATE_PLAYING)
            LatestCmpFlagResult = TRUE;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    }
    return -1;
}

Int8 CRunningScript::ProcessCommands600To699(Int32 CurrCommand)
{
    Bool8 LatestCmpFlagResult;
    CVehicle *pVehicle;
    CPed *pPed;
    Int32 GarageIndex;
    float NewX, NewY, NewZ;
    Int32 BlipIndex, ActualIndex;
    Int16 TotalKills;
    Char GarageName[10];
    Int32 ArrayIndex;

    switch (CurrCommand)
    {
    case 659:
        ScriptParams[0] = 0;
        StoreParameters(1);
        return 0;
    case 660:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            ((CAutomobile *)pVehicle)->m_nAutomobileFlags.bShouldNotChangeColour = false;
        else
            ((CAutomobile *)pVehicle)->m_nAutomobileFlags.bShouldNotChangeColour = true;
        return 0;
    case 662:
        CollectParameters(1);
        ScriptParams[0]--;
        if (CTheScripts::ScriptResourceManager.RemoveFromResourceManager(ScriptParams[0] + 290, 2, this))
            CStreaming::SetMissionDoesntRequireSpecialChar(ScriptParams[0]);
        return 0;
    case 663:
        CollectParameters(1);
        CDarkel::ResetModelsKilledByPlayer(ScriptParams[0]);
        return 0;
    case 664:
        CollectParameters(2);
        TotalKills = CDarkel::QueryModelsKilledByPlayer(ScriptParams[1], ScriptParams[0]);
        ScriptParams[0] = TotalKills;
        StoreParameters(1);
        return 0;
    case 665:
        ReadTextLabelFromScript(GarageName, 8);
        GarageIndex = CGarages::FindGarageIndex(GarageName);
        if (GarageIndex >= 0)
            CGarages::ActivateGarage(GarageIndex);
        return 0;
    case 667:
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
            pObject->ObjectCreatedBy = 6;
        else
            pObject->ObjectCreatedBy = MISSION_OBJECT;
        NewX = *(float *)&ScriptParams[1];
        NewY = *(float *)&ScriptParams[2];
        NewZ = *(float *)&ScriptParams[3];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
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
            CTheScripts::MissionCleanUp.AddEntityToList(ScriptParams[0], 3);
        return 0;
    }
    case 672:
        CollectParameters(1);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        LatestCmpFlagResult = false;
        if (CTheScripts::IsPedStopped(pPed))
            LatestCmpFlagResult = true;
        UpdateCompareFlag(LatestCmpFlagResult);
        return 0;
    case 675:
        CollectParameters(1);
        if (ScriptParams[0])
            TheCamera.SetWideScreenOn();
        else
            TheCamera.SetWideScreenOff();
        return 0;
    case 676:
    case 677:
        return 0;
    case 679:
        CollectParameters(4);
        // FAKEMATCH (#933): Z read first, where case 667 and Android read X first
        NewZ = *(float *)&ScriptParams[2];
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetCoordBlip(BLIPTYPE_CONTACT, CVector(NewX, NewY, NewZ), 2, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::SetBlipSprite(BlipIndex, ScriptParams[3]);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 680:
        CollectParameters(4);
        // FAKEMATCH (#933): Z read first, where case 667 and Android read X first
        NewZ = *(float *)&ScriptParams[2];
        NewX = *(float *)&ScriptParams[0];
        NewY = *(float *)&ScriptParams[1];
        if (NewZ <= -100.0f)
            NewZ = CWorld::FindGroundZForCoord(NewX, NewY);
        BlipIndex = CollectNextParameterWithoutIncreasingPC();
        ActualIndex = CRadar::GetActualBlipArrayIndex(BlipIndex);
        BlipIndex = CRadar::SetCoordBlip(BLIPTYPE_COORDS, CVector(NewX, NewY, NewZ), 5, BLIPDISPLAY_BOTH, ScriptName);
        CRadar::SetBlipSprite(BlipIndex, ScriptParams[3]);
        ScriptParams[0] = BlipIndex;
        StoreParameters(1);
        return 0;
    case 681:
        CollectParameters(2);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pPed->m_nPhysicalFlags.bOnlyDamagedByPlayer = true;
        else
            pPed->m_nPhysicalFlags.bOnlyDamagedByPlayer = false;
        return 0;
    case 682:
        CollectParameters(2);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pVehicle->m_nPhysicalFlags.bOnlyDamagedByPlayer = true;
        else
            pVehicle->m_nPhysicalFlags.bOnlyDamagedByPlayer = false;
        return 0;
    case 683:
        CollectParameters(6);
        pPed = CPools::GetPedPool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pPed->m_nPhysicalFlags.bNotDamagedByBullets = true;
        else
            pPed->m_nPhysicalFlags.bNotDamagedByBullets = false;
        if (ScriptParams[2])
            pPed->m_nPhysicalFlags.bNotDamagedByFlames = true;
        else
            pPed->m_nPhysicalFlags.bNotDamagedByFlames = false;
        if (ScriptParams[3])
            pPed->m_nPhysicalFlags.bIgnoresExplosions = true;
        else
            pPed->m_nPhysicalFlags.bIgnoresExplosions = false;
        if (ScriptParams[4])
            pPed->m_nPhysicalFlags.bNotDamagedByCollisions = true;
        else
            pPed->m_nPhysicalFlags.bNotDamagedByCollisions = false;
        if (ScriptParams[5])
            pPed->m_nPhysicalFlags.bNotDamagedByMelee = true;
        else
            pPed->m_nPhysicalFlags.bNotDamagedByMelee = false;
        return 0;
    case 684:
        CollectParameters(6);
        pVehicle = CPools::GetVehiclePool().GetAt(ScriptParams[0]);
        if (ScriptParams[1])
            pVehicle->m_nPhysicalFlags.bNotDamagedByBullets = true;
        else
            pVehicle->m_nPhysicalFlags.bNotDamagedByBullets = false;
        if (ScriptParams[2])
            pVehicle->m_nPhysicalFlags.bNotDamagedByFlames = true;
        else
            pVehicle->m_nPhysicalFlags.bNotDamagedByFlames = false;
        if (ScriptParams[3])
            pVehicle->m_nPhysicalFlags.bIgnoresExplosions = true;
        else
            pVehicle->m_nPhysicalFlags.bIgnoresExplosions = false;
        if (ScriptParams[4])
            pVehicle->m_nPhysicalFlags.bNotDamagedByCollisions = true;
        else
            pVehicle->m_nPhysicalFlags.bNotDamagedByCollisions = false;
        if (ScriptParams[5])
            pVehicle->m_nPhysicalFlags.bNotDamagedByMelee = true;
        else
            pVehicle->m_nPhysicalFlags.bNotDamagedByMelee = false;
        return 0;
    case 697:
        ReadTextLabelFromScript(GarageName, 8);
        GarageIndex = CGarages::FindGarageIndex(GarageName);
        if (GarageIndex >= 0)
            CGarages::DeActivateGarage(GarageIndex);
        return 0;
    }
    return -1;
}
