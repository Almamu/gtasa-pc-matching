// Partial: declarations are added as decompiled units need them. The virtuals are in the order of _ZTV9CPhysical.
#pragma once

#include "Entity.h"

class CColPoint;

class CPhysical : public CEntity
{
public:
    virtual ~CPhysical();  // vtable 0
    virtual void Add();  // vtable 2
    virtual void Remove();  // vtable 3
    virtual CRect GetBoundRect() const;  // vtable 9
    virtual void ProcessControl();  // vtable 10
    virtual void ProcessCollision();  // vtable 11
    virtual void ProcessShift();  // vtable 12
    virtual bool TestCollision(bool bApplySpeed);  // vtable 13
    virtual int32 ProcessEntityCollision(CEntity *pEntity, CColPoint *aColPoints);  // vtable 22
};
