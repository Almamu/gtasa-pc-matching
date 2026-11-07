// Partial: declarations are added as decompiled units need them.
#pragma once

#include "BaseModelInfo.h"
#include "../Collision/ColModel.h"

typedef struct
{
    char *pName;
    int32 hierId;
    uint32 flags;
} RwObjectNameIdAssocation;

// RwObjectNameIdAssocation::flags: not in the DWARF; Android's decompilation names it from its use here
#define VEHCOMP_NO_FRAME_ID 0x1  // SetFrameIds gives the frame no hierarchy id

typedef struct
{
    const char *pName;
    RwObject *pObject;
} RwObjectNameAssoc;

typedef struct
{
    int32 id;
    RwObject *pObject;
} RwObjectIdAssoc;

// CBaseModelInfo::m_flags above the base bits, for clumps: not in the DWARF; values from Android's decompilation
#define MI_CLUMP_IS_ANIMATED 0x100
#define MI_CLUMP_HAS_COMPLEX_HIERARCHY 0x200
#define MI_CLUMP_IS_DOOR 0x400
#define MI_CLUMP_COLLISION_STREAMED_WITH_MODEL 0x800

// 0x24 bytes
class CClumpModelInfo : public CBaseModelInfo
{
protected:
    // the name of the animation file, until ConvertAnimFileIndex swaps it for the animation block's index
    int32 m_animFileIndex;
public:
    CClumpModelInfo() {}
    virtual void Init();
    virtual void Shutdown();
    virtual CBoundingBox &GetBoundingBox() { return GetColModel(); }
    virtual uint8 GetModelType() { return MI_TYPE_CLUMP; }
    virtual int32 GetRwModelType() { return rpCLUMP; }
    virtual RwObject *CreateInstance();
    virtual RwObject *CreateInstance(RwMatrix *pMatrix);
    virtual void DeleteRwObject();
    virtual void SetClump(RpClump *pClump);
    RpClump *GetClump() { return (RpClump *)m_pRwObject; }
    virtual void SetAnimFile(const char *pName);
    virtual void ConvertAnimFileIndex();
    virtual int32 GetAnimFileIndex() { return m_animFileIndex; }
    uint32 GetIsAnimated() const { return m_flags & MI_CLUMP_IS_ANIMATED; }
    void SetIsAnimated(uint32 bIsAnimated)
    {
        if (bIsAnimated)
            m_flags |= MI_CLUMP_IS_ANIMATED;
        else
            m_flags &= ~MI_CLUMP_IS_ANIMATED;
    }
    uint32 GetHasComplexHierarchy() const { return m_flags & MI_CLUMP_HAS_COMPLEX_HIERARCHY; }
    void SetHasComplexHierarchy(uint32 bIsComplex)
    {
        if (bIsComplex)
            m_flags |= MI_CLUMP_HAS_COMPLEX_HIERARCHY;
        else
            m_flags &= ~MI_CLUMP_HAS_COMPLEX_HIERARCHY;
    }
    uint32 GetIsDoor() const { return m_flags & MI_CLUMP_IS_DOOR; }
    void SetIsDoor(uint32 isDoor)
    {
        if (isDoor)
            m_flags |= MI_CLUMP_IS_DOOR;
        else
            m_flags &= ~MI_CLUMP_IS_DOOR;
    }
    uint32 GetWasCollisionStreamedWithModel() { return m_flags & MI_CLUMP_COLLISION_STREAMED_WITH_MODEL; }
    void SetCollisionWasStreamedWithModel(uint32 coll)
    {
        if (coll)
            m_flags |= MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
        else
            m_flags &= ~MI_CLUMP_COLLISION_STREAMED_WITH_MODEL;
    }
    static RwFrame *GetFrameFromId(RpClump *pClump, int32 id);
    static RwFrame *GetFrameFromName(RpClump *pClump, const char *pName);
    static void FillFrameArray(RpClump *pClump, RwFrame **ppFrame);
    static RpAtomic *SetAtomicRendererCB(RpAtomic *pAtomic, void *pData);
protected:
    void SetFrameIds(RwObjectNameIdAssocation *pAssocArray);
    static RwFrame *FindFrameFromNameCB(RwFrame *pFrame, void *pData);
    static RwFrame *FindFrameFromNameWithoutIdCB(RwFrame *pFrame, void *pData);
    static RwFrame *FindFrameFromIdCB(RwFrame *pFrame, void *pData);
    static RwFrame *FillFrameArrayCB(RwFrame *pFrame, void *pData);
};
