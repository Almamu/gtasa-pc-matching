#include "script.h"
#include "darkel.h"
#include "garages.h"
#include "../Core/Camera.h"
#include "../Core/Pools.h"
#include "../Core/World.h"
#include "../FrontEnd/Radar.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/CutsceneObject.h"
#include "../Objects/Object.h"
#include "../Peds/copped.h"
#include "../Peds/Ped.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Automobile.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"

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
