#pragma once

#include <rwcore.h>

/* Direct3D 9 itself, from the DirectX 9.0b SDK in deps (it isn't on the include path, so it's reached from here) */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"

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
