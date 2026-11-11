#include "bridge.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (8496e0-849780, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

void CBridge::Init()
{
}

void CBridge::Update()
{
}

bool CBridge::ShouldLightsBeFlashing()
{
    return false;
}

void CBridge::FindBridgeEntities()
{
}

bool CBridge::ThisIsABridgeObjectMovingUp(UInt32 MI)
{
    return false;
}
