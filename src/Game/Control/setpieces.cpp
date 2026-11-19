#include "setpieces.h"
#include "carai.h"
#include "../Collision/ColPoint.h"
#include "../Core/Timer.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../Collision/ColModel.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Peds/PedIntelligence.h"
#include "../Peds/PlayerPed.h"
#include "../Peds/copped.h"
#include "../Renderer/Streaming.h"
#include "../Task/TaskPolice.h"
#include "../Vehicles/Automobile.h"

// FAKEMATCH (#3042): libGTASA has this body in BaseModelInfo.h (line 122); defined here, likely to steer the header's
// symbol counts
inline CBoundingBox &CBaseModelInfo::GetBoundingBox()
{
    return *m_pColModel;
}

// FAKEMATCH (#3043): libGTASA has this body in Entity.h (line 258); defined here, likely to steer the header's symbol
// counts
inline float CEntity::GetBoundRadius() const
{
    return CModelInfo::GetBoundingBox(m_nModelIndex).GetBoundRadius();
}

Int32 CSetPieces::NumSetPieces;
bool CSetPieces::bDebug;
CSetPiece CSetPieces::aSetPieces[NUM_SETPIECES];

void CSetPieces::Init()
{
    NumSetPieces = 0;
    bDebug = false;
}

void CSetPieces::AddOne(UInt8 Type, CVector2D ActivationAreaMin, CVector2D ActivationAreaMax,
                        CVector2D GenerationCoors1, CVector2D HelperPoint1, CVector2D GenerationCoors2,
                        CVector2D HelperPoint2)
{
    if (NumSetPieces < NUM_SETPIECES)
    {
        aSetPieces[NumSetPieces].Type = Type;
        aSetPieces[NumSetPieces].SetActivationAreaMin(CVector2D(CMaths::Min(ActivationAreaMin.x, ActivationAreaMax.x),
                                                                CMaths::Min(ActivationAreaMin.y, ActivationAreaMax.y)));
        aSetPieces[NumSetPieces].SetActivationAreaMax(CVector2D(CMaths::Max(ActivationAreaMin.x, ActivationAreaMax.x),
                                                                CMaths::Max(ActivationAreaMin.y, ActivationAreaMax.y)));
        aSetPieces[NumSetPieces].SetGenerationCoors1(GenerationCoors1);
        aSetPieces[NumSetPieces].SetHelperPoint1(HelperPoint1);
        aSetPieces[NumSetPieces].SetGenerationCoors2(GenerationCoors2);
        aSetPieces[NumSetPieces].SetHelperPoint2(HelperPoint2);
        NumSetPieces++;
    }
}

CCopPed *CSetPiece::TryToGenerateCopPed(CVector2D Coors)
{
    // FAKEMATCH (#3473): libGTASA's DWARF has no inlined CVector constructor in this function, as with Android's
    // `CVector PlaceCoors;` and `PlaceCoors = CVector(...);`, but that form is 17 bytes longer under cl
    CVector PlaceCoors(Coors.x, Coors.y, 1000.0f);
    CColPoint TestColPoint;
    CEntity *TestEntity;
    CCopPed *pCopPed;

    if (CWorld::ProcessVerticalLine(PlaceCoors, -1000.0f, TestColPoint, TestEntity, true, false, false, false, true,
                                    false, NULL))
    {
        PlaceCoors.z = TestColPoint.GetPosition().z + 0.9f;
    }

    Int16 Num;
    CWorld::FindObjectsKindaColliding(PlaceCoors, 0.6f, false, &Num, 16, NULL, false, true, true, false, false);
    if (Num == 0)
    {
        pCopPed = new CCopPed(COPTYPE_NORMAL);
        pCopPed->GetMatrix().tx = PlaceCoors.x;
        pCopPed->GetMatrix().ty = PlaceCoors.y;
        pCopPed->GetMatrix().tz = PlaceCoors.z;
        CWorld::Add(pCopPed);
        return pCopPed;
    }

    return NULL;
}

CAutomobile *CSetPiece::TryToGenerateCopCar(CVector2D Coors, CVector2D DirectionPoint)
{
    Int32 MI = CStreaming::GetDefaultCopCarModel(true);

    if (MI < 0)
        return NULL;

    CAutomobile *pCar = new CAutomobile(MI, RANDOM_VEHICLE, true);

    // FAKEMATCH (#3473): libGTASA's DWARF has no inlined CVector constructor in this function, as with Android's
    // `CVector PlaceCoors;` and `PlaceCoors = CVector(...);`, but that form is 19 bytes longer under cl
    CVector PlaceCoors(Coors.x, Coors.y, 1000.0f);
    CColPoint TestColPoint;
    CEntity *TestEntity;
    if (CWorld::ProcessVerticalLine(PlaceCoors, -1000.0f, TestColPoint, TestEntity, true, false, false, false, true,
                                    false, NULL))
    {
        PlaceCoors.z = TestColPoint.GetPosition().z + pCar->GetHeightAboveRoad();
    }

    CVector Front;
    Front = CVector(DirectionPoint.x - Coors.x, DirectionPoint.y - Coors.y, 0.0f);
    Front.Normalise();

    pCar->GetMatrix().xy = Front.x;
    pCar->GetMatrix().yy = Front.y;
    pCar->GetMatrix().zy = 0.0f;
    pCar->GetMatrix().xx = Front.y;
    pCar->GetMatrix().yx = -Front.x;
    pCar->GetMatrix().zx = 0.0f;
    pCar->GetMatrix().xz = 0.0f;
    pCar->GetMatrix().yz = 0.0f;
    pCar->GetMatrix().zz = 1.0f;
    pCar->GetMatrix().tx = PlaceCoors.x;
    pCar->GetMatrix().ty = PlaceCoors.y;
    pCar->GetMatrix().tz = PlaceCoors.z;

    Int16 Num;
    CWorld::FindObjectsKindaColliding(PlaceCoors, pCar->GetBoundRadius(), false, &Num, 16, NULL, false, true, true,
                                      false, false);
    if (Num == 0)
    {
        pCar->ChangeLawEnforcerState(true);
        CWorld::Add(pCar);
        return pCar;
    }

    delete pCar;
    return NULL;
}

void CSetPiece::Update()
{
    if (LastActivationTime == 0 || CTimer::GetTimeInMilliseconds() > LastActivationTime + 40000)
    {
        CAutomobile *pCar1, *pCar2;
        CCopPed *pCopPed1, *pCopPed2;
        CVector PlayerCoors = FindPlayerCoors();
        float HeightZ;

        if (PlayerCoors.x < GetActivationAreaMinX() || PlayerCoors.x > GetActivationAreaMaxX() ||
            PlayerCoors.y < GetActivationAreaMinY() || PlayerCoors.y > GetActivationAreaMaxY())
        {
            return;
        }

        switch (Type)
        {
        case SP_TWOCOPCARSINALLEY:
        case SP_TWOFASTCOPCARSINALLEY:
            if (FindPlayerPed()->GetWantedLevel() < 1)
                return;
            if (FindPlayerVehicle())
                return;

            pCar1 = TryToGenerateCopCar(GetGenerationCoors1(), GetHelperPoint1());
            if (!pCar1)
                return;
            pCar2 = TryToGenerateCopCar(GetGenerationCoors2(), GetHelperPoint2());
            if (pCar2)
            {
                pCar1->SetStatus(STATUS_PHYSICS);
                pCar1->AutoPilot.CruiseSpeed = 4;
                if (Type == SP_TWOFASTCOPCARSINALLEY)
                    pCar1->AutoPilot.CruiseSpeed = 24;
                pCar1->AutoPilot.ActualSpeed = pCar1->AutoPilot.CruiseSpeed;
                pCar1->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_SLOWDOWNFORCARS;
                pCar1->AutoPilot.Mission = CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1;
                pCar1->AutoPilot.TargetCoors = CVector(GetHelperPoint1X(), GetHelperPoint1Y(), 0.0f);
                pCar1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 25000;
                CCarAI::AddPoliceCarOccupants(pCar1, false);

                pCar2->SetStatus(STATUS_PHYSICS);
                pCar2->AutoPilot.CruiseSpeed = 4;
                if (Type == SP_TWOFASTCOPCARSINALLEY)
                    pCar2->AutoPilot.CruiseSpeed = 24;
                pCar2->AutoPilot.ActualSpeed = pCar2->AutoPilot.CruiseSpeed;
                pCar2->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_SLOWDOWNFORCARS;
                pCar2->AutoPilot.Mission = CAutoPilot::MISSION_SLOWLY_DRIVE_TOWARDS_PLAYER_1;
                pCar2->AutoPilot.TargetCoors = CVector(GetHelperPoint2X(), GetHelperPoint2Y(), 0.0f);
                pCar2->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 25000;
                CCarAI::AddPoliceCarOccupants(pCar2, false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
                break;
            }

            CWorld::Remove(pCar1);
            delete pCar1;
            return;
        case SP_CARBLOCKINGPLAYERFROMSIDE:
            if (FindPlayerPed()->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle())
                return;

            if ((FindPlayerCoors().x - GetGenerationCoors1X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors1Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar1 = TryToGenerateCopCar(GetGenerationCoors1(), GetHelperPoint1());
                if (!pCar1)
                    return;

                pCar1->SetStatus(STATUS_PHYSICS);
                pCar1->AutoPilot.CruiseSpeed = 16;
                pCar1->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_PLOUGHTHROUGH;
                pCar1->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK;
                pCar1->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                pCar1->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                pCar1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                pCar1->m_vecMoveSpeed = pCar1->GetMatrix().GetForward() * (2.0f / 3.0f);
                CCarAI::AddPoliceCarOccupants(pCar1, false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
            }
            break;
        case SP_CARRAMMINGPLAYERFROMSIDE:
            if (FindPlayerPed()->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle())
                return;

            if ((FindPlayerCoors().x - GetGenerationCoors1X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors1Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar1 = TryToGenerateCopCar(GetGenerationCoors1(), GetHelperPoint1());
                if (!pCar1)
                    return;

                pCar1->SetStatus(STATUS_PHYSICS);
                pCar1->AutoPilot.CruiseSpeed = 16;
                pCar1->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                pCar1->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_CLOSE;
                pCar1->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                pCar1->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                pCar1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                pCar1->m_vecMoveSpeed = pCar1->GetMatrix().GetForward() * (2.0f / 3.0f);
                CCarAI::AddPoliceCarOccupants(pCar1, false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
            }
            break;
        case SP_CREATECOPPERONFOOT:
        {
            if (FindPlayerPed()->GetWantedLevel() < 1)
                return;
            if (FindPlayerVehicle())
                return;

            pCopPed1 = TryToGenerateCopPed(GetGenerationCoors1());
            if (!pCopPed1)
                return;

            HeightZ = CWorld::FindGroundZForCoord(GetHelperPoint1X(), GetHelperPoint1Y());
            pCopPed1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
            pCopPed1->m_nPedFlags.bCullExtraFarAway = true;

            CTask *pTask = new CTaskComplexGoToPointAndStandStill(
                PEDMOVE_RUN, CVector(GetHelperPoint1X(), GetHelperPoint1Y(), HeightZ),
                CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false);
            pCopPed1->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexBeCop(PEDMOVE_WALK, 0, pTask), false);

            LastActivationTime = CTimer::GetTimeInMilliseconds();
            break;
        }
        case SP_CREATETWOCOPPERSONFOOT:
        {
            if (FindPlayerPed()->GetWantedLevel() < 1)
                return;
            if (FindPlayerVehicle())
                return;

            pCopPed1 = TryToGenerateCopPed(GetGenerationCoors1());
            if (!pCopPed1)
                return;

            HeightZ = CWorld::FindGroundZForCoord(GetHelperPoint1X(), GetHelperPoint1Y());
            pCopPed1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
            pCopPed1->m_nPedFlags.bCullExtraFarAway = true;

            CTask *pTask = new CTaskComplexGoToPointAndStandStill(
                PEDMOVE_RUN, CVector(GetHelperPoint1X(), GetHelperPoint1Y(), HeightZ),
                CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false);
            pCopPed1->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexBeCop(PEDMOVE_WALK, 0, pTask), false);

            pCopPed2 = TryToGenerateCopPed(GetGenerationCoors2());
            if (pCopPed2)
            {
                HeightZ = CWorld::FindGroundZForCoord(GetHelperPoint2X(), GetHelperPoint2Y());
                pCopPed2->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                pCopPed2->m_nPedFlags.bCullExtraFarAway = true;

                pTask = new CTaskComplexGoToPointAndStandStill(
                    PEDMOVE_RUN, CVector(GetHelperPoint1X(), GetHelperPoint1Y(), HeightZ),
                    CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                    CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false, false);
                pCopPed2->GetPedIntelligence()->AddTaskPrimary(new CTaskComplexBeCop(PEDMOVE_WALK, 0, pTask), false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
                break;
            }

            CWorld::Remove(pCopPed1);
            delete pCopPed1;
            return;
        }
        case SP_TWOCARSBLOCKINGPLAYERFROMSIDE:
            if (FindPlayerPed()->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle())
                return;

            if ((FindPlayerCoors().x - GetGenerationCoors1X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors1Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar1 = TryToGenerateCopCar(GetGenerationCoors1(), GetHelperPoint1());
                if (pCar1)
                {
                    pCar1->SetStatus(STATUS_PHYSICS);
                    pCar1->AutoPilot.CruiseSpeed = 16;
                    pCar1->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_PLOUGHTHROUGH;
                    pCar1->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK;
                    pCar1->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                    pCar1->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                    pCar1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                    pCar1->m_vecMoveSpeed = pCar1->GetMatrix().GetForward() * (2.0f / 3.0f);
                    CCarAI::AddPoliceCarOccupants(pCar1, false);

                    LastActivationTime = CTimer::GetTimeInMilliseconds();
                }
            }

            if ((FindPlayerCoors().x - GetGenerationCoors2X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors2Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar2 = TryToGenerateCopCar(GetGenerationCoors2(), GetHelperPoint2());
                if (!pCar2)
                    return;

                pCar2->SetStatus(STATUS_PHYSICS);
                pCar2->AutoPilot.CruiseSpeed = 16;
                pCar2->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_PLOUGHTHROUGH;
                pCar2->AutoPilot.Mission = CAutoPilot::MISSION_BLOCKPLAYER_FORWARDANDBACK;
                pCar2->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                pCar2->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                pCar2->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                pCar2->m_vecMoveSpeed = pCar2->GetMatrix().GetForward() * (2.0f / 3.0f);
                CCarAI::AddPoliceCarOccupants(pCar2, false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
            }
            break;
        case SP_TWOCARSRAMMINGPLAYERFROMSIDE:
            if (FindPlayerPed()->GetWantedLevel() < 2)
                return;
            if (!FindPlayerVehicle())
                return;

            if ((FindPlayerCoors().x - GetGenerationCoors1X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors1Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar1 = TryToGenerateCopCar(GetGenerationCoors1(), GetHelperPoint1());
                if (pCar1)
                {
                    pCar1->SetStatus(STATUS_PHYSICS);
                    pCar1->AutoPilot.CruiseSpeed = 16;
                    pCar1->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                    pCar1->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_CLOSE;
                    pCar1->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                    pCar1->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                    pCar1->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                    pCar1->m_vecMoveSpeed = pCar1->GetMatrix().GetForward() * (2.0f / 3.0f);
                    CCarAI::AddPoliceCarOccupants(pCar1, false);

                    LastActivationTime = CTimer::GetTimeInMilliseconds();
                }
            }

            if ((FindPlayerCoors().x - GetGenerationCoors2X()) * FindPlayerSpeed().x +
                    (FindPlayerCoors().y - GetGenerationCoors2Y()) * FindPlayerSpeed().y <
                0.0f)
            {
                pCar2 = TryToGenerateCopCar(GetGenerationCoors2(), GetHelperPoint2());
                if (!pCar2)
                    return;

                pCar2->SetStatus(STATUS_PHYSICS);
                pCar2->AutoPilot.CruiseSpeed = 16;
                pCar2->AutoPilot.DrivingMode = CAutoPilot::DRIVINGMODE_AVOIDCARS;
                pCar2->AutoPilot.Mission = CAutoPilot::MISSION_RAMPLAYER_CLOSE;
                pCar2->AutoPilot.TempAction = CAutoPilot::TEMPACT_GOFORWARD;
                pCar2->AutoPilot.TempActionFinish = CTimer::GetTimeInMilliseconds() + 100;
                pCar2->DontUseSmallerRemovalRange = CTimer::GetTimeInMilliseconds() + 10000;
                pCar2->m_vecMoveSpeed = pCar2->GetMatrix().GetForward() * (2.0f / 3.0f);
                CCarAI::AddPoliceCarOccupants(pCar2, false);

                LastActivationTime = CTimer::GetTimeInMilliseconds();
            }
            break;
        }
    }
}

void CSetPieces::Update()
{
    Int32 Batch = CTimer::m_FrameCounter % 8;

    for (Int32 C = Batch * NumSetPieces / 8; C < (Batch + 1) * NumSetPieces / 8; C++)
    {
        aSetPieces[C].Update();
    }
}
