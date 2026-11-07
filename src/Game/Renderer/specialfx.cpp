#include "specialfx.h"
#include "PostEffects.h"
#include "Sprite.h"
#include "../Core/Timer.h"
#include "../FrontEnd/hud_colour.h"
#include "../RwStuff/VisibilityPlugins.h"

CBulletTrace CBulletTraces::aTraces[16];
CRegisteredMotionBlurStreak CMotionBlurStreaks::aStreaks[4];
Int32 CBrightLights::NumBrightLights;
Int32 CShinyTexts::NumShinyTexts;

static RwIm3DVertex StreakVertices[4];

// defined in Pad.cpp
void LittleTest();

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
