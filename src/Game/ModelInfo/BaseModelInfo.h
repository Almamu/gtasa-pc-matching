#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class CAtomicModelInfo;
class CColModel;
class CDamageAtomicModelInfo;
class CLodAtomicModelInfo;
class CTimeInfo;

enum ModelInfoType
{
    MI_TYPE_NONE,
    MI_TYPE_ATOMIC,
    MI_TYPE_MLO,
    MI_TYPE_TIME,
    MI_TYPE_WEAPON,
    MI_TYPE_CLUMP,
    MI_TYPE_VEHICLE,
    MI_TYPE_PED,
    MI_TYPE_LOD,
    MI_TYPE_XTRACOMPS,
};

class CBaseModelInfo
{
protected:
    char m_pad[0x0c];
    int16 m_dynamicIndex;
    // at 0x12, where ClumpCollisionStreamRead sets 0x800 in it
    uint16 m_flags;
    CColModel *m_pColModel;
    char m_pad2[0x08];
public:
    CBaseModelInfo();
    void SetColModel(CColModel *pColModel, bool bOwnColModel);
    CColModel &GetColModel() { return *m_pColModel; }
    int16 GetDynamicIndex() { return m_dynamicIndex; }
    void SetDynamicIndex(int32 index) { m_dynamicIndex = index; }
    virtual ~CBaseModelInfo() {}
    virtual CAtomicModelInfo *AsAtomicModelInfoPtr() { return NULL; }
    virtual CDamageAtomicModelInfo *AsDamageAtomicModelInfoPtr() { return NULL; }
    virtual CLodAtomicModelInfo *AsLodAtomicModelInfoPtr() { return NULL; }
    virtual uint8 GetModelType() = 0;
    virtual CTimeInfo *GetTimeInfo() { return NULL; }
    virtual void Init();
    virtual void Shutdown();
    virtual void DeleteRwObject() = 0;
    virtual int32 GetRwModelType() = 0;
    virtual RwObject *CreateInstance() = 0;
    virtual RwObject *CreateInstance(RwMatrix *pMatrix) = 0;
    virtual void SetAnimFile(const char *pName) {}
    virtual void ConvertAnimFileIndex() {}
    virtual int32 GetAnimFileIndex() { return -1; }
};
