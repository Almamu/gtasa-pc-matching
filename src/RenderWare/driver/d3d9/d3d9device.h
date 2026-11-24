#pragma once

#include <rwcore.h>

/* Direct3D 9 itself, from the DirectX 9.0b SDK in deps (it isn't on the include path, so it's reached from here) */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"

#ifdef __cplusplus
extern "C" {
#endif

/* What the D3D9 driver's device code (the SDK's driver/d3d9/d3d9device.c) shares with the rest of the driver. Only what's
   been used so far is here, at the offsets the asm uses */

/* What the driver keeps of the adapter it runs on (unk_c9bce0, 0x21c bytes; the label colorDepth is its field at 0x214).
   The SDK's headers don't have it, so the field names are ours */
typedef struct _rwD3D9AdapterInformation _rwD3D9AdapterInformation;

struct _rwD3D9AdapterInformation
{
    RwChar name[512]; /* the adapter's description (MAX_DEVICE_IDENTIFIER_STRING, which d3d9.h lacks) */
    RwInt32 modeCount; /* how many display modes it has */
    D3DDISPLAYMODE mode; /* the display mode in use */
    RwInt32 colorDepth; /* bits per pixel of the display mode */
    RwInt32 flags; /* the mode's RwVideoModeFlag (rwVIDEOMODEEXCLUSIVE when full screen) */
};

/* the device's capabilities, as IDirect3D9_GetDeviceCaps filled them in (unk_c9bf00) */
extern D3DCAPS9 _RwD3D9DeviceCaps;

extern _rwD3D9AdapterInformation _RwD3D9AdapterInformation;

/* functions and globals (defined in d3d9device.c) that other files use, not in the SDK's headers */
extern RwRGBAReal AmbientSaturated;
extern D3DMATRIX _RwD3D9D3D9ViewTransform;
extern D3DMATRIX _RwD3D9D3D9ProjTransform;
extern const D3DMATRIX *_RwD3D9ActiveViewProjTransform;
extern LPDIRECT3DSURFACE9 _RwD3D9RenderSurface;
extern LPDIRECT3DSURFACE9 _RwD3D9DepthStencilSurface;
void _rwD3D9SetDepthStencilSurface(void *surface);
RwBool _rwD3D9SetRenderTarget(RwUInt32 index, void *surface);
RwBool _rwD3D9BeginScene(void);
extern D3DDEVTYPE _RwD3DAdapterType;
extern LPDIRECT3D9 _RwDirect3DObject;
extern RwUInt32 _RwD3DAdapterIndex;
extern D3DPRESENT_PARAMETERS Present;
extern RwUInt32 _RwD3D9ZBufferDepth;
extern HWND WindowHandle;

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

#ifdef __cplusplus
}
#endif
