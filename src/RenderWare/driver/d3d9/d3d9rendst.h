#pragma once

#include "d3d9device.h"

/* The D3D9 driver's render state cache (the SDK's driver/d3d9/d3d9rendst.c), as the rest of the driver uses it */

void _rwD3D9RenderStateFlushCache(void);

RwRaster *_rwD3D9RWGetRasterStage(RwUInt32 stage);
