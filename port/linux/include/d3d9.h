/* The Linux port's stand-in for Direct3D 9's <d3d9.h> (see windows.h), for Core/Main.cpp and RwStuff/RwCam.cpp,
   which take it under PLATFORM_LINUX in place of the DirectX SDK's. Main.cpp's Terminate3D puts the saved gamma ramp
   back on RwD3D9GetCurrentD3DDevice()'s device, so this has the device interface with that one method and the ramp;
   the port's renderer returns no device until it has a gamma ramp of its own (docs/linux-port.md, phase 2). */
#ifndef GTASA_LINUX_D3D9_H
#define GTASA_LINUX_D3D9_H
#include "windows.h"

#define D3DSGR_NO_CALIBRATION 0x00000000L
#define D3DSGR_CALIBRATE 0x00000001L

typedef struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
} D3DGAMMARAMP;

#ifdef __cplusplus
struct IDirect3DDevice9 {
    virtual void STDMETHODCALLTYPE SetGammaRamp(UINT swapChain, DWORD flags, const D3DGAMMARAMP *ramp) = 0;
};
#else
typedef struct IDirect3DDevice9 IDirect3DDevice9;
#endif
typedef IDirect3DDevice9 *LPDIRECT3DDEVICE9;

#endif
