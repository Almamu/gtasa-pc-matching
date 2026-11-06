#include "../skeleton/skeleton.h"

#ifndef TRUE
#define TRUE 1
#endif

// Static in Android's event.cpp. Here they're still in asm, under Game/Weapons/WeaponInfo.cpp, so they're declared
// with external linkage until they're decompiled into this file.
RsEventStatus KeyboardHandler(RsEvent event, void *param);
RsEventStatus PadHandler(RsEvent event, void *param);

RwBool AttachInputDevices()
{
    RsInputDeviceAttach(rsKEYBOARD, KeyboardHandler);
    RsInputDeviceAttach(rsPAD, PadHandler);

    return TRUE;
}
