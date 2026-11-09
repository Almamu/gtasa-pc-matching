#include "trafficlights.h"
#include "cheat.h"
#include "gamelogic.h"
#include "pathfind.h"
// for MIN_HORIZONTAL_ACCEL: the original's file works it out at startup, before Vehicle.h's handlingMgr.h constants (84b450)
#include "../Core/Camera.h"
#include "../Core/Entity.h"
#include "../Core/General.h"
#include "../Core/ModelIndices.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Vehicles/Vehicle.h"
#define LIGHT_GREEN 0
#define LIGHT_YELLOW 1
#define LIGHT_RED 2
#define LIGHT_OFF 3

#define DIR_NORTH_SOUTH 1
#define DIR_WEST_EAST 2

bool DoesLineSegmentIntersect(float A1X, float A1Y, float A2X, float A2Y, float B1X, float B1Y, float B2X, float B2Y)
{
    if (((A2X - A1X) * (B1Y - A1Y) - (A2Y - A1Y) * (B1X - A1X)) *
            ((A2X - A1X) * (B2Y - A1Y) - (A2Y - A1Y) * (B2X - A1X)) >
        0.0f)
        return false;
    if (((B2X - B1X) * (A1Y - B1Y) - (B2Y - B1Y) * (A1X - B1X)) *
            ((B2X - B1X) * (A2Y - B1Y) - (B2Y - B1Y) * (A2X - B1X)) >
        0.0f)
        return false;
    return true;
}

UInt8 CTrafficLights::ShouldCarStopForLight(CVehicle *pCar, bool bDontCheckLights)
{
    float Offset;
    CCarPathLink *pLink;

    if (pCar->GetVehicleAppearance() == APR_HELI || pCar->GetVehicleAppearance() == APR_PLANE)
        return false;

    if (!pCar->AutoPilot.OldLink.IsEmpty() && ThePaths.IsRegionLoaded(pCar->AutoPilot.OldLink))
    {
        pLink = ThePaths.FindLinkPointer(pCar->AutoPilot.OldLink);
        if (pLink->TrafficLightsCycle)
        {
            if ((!pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 == pCar->AutoPilot.OldNode) &&
                (pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 != pCar->AutoPilot.OldNode))
            {
                if (!bDontCheckLights &&
                    (pLink->TrafficLightsCycle != DIR_NORTH_SOUTH || LightForCars1() == LIGHT_GREEN) &&
                    (pLink->TrafficLightsCycle != DIR_WEST_EAST || LightForCars2() == LIGHT_GREEN))
                    return false;

                Offset = (pCar->GetPosition().x - pLink->GetCoorsX()) * (pLink->DirXb * 0.01f) +
                         (pCar->GetPosition().y - pLink->GetCoorsY()) * (pLink->DirYb * 0.01f);
                if (pCar->AutoPilot.InvertDirOldLink == -1)
                {
                    if (Offset > 0.0f && Offset < 12.0f)
                        return true;
                }
                else
                {
                    if (Offset < 0.0f && Offset > -12.0f)
                        return true;
                }
            }
        }
    }

    if (!pCar->AutoPilot.NewLink.IsEmpty() && ThePaths.IsRegionLoaded(pCar->AutoPilot.NewLink))
    {
        pLink = ThePaths.FindLinkPointer(pCar->AutoPilot.NewLink);
        if (pLink->TrafficLightsCycle)
        {
            if ((!pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 == pCar->AutoPilot.NewNode) &&
                (pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 != pCar->AutoPilot.NewNode))
            {
                if (!bDontCheckLights &&
                    (pLink->TrafficLightsCycle != DIR_NORTH_SOUTH || LightForCars1() == LIGHT_GREEN) &&
                    (pLink->TrafficLightsCycle != DIR_WEST_EAST || LightForCars2() == LIGHT_GREEN))
                    return false;

                Offset = (pCar->GetPosition().x - pLink->GetCoorsX()) * (pLink->DirXb * 0.01f) +
                         (pCar->GetPosition().y - pLink->GetCoorsY()) * (pLink->DirYb * 0.01f);
                if (pCar->AutoPilot.InvertDirNewLink == -1)
                {
                    if (Offset > 0.0f && Offset < 12.0f)
                        return true;
                }
                else
                {
                    if (Offset < 0.0f && Offset > -12.0f)
                        return true;
                }
            }
        }
    }

    if (!pCar->AutoPilot.VeryOldLink.IsEmpty() && ThePaths.IsRegionLoaded(pCar->AutoPilot.VeryOldLink))
    {
        pLink = ThePaths.FindLinkPointer(pCar->AutoPilot.VeryOldLink);
        if (pCar->GetStatus() == STATUS_PHYSICS && pLink->TrafficLightsCycle)
        {
            if ((!pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 == pCar->AutoPilot.VeryOldNode) &&
                (pLink->TrafficLightsNode1HasMoreNeighbours || pLink->Node1 != pCar->AutoPilot.VeryOldNode))
            {
                if (!bDontCheckLights &&
                    (pLink->TrafficLightsCycle != DIR_NORTH_SOUTH || LightForCars1() == LIGHT_GREEN) &&
                    (pLink->TrafficLightsCycle != DIR_WEST_EAST || LightForCars2() == LIGHT_GREEN))
                    return false;

                Offset = (pCar->GetPosition().x - pLink->GetCoorsX()) * (pLink->DirXb * 0.01f) +
                         (pCar->GetPosition().y - pLink->GetCoorsY()) * (pLink->DirYb * 0.01f);
                if (pCar->AutoPilot.InvertDirVeryOldLink == -1)
                {
                    if (Offset > 0.0f && Offset < 6.0f)
                        return true;
                }
                else
                {
                    if (Offset < 0.0f && Offset > -6.0f)
                        return true;
                }
            }
        }
    }

    return false;
}

UInt8 CTrafficLights::LightForCars1()
{
    UInt32 Time;

    if (CGameLogic::LaRiotsActiveHere())
        return LIGHT_GREEN;
    if (CCheat::IsCheatActive(CCheat::TRAFFICLIGHTS_CHEAT))
        return LIGHT_GREEN;

    Time = (CTimer::GetTimeInMilliseconds() / 2) & 16383;
    if (Time < 5000)
        return LIGHT_GREEN;
    if (Time < 6000)
        return LIGHT_YELLOW;
    return LIGHT_RED;
}

UInt8 CTrafficLights::LightForCars2()
{
    UInt32 Time;

    if (CGameLogic::LaRiotsActiveHere())
        return LIGHT_GREEN;
    if (CCheat::IsCheatActive(CCheat::TRAFFICLIGHTS_CHEAT))
        return LIGHT_GREEN;

    Time = (CTimer::GetTimeInMilliseconds() / 2) & 16383;
    if (Time < 6000)
        return LIGHT_RED;
    if (Time < 11000)
        return LIGHT_GREEN;
    if (Time < 12000)
        return LIGHT_YELLOW;
    return LIGHT_RED;
}

UInt8 CTrafficLights::LightForCars1_Visual()
{
    if (CGameLogic::LaRiotsActiveHere())
    {
        if ((CTimer::GetTimeInMilliseconds() / 1024) & 1)
            return LIGHT_OFF;
        return LIGHT_YELLOW;
    }
    return LightForCars1();
}

UInt8 CTrafficLights::LightForCars2_Visual()
{
    if (CGameLogic::LaRiotsActiveHere())
    {
        if ((CTimer::GetTimeInMilliseconds() / 1024) & 1)
            return LIGHT_OFF;
        return LIGHT_YELLOW;
    }
    return LightForCars2();
}

UInt8 CTrafficLights::LightForPeds()
{
    UInt32 Time = (CTimer::GetTimeInMilliseconds() / 2) & 16383;

    if (Time < 12000)
        return LIGHT_RED;
    if (Time < 16384 - 1000)
        return LIGHT_GREEN;
    return LIGHT_YELLOW;
}

bool CTrafficLights::ShouldCarStopForBridge(CVehicle *pCar)
{
    if (pCar->GetVehicleAppearance() == APR_HELI || pCar->GetVehicleAppearance() == APR_PLANE)
        return false;

    if (!pCar->AutoPilot.NewLink.IsEmpty() && ThePaths.IsRegionLoaded(pCar->AutoPilot.NewLink) &&
        !pCar->AutoPilot.OldLink.IsEmpty() && ThePaths.IsRegionLoaded(pCar->AutoPilot.OldLink))
    {
        if (ThePaths.FindLinkPointer(pCar->AutoPilot.NewLink)->BridgeLights &&
            !ThePaths.FindLinkPointer(pCar->AutoPilot.OldLink)->BridgeLights)
            return true;
    }
    return false;
}

Int32 CTrafficLights::FindTrafficLightTypeFromOrientation(float Orientation)
{
    if ((Orientation > 60.0f && Orientation < 150.0f) || (Orientation > 240.0f && Orientation < 330.0f))
        return DIR_NORTH_SOUTH;
    return DIR_WEST_EAST;
}

float CTrafficLights::FindOrientationForTrafficLightType(CEntity *pEntity)
{
    // FAKEMATCH (#534): the local and the *= are what puts the fmul between add esp, 8 and pop edi
    float Heading = CGeneral::GetATanOfXY(pEntity->GetMatrix().GetForward().x, pEntity->GetMatrix().GetForward().y);
    Heading *= 180.0f / PI;
    return Heading;
}

Int32 CTrafficLights::FindTrafficLightType(CEntity *pEntity)
{
    return FindTrafficLightTypeFromOrientation(FindOrientationForTrafficLightType(pEntity));
}

bool CTrafficLights::IsMITrafficLight(Int32 MI)
{
    if (MI == MI_TRAFFICLIGHTS || MI == MI_TRAFFICLIGHTS_VERTICAL || MI == MI_TRAFFICLIGHTS_MIAMI ||
        MI == MI_TRAFFICLIGHTS_VEGAS || MI == MI_TRAFFICLIGHTS_TWOVERTICAL || MI == MI_TRAFFICLIGHTS_3 ||
        MI == MI_TRAFFICLIGHTS_4 || MI == MI_TRAFFICLIGHTS_GAY || MI == MI_TRAFFICLIGHTS_5)
        return true;
    return false;
}
