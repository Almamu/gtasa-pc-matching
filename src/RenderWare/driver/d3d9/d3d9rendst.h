#pragma once

#include "d3d9device.h"

/* What the rest of the D3D9 driver uses of d3d9device.c's globals. They belong in d3d9device.h, and are here only to
   leave #956's copy of it as it is until both have landed */

/* The Direct3D device (rwcore.h only declares it when d3d9.h comes before it) */
extern LPDIRECT3DDEVICE9 _RwD3DDevice;

/* The driver's globals (dgGGlobals, unk_c9bcc0, 8 bytes in the SDK's d3d9device.obj): only the first field is known, the
   camera between rwD3D9CameraBeginUpdate and rwD3D9CameraEndUpdate, named as RwGlobals names the same thing. The SDK's
   headers don't have its type, so it has none here */
extern struct
{
    RwCamera *curCamera;
    RwUInt32 unk04;
} dgGGlobals;

/* The D3D9 driver's render state cache (the SDK's driver/d3d9/d3d9rendst.c), as the rest of the driver uses it */

void _rwD3D9RenderStateFlushCache(void);

RwRaster *_rwD3D9RWGetRasterStage(RwUInt32 stage);
