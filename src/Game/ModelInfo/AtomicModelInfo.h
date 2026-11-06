#pragma once

#include "BaseModelInfo.h"

class CAtomicModelInfo : public CBaseModelInfo
{
public:
    CAtomicModelInfo() {}
    virtual CAtomicModelInfo *AsAtomicModelInfoPtr() { return this; }
    virtual void Init();
    virtual RwObject *CreateInstance();
    virtual RwObject *CreateInstance(RwMatrix *pMatrix);
    virtual void DeleteRwObject();
    virtual uint8 GetModelType() { return MI_TYPE_ATOMIC; }
    virtual int32 GetRwModelType() { return rpATOMIC; }
    virtual void SetAtomic(RpAtomic *pAtomic);
};
