/* PC only: the stencil shadows, which Android doesn't have, so all of this is written from the asm, and the names are
   made up unless a label gave them */

#include <rwcore.h>
#include <rpworld.h>

#include "Sprite.h"
#include "../Core/Entity.h"
#include "../Effects/fx.h"
#include "../Maths/Vector.h"
#include "../Collision/ColModel.h"
#include "../Objects/Object.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/setup.h"

// defined in Pad.cpp (no header of its own is known)
void LittleTest();

/* An entity's shadow, kept in one of two lists: the free ones and the ones in use */
class CStencilShadowObject
{
public:
    CEntity *m_pOwner;
    Int16 m_nNumShadowTriangles;
    UInt8 m_nType; /* 1 or 2 */
    Int32 m_nMaxVertices;
    Int32 m_nNumVertices;
    CVector *m_pVertices;
    CStencilShadowObject *m_pNext;
    CStencilShadowObject *m_pPrev;

    CStencilShadowObject();
    ~CStencilShadowObject();
    CStencilShadowObject *Init(CEntity *pEntity, UInt8 type);
    void Shutdown();
};

/* Defined with the static initializer that constructs them (unk_c6a198, in asm) */
extern CStencilShadowObject aStencilShadowObjects[64];
CStencilShadowObject *pFreeStencilShadowObjects;
CStencilShadowObject *pStencilShadowObjects;

void sub_70F8F0()
{
    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;
}

RwImVertexIndex *sub_70F900(Int32 *pFirstIndex, Int32 numIndices)
{
    RwImVertexIndex *pIndices = &TempBufferRenderIndexList[TempBufferIndicesStored];

    *pFirstIndex = TempBufferIndicesStored;
    TempBufferIndicesStored += numIndices;
    return pIndices;
}

RwIm3DVertex *sub_70F930(Int32 numVertices)
{
    RwIm3DVertex *pVertices = &TempVertexBuffer.m_3d[TempBufferVerticesStored];
    TempBufferVerticesStored += numVertices;
    return pVertices;
}

static inline bool HasExploded(CObject *pObject) { return pObject->m_nObjectFlags.bHasExploded; }
static inline bool HasBeenShattered(CObject *pObject) { return pObject->m_nObjectFlags.bHasBeenShattered; }
static inline bool IsInvisible(CEntity *pEntity) { return !pEntity->GetIsVisible(); }

bool sub_70F950(CEntity *pEntity)
{
    if (pEntity->GetIsTypeObject())
        return IsInvisible(pEntity) || HasExploded((CObject *)pEntity) || HasBeenShattered((CObject *)pEntity);
    return false;
}

inline bool sub_70f9b0()
{
    bool bEnabled = false;

    if (g_fx.GetFxQuality() >= FX_QUALITY_MEDIUM && RwRasterGetDepth(RwCameraGetRaster(Scene.camera)) >= 32)
        bEnabled = true;
    return bEnabled;
}

bool InitUnknownRenderingSubsystem()
{
    RwD3D9SetStencilClear(0);
    pFreeStencilShadowObjects = aStencilShadowObjects;
    pStencilShadowObjects = NULL;
    for (Int32 i = 0; i < 64; i++)
    {
        CStencilShadowObject *pObject = &aStencilShadowObjects[i];

        pObject->m_pOwner = NULL;
        pObject->m_nNumShadowTriangles = 0;
        pObject->m_nType = 0;
        pObject->m_nNumVertices = 0;
        pObject->m_nMaxVertices = 0;
        pObject->m_pVertices = NULL;
        if (i == 0)
            pObject->m_pPrev = NULL;
        else
            pObject->m_pPrev = &aStencilShadowObjects[i - 1];
        if (i == 63)
            pObject->m_pNext = NULL;
        else
            pObject->m_pNext = &aStencilShadowObjects[i + 1];
    }
    return true;
}

RwV3d vecStencilShadowLightDirection = {1.0f, 1.0f, -2.0f};

bool sub_710AF0(RpLight *pLight)
{
    if (!pLight)
        return false;
    CVector vecDir = RwFrameGetMatrix(RpLightGetFrame(pLight))->at;
    vecDir.Normalise();
    vecStencilShadowLightDirection = vecDir;
    return true;
}

bool sub_710b50(const CVector &vecDirection)
{
    CVector vecDir = vecDirection;
    vecDir.Normalise();
    vecStencilShadowLightDirection = vecDir;
    return true;
}

inline CStencilShadowObject *sub_710ba0(CEntity *pEntity)
{
    for (CStencilShadowObject *pObject = pStencilShadowObjects; pObject; pObject = pObject->m_pNext)
    {
        if (pObject->m_pOwner == pEntity)
            return pObject;
    }
    return NULL;
}

/* Moves pObject from the list ppFrom heads to the head of ppTo's */
inline void sub_710bc0(CStencilShadowObject **ppFrom, CStencilShadowObject **ppTo, CStencilShadowObject *pObject)
{
    if (!pObject->m_pPrev)
    {
        CStencilShadowObject *pNext = pObject->m_pNext;

        *ppFrom = pNext;
        if (pNext)
            pNext->m_pPrev = NULL;
    }
    else if (!pObject->m_pNext)
        pObject->m_pPrev->m_pNext = NULL;
    else
    {
        pObject->m_pNext->m_pPrev = pObject->m_pPrev;
        pObject->m_pPrev->m_pNext = pObject->m_pNext;
    }

    pObject->m_pNext = *ppTo;
    pObject->m_pPrev = NULL;
    *ppTo = pObject;
    if (pObject->m_pNext)
        pObject->m_pNext->m_pPrev = pObject;
}

void sub_710C20(bool bForce, Int32 numIndices, Int32 numVertices)
{
    if (TempBufferIndicesStored + numIndices >= TEMPBUFFERINDEXSIZE ||
        TempBufferVerticesStored + numVertices >= TEMPBUFFERVERTSIZE || bForce)
    {
        if (TempBufferIndicesStored && TempBufferVerticesStored)
        {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
            LittleTest();
            if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL,
                                rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
                RwIm3DEnd();
            }
            TempBufferVerticesStored = 0;
            TempBufferIndicesStored = 0;
        }
    }
}

void sub_710cc0(Int32 numIndices, Int32 numVertices)
{
    if (TempBufferIndicesStored + numIndices >= TEMPBUFFERINDEXSIZE ||
        TempBufferVerticesStored + numVertices >= TEMPBUFFERVERTSIZE)
    {
        if (TempBufferIndicesStored && TempBufferVerticesStored)
        {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
            LittleTest();
            if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL,
                                rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
                RwIm3DEnd();
            }
            TempBufferVerticesStored = 0;
            TempBufferIndicesStored = 0;
        }
    }
}

CStencilShadowObject *CStencilShadowObject::Init(CEntity *pEntity, UInt8 type)
{
    if (type > 0 && type <= 2)
    {
        CCollisionData *pColData = pEntity->GetColModel().GetCollisionData();

        if (pColData && pColData->m_hasShadowTris)
        {
            Int32 numTriangles = pColData->m_nNoOfShadTriangles;

            if (numTriangles <= 0)
                return NULL;
            m_nNumShadowTriangles = numTriangles;
            m_nMaxVertices = numTriangles * 15;
            m_pOwner = pEntity;
            m_nType = type;
            m_nNumVertices = 0;
            m_pVertices = (CVector *)CMemoryMgr::Malloc(m_nMaxVertices * sizeof(CVector), 0);
            m_pOwner->RegisterReference(&m_pOwner);
            sub_710bc0(&pFreeStencilShadowObjects, &pStencilShadowObjects, this);
            return this;
        }
    }
    return NULL;
}

void CStencilShadowObject::Shutdown()
{
    if (m_pOwner)
        m_pOwner->CleanUpOldReference(&m_pOwner);
    m_pOwner = NULL;
    m_nType = 0;
    m_nNumVertices = 0;
    m_nMaxVertices = 0;
    if (m_pVertices)
    {
        CMemoryMgr::Free(m_pVertices);
        m_pVertices = NULL;
    }
    sub_710bc0(&pStencilShadowObjects, &pFreeStencilShadowObjects, this);
}

void sub_711390()
{
    CStencilShadowObject *pObject = pStencilShadowObjects;

    while (pObject)
    {
        CStencilShadowObject *pNext = pObject->m_pNext;

        pObject->Shutdown();
        pObject = pNext;
    }
}

CStencilShadowObject *sub_7116E0(CEntity *pEntity, UInt8 type, bool bFindExisting)
{
    if (bFindExisting)
    {
        CStencilShadowObject *pObject = sub_710ba0(pEntity);

        if (pObject)
            return pObject;
    }

    CStencilShadowObject *pObject = pFreeStencilShadowObjects;

    if (pObject && pObject->Init(pEntity, type))
        return pObject;
    return NULL;
}

void sub_711730(CEntity *pEntity)
{
    CStencilShadowObject *pObject = sub_710ba0(pEntity);

    if (pObject)
        pObject->Shutdown();
}

/* Still in asm */
void CStencilShadows__ListEntities(const CVector &vecCentre, bool bFindExisting);
void sub_70fae0(CStencilShadowObject *pObject, const CVector &vecCentre);
void someShittyCrash_afterCarBlownUp(CStencilShadowObject *pObject, const CVector &vecCentre);

CVector *pStencilShadowVertices;
CVector *pointIn;
CVector *pointOut;
UInt8 nStencilShadowSlot;
UInt8 nStencilShadowFrame;

bool CStencilShadows__Process(const CVector &vecCentre)
{
    if (!sub_70f9b0())
        return false;

    nStencilShadowFrame++;
    if ((nStencilShadowFrame & 7) == 0)
        CStencilShadows__ListEntities(vecCentre, false);
    else
        CStencilShadows__ListEntities(vecCentre, true);

    pStencilShadowVertices = (CVector *)CMemoryMgr::Malloc(0x6000, 0);
    pointIn = (CVector *)CMemoryMgr::Malloc(0x6000, 0);
    pointOut = (CVector *)CMemoryMgr::Malloc(0x6000, 0);

    Int32 numType1 = 0;
    CStencilShadowObject *pObject = pStencilShadowObjects;

    while (pObject)
    {
        CStencilShadowObject *pNext = pObject->m_pNext;

        switch (pObject->m_nType)
        {
        case 1:
            if ((numType1 & 3) == nStencilShadowSlot)
                someShittyCrash_afterCarBlownUp(pObject, vecCentre);
            numType1++;
            break;
        case 2:
            sub_70fae0(pObject, vecCentre);
            break;
        }
        pObject = pNext;
    }

    nStencilShadowSlot = (nStencilShadowSlot + 1) & 3;
    CMemoryMgr::Free(pStencilShadowVertices);
    pStencilShadowVertices = NULL;
    CMemoryMgr::Free(pointIn);
    pointIn = NULL;
    CMemoryMgr::Free(pointOut);
    pointOut = NULL;
    return true;
}
