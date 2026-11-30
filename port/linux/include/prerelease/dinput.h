/* The Linux port's stand-in for DirectX 9's <dinput.h> (see ../windows.h): the device states
   CControllerConfigManager keeps by value and the interfaces it keeps pointers to. The port's input is the platform
   layer's (SDL2, docs/linux-port.md). */
#ifndef GTASA_LINUX_DINPUT_H
#define GTASA_LINUX_DINPUT_H
#include "../windows.h"
typedef struct IDirectInput8 IDirectInput8;
typedef struct IDirectInputDevice8 IDirectInputDevice8;
typedef IDirectInput8 *LPDIRECTINPUT8;
typedef IDirectInputDevice8 *LPDIRECTINPUTDEVICE8;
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
