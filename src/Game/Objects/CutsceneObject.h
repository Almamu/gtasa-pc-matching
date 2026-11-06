// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Object.h"

// 0x19c bytes, the object pool's stride: the object pool's storage is sized by CCutsceneObject (Pools.h)
class CCutsceneObject : public CObject
{
public:
    uint8 _pad17c[0x20];  // 0x17c: CCutsceneObject's members, not declared yet
};
