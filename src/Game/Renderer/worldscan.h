// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwplcore.h>

#include "../Core/dma.h"

class CWorldScan
{
public:
    static void ScanWorld(RwV2d *Points, Int32 NumPoints, void (*HitFunc)(Int32, Int32));
    static void SetExtraRectangleToScan(float MinX, float MaxX, float MinY, float MaxY);
};
