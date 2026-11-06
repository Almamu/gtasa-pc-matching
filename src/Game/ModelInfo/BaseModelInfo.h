#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

class CAtomicModelInfo;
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
    char m_pad[0x1c];
public:
    CBaseModelInfo();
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
