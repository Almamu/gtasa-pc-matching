// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "Object.h"

// 0x19c bytes, the object pool's stride: the object pool's storage is sized by CCutsceneObject (Pools.h)
class CCutsceneObject : public CObject
{
    union
    {
        int32 m_boneIndex;
        RwFrame *m_pFrame;
    };  // 0x17c
    CCutsceneObject *m_pObj;  // 0x180
    CVector m_vecInitialPos;  // 0x184
    CVector m_vecAddPos;  // 0x190
public:
    CCutsceneObject();
    virtual ~CCutsceneObject();  // vtable 0
    virtual void SetModelIndex(uint32 index);  // vtable 5
    virtual void ProcessControl();  // vtable 10
    virtual void PreRender();  // vtable 17
    virtual bool SetupLighting();  // vtable 19
    virtual void RemoveLighting(bool reset);  // vtable 20
};
