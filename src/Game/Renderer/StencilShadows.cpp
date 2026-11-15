/* PC only: the stencil shadows, which Android doesn't have, so all of this is written from the asm, and the names are
   made up unless a label gave them */

#include <rwcore.h>
#include <rpworld.h>

#include "Sprite.h"
#include "color.h"
#include "sprite2d.h"
#include "../Core/Camera.h"
#include "../Core/Entity.h"
#include "../Effects/fx.h"
#include "../Maths/Vector.h"
#include "../Collision/ColModel.h"
#include "../Collision/ColTriangle.h"
#include "../Core/Pools.h"
#include "../Core/PtrList.h"
#include "../Core/Sector.h"
#include "../Core/TimeCycle.h"
#include "../Core/World.h"
#include "../Maths/Maths.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Objects/Object.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Heli.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/handlingMgr.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/setup.h"
#include "../skeleton/skeleton.h"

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

CStencilShadowObject::CStencilShadowObject()
{
}

CStencilShadowObject::~CStencilShadowObject()
{
}

// the original's file works out Camera.h and handlingMgr.h's constants at startup (854aa0-854b40, #383), and then
// constructs these (854b60)
CStencilShadowObject aStencilShadowObjects[64];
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

inline bool sub_70F950(CEntity *pEntity)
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

/* The entity's shadow, if it has one. Everything but ListEntities' vehicle loop has this inlined, and that loop calls
   sub_710ba0 */
inline CStencilShadowObject *FindStencilShadow(CEntity *pEntity)
{
    for (CStencilShadowObject *pObject = pStencilShadowObjects; pObject; pObject = pObject->m_pNext)
    {
        if (pObject->m_pOwner == pEntity)
            return pObject;
    }
    return NULL;
}

CStencilShadowObject *sub_710ba0(CEntity *pEntity);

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

/* Draws every shadow's volume in colour, two triangles at a time and then the odd one out */
#ifdef NONMATCHING
// (gz1, 2026-11-15) Not a Z1 shape (#2531): one exit, no early returns, no Android text. Reading the vertices in the
// calls (no v0-v5 copies, `i += 6` at the end): 159 masked instructions against 12.
// (free1, 2026-11-13) 28 instructions off (sequence diff). The odd triangle's block (sched region r7, 77 nodes, NOT
// capped) differs too: the original stores the first vertex's x through `[eax*4 + TempVertexBuffer]` BEFORE its `lea
// eax, [eax*4 + TempVertexBuffer]`, where ours makes the pointer first. In matched code that order is what cl emits for
// the first use of a CSE'd address EXPRESSION (`x[i].m += k`, `(p - arr[i]).Magnitude()` then `&arr[i]`), not for a
// named pointer, so the vertex pointer may not be a plain local in the original. Indexing every vertex through a counter
// local (`TempVertexBuffer.m_3d[nv + k]`, with or without the sub_70F930 call) is far worse (186 instructions).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: scheduler region: r3 is capped (82 nodes, no
// #615) in the vertex loop and the colour stores sink below the positions inside it; integer code only, so brackets
// can't move the break.
// (swp, 2026-11-12) Also tried: gp3b's gen.py with every adjacent swap and every move of a statement within its block
// (up to 8 places), with its other generators: nothing closer.
// (gp3a, 2026-11-12) Also tried: statement-level batch variants (adjacent swaps, sinks/hoists, tail-merge shapes,
// if/else arm swaps, call brackets per callee, accessor subsets, 1-7 valued-local probes): still 326 bytes.
// Same instructions, 326 bytes off: the original stores each vertex's colour right after its position, where cl sinks
// the six colour stores below the positions, with the counters' updates in other places. Setting the colour before the
// position, all positions before all colours, writing the buffers without sub_70F900 and sub_70F930, and moving i += 6
// all came out further off
// Also unchanged (p2d): RxObjSpace3DVertexSetPreLitColor or RWRGBALONG for the colour, the positions as an objVertex
// copy, colourArg read directly, and v0-v5 declared at the top of the function.
bool sub_710d50(const CRGBA &colourArg)
{
    CRGBA colour = colourArg;
    CStencilShadowObject *pNext;

    sub_70F8F0();
    for (CStencilShadowObject *pObject = pStencilShadowObjects; pObject; pObject = pNext)
    {
        CVector *pShadowVertices;
        Int32 numQuads;
        Int32 i;
        Int32 q;

        pNext = pObject->m_pNext;
        pShadowVertices = pObject->m_pVertices;
        numQuads = pObject->m_nNumVertices / 6;
        i = 0;
        for (q = 0; q < numQuads; q++)
        {
            CVector v0 = pShadowVertices[i + 0];
            CVector v1 = pShadowVertices[i + 1];
            CVector v2 = pShadowVertices[i + 2];
            CVector v3 = pShadowVertices[i + 3];
            CVector v4 = pShadowVertices[i + 4];
            CVector v5 = pShadowVertices[i + 5];
            Int32 first;

            i += 6;
            sub_710cc0(6, 6);
            RwImVertexIndex *pIndices = sub_70F900(&first, 6);
            pIndices[0] = first;
            pIndices[1] = first + 1;
            pIndices[2] = first + 2;
            pIndices[3] = first + 3;
            pIndices[4] = first + 4;
            pIndices[5] = first + 5;
            RwIm3DVertex *pVertices = sub_70F930(6);
            RwIm3DVertexSetPos(&pVertices[0], v0.x, v0.y, v0.z);
            RwIm3DVertexSetRGBA(&pVertices[0], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[1], v1.x, v1.y, v1.z);
            RwIm3DVertexSetRGBA(&pVertices[1], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[2], v2.x, v2.y, v2.z);
            RwIm3DVertexSetRGBA(&pVertices[2], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[3], v3.x, v3.y, v3.z);
            RwIm3DVertexSetRGBA(&pVertices[3], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[4], v4.x, v4.y, v4.z);
            RwIm3DVertexSetRGBA(&pVertices[4], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[5], v5.x, v5.y, v5.z);
            RwIm3DVertexSetRGBA(&pVertices[5], colour.red, colour.green, colour.blue, colour.alpha);
        }
        if ((pObject->m_nNumVertices / 3) & 1)
        {
            CVector v0 = pShadowVertices[i + 0];
            CVector v1 = pShadowVertices[i + 1];
            CVector v2 = pShadowVertices[i + 2];
            Int32 first;

            sub_710cc0(3, 3);
            RwImVertexIndex *pIndices = sub_70F900(&first, 3);
            pIndices[0] = first;
            pIndices[1] = first + 1;
            pIndices[2] = first + 2;
            RwIm3DVertex *pVertices = sub_70F930(3);
            RwIm3DVertexSetPos(&pVertices[0], v0.x, v0.y, v0.z);
            RwIm3DVertexSetRGBA(&pVertices[0], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[1], v1.x, v1.y, v1.z);
            RwIm3DVertexSetRGBA(&pVertices[1], colour.red, colour.green, colour.blue, colour.alpha);
            RwIm3DVertexSetPos(&pVertices[2], v2.x, v2.y, v2.z);
            RwIm3DVertexSetRGBA(&pVertices[2], colour.red, colour.green, colour.blue, colour.alpha);
        }
    }

    if (TempBufferIndicesStored && TempBufferVerticesStored)
    {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
        LittleTest();
        if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL, rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
        {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }
        TempBufferVerticesStored = 0;
        TempBufferIndicesStored = 0;
    }
    return true;
}
#else
bool sub_710d50(const CRGBA &colourArg);
#endif

/* The signed square of an entity's distance from its bounding sphere: negative inside it. Two copies, one for each
   type of shadow */
static float sub_711160(CEntity *pEntity, const CVector &vecCentre)
{
    CColModel &colModel = pEntity->GetColModel();
    CVector vecSphereCentre;

    pEntity->TransformIntoWorldSpace(vecSphereCentre, colModel.GetBoundOffset());
    float fRadius = colModel.GetBoundRadius();
    float fDistance = (vecCentre - vecSphereCentre).Magnitude();
    float fSign = 1.0f;

    if (fDistance < fRadius)
        fSign = -1.0f;
    fDistance -= fRadius;
    fSign *= fDistance;
    fSign *= fDistance;
    return fSign;
}

static float sub_7111f0(CEntity *pEntity, const CVector &vecCentre)
{
    CColModel &colModel = pEntity->GetColModel();
    CVector vecSphereCentre;

    pEntity->TransformIntoWorldSpace(vecSphereCentre, colModel.GetBoundOffset());
    float fRadius = colModel.GetBoundRadius();
    float fDistance = (vecCentre - vecSphereCentre).Magnitude();
    float fSign = 1.0f;

    if (fDistance < fRadius)
        fSign = -1.0f;
    fDistance -= fRadius;
    fSign *= fDistance;
    fSign *= fDistance;
    return fSign;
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

/* Renders the shadows: the volumes into the stencil buffer, front faces counting up and back faces down, then a
   darkening rectangle over the screen wherever the count isn't zero */
bool sub_7113b0()
{
    if (!sub_70f9b0())
        return false;

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONMASK, (void *)0xffffffff);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONWRITEMASK, (void *)0xffffffff);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, (void *)rwSTENCILFUNCTIONALWAYS);
    RwRenderStateSet(rwRENDERSTATESTENCILFAIL, (void *)rwSTENCILOPERATIONKEEP);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, (void *)rwSTENCILOPERATIONKEEP);
    RwRenderStateSet(rwRENDERSTATESTENCILPASS, (void *)rwSTENCILOPERATIONKEEP);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, (void *)0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, (void *)rwSTENCILOPERATIONINCR);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLFRONT);
    sub_710d50(CRGBA(0, 0, 0, 255));
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, (void *)rwSTENCILOPERATIONDECR);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
    sub_710d50(CRGBA(0, 0, 0, 255));
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEFLAT);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, (void *)1);
    RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, (void *)rwSTENCILFUNCTIONLESSEQUAL);
    RwRenderStateSet(rwRENDERSTATESTENCILFAIL, (void *)rwSTENCILOPERATIONKEEP);
    RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, (void *)rwSTENCILOPERATIONKEEP);
    RwRenderStateSet(rwRENDERSTATESTENCILPASS, (void *)rwSTENCILOPERATIONKEEP);
    CSprite2d::InitPerFrame();

    CRGBA colour(0, 0, 0, 50);

    colour.alpha = (colour.alpha * CTimeCycle::GetShadowStrength()) >> 8;
    CSprite2d::DrawRect(CRect(0.0f, 0.0f, (float)RsGlobal.screenWidth, (float)RsGlobal.screenHeight), colour);
    RwRenderStateSet(rwRENDERSTATESTENCILENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
    return true;
}

CStencilShadowObject *sub_7116E0(CEntity *pEntity, UInt8 type, bool bFindExisting)
{
    if (bFindExisting)
    {
        CStencilShadowObject *pObject = FindStencilShadow(pEntity);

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
    CStencilShadowObject *pObject = FindStencilShadow(pEntity);

    if (pObject)
        pObject->Shutdown();
}

static inline bool HasShadowTriangles(CEntity *pEntity)
{
    CColModel *pColModel = &pEntity->GetColModel();

    return pColModel && pColModel->GetCollisionData() && pColModel->GetCollisionData()->m_hasShadowTris;
}

/* Gives the list's entities near vecCentre a shadow; false once there are no free shadows left */
// FAKEMATCH (#1525): a plain inline isn't inlined into ListEntities, so the original may have had this written out
// twice, or as a macro
__forceinline bool ListEntitiesInList(CPtrList &list, const CVector &vecCentre)
{
    CPtrNode *pNode = list.GetHeadPtr();

    while (pNode)
    {
        CEntity *pEntity = (CEntity *)pNode->GetPtr();
        pNode = pNode->GetNextPtr();

        if (pEntity->m_nFlags.bIsProcObject || sub_70F950(pEntity) || !HasShadowTriangles(pEntity))
            continue;
        if (pEntity->GetScanCode() == CWorld::GetCurrentScanCode())
            continue;
        pEntity->SetScanCode(CWorld::GetCurrentScanCode());
        if (!pEntity->IsInCurrentArea())
            continue;
        if (CModelInfo::GetModelInfo(pEntity->m_nModelIndex)->GetModelType() != MI_TYPE_ATOMIC)
            continue;
        if (FindStencilShadow(pEntity))
            continue;
        if (sub_711160(pEntity, vecCentre) <= 2500.0f)
        {
            if (!pFreeStencilShadowObjects)
                return false;
            pFreeStencilShadowObjects->Init(pEntity, 1);
            if (!pFreeStencilShadowObjects)
                return false;
        }
    }
    return true;
}

/* Drops the shadows that are no longer wanted and, unless bCleanUpOnly, gives the vehicles, buildings and objects within
   50 of vecCentre theirs. False when it ran out of free shadows. The if/else and the nested ifs keep one epilogue for
   every return true, as the original has */
bool CStencilShadows__ListEntities(const CVector &vecCentre, bool bCleanUpOnly)
{
    CStencilShadowObject *pObject;
    CStencilShadowObject *pNext;

    if (bCleanUpOnly)
    {
        for (pObject = pStencilShadowObjects; pObject; pObject = pNext)
        {
            CEntity *pEntity = pObject->m_pOwner;

            pNext = pObject->m_pNext;
            if (!pEntity || sub_70F950(pEntity))
                pObject->Shutdown();
        }
    }
    else
    {
        for (pObject = pStencilShadowObjects; pObject; pObject = pNext)
        {
            CEntity *pEntity = pObject->m_pOwner;

            pNext = pObject->m_pNext;
            if (pEntity && !sub_70F950(pEntity))
            {
                switch (pObject->m_nType)
                {
                case 1:
                    if (sub_711160(pEntity, vecCentre) > 2500.0f || !pEntity->IsInCurrentArea())
                        pObject->Shutdown();
                    break;
                case 2:
                    if (sub_7111f0(pEntity, vecCentre) > 2500.0f)
                        pObject->Shutdown();
                    break;
                }
            }
            else
                pObject->Shutdown();
        }

        if (pFreeStencilShadowObjects)
        {
            CVehiclePool *pPool = CPools::ms_pVehiclePool;
            Int32 size = pPool->GetSize();

            for (Int32 i = 0; i < size; i++)
            {
                CVehicle *pVehicle = pPool->GetSlot(i);

                if (pVehicle && HasShadowTriangles(pVehicle) && pVehicle->m_listEntryInfo.GetHeadPtr() &&
                    !sub_710ba0(pVehicle) && sub_7111f0(pVehicle, vecCentre) <= 2500.0f)
                {
                    if (!pFreeStencilShadowObjects)
                        return false;
                    pFreeStencilShadowObjects->Init(pVehicle, 2);
                    if (!pFreeStencilShadowObjects)
                        return false;
                }
            }

            if (pFreeStencilShadowObjects)
            {
                CVector vecPos = vecCentre;
                float fMinX = vecPos.x - 50.0f;
                float fMinY = vecPos.y - 50.0f;
                float fMaxX = vecPos.x + 50.0f;
                float fMaxY = vecPos.y + 50.0f;
                Int32 nLeft = MAX((Int32)CMaths::Floor(fMinX / 50.0f + 60.0f), 0);
                Int32 nTop = MAX((Int32)CMaths::Floor(fMinY / 50.0f + 60.0f), 0);
                Int32 nRight = MIN((Int32)CMaths::Floor(fMaxX / 50.0f + 60.0f), 119);
                Int32 nBottom = MIN((Int32)CMaths::Floor(fMaxY / 50.0f + 60.0f), 119);

                CWorld::AdvanceCurrentScanCode();
                for (Int32 y = nTop; y <= nBottom; y++)
                {
                    for (Int32 x = nLeft; x <= nRight; x++)
                    {
                        if (!ListEntitiesInList(CWorld::GetSector(x, y).GetOverlapBuildingPtrList(), vecCentre))
                            return false;
                        if (!ListEntitiesInList(CWorld::GetRepeatSector(x, y).GetOverlapObjectPtrList(), vecCentre))
                            return false;
                    }
                }
            }
        }
    }
    return true;
}

// FAKEMATCH (#1525): the original calls this from ListEntities' vehicle loop, and only the pragma keeps cl from
// inlining it there
#pragma auto_inline(off)
CStencilShadowObject *sub_710ba0(CEntity *pEntity)
{
    return FindStencilShadow(pEntity);
}
#pragma auto_inline(on)

/* A shadow's silhouette edges, while it's built: pairs of indices into pointOut */
struct CStencilShadowEdge
{
    UInt16 m_nVertex1;
    UInt16 m_nVertex2;
};

CStencilShadowEdge *pStencilShadowEdges;
CVector *pointIn;
CVector *pointOut;

// (free5, 2026-11-13) someShittyCrash_afterCarBlownUp's pEntity/pColData registers, from the allocator log: pColData's
// range across the GetMatrix and Invert calls has weight 6 here, so it takes ebx (the only register left) and
// pEntity is pushed to ebp by the 600 that leaves on ebx. In the original that range stays in memory (pColData is
// reloaded from its slot for the vertex count, as sub_70fae0's is in both builds), so pEntity gets ebx and ebp is pushed only before Invert. The dot product also differs where sub_70fae0's
// doesn't: the original multiplies the cross product's last component while it's still on the x87 stack, where
// this stores all three and reloads them. No change from: a `float fExtrude = 60.0f;` local (initialised or
// assigned) used in the six products, the two early tests joined or as else-if, the matrix through a reference, and
// pEntity read after the collision checks.
// sub_70fae0 and someShittyCrash_afterCarBlownUp are drafts, but outside #ifdef NONMATCHING: sub_70fa70 is a static
// that cl only compiles (with its first two arguments in ecx and edx, as the original has them) while a caller in this
// file is compiled. Their own asm is still what's linked.
// sub_70fae0 has the original's instructions, 0x83c bytes against 0x830: its frame is 12 bytes bigger, so the stack
// offsets differ, and the triangle loop adds 3 to the vertex count in edi where the original uses eax. The two
// copies (vecOrigin, vecTip), the pointer walked through the stores, vecLight * fExtrude written out in each sum and
// numEdges as the edge loop's bound (otherwise cl unrolls it four times) all got it there.
// someShittyCrash_afterCarBlownUp is the same code for type 1 shadows, 0x7fd bytes against 0x7e0: it keeps pEntity
// in ebp where the original has ebx, and pColData in a register where the original keeps it on the stack
// Also tried (n5a): 0 to 8 valued-local probes, a matrix reference instead of the pointer, the globals pointIn and
// pointOut read directly (that gives the original's size, 0x7e0, but more registers differ), the two early tests
// joined, the collision model through a reference, and the owner read at each use: none moves pEntity out of ebp
// (solo27, 2026-11-14) someShittyCrash_afterCarBlownUp's EH alias is sub_70fae0's: {vecTip, vecOrigin, invMatrix} on all
// 9 calls with one, and its frame is 0x150 against 0x144 the same way: freed of the vecFar* in the model, it's 312
// bytes against the original's 324, as sub_70fae0's note has it
// Android's CVector member; its copy (70f890) is at the head of this file's run
inline void CVector::FromCross(const CVector &a, const CVector &b)
{
    x = a.y * b.z - a.z * b.y;
    y = a.z * b.x - a.x * b.z;
    z = a.x * b.y - a.y * b.x;
}

/* Adds edge a-b to the silhouette, or takes it out if it's there already: an edge two triangles facing the light
   share isn't on it */
static void sub_70fa70(CStencilShadowEdge *pEdges, UInt16 *pNumEdges, UInt16 a, UInt16 b)
{
    for (Int32 i = 0; i < *pNumEdges; i++)
    {
        if ((pEdges[i].m_nVertex1 == a && pEdges[i].m_nVertex2 == b) ||
            (pEdges[i].m_nVertex1 == b && pEdges[i].m_nVertex2 == a))
        {
            if (*pNumEdges > 1)
            {
                pEdges[i].m_nVertex1 = pEdges[*pNumEdges - 1].m_nVertex1;
                pEdges[i].m_nVertex2 = pEdges[*pNumEdges - 1].m_nVertex2;
            }
            (*pNumEdges)--;
            return;
        }
    }
    pEdges[*pNumEdges].m_nVertex1 = a;
    pEdges[*pNumEdges].m_nVertex2 = b;
    (*pNumEdges)++;
}

/* Builds a vehicle's shadow volume from its collision model's shadow mesh: the triangles facing the light as they are,
   the others pushed away from it, and the silhouette's edges joining the two */
// Tried (n4a): dropping the vecA/B/C, vecWorldA/B/C or vec1/vec2 copies, vecOrigin and vecTip initialised from the
// products, and declaring vecLocalLight, vecFar* or vecAB/AC apart from their values: the frame stays 12 bytes bigger,
// or worse.
// (frm, 2026-11-13) Frame log (main's `frame var` lines, tools/frame-model.py): the extra 12 bytes come from vecOrigin
// and vecTip. Their addresses go to operator*, so each is live with everything in its block, the whole function, and
// both get slots of their own; the original has vecOrigin at -300 sharing with vecFarA and vecTip at -288 with
// vecFarB/vecFarC (offsets from the original's [esp+38h]/[esp+44h] just after Invert's pushes). In a block of their
// own (`CVector vecLocalLight; { ...; vecLocalLight = vecTip - vecOrigin; }`) they share with vecA/vec2 and vecWorldA
// instead and the frame comes out 12 bytes SMALLER than the original's (0x13c, 1254 bytes off against 1705), so the
// original's lifetimes are in between: live with the loop body's vectors but not the else arm's vecFar*. Also no
// better: only one of the two in the block (1666, 1675), `invMatrix * CVector(0.0f, 0.0f, 0.0f)` for vecOrigin
// (1683, 1660 assigned), both through a CVector temporary (1381).
// (fsb, 2026-11-13) frame-model.py original on a diff realigned by instruction text (243 of 247 operands): the
// original has two loop indices, the points loop's i at one slot and the triangle loop's at another, so the points
// loop had an i of its own (`for (Int32 i = 0; ...)` there alone leaves the bytes as they are, the frame being
// dominated by vecOrigin/vecTip). In the model, that split plus vecOrigin/vecTip not live with vecFarA/B/C gives 21 of
// the original's 27 slot groups; the 4-byte temporaries' groups still differ.
// (solo27, 2026-11-14) `frame alias` log line: the EH alias on all 10 calls with one (the four before invMatrix, the
// five after it and ~CMatrix; sub_70fa70's three have none) is {vecTip, vecOrigin, invMatrix}, all three function-scope
// escaping locals, which every group has, so no later block can free them (docs/symptoms/2026-11-14-0602). The frame
// model gives the original's two slots (vecOrigin with vecFarA, vecTip with vecFarC) when only the vecFar* conflicts
// are taken off vecOrigin and vecTip, but that's still 12 bytes short (316 against 328), the same size as the block
// form: the original has one more 12-byte slot, vecA's alone where this shares it with vec2. No source form found frees them from the else arm's vecFar* and not from the rest: scope (escaping locals are
// live to the end of their scope) and ~CMatrix's alias (live to the end of the function) both cover the else arm.
// (rgn2, 2026-11-13) Not a scheduler-region case: its one capped block (the triangle loop's vertex transforms) has
// the original's instructions in the original's order. What differs is the frame, the vertex count's register, and the
// order of four stores before the jle at 70fcca, which aren't in a capped block.
bool sub_70fae0(CStencilShadowObject *pObject, const CVector &vecCentre)
{
    CEntity *pEntity = pObject->m_pOwner;
    float fExtrude;

    if (pEntity->GetIsTypeVehicle() && (((CVehicle *)pEntity)->GetVehicleType() == VEHICLE_TYPE_PLANE ||
                                        ((CVehicle *)pEntity)->GetVehicleType() == VEHICLE_TYPE_HELI))
        fExtrude = 40.0f;
    else
        fExtrude = 5.0f;

    CCollisionData *pColData = pEntity->GetColModel().GetCollisionData();

    if (!pColData)
        return false;
    if (pColData->m_nNoOfShadTriangles != pObject->m_nNumShadowTriangles)
        return false;

    CMatrix *pMatrix = &pEntity->GetMatrix();

    if (pEntity->GetIsTypeVehicle() && ((CVehicle *)pEntity)->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
    {
        ((CBike *)pEntity)->CalculateLeanMatrix();
        pMatrix = &((CBike *)pEntity)->m_LeanMatrix;
    }

    CMatrix invMatrix;

    Invert(*pMatrix, invMatrix);

    CVector vecLight = vecStencilShadowLightDirection;
    CVector vecOrigin(0.0f, 0.0f, 0.0f);
    CVector vecTip = vecStencilShadowLightDirection;

    vecOrigin = invMatrix * vecOrigin;
    vecTip = invMatrix * vecTip;

    CVector vecLocalLight = vecTip - vecOrigin;
    CStencilShadowEdge *pEdges = pStencilShadowEdges;
    Int32 numTriangles = pObject->m_nNumShadowTriangles;
    UInt16 numEdges;
    Int32 i;

    pObject->m_nNumVertices = 0;
    numEdges = 0;
    Int32 numPoints = pColData->m_nNoOfShadTriangleVerts;
    CVector *pPointsIn = pointIn;
    CVector *pPointsOut = pointOut;

    for (i = 0; i < numPoints; i++)
        pColData->GetShadTrianglePoint(pPointsIn[i], i);
    TransformPoints(pPointsOut, numPoints, *pMatrix, pPointsIn);

    for (i = 0; i < numTriangles; i++)
    {
        CColTriangle &triangle = pColData->m_pShadTriangleArray[i];
        UInt16 a = triangle.m_nIndex1;
        UInt16 b = triangle.m_nIndex2;
        UInt16 c = triangle.m_nIndex3;
        CVector vecA = pPointsIn[a];
        CVector vecB = pPointsIn[b];
        CVector vecC = pPointsIn[c];
        CVector vecWorldA = pPointsOut[a];
        CVector vecWorldB = pPointsOut[b];
        CVector vecWorldC = pPointsOut[c];
        CVector vecAB = vecB - vecA;
        CVector vecAC = vecC - vecA;
        CVector vecNormal;

        vecNormal.FromCross(vecAB, vecAC);

        if (DotProduct(vecNormal, vecLocalLight) >= 0.0f)
        {
            sub_70fa70(pEdges, &numEdges, a, b);
            sub_70fa70(pEdges, &numEdges, b, c);
            sub_70fa70(pEdges, &numEdges, c, a);
            if (pObject->m_nNumVertices + 3 >= pObject->m_nMaxVertices)
                break;
            CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

            *pVertices++ = vecWorldA;
            *pVertices++ = vecWorldC;
            *pVertices = vecWorldB;
        }
        else
        {
            CVector vecFarA = vecWorldA + vecLight * fExtrude;
            CVector vecFarC = vecWorldC + vecLight * fExtrude;
            CVector vecFarB = vecWorldB + vecLight * fExtrude;

            if (pObject->m_nNumVertices + 3 >= pObject->m_nMaxVertices)
                break;
            CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

            *pVertices++ = vecFarA;
            *pVertices++ = vecFarC;
            *pVertices = vecFarB;
        }
        pObject->m_nNumVertices += 3;
    }

    for (i = 0; i < numEdges; i++)
    {
        UInt16 vertex1 = pEdges[i].m_nVertex1;
        UInt16 vertex2 = pEdges[i].m_nVertex2;
        CVector vec1 = pPointsOut[vertex1];
        CVector vec2 = pPointsOut[vertex2];
        CVector vecFar1 = vec1 + vecLight * fExtrude;
        CVector vecFar2 = vec2 + vecLight * fExtrude;

        if (pObject->m_nNumVertices + 6 >= pObject->m_nMaxVertices)
            break;
        CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

        *pVertices++ = vec1;
        *pVertices++ = vec2;
        *pVertices++ = vecFar1;
        *pVertices++ = vec2;
        *pVertices++ = vecFar2;
        *pVertices = vecFar1;
        pObject->m_nNumVertices += 6;
    }
    return true;
}

/* The same for a building or an object, pushed 60 away from the light */
bool someShittyCrash_afterCarBlownUp(CStencilShadowObject *pObject, const CVector &vecCentre)
{
    CEntity *pEntity = pObject->m_pOwner;

    CCollisionData *pColData = pEntity->GetColModel().GetCollisionData();

    if (!pColData)
        return false;
    if (pColData->m_nNoOfShadTriangles != pObject->m_nNumShadowTriangles)
        return false;

    CMatrix *pMatrix = &pEntity->GetMatrix();

    CMatrix invMatrix;

    Invert(*pMatrix, invMatrix);

    CVector vecLight = vecStencilShadowLightDirection;
    CVector vecOrigin(0.0f, 0.0f, 0.0f);
    CVector vecTip = vecStencilShadowLightDirection;

    vecOrigin = invMatrix * vecOrigin;
    vecTip = invMatrix * vecTip;

    CVector vecLocalLight = vecTip - vecOrigin;
    CStencilShadowEdge *pEdges = pStencilShadowEdges;
    Int32 numTriangles = pObject->m_nNumShadowTriangles;
    UInt16 numEdges;
    Int32 i;

    pObject->m_nNumVertices = 0;
    numEdges = 0;
    Int32 numPoints = pColData->m_nNoOfShadTriangleVerts;
    CVector *pPointsIn = pointIn;
    CVector *pPointsOut = pointOut;

    for (i = 0; i < numPoints; i++)
        pColData->GetShadTrianglePoint(pPointsIn[i], i);
    TransformPoints(pPointsOut, numPoints, *pMatrix, pPointsIn);

    for (i = 0; i < numTriangles; i++)
    {
        CColTriangle &triangle = pColData->m_pShadTriangleArray[i];
        UInt16 a = triangle.m_nIndex1;
        UInt16 b = triangle.m_nIndex2;
        UInt16 c = triangle.m_nIndex3;
        CVector vecA = pPointsIn[a];
        CVector vecB = pPointsIn[b];
        CVector vecC = pPointsIn[c];
        CVector vecWorldA = pPointsOut[a];
        CVector vecWorldB = pPointsOut[b];
        CVector vecWorldC = pPointsOut[c];
        CVector vecAB = vecB - vecA;
        CVector vecAC = vecC - vecA;
        CVector vecNormal;

        vecNormal.FromCross(vecAB, vecAC);

        if (DotProduct(vecNormal, vecLocalLight) >= 0.0f)
        {
            sub_70fa70(pEdges, &numEdges, a, b);
            sub_70fa70(pEdges, &numEdges, b, c);
            sub_70fa70(pEdges, &numEdges, c, a);
            if (pObject->m_nNumVertices + 3 >= pObject->m_nMaxVertices)
                break;
            CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

            *pVertices++ = vecWorldA;
            *pVertices++ = vecWorldC;
            *pVertices = vecWorldB;
        }
        else
        {
            CVector vecFarA = vecWorldA + vecLight * 60.0f;
            CVector vecFarC = vecWorldC + vecLight * 60.0f;
            CVector vecFarB = vecWorldB + vecLight * 60.0f;

            if (pObject->m_nNumVertices + 3 >= pObject->m_nMaxVertices)
                break;
            CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

            *pVertices++ = vecFarA;
            *pVertices++ = vecFarC;
            *pVertices = vecFarB;
        }
        pObject->m_nNumVertices += 3;
    }

    for (i = 0; i < numEdges; i++)
    {
        UInt16 vertex1 = pEdges[i].m_nVertex1;
        UInt16 vertex2 = pEdges[i].m_nVertex2;
        CVector vec1 = pPointsOut[vertex1];
        CVector vec2 = pPointsOut[vertex2];
        CVector vecFar1 = vec1 + vecLight * 60.0f;
        CVector vecFar2 = vec2 + vecLight * 60.0f;

        if (pObject->m_nNumVertices + 6 >= pObject->m_nMaxVertices)
            break;
        CVector *pVertices = &pObject->m_pVertices[pObject->m_nNumVertices];

        *pVertices++ = vec1;
        *pVertices++ = vec2;
        *pVertices++ = vecFar1;
        *pVertices++ = vec2;
        *pVertices++ = vecFar2;
        *pVertices = vecFar1;
        pObject->m_nNumVertices += 6;
    }
    return true;
}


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

    pStencilShadowEdges = (CStencilShadowEdge *)CMemoryMgr::Malloc(0x6000, 0);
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
    CMemoryMgr::Free(pStencilShadowEdges);
    pStencilShadowEdges = NULL;
    CMemoryMgr::Free(pointIn);
    pointIn = NULL;
    CMemoryMgr::Free(pointOut);
    pointOut = NULL;
    return true;
}
