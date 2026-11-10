#include "carai.h"
#include "../Core/General.h"
#include "../Core/Pools.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/ModelInfo.h"
#include "../ModelInfo/VehicleModelInfo.h"
#include "../Peds/Ped.h"
#include "../Peds/PedIntelligence.h"
#include "../Task/TaskCar.h"
#include "../Task/TaskEmergencyServices.h"
#include "../Task/TaskPolice.h"
#include "../Task/TaskTypes.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"

void CCarAI::AddAmbulanceOccupants(CVehicle *pVehicle)
{
    CPed *pDriver = pVehicle->SetUpDriver(-1, false, false);
    CPed *pPassenger = pVehicle->SetupPassenger(1, -1, false, false);
    pDriver->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pDriver->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexMedicTreatInjuredPed(pVehicle, pPassenger, true),
                                                  false);
    pPassenger->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pPassenger->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexMedicTreatInjuredPed(pVehicle, pDriver, false),
                                                     false);
}

void CCarAI::AddFiretruckOccupants(CVehicle *pVehicle)
{
    CPed *pDriver = pVehicle->SetUpDriver(-1, false, false);
    CPed *pPassenger = pVehicle->SetupPassenger(0, -1, false, false);
    pDriver->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pDriver->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexDriveFireTruck(pVehicle, pPassenger, true), false);
    pPassenger->GetPedIntelligence()->AddTaskDefault(new CTaskSimpleCarDrive(pVehicle, NULL, false), false);
    pPassenger->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexDriveFireTruck(pVehicle, pDriver, false), false);
}

void CCarAI::TellOccupantsToLeaveCar(CVehicle *pVehicle)
{
    if (pVehicle->pDriver)
    {
        CTaskComplexCopInCar *pCopInCarTask =
            (CTaskComplexCopInCar *)pVehicle->pDriver->GetPedIntelligence()->FindTaskByType(
                CTaskTypes::TASK_COMPLEX_COP_IN_CAR);
        if (pCopInCarTask)
            pCopInCarTask->SetArrivedAtDestination();
        else
            pVehicle->pDriver->GetPedIntelligence()->AddTaskPrimary(
                new CTaskComplexLeaveCar(pVehicle, 0, 0, true, false), false);
    }

    int iTime = 100;
    for (int i = 0; i < pVehicle->m_nMaxPassengers; i++)
    {
        if (pVehicle->pPassengers[i])
        {
            CTaskComplexCopInCar *pCopInCarTask =
                (CTaskComplexCopInCar *)pVehicle->pPassengers[i]->GetPedIntelligence()->FindTaskByType(
                    CTaskTypes::TASK_COMPLEX_COP_IN_CAR);
            if (pCopInCarTask)
                pCopInCarTask->SetArrivedAtDestination();
            else
            {
                pVehicle->pPassengers[i]->GetPedIntelligence()->AddTaskPrimary(
                    new CTaskComplexLeaveCar(pVehicle, 0, 0, true, false), false);
                iTime += CGeneral::GetRandomNumberInRange(200, 400);
            }
        }
    }
}

void CCarAI::MakeWayForCarWithSiren(CVehicle *pVehicleWithSiren)
{
    CVehiclePool &VehiclePool = CPools::GetVehiclePool();
    CVehicle *pVehicle;
    Int32 i;
    float Distance, SirenCarSpeed, DotProd, DotProd2;
    float SirenCarForwardX, SirenCarForwardY;
    float DeltaX, DeltaY, CarSpeedX, CarSpeedY, CarSpeed;

    i = VehiclePool.GetSize();
    SirenCarSpeed = CMaths::Sqrt(pVehicleWithSiren->m_vecMoveSpeed.x * pVehicleWithSiren->m_vecMoveSpeed.x +
                                 pVehicleWithSiren->m_vecMoveSpeed.y * pVehicleWithSiren->m_vecMoveSpeed.y);

    if (SirenCarSpeed < 0.1f)
        return;

    SirenCarForwardX = pVehicleWithSiren->m_vecMoveSpeed.x / SirenCarSpeed;
    SirenCarForwardY = pVehicleWithSiren->m_vecMoveSpeed.y / SirenCarSpeed;

    while (i--)
    {
        pVehicle = VehiclePool.GetSlot(i);
        if (pVehicle &&
            (pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_CAR ||
             pVehicle->GetBaseVehicleType() == VEHICLE_TYPE_BIKE) &&
            (pVehicle->GetStatus() == STATUS_SIMPLE || pVehicle->GetStatus() == STATUS_PHYSICS) &&
            pVehicle->GetVehicleCreatedBy() == RANDOM_VEHICLE && !pVehicle->GetIsLawEnforcer() &&
            (!pVehicle->pDriver || pVehicle->pDriver->GetCharCreatedBy() == RANDOM_CHAR) &&
            pVehicle != pVehicleWithSiren && !pVehicle->m_nVehicleFlags.bIsAmbulanceOnDuty &&
            !pVehicle->m_nVehicleFlags.bIsFireTruckOnDuty && !pVehicle->m_nVehicleFlags.bMadDriver &&
            ((CVehicleModelInfo *)CModelInfo::GetModelInfo(pVehicle->GetModelIndex()))->GetVehicleList() != 5)
        {
            if (ABS(pVehicleWithSiren->GetPosition().z - pVehicle->GetPosition().z) < 5.0f)
            {
                DeltaX = pVehicle->GetPosition().x - pVehicleWithSiren->GetPosition().x;
                DeltaY = pVehicle->GetPosition().y - pVehicleWithSiren->GetPosition().y;

                Distance = CMaths::Sqrt(DeltaX * DeltaX + DeltaY * DeltaY);

                if (Distance < SirenCarSpeed * 45.0f + 40.0f)
                {
                    CarSpeedX = pVehicle->m_vecMoveSpeed.x;
                    CarSpeedY = pVehicle->m_vecMoveSpeed.y;
                    CarSpeed = CMaths::Sqrt(CarSpeedX * CarSpeedX + CarSpeedY * CarSpeedY);

                    if (CarSpeed > 0.05f)
                    {
                        DotProd = (SirenCarForwardX * DeltaX + SirenCarForwardY * DeltaY) / Distance;
                        if (DotProd > 0.8f)
                        {
                            DotProd2 = SirenCarForwardX * pVehicle->m_pMat->GetForward().x +
                                       SirenCarForwardY * pVehicle->m_pMat->GetForward().y;
                            if (DotProd2 > 0.7f || DotProd2 < -0.9f)
                            {
                                if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_SWIRVELEFT_STOP &&
                                    pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_SWIRVERIGHT_STOP)
                                {
                                    if (SirenCarForwardY * DeltaX - SirenCarForwardX * DeltaY > 0.0f)
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVELEFT_STOP;
                                    else
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVERIGHT_STOP;

                                    if (DotProd2 < 0.0f)
                                    {
                                        if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_SWIRVELEFT_STOP)
                                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVERIGHT_STOP;
                                        else
                                            pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_SWIRVELEFT_STOP;
                                    }

                                    if (pVehicle->AutoPilot.TempAction == CAutoPilot::TEMPACT_SWIRVERIGHT_STOP)
                                        pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;

                                    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2500;
                                }
                                if (pVehicle->GetStatus() != STATUS_GHOST)
                                    pVehicle->SetStatus(STATUS_PHYSICS);
                            }
                            else if (DeltaX * pVehicle->m_vecMoveSpeed.x + DeltaY * pVehicle->m_vecMoveSpeed.y < 0.0f)
                            {
                                if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_WAIT &&
                                    pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_BRAKE)
                                {
                                    pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                                    pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 4000;
                                }
                            }
                        }
                        else if (DeltaX * pVehicle->m_vecMoveSpeed.x + DeltaY * pVehicle->m_vecMoveSpeed.y < 0.0f)
                        {
                            if (pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_WAIT &&
                                pVehicle->AutoPilot.TempAction != CAutoPilot::TEMPACT_BRAKE)
                            {
                                pVehicle->AutoPilot.TempAction = CAutoPilot::TEMPACT_WAIT;
                                pVehicle->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 2000;
                            }
                        }
                    }
                }
            }
        }
    }
}
