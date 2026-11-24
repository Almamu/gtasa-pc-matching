#pragma once

#include "d3d9device.h"

#ifdef __cplusplus
extern "C" {
#endif

/* What the rest of the D3D9 driver uses of d3d9device.c's globals. They belong in d3d9device.h, and are here only to
   leave #956's copy of it as it is until both have landed */

/* The Direct3D device (rwcore.h only declares it when d3d9.h comes before it) */
extern LPDIRECT3DDEVICE9 _RwD3DDevice;

/* The driver's globals (dgGGlobals, unk_c9bcc0, 8 bytes in the SDK's d3d9device.obj), as Android's barwtyp.h has them: the
   camera between rwD3D9CameraBeginUpdate and rwD3D9CameraEndUpdate, and the memory functions D3D9System's
   rwDEVICESYSTEMREGISTER is given */
typedef struct RwRwDeviceGlobals RwRwDeviceGlobals;

struct RwRwDeviceGlobals
{
    RwCamera *curCamera;
    RwMemoryFunctions *memFuncs;
};

extern RwRwDeviceGlobals dgGGlobals;

/* The D3D9 driver's render state cache (the SDK's driver/d3d9/d3d9rendst.c), as the rest of the driver uses it */

void _rwD3D9RenderStateFlushCache(void);

RwRaster *_rwD3D9RWGetRasterStage(RwUInt32 stage);

/* functions (defined in d3d9rendst.c) that other files use, not in the SDK's headers */
RwBool _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);
RwBool _rwD3D9RenderStateIsVertexAlphaEnable(void);
void _rwD3D9RenderStateOpen(void);
void _rwD3D9RenderStateReset(void);
RwBool _rwD3D9RWSetRenderState(RwRenderState state, void *param);
RwBool _rwD3D9RWGetRenderState(RwRenderState state, void *param);
void _rwD3D9SetTextureAnisotropyOffset(RwInt32 anisotTextureOffset);
RwBool _rwD3D9RenderStateSrcBlend(RwBlendFunction srcBlend);
RwBool _rwD3D9RenderStateDestBlend(RwBlendFunction dstBlend);
RwBool _rwD3D9RWSetRasterStage(RwRaster *raster, RwUInt32 stage);

#ifdef __cplusplus
}
#endif
