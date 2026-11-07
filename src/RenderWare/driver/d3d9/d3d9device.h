#pragma once

#include <rwcore.h>

/* Direct3D 9 itself, from the DirectX 9.0b SDK in deps (it isn't on the include path, so it's reached from here) */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"

/* What the D3D9 driver's device code (the SDK's driver/d3d9/d3d9device.c) shares with the rest of the driver. Only what's
   been used so far is here, at the offsets the asm uses */

/* What the driver keeps of the adapter it runs on (unk_c9bce0; the label colorDepth is its field at 0x214, after a
   0x200-byte name, a count and a 16-byte display mode) */
typedef struct _rwD3D9AdapterInformation _rwD3D9AdapterInformation;

struct _rwD3D9AdapterInformation
{
    RwUInt8 pad[0x214];
    RwInt32 colorDepth; /* bits per pixel of the display mode */
};

/* the device's capabilities, as IDirect3D9_GetDeviceCaps filled them in (unk_c9bf00) */
extern D3DCAPS9 _RwD3D9DeviceCaps;

extern _rwD3D9AdapterInformation _RwD3D9AdapterInformation;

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
