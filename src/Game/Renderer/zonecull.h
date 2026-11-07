// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

#define ATTRZONE_INTUNNELNESS 0x2000  // CWeather::UpdateInTunnelness darkens the camera's view

class CCullZones
{
public:
    static Int32 CurrentFlags_Camera;
    static bool CamNoRain();
    static bool PlayerNoRain();
};
