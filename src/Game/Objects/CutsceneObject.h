// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Object.h"

// 0x19c bytes, the object pool's stride: the object pool's storage is sized by CCutsceneObject (Pools.h)
class CCutsceneObject : public CObject
{
public:
    uint8 _pad28[0x174];  // 0x28: CPhysical's members and those of CObject and CCutsceneObject, not declared yet
};
