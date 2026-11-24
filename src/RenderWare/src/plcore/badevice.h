#pragma once

#include <rwcore.h>

/* functions (defined in badevice.c) */
RwUInt32 _rwGetNumEngineInstances(void);

RwBool _rwDeviceSystemRequest(RwDevice *device, RwInt32 requestID, void *pOut, void *pInOut, RwInt32 numIn);

/* functions (defined in the driver, d3d9device.c) that other files use, not in the SDK's headers */
RwDevice *_rwDeviceGetHandle(void);
