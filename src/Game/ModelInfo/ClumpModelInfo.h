// Partial: declarations are added as decompiled units need them.
#pragma once

#include "BaseModelInfo.h"

class CBoundingBox;

typedef struct
{
    char *pName;
    int32 hierId;
    uint32 flags;
} RwObjectNameIdAssocation;

typedef struct
{
    const char *pName;
    RwObject *pObject;
} RwObjectNameAssoc;

#define MI_CLUMP_COLLISION_STREAMED_WITH_MODEL 0x800

class CClumpModelInfo : public CBaseModelInfo
{
protected:
    int32 m_animFileIndex;
public:
    CClumpModelInfo() {}
    virtual void Init();  // vtable 6
    virtual void Shutdown();  // vtable 7
    virtual CBoundingBox &GetBoundingBox();  // vtable 15
    virtual uint8 GetModelType();  // vtable 4
    virtual int32 GetRwModelType();  // vtable 9
    virtual RwObject *CreateInstance();  // vtable 11
    virtual RwObject *CreateInstance(RwMatrix *pMatrix);  // vtable 10
    virtual void DeleteRwObject();  // vtable 8
    virtual void SetClump(RpClump *pClump);  // vtable 16
    RpClump *GetClump() { return (RpClump *)m_pRwObject; }
    virtual void SetAnimFile(const char *pName);  // vtable 12
    virtual void ConvertAnimFileIndex();  // vtable 13
    virtual int32 GetAnimFileIndex();  // vtable 14
    void SetFrameIds(RwObjectNameIdAssocation *pIdArray);
    static RpAtomic *SetAtomicRendererCB(RpAtomic *pAtomic, void *pData);
    void SetCollisionWasStreamedWithModel(uint32 coll)
    {
        if (coll)
            m_flags |= MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
        else
            m_flags &= ~MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
    }
};
