#include "AtomicModelInfo.h"
#include "ModelInfo.h"
#include "TimeModelInfo.h"
#include "../Animation/AnimManager.h"
#include "../Control/tag.h"
#include "../Core/KeyGen.h"
#include "../Pipes/CarFXRenderer.h"
#include "../Pipes/CustomBuildingRenderer.h"
#include "../Renderer/2DEffect.h"
#include <string.h>

bool CDamageAtomicModelInfo::m_bCreateDamagedVersion;

#ifdef NONMATCHING
// One byte short and with the registers of two loads swapped: the original reads the geometry into eax and the plugin offset
// into edx for the second count, and has eax then edx for the two vtable loads, where this has edx then eax. Tried without
// change: no pGeom, two pGeom locals, the geometry through m_pRwObject, a plain + and the test of the anim file reversed.
void CAtomicModelInfo::SetAtomic(RpAtomic *pAtomic)
{
    RpGeometry *pGeom;

    if (m_pRwObject)
    {
        pGeom = RpAtomicGetGeometry((RpAtomic *)m_pRwObject);

        m_num2dEffects -= RpGeometryGetNum2dEffects(pGeom);
    }

    m_pRwObject = (RwObject *)pAtomic;

    pGeom = RpAtomicGetGeometry(pAtomic);

    m_num2dEffects += RpGeometryGetNum2dEffects(pGeom);

    AddTexDictionaryRef();
    if (GetAnimFileIndex() != -1)
        CAnimManager::AddAnimBlockRef(GetAnimFileIndex());

    if (CCustomBuildingRenderer::IsCBPCPipelineAttached(pAtomic))
    {
        CCustomBuildingRenderer::AtomicSetup(pAtomic);
    }
    else if (CCarFXRenderer::IsCCPCPipelineAttached(pAtomic))
    {
        CCarFXRenderer::SetCustomFXAtomicRenderPipelinesVMICB(pAtomic, NULL);
    }

    if (!GetIsUpgrade() && GetIsTag())
        CTagManager::SetupAtomic(pAtomic);

    SetHasBeenPreRendered(true);
}
#endif

void CAtomicModelInfo::Init()
{
    CBaseModelInfo::Init();
}

void CAtomicModelInfo::DeleteRwObject()
{
    if (m_pRwObject)
    {
        RpGeometry *pGeom = RpAtomicGetGeometry((RpAtomic *)m_pRwObject);

        m_num2dEffects -= RpGeometryGetNum2dEffects(pGeom);

        RwFrame *pFrame = RpAtomicGetFrame((RpAtomic *)m_pRwObject);
        RpAtomicDestroy((RpAtomic *)m_pRwObject);
        RwFrameDestroy(pFrame);
        m_pRwObject = NULL;

        RemoveTexDictionaryRef();
        if (GetAnimFileIndex() != -1)
            CAnimManager::RemoveAnimBlockRef(GetAnimFileIndex());
    }
}

RpAtomic *CAtomicModelInfo::GetAtomicFromDistance(float dist)
{
    if (GetLodDistance() > dist)
        return (RpAtomic *)m_pRwObject;

    return NULL;
}

RwObject *CAtomicModelInfo::CreateInstance(RwMatrix *pMatrix)
{
    if (m_pRwObject == NULL)
        return NULL;

    AddRef();

    RpAtomic *pAtomic = RpAtomicClone((RpAtomic *)m_pRwObject);
    RwFrame *pFrame = RwFrameCreate();
    *RwFrameGetMatrix(pFrame) = *pMatrix;
    RpAtomicSetFrame(pAtomic, pFrame);

    RemoveRef();

    return (RwObject *)pAtomic;
}

RwObject *CAtomicModelInfo::CreateInstance()
{
    if (m_pRwObject == NULL)
        return NULL;

    AddRef();

    RpAtomic *pAtomic = RpAtomicClone((RpAtomic *)m_pRwObject);
    RwFrame *pFrame = RwFrameCreate();
    RpAtomicSetFrame(pAtomic, pFrame);

    RemoveRef();

    return (RwObject *)pAtomic;
}

CTimeInfo *CTimeInfo::FindOtherTimeModel(const char *pName)
{
    char otherName[24];
    char *pIdentifier;
    int32 i;
    CBaseModelInfo *pModelInfo;
    CTimeInfo *pTimeInfo;

    strcpy(otherName, pName);

    if ((pIdentifier = strstr(otherName, "_nt")) != NULL)
    {
        strncpy(pIdentifier, "_dy", 4);
    }
    else if ((pIdentifier = strstr(otherName, "_dy")) != NULL)
    {
        strncpy(pIdentifier, "_nt", 4);
    }
    else
    {
        return NULL;
    }

    uint32 key = CKeyGen::GetUppercaseKey(otherName);

    for (i = 0; i < 20000; i++)
    {
        pModelInfo = CModelInfo::GetModelInfo(i);
        if (pModelInfo)
        {
            pTimeInfo = pModelInfo->GetTimeInfo();
            if (pTimeInfo)
            {
                if (pModelInfo->GetHashKey() == key)
                    break;
            }
        }
    }

    if (i == 20000)
        return NULL;

    m_otherModel = i;
    return pTimeInfo;
}

void CDamageAtomicModelInfo::Init()
{
    CAtomicModelInfo::Init();
    m_pDamageAtomic = NULL;
}

void CDamageAtomicModelInfo::SetDamagedAtomic(RpAtomic *pAtomic)
{
    m_pDamageAtomic = pAtomic;

    if (CCustomBuildingRenderer::IsCBPCPipelineAttached(pAtomic))
    {
        CCustomBuildingRenderer::AtomicSetup(pAtomic);
    }
    else if (CCarFXRenderer::IsCCPCPipelineAttached(pAtomic))
    {
        CCarFXRenderer::SetCustomFXAtomicRenderPipelinesVMICB(pAtomic, NULL);
    }
}

RwObject *CDamageAtomicModelInfo::CreateInstance(RwMatrix *pMatrix)
{
    if (m_bCreateDamagedVersion)
    {
        if (m_pDamageAtomic == NULL)
            return NULL;

        RpAtomic *pAtomic = RpAtomicClone(m_pDamageAtomic);
        RwFrame *pFrame = RwFrameCreate();
        *RwFrameGetMatrix(pFrame) = *pMatrix;
        RpAtomicSetFrame(pAtomic, pFrame);
        return (RwObject *)pAtomic;
    }

    return CAtomicModelInfo::CreateInstance(pMatrix);
}

RwObject *CDamageAtomicModelInfo::CreateInstance()
{
    if (m_bCreateDamagedVersion)
    {
        if (m_pDamageAtomic == NULL)
            return NULL;

        RpAtomic *pAtomic = RpAtomicClone(m_pDamageAtomic);
        RwFrame *pFrame = RwFrameCreate();
        RpAtomicSetFrame(pAtomic, pFrame);
        return (RwObject *)pAtomic;
    }

    return CAtomicModelInfo::CreateInstance();
}

void CDamageAtomicModelInfo::DeleteRwObject()
{
    if (m_pDamageAtomic)
    {
        RwFrame *pFrame = RpAtomicGetFrame(m_pDamageAtomic);
        RpAtomicDestroy(m_pDamageAtomic);
        RwFrameDestroy(pFrame);
        m_pDamageAtomic = NULL;
    }

    CAtomicModelInfo::DeleteRwObject();
}
