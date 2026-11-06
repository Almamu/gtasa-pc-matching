#pragma once

#include "AtomicModelInfo.h"

class CLodAtomicModelInfo : public CAtomicModelInfo
{
protected:
    int16 numChildren;
    int16 numChildrenRendered;
public:
    CLodAtomicModelInfo()
    {
        numChildren = 0;
        numChildrenRendered = 0;
    }
    virtual uint8 GetModelType() { return MI_TYPE_LOD; }
    virtual CLodAtomicModelInfo *AsLodAtomicModelInfoPtr() { return this; }
    virtual void Init();
};
