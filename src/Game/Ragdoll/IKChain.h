// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CPed;

class IKChainManager_c
{
public:
    bool IsArmPointing(int32 iArm, CPed *pPed);
};

extern IKChainManager_c g_ikChainMan;
