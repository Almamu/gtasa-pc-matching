#include "Sprite.h"
#include "Draw.h"
#include "sprite2d.h"
#include "../Core/Camera.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../RwStuff/handy.h"
#include "../RwStuff/setup.h"
#include "../skeleton/skeleton.h"

float CSprite::m_f2DNearScreenZ;
float CSprite::m_f2DFarScreenZ;
float CSprite::m_fRecipNearClipPlane;
bool32 CSprite::m_bFlushSpriteBufferSwitchZTest;

static int32 nSpriteBufferIndex;
static RwIm2DVertex verts[4];

void CSprite::Initialise()
{
}

void CSprite::Draw3DSprite(float x, float y, float z, float sizeX, float sizeY, float r, float g, float b, float a)
{
}

bool CSprite::CalcScreenCoors(const RwV3d &In, RwV3d *pResult, float *pScaleX, float *pScaleY, bool ClipFarPlane,
                              bool ClipNearPlane)
{
    RwReal nearClip, farClip;

    nearClip = CDraw::GetNearClipZ();
    farClip = CDraw::GetFarClipZ();

    *pResult = TheCamera.GetViewMatrix() * *(CVector *)&In;

    if ((!(pResult->z > nearClip + 1.0f) && ClipNearPlane) || (!(pResult->z < farClip) && ClipFarPlane))
        return false;

    RwReal recipZ = 1.0f / pResult->z;

    pResult->x = pResult->x * (recipZ * RsGlobal.screenWidth);
    pResult->y = pResult->y * (recipZ * RsGlobal.screenHeight);

    // PC writes both scales unconditionally, and has no aspect correction
    *pScaleX = recipZ * RsGlobal.screenWidth;
    *pScaleY = recipZ * RsGlobal.screenHeight;

    *pScaleX = *pScaleX / CDraw::GetFOV() * 70.0f;
    *pScaleY = *pScaleY / CDraw::GetFOV() * 70.0f;

    return true;
}

void CSprite::FlushSpriteBuffer()
{
    if (nSpriteBufferIndex > 0)
    {
        if (m_bFlushSpriteBufferSwitchZTest)
        {
            RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
            RwIm2DRenderIndexedPrimitive_BUGFIX(rwPRIMTYPETRILIST, TempVertexBuffer.m_2d, nSpriteBufferIndex * 4,
                                                TempBufferRenderIndexList, nSpriteBufferIndex * 6);
            RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
        }
        else
        {
            RwIm2DRenderIndexedPrimitive_BUGFIX(rwPRIMTYPETRILIST, TempVertexBuffer.m_2d, nSpriteBufferIndex * 4,
                                                TempBufferRenderIndexList, nSpriteBufferIndex * 6);
        }

        nSpriteBufferIndex = 0;
    }
}

void CSprite::InitSpriteBuffer()
{
    m_f2DNearScreenZ = RwIm2DGetNearScreenZ();
    m_f2DFarScreenZ = RwIm2DGetFarScreenZ();
}

void CSprite::InitSpriteBuffer2D()
{
    m_fRecipNearClipPlane = 1.0f / RwCameraGetNearClipPlane(Scene.camera);
    InitSpriteBuffer();
}
