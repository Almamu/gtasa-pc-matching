#include "specialfx.h"
#include "PostEffects.h"
#include "Sprite.h"
#include "../Core/Timer.h"
#include "../Core/TimeCycle.h"
#include "../Core/Camera.h"
#include "../Core/World.h"
#include "../Collision/ColStore.h"
#include "../Core/player.h"
#include "../Peds/PlayerPed.h"
#include "../Weapons/WeaponInfo.h"
#include "../FrontEnd/hud_colour.h"
#include "../RwStuff/VisibilityPlugins.h"
#include "../RwStuff/lights.h"
#include "../RwStuff/TxdStore.h"
#include "../Core/FileMgr.h"
#include "../RwStuff/handy.h"
#include "../RwStuff/setup.h"
#include "../Effects/fx.h"
#include "../ModelInfo/ModelInfo.h"
#include "Streaming.h"
#include <math.h>
#include <stdio.h>

CBulletTrace CBulletTraces::aTraces[16];
CRegisteredMotionBlurStreak CMotionBlurStreaks::aStreaks[4];
Int32 CBrightLights::NumBrightLights;
CBrightLight CBrightLights::aBrightLights[MAX_NUM_BRIGHTLIGHTS];
Int32 CShinyTexts::NumShinyTexts;
CShinyText CShinyTexts::aShinyTexts[MAX_NUM_SHINYTEXTS];
RpClump *C3dMarkers::m_pRpClumpArray[MARKER3D_NUM];
// C3dMarkers::m_aMarkerArray isn't defined here: C3dMarker's constructor and destructor give it a static
// initialiser and an atexit destructor, which the build can't place yet
int32 C3dMarkers::NumActiveMarkers;
// C3dMarkers::m_colDiamond(255, 255, 255, 255) isn't defined here either: CRGBA's constructor isn't inline
float C3dMarkers::m_angleDiamond;
bool8 C3dMarkers::IgnoreRenderLimit;
CCheckpoint CCheckpoints::m_aCheckPtArray[32];
int32 CCheckpoints::NumActiveCPts;

static RwIm3DVertex StreakVertices[4];

RwTexture *gpFinishFlagTex;

bool CSpecialFX::bVideoCam;
bool CSpecialFX::bLiftCam;
UInt32 CSpecialFX::SnapShotFrames;
bool CSpecialFX::bSnapShotActive;

// defined in Pad.cpp
void LittleTest();
// defined in Main.cpp
void RenderScene();
RwCamera *RsCameraBeginUpdate(RwCamera *pCamera);
// PC only, with no name (in Sprite.cpp's range): whether the camera's raster can take a stencil
bool sub_70f9b0();

C3dMarkers::user3dMarkers C3dMarkers::ms_user3dMarkers[5];
RwRGBA C3dMarkers::m_user3dMarkerColor;

Int32 C3dMarkers::User3dMarkerFindFirstFreeSlot()
{
    for (Int32 i = 0; i < 5; i++)
    {
        if (!ms_user3dMarkers[i].bActive)
            return i;
    }
    return -1;
}

Int32 C3dMarkers::User3dMarkerSet(float x, float y, float z, Int32 colID)
{
    Int32 n = User3dMarkerFindFirstFreeSlot();
    if (n == -1)
        return -1;

    ms_user3dMarkers[n].pos.x = x;
    ms_user3dMarkers[n].pos.y = y;
    ms_user3dMarkers[n].pos.z = z;

    ms_user3dMarkers[n].r = HudColour.GetRGBA(colID).red;
    ms_user3dMarkers[n].g = HudColour.GetRGBA(colID).green;
    ms_user3dMarkers[n].b = HudColour.GetRGBA(colID).blue;

    ms_user3dMarkers[n].bActive = true;

    return n;
}

void C3dMarkers::User3dMarkerDelete(Int32 n)
{
    if (n < 0 || n > 4)
        return;

    ms_user3dMarkers[n].bActive = false;
}

void C3dMarkers::User3dMarkerDeleteAll()
{
    for (Int32 i = 0; i < 5; i++)
        ms_user3dMarkers[i].bActive = false;
}

RpAtomic *C3dMarkers::User3dMarkerAtomicCB(RpAtomic *pAtomic, void *pData)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);

    RpMaterial *pMaterial = RpGeometryGetMaterial(pGeometry, 0);

    RpMaterialSetColor(pMaterial, &m_user3dMarkerColor);

    return NULL;
}

C3dMarkers::directionArrows C3dMarkers::ms_directionArrows[5];

void C3dMarkers::DirectionArrowsInit()
{
    for (Int32 i = 0; i < 5; i++)
        ms_directionArrows[i].bActive = false;
}

Int32 C3dMarkers::DirectionArrowFindFirstFreeSlot()
{
    for (Int32 i = 0; i < 5; i++)
    {
        if (!ms_directionArrows[i].bActive)
            return i;
    }
    return -1;
}

void C3dMarkers::DirectionArrowSet(CVector pos, float fSize, Int32 r, Int32 g, Int32 b, Int32 a, float normalX,
                                   float normalY, float normalZ)
{
    Int32 n = DirectionArrowFindFirstFreeSlot();
    if (n == -1)
        return;

    ms_directionArrows[n].pos.x = pos.x;
    ms_directionArrows[n].pos.y = pos.y;
    ms_directionArrows[n].pos.z = pos.z + 3.0f;

    ms_directionArrows[n].fSize = fSize;

    ms_directionArrows[n].normal.x = normalX;
    ms_directionArrows[n].normal.y = normalY;
    ms_directionArrows[n].normal.z = normalZ;

    ms_directionArrows[n].r = r;
    ms_directionArrows[n].g = g;
    ms_directionArrows[n].b = b;
    ms_directionArrows[n].a = a;

    ms_directionArrows[n].bActive = true;
}

#ifdef NONMATCHING
// The original has matrix below aMat in the frame (0x50 and 0x98, here the other way round), and indexes matrix's
// rows from esp in both Scale loops ([esp + eax*4 + 0x40], counting eax up to 12), where this walks a pointer with a
// down-counter. Everything else is the same. Tried: Scale as one loop (unrolls), a 16-bit counter, a 2D array, aMat's
// stores through GetRight/GetForward/GetUp, matrix = matrix * aMat, and swapping the two declarations
void C3dMarkers::DirectionArrowsDraw()
{
    bool bRenderStatesWereChanged = false;

    for (Int32 i = 0; i < 5; i++)
    {
        if (ms_directionArrows[i].bActive)
        {
            if (!bRenderStatesWereChanged)
            {
                RwRenderStateGet(rwRENDERSTATECULLMODE, &CPostEffects::ms_imf.cullMode);
                RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &CPostEffects::ms_imf.bZTest);
                RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &CPostEffects::ms_imf.bZWrite);
                RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &CPostEffects::ms_imf.bVertexAlpha);

                RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
                RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);

                bRenderStatesWereChanged = true;
            }

            RpClump *pClump = m_pRpClumpArray[MARKER3D_CONE];

            RwV3d pos = ms_directionArrows[i].pos;
            RwFrame *pFrame = RpClumpGetFrame(pClump);

            RwFrameSetIdentity(pFrame);
            RwFrameTranslate(pFrame, &pos, rwCOMBINEREPLACE);

            CVector norm;
            norm.x = ms_directionArrows[i].normal.x;
            norm.y = ms_directionArrows[i].normal.y;
            norm.z = ms_directionArrows[i].normal.z;

            CMatrix m_mat(RwFrameGetMatrix(pFrame), false);
            m_mat.UpdateRW();

            CMatrix matrix;
            matrix.Attach(m_mat.m_pRwMat, false);

            CMatrix aMat;
            aMat.SetUnity();

            if (!(norm.x == 0.0f && norm.y == 0.0f && norm.z == 1.0f))
            {
                CVector vec, vec2, z_vec;
                z_vec.x = 0.0f;
                z_vec.y = 0.0f;
                z_vec.z = 1.0f;
                vec = CrossProduct(z_vec, norm);
                vec.Normalise();
                vec2 = CrossProduct(norm, vec);
                vec2.Normalise();

                aMat.xx = vec.x;
                aMat.xy = vec2.x;
                aMat.xz = norm.x;

                aMat.yx = vec.y;
                aMat.yy = vec2.y;
                aMat.yz = norm.y;

                aMat.zx = vec.z;
                aMat.zy = vec2.z;
                aMat.zz = norm.z;
            }

            matrix *= aMat;

            matrix.Scale(ms_directionArrows[i].fSize);

            matrix.UpdateRW();

            RwFrameUpdateObjects(pFrame);

            m_user3dMarkerColor.red = 0;
            m_user3dMarkerColor.green = 0;
            m_user3dMarkerColor.blue = 0;
            m_user3dMarkerColor.alpha = 255;

            RpClumpForAllAtomics(pClump, User3dMarkerAtomicCB, NULL);

            RpClumpRender(pClump);

            RwV3d scale;
            matrix.Scale(0.8f);

            matrix.UpdateRW();
            RwFrameUpdateObjects(pFrame);

            m_user3dMarkerColor.red = ms_directionArrows[i].r;
            m_user3dMarkerColor.green = ms_directionArrows[i].g;
            m_user3dMarkerColor.blue = ms_directionArrows[i].b;
            m_user3dMarkerColor.alpha = ms_directionArrows[i].a;

            RpClumpForAllAtomics(pClump, User3dMarkerAtomicCB, NULL);

            RpClumpRender(pClump);

            ms_directionArrows[i].bActive = false;
        }
    }

    if (bRenderStatesWereChanged)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)CPostEffects::ms_imf.cullMode);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)CPostEffects::ms_imf.bZTest);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)CPostEffects::ms_imf.bZWrite);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)CPostEffects::ms_imf.bVertexAlpha);
    }
}
#endif

static RwImVertexIndex StreakIndexList[12];

// PC only, with no name: CReplay::TriggerPlayback ends a camera flash with it
void sub_721d30()
{
    if (CSpecialFX::bSnapShotActive)
    {
        CSpecialFX::bSnapShotActive = false;
        CTimer::SetTimeScale(1.0f);
    }
}

void CBulletTraces::Init()
{
    for (Int32 i = 0; i < 16; i++)
        aTraces[i].bIsUsed = false;
}

void CBulletTrace::Update()
{
    UInt32 Age = CTimer::m_snTimeInMilliseconds - TimeCreated;

    if (Age >= LifeTime)
    {
        bIsUsed = false;
    }
}

void CMotionBlurStreaks::Init()
{
    for (Int32 i = 0; i < 4; i++)
        aStreaks[i].ID = 0;
}

void CMotionBlurStreaks::RegisterStreak(uint32 ID, UInt8 R, UInt8 G, UInt8 B, UInt8 A, CVector FirstPoint,
                                        CVector SecondPoint)
{
    Int32 i, C;

    for (C = 0; C < 4; C++)
    {
        if (aStreaks[C].ID == ID)
        {
            aStreaks[C].R = R;
            aStreaks[C].G = G;
            aStreaks[C].B = B;
            aStreaks[C].A = A;
            aStreaks[C].FirstPoints[0] = FirstPoint;
            aStreaks[C].SecondPoints[0] = SecondPoint;
            aStreaks[C].bThisOneUsed[0] = true;
            return;
        }
    }

    for (C = 0; C < 4; C++)
    {
        if (aStreaks[C].ID == 0)
        {
            aStreaks[C].ID = ID;
            aStreaks[C].R = R;
            aStreaks[C].G = G;
            aStreaks[C].B = B;
            aStreaks[C].A = A;
            aStreaks[C].FirstPoints[0] = FirstPoint;
            aStreaks[C].SecondPoints[0] = SecondPoint;
            aStreaks[C].bThisOneUsed[0] = true;
            for (i = 1; i < 3; i++)
                aStreaks[C].bThisOneUsed[i] = false;
            return;
        }
    }
}

void CRegisteredMotionBlurStreak::Update()
{
    Int32 i;
    bool bAnyThingUsed = false;

    for (i = 2; i > 0; i--)
    {
        FirstPoints[i] = FirstPoints[i - 1];
        SecondPoints[i] = SecondPoints[i - 1];
        bThisOneUsed[i] = bThisOneUsed[i - 1];
        bAnyThingUsed = bAnyThingUsed || bThisOneUsed[i];
    }
    bThisOneUsed[0] = false;

    if (!bAnyThingUsed)
    {
        ID = 0;
    }
}

void CRegisteredMotionBlurStreak::Render()
{
    Int32 i, Intensity, IntensityNext;

    for (i = 0; i < 2; i++)
    {
        if (bThisOneUsed[i] && bThisOneUsed[i + 1])
        {
            Intensity = ((3 - i) * 85 / 3) * A / 255.0f;
            IntensityNext = ((2 - i) * 85 / 3) * A / 255.0f;
            RwIm3DVertexSetRGBA(&StreakVertices[0], R, G, B, Intensity);
            RwIm3DVertexSetRGBA(&StreakVertices[1], R, G, B, Intensity);
            RwIm3DVertexSetRGBA(&StreakVertices[2], R, G, B, IntensityNext);
            RwIm3DVertexSetRGBA(&StreakVertices[3], R, G, B, IntensityNext);
            RwIm3DVertexSetPos(&StreakVertices[0], FirstPoints[i].x, FirstPoints[i].y, FirstPoints[i].z);
            RwIm3DVertexSetPos(&StreakVertices[1], SecondPoints[i].x, SecondPoints[i].y, SecondPoints[i].z);
            RwIm3DVertexSetPos(&StreakVertices[2], FirstPoints[i + 1].x, FirstPoints[i + 1].y, FirstPoints[i + 1].z);
            RwIm3DVertexSetPos(&StreakVertices[3], SecondPoints[i + 1].x, SecondPoints[i + 1].y, SecondPoints[i + 1].z);

            LittleTest();
            if (RwIm3DTransform(StreakVertices, 4, NULL, rwIM3D_VERTEXUV))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, StreakIndexList, 12);
                RwIm3DEnd();
            }
        }
    }
}

void CBrightLights::Init()
{
    NumBrightLights = 0;
}

void CBrightLights::RenderOutGeometryBuffer()
{
    if (TempBufferIndicesStored)
    {
        LittleTest();
        if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL, rwIM3D_VERTEXUV))
        {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }

        TempBufferIndicesStored = TempBufferVerticesStored = 0;
    }
}

void CShinyTexts::Init()
{
    NumShinyTexts = 0;
}

void CShinyTexts::RenderOutGeometryBuffer()
{
    if (TempBufferIndicesStored)
    {
        LittleTest();
        if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL, rwIM3D_VERTEXUV))
        {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
            RwIm3DEnd();
        }

        TempBufferIndicesStored = TempBufferVerticesStored = 0;
    }
}

RpAtomic *MarkerAtomicCB(RpAtomic *pAtomic, void *pData)
{
    *(RpAtomic **)pData = pAtomic;
    return pAtomic;
}

bool8 C3dMarker::AddMarker(uint32 nIdentifier, uint16 nType, float fSize, uint8 setr, uint8 setg, uint8 setb, uint8 seta,
                           uint16 nPeriod, float fPulseFrac, int16 nRotRate)
{
    m_nIdentifier = nIdentifier;

    m_mat.SetUnity();

    RpAtomic *pLoadedAtomic = NULL;
    if (nType == MARKER3D_TUBE)
        RpClumpForAllAtomics(C3dMarkers::m_pRpClumpArray[MARKER3D_CYLINDER2], MarkerAtomicCB, &pLoadedAtomic);
    else if (nType == MARKER3D_ARROW2)
        RpClumpForAllAtomics(C3dMarkers::m_pRpClumpArray[MARKER3D_ARROW], MarkerAtomicCB, &pLoadedAtomic);
    else
        RpClumpForAllAtomics(C3dMarkers::m_pRpClumpArray[nType], MarkerAtomicCB, &pLoadedAtomic);

    RpAtomic *pCurrentAtomic = RpAtomicClone(pLoadedAtomic);
    RwFrame *pFrame = RwFrameCreate();

    RpAtomicSetFrame(pCurrentAtomic, pFrame);
    CVisibilityPlugins::SetAtomicRenderCallback(pCurrentAtomic, NULL);

    RpGeometry *pGeom = RpAtomicGetGeometry(pCurrentAtomic);

    RpGeometrySetFlags(pGeom, RpGeometryGetFlags(pGeom) | rpGEOMETRYMODULATEMATERIALCOLOR);

    m_pRwObject = (RwObject *)pCurrentAtomic;
    m_mat.Attach(RwFrameGetMatrix(RpAtomicGetFrame(pCurrentAtomic)), false);
    m_pMaterial = RpGeometryGetMaterial(pGeom, 0);

    m_fStdSize = m_fSize = fSize;
    rwColour.red = setr;
    rwColour.green = setg;
    rwColour.blue = setb;
    rwColour.alpha = seta;
    m_nPulsePeriod = nPeriod;
    m_fPulseFraction = fPulseFrac;
    m_nRotateRate = nRotRate;
    m_nStartTime = CTimer::GetTimeInMilliseconds();
    m_nType = nType;
    m_roofHeight = 65535.0f;
    m_lastPosition = CVector(0.0f, 0.0f, 0.0f);
    m_OnScreenTestTime = CTimer::GetTimeInMilliseconds();

    return m_pRwObject != NULL;
}

void C3dMarker::DeleteMarkerObject()
{
    m_nIdentifier = 0;
    m_nStartTime = 0;
    m_bIsUsed = false;
    m_bIsActive = false;
    m_nType = 257;

    RwFrame *pFrame = RpAtomicGetFrame((RpAtomic *)m_pRwObject);
    RpAtomicDestroy((RpAtomic *)m_pRwObject);
    RwFrameDestroy(pFrame);
    m_pRwObject = NULL;
}

void C3dMarker::Render()
{
    // PC only, with no name: the alpha used last, which the next marker's is nudged away from
    static UInt8 unk_8d5e44 = 255;

    if (m_pRwObject == NULL)
        return;

    if (m_nType == MARKER3D_CYLINDER2)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
    }
    else
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
    }

    m_mat.UpdateRW();

    CMatrix matrix;
    matrix.Attach(m_mat.m_pRwMat, false);

    if (m_nType == MARKER3D_TORUS || m_nType == MARKER3D_ARROW2)
    {
        CMatrix aMat;
        aMat.SetUnity();

        if (!(m_normal.x == 0.0f && m_normal.y == 0.0f && m_normal.z == 1.0f))
        {
            CVector vec, vec2, z_vec;
            z_vec.x = 0.0f;
            z_vec.y = 0.0f;
            z_vec.z = 1.0f;
            vec = CrossProduct(z_vec, m_normal);
            vec.Normalise();
            vec2 = CrossProduct(m_normal, vec);
            vec2.Normalise();

            aMat.xx = vec.x;
            aMat.xy = vec2.x;
            aMat.xz = m_normal.x;

            aMat.yx = vec.y;
            aMat.yy = vec2.y;
            aMat.yz = m_normal.y;

            aMat.zx = vec.z;
            aMat.zy = vec2.z;
            aMat.zz = m_normal.z;
        }

        matrix *= aMat;
    }

    matrix.Scale(m_fSize);
    if (m_nType == MARKER3D_TUBE)
        matrix.Scale(1.0f, 1.0f, 20.0f);

    matrix.UpdateRW();
    RwFrameUpdateObjects(RpAtomicGetFrame((RpAtomic *)m_pRwObject));

    if (m_nType == MARKER3D_ARROW || m_nType == MARKER3D_CONE || m_nType == MARKER3D_CONE_NO_COLLISION)
    {
        rwColour.alpha = 255;
    }

    if (rwColour.alpha == unk_8d5e44)
    {
        if (rwColour.alpha > 127)
            rwColour.alpha--;
        else
            rwColour.alpha++;
    }
    unk_8d5e44 = rwColour.alpha;

    RpMaterialSetColor(m_pMaterial, &rwColour);

    SetBrightMarkerColours(m_fBrightness);

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);

    if (m_nType == MARKER3D_ARROW2)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
    }

    RpAtomicRender((RpAtomic *)m_pRwObject);

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);

    ReSetAmbientAndDirectionalColours();
}

bool C3dMarker::IsZCoordinateUpToDate()
{
    if (m_LastMapReadX == (Int16)m_mat.tx && m_LastMapReadY == (Int16)m_mat.ty)
        return true;
    return false;
}

RpAtomic *RemoveRefsCB(RpAtomic *pAtomic, void *data)
{
    CVisibilityPlugins::GetModelInfo(pAtomic)->RemoveRef();
    return pAtomic;
}

void RemoveRefsForAtomic(RpClump *pClump)
{
    RpClumpForAllAtomics(pClump, RemoveRefsCB, NULL);
}

void C3dMarkers::Shutdown()
{
    for (int32 i = 0; i < 32; i++)
    {
        if (m_aMarkerArray[i].m_pRwObject)
            m_aMarkerArray[i].DeleteMarkerObject();
    }

    for (int32 i = 0; i < MARKER3D_NUM; i++)
    {
        if (m_pRpClumpArray[i])
        {
            RemoveRefsForAtomic(m_pRpClumpArray[i]);

            RpClumpDestroy(m_pRpClumpArray[i]);

            for (int32 j = 0; j < MARKER3D_NUM; j++)
            {
                if (i != j && m_pRpClumpArray[j] == m_pRpClumpArray[i])
                    m_pRpClumpArray[j] = NULL;
            }

            m_pRpClumpArray[i] = NULL;
        }
    }
}

void C3dMarkers::Update()
{
    m_angleDiamond += 5.0f * CTimer::GetTimeStep();

    for (int32 i = 0; i < 32; i++)
    {
        C3dMarker *pMarker = &m_aMarkerArray[i];
        if (pMarker->m_bIsUsed)
        {
            pMarker->m_mat.UpdateRW();
            RwFrameUpdateObjects((RwFrame *)rwObjectGetParent(pMarker->m_pRwObject));
            pMarker->m_bIsActive = true;
        }
    }
}

RpClump *C3dMarkers::LoadMarker(const char *name)
{
    int32 index;

    CBaseModelInfo *pModelInfo = CModelInfo::GetModelInfo(name, &index);
    CStreaming::RequestModel(index, STRFLAG_DONTDELETE);
    CStreaming::LoadAllRequestedModels(false);

    RpAtomic *pAtomic = (RpAtomic *)pModelInfo->CreateInstance();
    pModelInfo->AddRef();

    RpClump *pClump = RpClumpCreate();

    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);

    RwFrameSetIdentity(pFrame);

    RpClumpAddAtomic(pClump, pAtomic);
    RpClumpSetFrame(pClump, pFrame);

    return pClump;
}

void C3dMarkers::ForceRender(bool8 value)
{
    IgnoreRenderLimit = value;
}

void CCheckpoints::Init()
{
    for (int32 i = 0; i < 32; i++)
    {
        m_aCheckPtArray[i].m_nType = 257;
        m_aCheckPtArray[i].m_bIsUsed = false;
        m_aCheckPtArray[i].m_nIdentifier = 0;
        m_aCheckPtArray[i].rwColour.red = 255;
        m_aCheckPtArray[i].rwColour.green = 255;
        m_aCheckPtArray[i].rwColour.blue = 255;
        m_aCheckPtArray[i].rwColour.alpha = 255;
        m_aCheckPtArray[i].m_nPulsePeriod = 1024;
        m_aCheckPtArray[i].m_nRotateRate = 5;
        m_aCheckPtArray[i].m_pos.x = 0.0f;
        m_aCheckPtArray[i].m_pos.y = 0.0f;
        m_aCheckPtArray[i].m_pos.z = 0.0f;
        m_aCheckPtArray[i].m_pointDir.x = 0.0f;
        m_aCheckPtArray[i].m_pointDir.y = 0.0f;
        m_aCheckPtArray[i].m_pointDir.z = 0.0f;
        m_aCheckPtArray[i].m_fPulseFraction = 0.25f;
        m_aCheckPtArray[i].m_fSize = 1.0f;
        m_aCheckPtArray[i].m_fCameraRange = 0.0f;
        m_aCheckPtArray[i].m_multiSize = 0.0f;
        m_aCheckPtArray[i].m_rotFlag = true;
    }

    NumActiveCPts = 0;
}

void CCheckpoints::Shutdown()
{
}

void CCheckpoints::UpdatePos(uint32 nIdentifier, CVector &newPos)
{
    for (int32 i = 0; i < 32; i++)
    {
        if (m_aCheckPtArray[i].m_nIdentifier == nIdentifier)
        {
            m_aCheckPtArray[i].m_pos.x = newPos.x;
            m_aCheckPtArray[i].m_pos.y = newPos.y;
            if (m_aCheckPtArray[i].m_nType == 7)
                m_aCheckPtArray[i].m_pos.z = newPos.z + m_aCheckPtArray[i].m_multiSize;
            else if (m_aCheckPtArray[i].m_nType != 8)
                m_aCheckPtArray[i].m_pos.z = newPos.z;
            return;
        }
    }
}

void CCheckpoints::SetHeading(uint32 nIdentifier, float fHeading)
{
    for (int32 i = 0; i < 32; i++)
    {
        if (m_aCheckPtArray[i].m_nIdentifier == nIdentifier)
        {
            CVector *pVec = &m_aCheckPtArray[i].m_pointDir;

            pVec->x = cos(fHeading * PI / 180.0f);
            pVec->y = sin(fHeading * PI / 180.0f);
            pVec->Normalise();

            return;
        }
    }
}

#ifdef NONMATCHING
// One difference: the original adds m_multiSize to m_pointDir.z as fld m_multiSize, fadd z, and this as fld z,
// fadd m_multiSize (x matches, with m_multiSize first, and y, with y first). Tried z = m_multiSize + z, z = z + m,
// a reference to m_pointDir, and m_pointDir += CVector(m, m, m)
void CCheckpoints::Update()
{
    CVector playerPos = FindPlayerCoors(-1);

    for (int32 i = 0; i < 32; i++)
    {
        if (m_aCheckPtArray[i].m_nType == 5)
        {
            if (m_aCheckPtArray[i].m_multiSize > 0.5f && m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_rotFlag = false;
            if (m_aCheckPtArray[i].m_multiSize < -0.5f && !m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_rotFlag = true;
            if (m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_multiSize = 0.1f;
            else
                m_aCheckPtArray[i].m_multiSize = -0.1f;

            m_aCheckPtArray[i].m_pointDir.x += m_aCheckPtArray[i].m_multiSize;
            m_aCheckPtArray[i].m_pointDir.y += m_aCheckPtArray[i].m_multiSize;
            m_aCheckPtArray[i].m_pointDir.z += m_aCheckPtArray[i].m_multiSize;
            m_aCheckPtArray[i].m_pointDir.Normalise();
        }

        if (m_aCheckPtArray[i].m_nType == 6)
        {
            if (m_aCheckPtArray[i].m_multiSize > 0.75f && m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_rotFlag = false;
            if (m_aCheckPtArray[i].m_multiSize < 0.0f && !m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_rotFlag = true;
            if (m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_multiSize += 0.01f;
            else
                m_aCheckPtArray[i].m_multiSize -= 0.01f;

            if (m_aCheckPtArray[i].m_multiSize < 0.0f)
                m_aCheckPtArray[i].m_nType = 257;
        }
        if (m_aCheckPtArray[i].m_nType == 7)
        {
            float x = playerPos.x - m_aCheckPtArray[i].m_pos.x;
            float y = playerPos.y - m_aCheckPtArray[i].m_pos.y;
            if (x < 0.0f)
                x *= -1.0f;
            if (y < 0.0f)
                y *= -1.0f;
            if (x * x + y * y <= m_aCheckPtArray[i].m_fSize * m_aCheckPtArray[i].m_fSize)
            {
                m_aCheckPtArray[i].m_nType = 8;
                m_aCheckPtArray[i].m_multiSize = -0.1f;
            }
            else
            {
                if (m_aCheckPtArray[i].m_multiSize > 0.2f && m_aCheckPtArray[i].m_rotFlag)
                    m_aCheckPtArray[i].m_rotFlag = false;
                if (m_aCheckPtArray[i].m_multiSize < -0.2f && !m_aCheckPtArray[i].m_rotFlag)
                    m_aCheckPtArray[i].m_rotFlag = true;
                if (m_aCheckPtArray[i].m_rotFlag)
                m_aCheckPtArray[i].m_multiSize += 0.02f;
            else
                m_aCheckPtArray[i].m_multiSize -= 0.02f;

                m_aCheckPtArray[i].m_pos.z += m_aCheckPtArray[i].m_multiSize;
            }
        }
        if (m_aCheckPtArray[i].m_nType == 8)
        {
            float x = playerPos.x - m_aCheckPtArray[i].m_pos.x;
            float y = playerPos.y - m_aCheckPtArray[i].m_pos.y;
            if (x < 0.0f)
                x *= -1.0f;
            if (y < 0.0f)
                y *= -1.0f;
            if (x * x + y * y > m_aCheckPtArray[i].m_fSize * m_aCheckPtArray[i].m_fSize)
            {
                m_aCheckPtArray[i].m_nType = 7;
                m_aCheckPtArray[i].m_rotFlag = true;
                m_aCheckPtArray[i].m_multiSize = 0.02f;
            }

            if (m_aCheckPtArray[i].m_pos.z > playerPos.z - 0.75f)
                m_aCheckPtArray[i].m_pos.z += m_aCheckPtArray[i].m_multiSize;
            else
                printf("Done");
        }
    }
}
#endif

#ifdef NONMATCHING
// One difference, in dist's x term: the original multiplies (x - the second FindPlayerCoors) by (x - the first), as
// if the right factor's call had been made first, where this loads the first call's term first. The rest matches
CCheckpoint *CCheckpoints::PlaceMarker(uint32 nIdentifier, uint16 nType, CVector &vecPosition, CVector &pointDir,
                                       float fSize, uint8 r, uint8 g, uint8 b, uint8 a, uint16 nPeriod,
                                       float fPulseFrac, int16 nRotRate)
{
    const CVector vecTempPlayerPos = FindPlayerCentreOfWorld(0);
    CCheckpoint *pCP = NULL;
    float dist;
    int32 i;

    float fCamRange = CMaths::Sqrt((vecPosition.x - vecTempPlayerPos.x) * (vecPosition.x - vecTempPlayerPos.x) +
                                   (vecPosition.y - vecTempPlayerPos.y) * (vecPosition.y - vecTempPlayerPos.y));

    for (i = 0; i < 32; i++)
    {
        if (m_aCheckPtArray[i].m_bIsUsed && m_aCheckPtArray[i].m_nIdentifier == nIdentifier)
        {
            pCP = &m_aCheckPtArray[i];

            if (nType == CHECKPOINT_TORUS || nType == CHECKPOINT_TORUSROT || nType == CHECKPOINT_TORUS_UPDOWN)
            {
                dist = CMaths::Sqrt((vecPosition.x - FindPlayerCoors(-1).x) * (vecPosition.x - FindPlayerCoors(-1).x) +
                                    (vecPosition.y - FindPlayerCoors(-1).y) * (vecPosition.y - FindPlayerCoors(-1).y));

                if (dist < 2.0f)
                {
                    if (nType == CHECKPOINT_TORUS_UPDOWN)
                        nType = CHECKPOINT_TORUS_DOWN;
                    else
                        nType = CHECKPOINT_TORUSTHROUGH;
                }
            }
            break;
        }
    }

    if (pCP == NULL)
    {
        for (i = 0; i < 32; i++)
        {
            if (m_aCheckPtArray[i].m_nType == 257)
            {
                pCP = &m_aCheckPtArray[i];
                break;
            }
        }

        if (pCP == NULL)
        {
            for (i = 0; i < 32; i++)
            {
                if (fCamRange < m_aCheckPtArray[i].m_fCameraRange)
                {
                    if (pCP == NULL || m_aCheckPtArray[i].m_fCameraRange > pCP->m_fCameraRange)
                        pCP = &m_aCheckPtArray[i];
                }
            }

            if (pCP == NULL)
                return pCP;

            pCP->m_nType = 257;
        }
    }

    pCP->m_fCameraRange = fCamRange;
    pCP->m_fSize = fSize;
    pCP->rwColour.red = r;
    pCP->rwColour.green = g;
    pCP->rwColour.blue = b;
    pCP->rwColour.alpha = a;
    pCP->m_nRotateRate = nRotRate;
    pCP->m_pos = vecPosition;
    pCP->m_pointDir = pointDir;
    pCP->m_bIsUsed = true;
    pCP->m_nIdentifier = nIdentifier;
    pCP->m_nType = nType;
    pCP->m_nPulsePeriod = nPeriod;
    pCP->m_fPulseFraction = fPulseFrac;
    pCP->m_pointDir -= pCP->m_pos;
    pCP->m_pointDir.Normalise();

    return pCP;
}
#endif

void CCheckpoints::DeleteCP(uint32 nIdentifier, uint16 nType)
{
    for (int32 i = 0; i < 32; i++)
    {
        CCheckpoint *pCP = &m_aCheckPtArray[i];
        if (pCP->m_bIsUsed)
        {
            if (pCP->m_nIdentifier == nIdentifier && pCP->m_nType == nType)
            {
                pCP->m_bIsUsed = false;
                pCP->m_nType = 257;
                pCP->m_nIdentifier = 0;
            }
        }
    }
}

RwRaster *CMirrors::pBuffer;
RwRaster *CMirrors::pZBuffer;
Int32 CMirrors::TypeOfMirror;
UInt32 CMirrors::MirrorFlags;
bool CMirrors::bRenderingReflection;
bool CMirrors::d3dRestored;

// PC's also destroys the buffers, by calling ShutDown: its out-of-line copy (723050) comes after ShutDown's, and
// CSpecialFX::Init has the same code inlined where Android calls it
void CMirrors::Init()
{
    ShutDown();
}

void CMirrors::ShutDown()
{
    if (pBuffer)
    {
        RwRasterDestroy(pBuffer);
        pBuffer = NULL;
    }
    if (pZBuffer)
    {
        RwRasterDestroy(pZBuffer);
        pZBuffer = NULL;
    }

    TypeOfMirror = MIRTYPE_NONE;
    MirrorFlags = 0;  // Android's MIRROR_FLAGS_NONE
}

void CMirrors::CreateBuffer()
{
    if (pBuffer == NULL)
    {
        Int32 depth = RwRasterGetDepth(RwCameraGetRaster(Scene.camera));

        bool bBuffersAllocated = false;

        if (g_fx.GetFxQuality() >= FX_QUALITY_MEDIUM)
        {
            pBuffer = RwRasterCreate(1024, 512, depth, rwRASTERTYPECAMERATEXTURE);
            if (pBuffer)
            {
                pZBuffer = RwRasterCreate(1024, 512, depth, rwRASTERTYPEZBUFFER);
                if (pZBuffer)
                {
                    bBuffersAllocated = true;
                }
                else
                {
                    RwRasterDestroy(pBuffer);
                    pBuffer = NULL;
                }
            }
        }

        if (!bBuffersAllocated)
        {
            pBuffer = RwRasterCreate(512, 256, depth, rwRASTERTYPECAMERATEXTURE);
            pZBuffer = RwRasterCreate(512, 256, depth, rwRASTERTYPEZBUFFER);
        }
    }
}

void CMirrors::BuildCamMatrix(CMatrix *pCamMatrix, CVector Source, CVector Dest)
{
    pCamMatrix->SetTranslateOnly(Source);
    pCamMatrix->GetForward() = Dest - Source;
    pCamMatrix->GetForward().Normalise();
    pCamMatrix->GetUp() = CVector(0.0f, 0.0f, 1.0f);

    pCamMatrix->GetRight() = CrossProduct(pCamMatrix->GetUp(), pCamMatrix->GetForward());
    pCamMatrix->GetRight().Normalise();
    pCamMatrix->GetUp() = CrossProduct(pCamMatrix->GetForward(), pCamMatrix->GetRight());
}

void C3dMarkers::User3dMarkersDraw()
{
    float fSize = 0.8f;  // Android's DWARF: 0.8f, unused

    bool bRenderStatesWereChanged = false;

    for (Int32 i = 0; i < 5; i++)
    {
        if (ms_user3dMarkers[i].bActive)
        {
            if (!bRenderStatesWereChanged)
            {
                RwRenderStateGet(rwRENDERSTATECULLMODE, &CPostEffects::ms_imf.cullMode);
                RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &CPostEffects::ms_imf.bZTest);
                RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &CPostEffects::ms_imf.bZWrite);

                RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);

                bRenderStatesWereChanged = true;
            }

            RpClump *pClump = m_pRpClumpArray[MARKER3D_CONE];

            RwV3d pos = ms_user3dMarkers[i].pos;
            RwFrame *pFrame = RpClumpGetFrame(pClump);

            pos.z += CMaths::Sin(m_angleDiamond * PI / 180.0f) * 0.25f;

            RwFrameSetIdentity(pFrame);
            RwFrameTranslate(pFrame, &pos, rwCOMBINEREPLACE);

            m_user3dMarkerColor.red = ms_user3dMarkers[i].r;
            m_user3dMarkerColor.green = ms_user3dMarkers[i].g;
            m_user3dMarkerColor.blue = ms_user3dMarkers[i].b;
            m_user3dMarkerColor.alpha = 255;

            RpClumpForAllAtomics(pClump, User3dMarkerAtomicCB, NULL);

            RpClumpRender(pClump);
        }
    }

    if (bRenderStatesWereChanged)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)CPostEffects::ms_imf.cullMode);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)CPostEffects::ms_imf.bZTest);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)CPostEffects::ms_imf.bZWrite);
    }
}

void CSpecialFX::Shutdown()
{
    C3dMarkers::Shutdown();

    if (gpFinishFlagTex)
    {
        RwTextureDestroy(gpFinishFlagTex);
        gpFinishFlagTex = NULL;
    }

    CMirrors::ShutDown();
}

void CSpecialFX::AddWeaponStreak(int32 nWeaponType)
{
    static CMatrix MatLTM;

    if (FindPlayerPed(-1) && FindPlayerPed(-1)->m_pWeaponClump)
    {
        RpClump *pWeaponClump = FindPlayerPed(-1)->m_pWeaponClump;

        if (nWeaponType == WEAPONTYPE_BASEBALLBAT)
        {
            // FAKEMATCH (#FM1): Android's MatLTM = CMatrix(...), whose temporary passes the constructor's eax to
            // operator= where the original passes the slot; a named local in a block gives the slot, as in #551
            {
                CMatrix matrix(RwFrameGetLTM(RpClumpGetFrame(pWeaponClump)), false);
                MatLTM = matrix;
            }

            CVector TempVec1 = MatLTM * CVector(0.02f, 0.05f, 0.07f);
            CVector TempVec2 = MatLTM * CVector(0.246f, 0.0325f, 0.796f);
            CMotionBlurStreaks::RegisterStreak((uint32)pWeaponClump, 100, 100, 100, 255, TempVec1, TempVec2);
        }
        else if (nWeaponType == WEAPONTYPE_GOLFCLUB)
        {
            // FAKEMATCH (#FM1): Android's MatLTM = CMatrix(...), whose temporary passes the constructor's eax to
            // operator= where the original passes the slot; a named local in a block gives the slot, as in #551
            {
                CMatrix matrix(RwFrameGetLTM(RpClumpGetFrame(pWeaponClump)), false);
                MatLTM = matrix;
            }

            CVector TempVec1 = MatLTM * CVector(0.02f, 0.05f, 0.07f);
            CVector TempVec2 = MatLTM * CVector(-0.054f, 0.0325f, 0.796f);
            CMotionBlurStreaks::RegisterStreak((uint32)pWeaponClump, 100, 100, 100, 255, TempVec1, TempVec2);
        }
        else if (nWeaponType == WEAPONTYPE_KATANA)
        {
            // FAKEMATCH (#FM1): Android's MatLTM = CMatrix(...), whose temporary passes the constructor's eax to
            // operator= where the original passes the slot; a named local in a block gives the slot, as in #551
            {
                CMatrix matrix(RwFrameGetLTM(RpClumpGetFrame(pWeaponClump)), false);
                MatLTM = matrix;
            }

            CVector TempVec1 = MatLTM * CVector(0.02f, 0.05f, 0.07f);
            CVector TempVec2 = MatLTM * CVector(0.096f, -0.0175f, 1.096f);
            CMotionBlurStreaks::RegisterStreak((uint32)pWeaponClump, 100, 100, 100, 255, TempVec1, TempVec2);
        }
    }
}

void CBulletTraces::Update()
{
    for (Int32 i = 0; i < 16; i++)
    {
        if (aTraces[i].bIsUsed)
            aTraces[i].Update();
    }
}

void CMotionBlurStreaks::Update()
{
    Int32 i;

    for (i = 0; i < 4; i++)
    {
        if (aStreaks[i].ID)
            aStreaks[i].Update();
    }
}

void CMotionBlurStreaks::Render()
{
    Int32 i;
    bool bModeSetAllready = false;

    for (i = 0; i < 4; i++)
    {
        if (aStreaks[i].ID)
        {
            if (!bModeSetAllready)
            {
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
                RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
                RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)TRUE);
                RwRenderStateSet(rwRENDERSTATEFOGCOLOR,
                                 (void *)RWRGBALONG(CTimeCycle::m_CurrentColours.m_nSkyBottomRed,
                                                    CTimeCycle::m_CurrentColours.m_nSkyBottomGreen,
                                                    CTimeCycle::m_CurrentColours.m_nSkyBottomBlue, 255));
                RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);

                bModeSetAllready = true;
            }

            aStreaks[i].Render();
        }
    }

    if (bModeSetAllready)
    {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    }
}

void CBrightLights::RegisterOne(CVector Coors, CVector Up, CVector Side, CVector Front, UInt8 Type, UInt8 Red,
                                UInt8 Green, UInt8 Blue)
{
    if (Type == CBrightLight::NONE)
        return;

    if (NumBrightLights >= MAX_NUM_BRIGHTLIGHTS)
        return;

    aBrightLights[NumBrightLights].DistToCam = (Coors - TheCamera.GetPosition()).Magnitude();

    aBrightLights[NumBrightLights].DistToCam /= TheCamera.LODDistMultiplier;

    if (aBrightLights[NumBrightLights].DistToCam <= 60.0f)
    {
        aBrightLights[NumBrightLights].Coors = Coors;
        aBrightLights[NumBrightLights].Up = Up;
        aBrightLights[NumBrightLights].Side = Side;
        aBrightLights[NumBrightLights].Front = Front;
        aBrightLights[NumBrightLights].Type = Type;
        aBrightLights[NumBrightLights].Red = Red;
        aBrightLights[NumBrightLights].Green = Green;
        aBrightLights[NumBrightLights].Blue = Blue;
        NumBrightLights++;
    }
}


void CShinyTexts::RegisterOne(CVector Coors1, CVector Coors2, CVector Coors3, CVector Coors4, float Tex1U, float Tex1V,
                              float Tex2U, float Tex2V, float Tex3U, float Tex3V, float Tex4U, float Tex4V, UInt8 Type,
                              UInt8 Red, UInt8 Green, UInt8 Blue, float Range)
{
    float Multiplier;

    if (NumShinyTexts >= MAX_NUM_SHINYTEXTS)
        return;

    aShinyTexts[NumShinyTexts].DistToCam = (Coors1 - TheCamera.GetPosition()).Magnitude();

    if (aShinyTexts[NumShinyTexts].DistToCam <= Range)
    {
        aShinyTexts[NumShinyTexts].Coors1 = Coors1;
        aShinyTexts[NumShinyTexts].Coors2 = Coors2;
        aShinyTexts[NumShinyTexts].Coors3 = Coors3;
        aShinyTexts[NumShinyTexts].Coors4 = Coors4;
        aShinyTexts[NumShinyTexts].Tex1U = Tex1U;
        aShinyTexts[NumShinyTexts].Tex1V = Tex1V;
        aShinyTexts[NumShinyTexts].Tex2U = Tex2U;
        aShinyTexts[NumShinyTexts].Tex2V = Tex2V;
        aShinyTexts[NumShinyTexts].Tex3U = Tex3U;
        aShinyTexts[NumShinyTexts].Tex3V = Tex3V;
        aShinyTexts[NumShinyTexts].Tex4U = Tex4U;
        aShinyTexts[NumShinyTexts].Tex4V = Tex4V;
        aShinyTexts[NumShinyTexts].Type = Type;
        aShinyTexts[NumShinyTexts].Red = Red;
        aShinyTexts[NumShinyTexts].Green = Green;
        aShinyTexts[NumShinyTexts].Blue = Blue;
        if (aShinyTexts[NumShinyTexts].DistToCam > Range * 0.5f)
        {
            Multiplier = 1.0f - (aShinyTexts[NumShinyTexts].DistToCam - Range * 0.5f) / (Range * 0.5f);
            aShinyTexts[NumShinyTexts].Red = Multiplier * aShinyTexts[NumShinyTexts].Red;
            aShinyTexts[NumShinyTexts].Green = Multiplier * aShinyTexts[NumShinyTexts].Green;
            aShinyTexts[NumShinyTexts].Blue = Multiplier * aShinyTexts[NumShinyTexts].Blue;
        }

        NumShinyTexts++;
    }
}

void C3dMarker::UpdateZCoordinate(CVector vecTempPlayerPos, float fSize)
{
    if (IsZCoordinateUpToDate())
        return;

    if ((vecTempPlayerPos.x - m_mat.tx) * (vecTempPlayerPos.x - m_mat.tx) +
                (vecTempPlayerPos.y - m_mat.ty) * (vecTempPlayerPos.y - m_mat.ty) <
            10000.0f &&
        CColStore::HasCollisionLoaded(m_mat.GetTranslate(), 0))
    {
        bool bFoundGround;
        float GroundZ = CWorld::FindGroundZFor3DCoord(m_mat.tx, m_mat.ty, m_mat.tz + 1.0f, &bFoundGround, NULL);

        if (bFoundGround)
            m_mat.tz = GroundZ - fSize * 0.05f;

        m_LastMapReadX = m_mat.tx;
        m_LastMapReadY = m_mat.ty;
    }
}

void C3dMarker::SetZCoordinateIfNotUpToDate(float NewZ)
{
    if (!IsZCoordinateUpToDate())
    {
        m_mat.tz = NewZ;
    }
}

C3dMarker *C3dMarkers::PlaceMarkerSet(uint32 nIdentifier, uint16 nType, CVector &vecPosition, float fSize, uint8 r,
                                      uint8 g, uint8 b, uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate)
{
    a = a / 3.0f;

    C3dMarker *pMarker = PlaceMarker(nIdentifier, nType, vecPosition, fSize, r, g, b, a, nPeriod, fPulseFrac, 1, 0.0f,
                                     0.0f, 0.0f, false);

    return pMarker;
}

void CCheckpoints::Render()
{
    for (int32 i = 0; i < 32; i++)
    {
        if (m_aCheckPtArray[i].m_bIsUsed)
        {
            m_aCheckPtArray[i].Render();
        }
    }

    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
}

void CSpecialFX::Update()
{
    CMotionBlurStreaks::Update();
    CBulletTraces::Update();
    CCheckpoints::Update();
    C3dMarkers::Update();
}

void CSpecialFX::Render()
{
    CMotionBlurStreaks::Render();
    CBulletTraces::Render();
    CBrightLights::Render();
    CShinyTexts::Render();
    C3dMarkers::Render();
    CCheckpoints::Render();
}

void C3dMarkers::Render()
{
    NumActiveMarkers = 0;

    ActivateDirectional();

    static RwRGBAReal AmbientL;
    static RwRGBAReal DirectL;

    SetAmbientColours(&AmbientL);
    SetDirectionalColours(&DirectL);

    User3dMarkersDraw();

    for (int32 i = 0; i < 32; i++)
    {
        C3dMarker *pMarker = &m_aMarkerArray[i];

        if (pMarker->m_bIsActive)
        {
            if ((pMarker->m_fCameraRange < 150.0f || IgnoreRenderLimit || pMarker->m_nType == MARKER3D_TORUS) &&
                TheCamera.IsSphereVisible2d(pMarker->m_mat.GetTranslate(), 2.0f))
            {
                pMarker->Render();
            }

            pMarker->m_bIsUsed = false;
            pMarker->m_bIsActive = false;
            NumActiveMarkers++;
        }
        else if (pMarker->m_pRwObject)
        {
            pMarker->DeleteMarkerObject();
        }
    }

    DirectionArrowsDraw();
}

void C3dMarkers::PlaceMarkerCone(uint32 nIdentifier, CVector &vecPosition, float fSize, uint8 r, uint8 g, uint8 b,
                                 uint8 a, uint16 nPeriod, float fPulseFrac, int16 nRotRate, bool8 useCollision)
{
    float minMarkerDistance = 1.6f;

    float distMarker = (vecPosition - TheCamera.GetPosition()).Magnitude();
    if (distMarker < minMarkerDistance)
        return;

    a = m_colDiamond.alpha;

    if (useCollision)
    {
        PlaceMarker(nIdentifier, MARKER3D_CONE, vecPosition, fSize, r, g, b, a, nPeriod, fPulseFrac, 0, 0.0f, 0.0f,
                    0.0f, false);
    }
    else
    {
        PlaceMarker(nIdentifier, MARKER3D_CONE_NO_COLLISION, vecPosition, fSize, r, g, b, a, nPeriod, fPulseFrac, 0,
                    0.0f, 0.0f, 0.0f, false);
    }
}

void CMirrors::BeforeMainRender()
{
    if (TypeOfMirror)
    {
        RwRaster *OldRaster = RwCameraGetRaster(Scene.camera);
        RwRaster *OldZRaster = RwCameraGetZRaster(Scene.camera);
        RwCameraSetRaster(Scene.camera, pBuffer);
        RwCameraSetZRaster(Scene.camera, pZBuffer);

        TheCamera.SetCameraUpForMirror();

        RwRGBA ClearColor = {0, 0, 0, 255};

        if (sub_70f9b0())
            RwCameraClear(Scene.camera, &ClearColor, rwCAMERACLEARIMAGE | rwCAMERACLEARZ | rwCAMERACLEARSTENCIL);
        else
            RwCameraClear(Scene.camera, &ClearColor, rwCAMERACLEARIMAGE | rwCAMERACLEARZ);

        if (!RsCameraBeginUpdate(Scene.camera))
            return;
        {
            bRenderingReflection = true;
            DefinedState();

            RenderScene();

            CVisibilityPlugins::RenderWeaponPedsForPC();
            CVisibilityPlugins::ResetWeaponPedsForPC();

            bRenderingReflection = false;

            RwCameraEndUpdate(Scene.camera);

            RwCameraSetRaster(Scene.camera, OldRaster);
            RwCameraSetZRaster(Scene.camera, OldZRaster);

            TheCamera.RestoreCameraAfterMirror();
        }
    }
}

void C3dMarkers::Init()
{
    for (int32 i = 0; i < 32; i++)
    {
        m_aMarkerArray[i].m_pRwObject = NULL;
        m_aMarkerArray[i].m_nType = 257;
        m_aMarkerArray[i].m_bIsUsed = false;
        m_aMarkerArray[i].m_bIsActive = false;
        m_aMarkerArray[i].m_nIdentifier = 0;
        m_aMarkerArray[i].rwColour.red = 255;
        m_aMarkerArray[i].rwColour.green = 255;
        m_aMarkerArray[i].rwColour.blue = 255;
        m_aMarkerArray[i].rwColour.alpha = 255;
        m_aMarkerArray[i].m_nPulsePeriod = 1024;
        m_aMarkerArray[i].m_nRotateRate = 5;
        m_aMarkerArray[i].m_nStartTime = 0;
        m_aMarkerArray[i].m_fPulseFraction = 0.25f;
        m_aMarkerArray[i].m_fStdSize = 1.0f;
        m_aMarkerArray[i].m_fSize = 1.0f;
        m_aMarkerArray[i].m_fBrightness = 1.0f;
        m_aMarkerArray[i].m_fCameraRange = 0.0f;
        m_aMarkerArray[i].m_normal.x = 0.0f;
        m_aMarkerArray[i].m_normal.y = 0.0f;
        m_aMarkerArray[i].m_normal.z = 1.0f;
        m_aMarkerArray[i].m_LastMapReadX = 30000;
        m_aMarkerArray[i].m_roofHeight = 65535.0f;
        m_aMarkerArray[i].m_lastPosition = CVector(0.0f, 0.0f, 0.0f);
    }

    for (int32 i = 0; i < MARKER3D_NUM; i++)
        m_pRpClumpArray[i] = NULL;

    NumActiveMarkers = 0;

    m_angleDiamond = 0.0f;

    int32 txdSlot = CTxdStore::FindTxdSlot("particle");

    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(txdSlot);

    CFileMgr::ChangeDir("\\");

    m_pRpClumpArray[MARKER3D_CYLINDER2] = LoadMarker("cylinder");

    m_pRpClumpArray[MARKER3D_TORUS] = LoadMarker("hoop");

    m_pRpClumpArray[MARKER3D_CONE] = m_pRpClumpArray[MARKER3D_CONE_NO_COLLISION] = m_pRpClumpArray[MARKER3D_ARROW] =
        LoadMarker("diamond_3");

    CTxdStore::PopCurrentTxd();
}

void CSpecialFX::Init()
{
    CBulletTraces::Init();

    C3dMarkers::User3dMarkerDeleteAll();
    C3dMarkers::DirectionArrowsInit();

    StreakIndexList[0] = 0;
    StreakIndexList[1] = 1;
    StreakIndexList[2] = 2;
    StreakIndexList[3] = 1;
    StreakIndexList[4] = 3;
    StreakIndexList[5] = 2;
    StreakIndexList[6] = 0;
    StreakIndexList[7] = 2;
    StreakIndexList[8] = 1;
    StreakIndexList[9] = 1;
    StreakIndexList[10] = 2;
    StreakIndexList[11] = 3;

    RwIm3DVertexSetU(&StreakVertices[0], 0.0f);
    RwIm3DVertexSetV(&StreakVertices[0], 0.0f);
    RwIm3DVertexSetU(&StreakVertices[1], 1.0f);
    RwIm3DVertexSetV(&StreakVertices[1], 0.0f);
    RwIm3DVertexSetU(&StreakVertices[2], 0.0f);
    RwIm3DVertexSetV(&StreakVertices[2], 0.0f);
    RwIm3DVertexSetU(&StreakVertices[3], 1.0f);
    RwIm3DVertexSetV(&StreakVertices[3], 0.0f);

    CMotionBlurStreaks::Init();
    CBrightLights::Init();
    CShinyTexts::Init();

    C3dMarkers::Init();
    CCheckpoints::Init();

    bVideoCam = false;
    bLiftCam = false;
    SnapShotFrames = 0;
    bSnapShotActive = false;

    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("particle"));

    if (gpFinishFlagTex == NULL)
    {
        gpFinishFlagTex = RwTextureRead("finishFlag", NULL);
    }
    CTxdStore::PopCurrentTxd();

    CMirrors::Init();
}
