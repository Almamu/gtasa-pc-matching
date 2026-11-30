/* The Linux port's stand-in for DirectX 9's <dinput.h> (see ../windows.h): the device states
   CControllerConfigManager keeps by value and the interfaces it keeps pointers to. The port's input is the platform
   layer's (SDL2, docs/linux-port.md). */
#ifndef GTASA_LINUX_DINPUT_H
#define GTASA_LINUX_DINPUT_H
#include "../windows.h"
typedef struct IDirectInput8 IDirectInput8;
typedef struct _DIDEVCAPS {
    DWORD dwSize, dwFlags, dwDevType, dwAxes, dwButtons, dwPOVs;
    DWORD dwFFSamplePeriod, dwFFMinTimeResolution, dwFirmwareRevision, dwHardwareRevision, dwFFDriverVersion;
} DIDEVCAPS, *LPDIDEVCAPS;
/* A device as Pad.cpp and ControllerConfig.cpp ask it for its buttons and axes (GetCapabilities on the mouse's and the
   first pad's, which win.h's psGlobalType keeps). Only the port's input layer makes them (platform/input.cpp, on SDL2
   or nothing), so this isn't COM's layout: the methods the game calls and the one the platform layer reads with. */
#ifdef __cplusplus
struct IDirectInputDevice8 {
    virtual HRESULT STDMETHODCALLTYPE GetCapabilities(LPDIDEVCAPS caps) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceState(DWORD size, LPVOID state) = 0;
};
#else
typedef struct IDirectInputDevice8 IDirectInputDevice8;
#endif
typedef IDirectInputDevice8 IDirectInputDevice8A;
typedef IDirectInput8 *LPDIRECTINPUT8;
typedef IDirectInputDevice8 *LPDIRECTINPUTDEVICE8, *LPDIRECTINPUTDEVICE8A;
typedef struct DIJOYSTATE2 {
    LONG lX, lY, lZ, lRx, lRy, lRz, rglSlider[2];
    DWORD rgdwPOV[4];
    BYTE rgbButtons[128];
    LONG lVX, lVY, lVZ, lVRx, lVRy, lVRz, rglVSlider[2];
    LONG lAX, lAY, lAZ, lARx, lARy, lARz, rglASlider[2];
    LONG lFX, lFY, lFZ, lFRx, lFRy, lFRz, rglFSlider[2];
} DIJOYSTATE2, *LPDIJOYSTATE2;
typedef struct _DIMOUSESTATE2 { LONG lX, lY, lZ; BYTE rgbButtons[8]; } DIMOUSESTATE2, *LPDIMOUSESTATE2;
#endif
