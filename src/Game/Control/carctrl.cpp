#include "carctrl.h"
#include "../Core/General.h"
#include "../Core/Timer.h"
#include "../Core/Wanted.h"
#include "../Core/player.h"
#include "../Peds/population.h"
#include "../Renderer/Streaming.h"
#include "../Vehicles/Vehicle.h"

float CCarCtrl::CarDensityMultiplier = 1.0f;
int32 CCarCtrl::NumRandomCars;
Int32 CCarCtrl::NumLawEnforcerCars;
int32 CCarCtrl::NumMissionCars;
int32 CCarCtrl::NumParkedCars;
int32 CCarCtrl::NumPermanentVehicles;
int32 CCarCtrl::NumAmbulancesOnDuty;
int32 CCarCtrl::NumFireTrucksOnDuty;
UInt32 CCarCtrl::LastTimeAmbulanceCreated;
UInt32 CCarCtrl::LastTimeFireTruckCreated;
UInt32 CCarCtrl::LastTimeLawEnforcerCreated;
float CCarCtrl::TimeNextMadDriverChaseCreated;
UInt8 CCarCtrl::CountDownToCarsAtStart;
bool CCarCtrl::bCarsGeneratedAroundCamera;
bool CCarCtrl::bAllowEmergencyServicesToBeCreated = true;

CVehicle *apCarsToKeep[2];
UInt32 aCarsToKeepTime[2];

Int32 SequenceElements;
Int32 SequenceRandomOffset;
bool bSequenceOtherWay;

void CCarCtrl::Init()
{
    Int32 C;

    CarDensityMultiplier = 1.0f;
    NumLawEnforcerCars = NumRandomCars = 0;
    NumMissionCars = 0;
    NumParkedCars = 0;
    NumPermanentVehicles = 0;
    NumAmbulancesOnDuty = 0;
    NumFireTrucksOnDuty = 0;
    LastTimeAmbulanceCreated = 0;
    LastTimeFireTruckCreated = 0;
    TimeNextMadDriverChaseCreated = CGeneral::GetRandomNumberInRange(600.0f, 1200.0f);
    bAllowEmergencyServicesToBeCreated = true;
    bCarsGeneratedAroundCamera = false;

    CountDownToCarsAtStart = 2;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }

    for (C = 0; C < 11; C++)
    {
        CPopulation::m_LoadedGangCars[C].Clear();
    }
    CPopulation::m_AppropriateLoadedCars.Clear();
    CPopulation::m_InAppropriateLoadedCars.Clear();
    CPopulation::m_LoadedBoats.Clear();
}

void CCarCtrl::ReInit()
{
    Int32 C;

    CarDensityMultiplier = 1.0f;
    NumLawEnforcerCars = NumRandomCars = 0;
    NumMissionCars = 0;
    NumParkedCars = 0;
    NumPermanentVehicles = 0;
    NumAmbulancesOnDuty = 0;
    NumFireTrucksOnDuty = 0;
    LastTimeLawEnforcerCreated = 0;

    bAllowEmergencyServicesToBeCreated = true;

    CountDownToCarsAtStart = 2;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }

    for (C = 0; C < 11; C++)
    {
        CPopulation::m_LoadedGangCars[C].Clear();
    }
    CPopulation::m_AppropriateLoadedCars.Clear();
    CPopulation::m_InAppropriateLoadedCars.Clear();
    CPopulation::m_LoadedBoats.Clear();
}

void CCarCtrl::InitSequence(Int32 NumElements)
{
    SequenceElements = NumElements;

    SequenceRandomOffset = CGeneral::GetRandomNumber() % SequenceElements;

    // FAKEMATCH (#TODO-SEQ): only the byte cast gives the original's `shr al, 4` (Android: `(GetRandomNumber() & 16) != 0`)
    bSequenceOtherWay = ((UInt8)CGeneral::GetRandomNumber() & 16) != 0;
}

Int32 CCarCtrl::FindSequenceElement(Int32 Element)
{
    if (bSequenceOtherWay)
    {
        return (Element + SequenceRandomOffset) % SequenceElements;
    }
    else
    {
        return (SequenceRandomOffset - Element + SequenceElements) % SequenceElements;
    }
}

int32 CCarCtrl::ChooseCarModelToLoad(int32 CarGroup)
{
    for (Int32 C = 0; C < 16; C++)
    {
        int32 index = CGeneral::GetRandomNumberInRange(0, CPopulation::GetNumCarsInGroup(CarGroup));

        Int32 MI = CPopulation::GetCarGroupCar(CarGroup, index);
        if (!CStreaming::HasModelLoaded(MI))
        {
            return MI;
        }
    }
    return -1;
}

int32 CCarCtrl::ChooseBoatModel()
{
    return CPopulation::m_LoadedBoats.PickLeastUsedModel(1);
}

int32 CCarCtrl::ChoosePoliceCarModel(Bool bNoBikes)
{
    // 427: the SWAT van (enforcer), 285: the SWAT ped
    if (FindPlayerWanted(-1)->AreSwatRequired() && CStreaming::HasModelLoaded(427) && CStreaming::HasModelLoaded(285))
    {
        if (CGeneral::GetRandomNumberInRange(0, 3) == 2)
        {
            return 427;
        }
    }
    // 490: the FBI rancher, 286: the FBI ped
    else if (FindPlayerWanted(-1)->AreFbiRequired() && CStreaming::HasModelLoaded(490) &&
             CStreaming::HasModelLoaded(286))
    {
        return 490;
    }
    // 432: the Rhino, 433: the Barracks, 287: the army ped
    else if (FindPlayerWanted(-1)->AreArmyRequired() && CStreaming::HasModelLoaded(432) &&
             CStreaming::HasModelLoaded(433) && CStreaming::HasModelLoaded(287))
    {
        return CGeneral::GetRandomTrueFalse() ? 433 : 432;
    }

    return CStreaming::GetDefaultCopCarModel(bNoBikes);
}

int32 CCarCtrl::ChooseGangCarModel(int32 gang)
{
    return CPopulation::PickGangCar(gang);
}

void CCarCtrl::RegisterVehicleOfInterest(CVehicle *pVeh)
{
    Int16 C, OldestC;
    UInt32 OldestTime;

    for (C = 0; C < 2; C++)
    {
        if (pVeh == apCarsToKeep[C])
        {
            aCarsToKeepTime[C] = CTimer::GetTimeInMilliseconds();
            return;
        }
    }

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == NULL)
        {
            apCarsToKeep[C] = pVeh;
            aCarsToKeepTime[C] = CTimer::GetTimeInMilliseconds();
            return;
        }
    }

    OldestTime = 0xffffffff;
    OldestC = 0;
    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] && aCarsToKeepTime[C] < OldestTime)
        {
            OldestC = C;
            OldestTime = aCarsToKeepTime[C];
        }
    }

    apCarsToKeep[OldestC] = pVeh;
    aCarsToKeepTime[OldestC] = CTimer::GetTimeInMilliseconds();
}

UInt8 CCarCtrl::IsThisVehicleInteresting(CVehicle *pVeh)
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == pVeh)
            return true;
    }
    return false;
}

void CCarCtrl::RemoveFromInterestingVehicleList(CVehicle *pVeh)
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        if (apCarsToKeep[C] == pVeh)
            apCarsToKeep[C] = NULL;
    }
}

void CCarCtrl::ClearInterestingVehicleList()
{
    Int16 C;

    for (C = 0; C < 2; C++)
    {
        apCarsToKeep[C] = NULL;
    }
}

void CCarCtrl::PruneVehiclesOfInterest()
{
    if ((CTimer::m_FrameCounter & 63) == 19)
    {
        if (FindPlayerCoors(-1).z < 950.0f)
        {
            for (Int32 C = 0; C < 2; C++)
            {
                if (apCarsToKeep[C] && CTimer::GetTimeInMilliseconds() > aCarsToKeepTime[C] + 180000)
                {
                    apCarsToKeep[C] = NULL;
                }
            }
        }
    }
}

UInt8 CCarCtrl::IsThisVehicleOnRadar(CVehicle *pVeh, int32 *pColourCode)
{
    if (pVeh->GetIsLawEnforcer())
    {
        *pColourCode = 2;
        return true;
    }
    else if (pVeh->m_nVehicleFlags.bIsLocked)
    {
        *pColourCode = 3;
        return true;
    }
    else
    {
        *pColourCode = 1;
        return true;
    }
}

void CCarCtrl::SwitchVehicleToRealPhysics(CVehicle *pVeh)
{
    pVeh->SetStatus(STATUS_PHYSICS);

    pVeh->AutoPilot.TempAction = CAutoPilot::TEMPACT_NONE;

    pVeh->AutoPilot.LastTimeNotStuck = CTimer::GetTimeInMilliseconds() + 2000;
    pVeh->AutoPilot.LastTimeMoving = CTimer::GetTimeInMilliseconds();

    pVeh->m_nNoOfStaticFrames = 0;
}

// AddOrSub 0 counts the car in, anything else counts it out
void CCarCtrl::UpdateCarCount(CVehicle *pVeh, UInt8 AddOrSub)
{
    if (AddOrSub == 0)
    {
        switch (pVeh->GetVehicleCreatedBy())
        {
        case RANDOM_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                NumLawEnforcerCars++;
            }
            NumRandomCars++;
            break;
        }
        case MISSION_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                pVeh->m_nVehicleFlags.bIsLawEnforcer = false;
                NumLawEnforcerCars--;
            }
            NumMissionCars++;
            break;
        }
        case PARKED_VEHICLE:
        {
            NumParkedCars++;
            break;
        }
        case PERMANENT_VEHICLE:
        {
            NumPermanentVehicles++;
            break;
        }
        default:
            break;
        }
    }
    else
    {
        switch (pVeh->GetVehicleCreatedBy())
        {
        case RANDOM_VEHICLE:
        {
            if (pVeh->GetIsLawEnforcer())
            {
                NumLawEnforcerCars--;
                if (NumLawEnforcerCars < 0)
                    NumLawEnforcerCars = 0;
            }
            NumRandomCars--;
            if (NumRandomCars < 0)
                NumRandomCars = 0;
            break;
        }
        case MISSION_VEHICLE:
        {
            NumMissionCars--;
            if (NumMissionCars < 0)
                NumMissionCars = 0;
            break;
        }
        case PARKED_VEHICLE:
        {
            NumParkedCars--;
            if (NumParkedCars < 0)
                NumParkedCars = 0;
            break;
        }
        case PERMANENT_VEHICLE:
        {
            NumPermanentVehicles--;
            if (NumPermanentVehicles < 0)
                NumPermanentVehicles = 0;
            break;
        }
        }
    }
}

bool CCarCtrl::ThisRoadObjectCouldMove(UInt32 ModelIndex)
{
    return false;
}

bool CCarCtrl::MapCouldMoveInThisArea(float TestX, float TestY)
{
    return false;
}

bool CCarCtrl::BoatWithTallMast(UInt32 MI)
{
    switch (MI)
    {
    case 454:  // tropic
    case 484:  // marquis
        return true;
    }
    return false;
}

// The cruise speed multiplier for the path node's speed (its 2-bit Speed: 0, 1 or 2, 1 the normal one; -1 for the
// drive-throughs, PickNextNodeAccordingStrategy)
float CCarCtrl::FindSpeedMultiplierWithSpeedFromNodes(Int8 SpeedFromNodes)
{
    float ReturnVal;

    switch (SpeedFromNodes)
    {
    case -1:
        ReturnVal = 0.5f;
        break;
    case 0:
        ReturnVal = 0.65f;
        break;
    case 2:
        ReturnVal = 2.3f;
        break;
    default:
        ReturnVal = 1.0f;
        break;
    }
    return ReturnVal;
}
