// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

// RsGlobal.ps on PC. Android's has fullScreen and lastMousePos only: PC's has two more members before them, the first
// the window CMenuManager::CentreMousePointer hands to ClientToScreen
typedef struct
{
    void *m_field0;  // 0x0: the window (HWND)
    void *m_field4;  // 0x4
    RwBool fullScreen;  // 0x8
    RwV2d lastMousePos;  // 0xc
} psGlobalType;

#define PSGLOBAL(var) (((psGlobalType *)(RsGlobal.ps))->var)
