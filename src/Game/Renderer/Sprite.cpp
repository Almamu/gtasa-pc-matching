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

void CSprite::RenderOneXLUSprite(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY, UInt8 R,
                                 UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ, UInt8 Alpha, bool8 FlipU,
                                 bool8 FlipV)
{
    RwReal x[4], y[4], u[4], v[4];

    x[0] = ScreenX - SizeX;
    x[1] = ScreenX - SizeX;
    x[2] = ScreenX + SizeX;
    x[3] = ScreenX + SizeX;

    y[0] = ScreenY - SizeY;
    y[1] = ScreenY + SizeY;
    y[2] = ScreenY + SizeY;
    y[3] = ScreenY - SizeY;

    if (!FlipU)
    {
        u[0] = 0.0f;
        u[1] = 0.0f;
        u[2] = 1.0f;
        u[3] = 1.0f;
    }
    else
    {
        u[0] = 1.0f;
        u[1] = 1.0f;
        u[2] = 0.0f;
        u[3] = 0.0f;
    }

    if (!FlipV)
    {
        v[0] = 0.0f;
        v[1] = 1.0f;
        v[2] = 1.0f;
        v[3] = 0.0f;
    }
    else
    {
        v[0] = 1.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 1.0f;
    }

    for (int32 count = 0; count < 4; count++)
    {
        if (x[count] < 0.0f)
        {
            u[count] = x[count] / SizeX * -0.5f;
            x[count] = 0.0f;
        }

        if (x[count] > RsGlobal.screenWidth)
        {
            const float offset = x[count] - RsGlobal.screenWidth;
            u[count] = 1.0f - (offset * 0.5f) / SizeX;
            x[count] = RsGlobal.screenWidth;
        }

        if (y[count] < 0.0f)
        {
            v[count] = y[count] / SizeY * -0.5f;
            y[count] = 0.0f;
        }

        if (y[count] > RsGlobal.screenHeight)
        {
            const float offset = y[count] - RsGlobal.screenHeight;
            v[count] = 1.0f - (offset * 0.5f) / SizeY;
            y[count] = RsGlobal.screenHeight;
        }
    }

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (RwIm2DGetFarScreenZ() - RwIm2DGetNearScreenZ()) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             RwIm2DGetNearScreenZ();

    RwIm2DVertexSetScreenZ(&verts[0], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[0], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[1], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[1], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[2], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[2], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[3], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[3], RecipZ);

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[3], col.red, col.green, col.blue, col.alpha);

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
}

void CSprite::RenderOneXLUSprite_Triangle(float ScreenX1, float ScreenY1, float ScreenX2, float ScreenY2,
                                          float ScreenX3, float ScreenY3, float ScreenZ, UInt8 R, UInt8 G, UInt8 B,
                                          Int16 Intensity16, float RecipZ, UInt8 Alpha)
{
    Int32 Multiplier;

    if (ScreenZ < 2.3f)
    {
        if (ScreenZ < 1.3f)
            return;

        Multiplier = (ScreenZ - 1.3f) * 255.0f;
        R = (Multiplier * R) >> 8;
        G = (Multiplier * G) >> 8;
        B = (Multiplier * B) >> 8;
        Intensity16 = (Multiplier * Intensity16) >> 8;
    }

    RwIm2DVertexSetScreenX(&verts[0], ScreenX1);
    RwIm2DVertexSetScreenX(&verts[1], ScreenX2);
    RwIm2DVertexSetScreenX(&verts[2], ScreenX3);

    RwIm2DVertexSetScreenY(&verts[0], ScreenY1);
    RwIm2DVertexSetScreenY(&verts[1], ScreenY2);
    RwIm2DVertexSetScreenY(&verts[2], ScreenY3);

    const float ZBufferVal = (RwIm2DGetFarScreenZ() - RwIm2DGetNearScreenZ()) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             RwIm2DGetNearScreenZ();

    RwIm2DVertexSetScreenZ(&verts[0], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[0], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[1], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[1], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[2], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[2], RecipZ);

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRILIST, verts, 3);
}

void CSprite::RenderOneXLUSprite_Rotate_Aspect(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY,
                                               UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ,
                                               float Rotation, UInt8 Alpha)
{
    RwReal x[4], y[4], u[4], v[4];
    float CosRot, SinRot;
    Int32 Multiplier;

    if (ScreenZ < 2.3f)
    {
        if (ScreenZ < 1.3f)
            return;

        Multiplier = (ScreenZ - 1.3f) * 255.0f;
        R = R * Multiplier >> 8;
        G = G * Multiplier >> 8;
        B = B * Multiplier >> 8;
        Intensity16 = Intensity16 * Multiplier >> 8;
    }

    SinRot = CMaths::Sin(Rotation);
    CosRot = CMaths::Cos(Rotation);

    x[0] = (-CosRot - SinRot) * SizeX + ScreenX;
    x[1] = (SinRot - CosRot) * SizeX + ScreenX;
    x[2] = (SinRot + CosRot) * SizeX + ScreenX;
    x[3] = (CosRot - SinRot) * SizeX + ScreenX;

    y[0] = (SinRot - CosRot) * SizeY + ScreenY;
    y[1] = (SinRot + CosRot) * SizeY + ScreenY;
    y[2] = (CosRot - SinRot) * SizeY + ScreenY;
    y[3] = (-CosRot - SinRot) * SizeY + ScreenY;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (RwIm2DGetFarScreenZ() - RwIm2DGetNearScreenZ()) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             RwIm2DGetNearScreenZ();

    RwIm2DVertexSetScreenZ(&verts[0], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[0], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[1], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[1], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[2], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[2], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[3], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[3], RecipZ);

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[3], col.red, col.green, col.blue, col.alpha);

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
}

void CSprite::RenderOneXLUSprite_Rotate_Dimension(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY,
                                                  UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ,
                                                  float Rotation, UInt8 Alpha)
{
    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    RwReal x[4], y[4], u[4], v[4];

    x[0] = ScreenX - CosRot * SizeX - SinRot * SizeY;
    x[1] = ScreenX - CosRot * SizeX + SinRot * SizeY;
    x[2] = ScreenX + CosRot * SizeX + SinRot * SizeY;
    x[3] = ScreenX + CosRot * SizeX - SinRot * SizeY;

    y[0] = ScreenY - CosRot * SizeY + SinRot * SizeX;
    y[1] = ScreenY + CosRot * SizeY + SinRot * SizeX;
    y[2] = ScreenY + CosRot * SizeY - SinRot * SizeX;
    y[3] = ScreenY - CosRot * SizeY - SinRot * SizeX;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (RwIm2DGetFarScreenZ() - RwIm2DGetNearScreenZ()) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             RwIm2DGetNearScreenZ();

    RwIm2DVertexSetScreenZ(&verts[0], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[0], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[1], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[1], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[2], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[2], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[3], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[3], RecipZ);

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);
    RwIm2DVertexSetIntRGBA(&verts[3], col.red, col.green, col.blue, col.alpha);

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
}

void CSprite::RenderOneXLUSprite_Rotate_2Colours(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY,
                                                 UInt8 R1, UInt8 G1, UInt8 B1, UInt8 R2, UInt8 G2, UInt8 B2,
                                                 float ToColour1X, float ToColour1Y, float RecipZ, float Rotation,
                                                 UInt8 Alpha)
{
    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    RwReal x[4], y[4], u[4], v[4];

    x[0] = (-CosRot - SinRot) * SizeX + ScreenX;
    x[1] = (SinRot - CosRot) * SizeX + ScreenX;
    x[2] = (SinRot + CosRot) * SizeX + ScreenX;
    x[3] = (CosRot - SinRot) * SizeX + ScreenX;

    y[0] = (SinRot - CosRot) * SizeY + ScreenY;
    y[1] = (SinRot + CosRot) * SizeY + ScreenY;
    y[2] = (CosRot - SinRot) * SizeY + ScreenY;
    y[3] = (-CosRot - SinRot) * SizeY + ScreenY;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (RwIm2DGetFarScreenZ() - RwIm2DGetNearScreenZ()) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             RwIm2DGetNearScreenZ();

    RwIm2DVertexSetScreenZ(&verts[0], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[0], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[1], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[1], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[2], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[2], RecipZ);
    RwIm2DVertexSetScreenZ(&verts[3], ZBufferVal);
    RwIm2DVertexSetRecipCameraZ(&verts[3], RecipZ);

    RwRGBA col;
    col.alpha = Alpha;

    float Colour1 = ((-CosRot - SinRot) * ToColour1X + (SinRot - CosRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = MIN(1.0f, MAX(Colour1, 0.0f));
    float Colour2 = 1.0f - Colour1;
    col.red = Colour1 * R1 + Colour2 * R2;
    col.green = Colour1 * G1 + Colour2 * G2;
    col.blue = Colour1 * B1 + Colour2 * B2;
    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((SinRot - CosRot) * ToColour1X + (SinRot + CosRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = MIN(1.0f, MAX(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = Colour1 * R1 + Colour2 * R2;
    col.green = Colour1 * G1 + Colour2 * G2;
    col.blue = Colour1 * B1 + Colour2 * B2;
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((SinRot + CosRot) * ToColour1X + (CosRot - SinRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = MIN(1.0f, MAX(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = Colour1 * R1 + Colour2 * R2;
    col.green = Colour1 * G1 + Colour2 * G2;
    col.blue = Colour1 * B1 + Colour2 * B2;
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((CosRot - SinRot) * ToColour1X + (-CosRot - SinRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = MIN(1.0f, MAX(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = Colour1 * R1 + Colour2 * R2;
    col.green = Colour1 * G1 + Colour2 * G2;
    col.blue = Colour1 * B1 + Colour2 * B2;
    RwIm2DVertexSetIntRGBA(&verts[3], col.red, col.green, col.blue, col.alpha);

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
}

// (asm3, 2026-11-15) The colour members read through `const volatile CRGBA &` casts, for the dependence edges idasched
// found missing: 108 bytes (from 54), the loads pinned in the wrong places.
// (steamdr, 2026-11-15) Steam's VC10 copy is 754ff0 (by hand: the only close Steam function; 70e2d0's is 755120). VC10
// is 6 bytes off it, one swap of the same kind as cl 13's gap: Steam stores vertex 1's colour before loading
// TopRightrgba, VC10 loads the pointer first. No form tested.
// (fresh2, 2026-11-15) Checked against #2305's memory-edge rule for the extra dependence edges idasched found missing.
// Reading CSprite::m_f2DNearScreenZ and m_fRecipNearClipPlane at each use, so that each global load gets an edge from
// every earlier store through maVertices, gives 22 masked: it adds reloads, and the size grows to 293. So the original
// copies them into locals as the DWARF's const floats say, and the edges have to come from somewhere else. The DWARF's
// `pv` with `&pv[n]` gives the same 7. line-diff shows only the two declarations' widths (`const float`, the first one
// two characters wider than `const float fScreenZ = `), which don't change code.
// (idasched, 2026-11-14) Replayed with C2's own pick rule (symptom 2026-11-14-2251): not a tie. At the first
// difference `fst [eax+12]` (n15, 128001) and `xor edx, edx` (n19, 130048) issue in one cycle (one x87 and one integer
// node), in priority order; the original's order needs n15's height + succs >= n19's (2 more than now). No region end
// from node 51 to 81 and no single extra node in a natural place does it; nudging n15 +2, n41 -12, n39 +6 and n60 -3
// (x1024) reproduces the whole region, so the original's dependence graph has other edges.
// (solo48, 2026-11-14) The DWARF's `pv` stepped with `pv++` gives `add eax, 1Ch` between the vertices, which the
// original lacks. `pv` indexed (`&pv[n]`) with the const floats gives the same 54 bytes. Each vertex's rows run X, Y
// (Z folded in), a line with no code, RecipZ, another line with no code, U and V, colour. Vertex 3 has the second of
// those lines ahead of RecipZ. On D3D9 RwIm2DVertexSetCameraZ is `/* Nothing */`, so those lines move no code.
// (solo16, 2026-11-14) The original's DWARF declares fScreenZ and fRecipCameraZ `const float` (and a `pv` pointer);
// `const` changes nothing (54 bytes). Its line table keeps each vertex's stores in this statement order.
// (osched, 2026-11-13) Lined up with the region's nodes, the original issues each vertex's `xor edx, edx` (n19, n40,
// n60) later and BottomRightrgba's pointer load (n41) later; the xor's priority counts every later edx write in the
// region. No node probe moves it: `(float)(double)x` and an inline taking `const float &` on 1-8 screen x/y add no node
// to a copy, and nested brackets round `x * 1.0f` fold away (all 54 bytes).
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: region (no #615). one capped region (82
// nodes, no #615): `xor edx, edx` (n19, prio 130048, h=101) beats `fst [eax+12]` (n15, 128001, h=100); heights run to
// the region's end, so the original's first break (and every height) sits elsewhere: the block's node count before the
// break differs. Not single-use named floats or bracketed arguments for 1-4 of vertices 1-3's screen x/y (all 54: they
// add no node here) [13/54]
// (schd, 2026-11-13) Scheduler log: one region, no bracket pseudo-instructions, so the 80-instruction region break
// can't be moved by brackets. The colour pointers' loads (`mov esi, _xxxrgba$[esp]`) carry the +32768 memory-read
// bonus and issue as soon as esi is free, ahead of the stores the original keeps before them; the `mov dh`/`mov dl`
// partial-register edges are 7 cycles. Not solved.
// Also tried (tiny4, 2026-11-12): the rectangle's edges read into locals first (95), the colours through local
// references, fRecipCameraZ declared first (29): no better than 13.
// Also tried (gp3b, 2026-11-12, batch variants, ~1100 compiled): a 2-round greedy over every gen.py generator (each
// statement moved within 10 of its place, swaps, call brackets): 9 normalised instructions at best (from 13) with
// vertex 2's ScreenX set just before its colour; Y before X for vertices 0, 1 or 3 (with or without that), the near-
// plane values read straight from the statics: worse.
// Draft, kept outside #ifdef NONMATCHING: with only its declaration, the 2D sprite functions that call it compile
// differently.
// Only scheduling differs: the original keeps each vertex's stores in statement order, where this interleaves the
// colour packing with the next vertex's stores (statement orders tried: XYZRCUV, XYZRUVC, XYCZRUV, XYZURVC). Android's pv++
// form and the members read in place of the two locals are further off (n3c2)
void CSprite::Set4Vertices2D(RwIm2DVertex *maVertices, const CRect &Rectangle, const CRGBA &TopLeftrgba,
                             const CRGBA &TopRightrgba, const CRGBA &BottomLeftrgba, const CRGBA &BottomRightrgba)
{
    float fScreenZ = m_f2DNearScreenZ;
    float fRecipCameraZ = m_fRecipNearClipPlane;

    RwIm2DVertexSetScreenX(&maVertices[0], Rectangle.left);
    RwIm2DVertexSetScreenY(&maVertices[0], Rectangle.bottom);
    RwIm2DVertexSetScreenZ(&maVertices[0], fScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[0], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[0], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[0], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[0], BottomLeftrgba.red, BottomLeftrgba.green, BottomLeftrgba.blue, BottomLeftrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[1], Rectangle.right);
    RwIm2DVertexSetScreenY(&maVertices[1], Rectangle.bottom);
    RwIm2DVertexSetScreenZ(&maVertices[1], fScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[1], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[1], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[1], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[1], BottomRightrgba.red, BottomRightrgba.green, BottomRightrgba.blue, BottomRightrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[2], Rectangle.right);
    RwIm2DVertexSetScreenY(&maVertices[2], Rectangle.top);
    RwIm2DVertexSetScreenZ(&maVertices[2], fScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[2], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[2], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[2], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[2], TopRightrgba.red, TopRightrgba.green, TopRightrgba.blue, TopRightrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[3], Rectangle.left);
    RwIm2DVertexSetScreenY(&maVertices[3], Rectangle.top);
    RwIm2DVertexSetScreenZ(&maVertices[3], fScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[3], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[3], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[3], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[3], TopLeftrgba.red, TopLeftrgba.green, TopLeftrgba.blue, TopLeftrgba.alpha);
}

// (asm14, 2026-11-16) A dead flag block reading the four colours' members (C1 numbers) ahead of the stores: the same
// bytes.
// (steamdr, 2026-11-15) Steam's VC10 copy is 755120 (by hand: the closest Steam function). VC10 is 88 bytes (37 masked
// instructions) off it; no form tested.
// (fresh2, 2026-11-15) As 70e1c0: line-diff shows only the two declarations' widths (`const float`), and none of
// tonight's exact rules other than the scheduler's (#2528, already replayed by idasched) applies. The stores' order is
// fixed by priorities and dependence edges inside one 81-instruction region.
// (idasched, 2026-11-14) Not a tie either (symptom 2026-11-14-2251): the original issues the y store (n10) and the
// BottomLeftrgba load (n18) ahead of x's fld/fstp and the `xor edx`, which needs other readiness, not only other
// priorities; no single-node priority change gets past the 6th instruction.
// (osched, 2026-11-13) Lined up with the region's nodes, the original issues vertex 1's z/rhw stores (n33, n34), its
// v store (n37) and vertex 2's `fld st(1)` (n53) later than ours: the same kind of priority difference as 70e1c0.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: region (no #615). as 70e1c0: one capped
// region, `mov [eax+4], ecx` and the first vertex's stores issue in another order than the original's [35/148]
// Draft, kept outside #ifdef NONMATCHING: with only its declaration, the 2D sprite functions that call it compile
// differently.
// Only scheduling differs: the original stores the first vertex's y before its x and keeps each vertex's stores in
// statement order, where this interleaves the colour packing with the next vertex's stores
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: 35 -> 31 only by declaring fRecipCameraZ after vertex 0's screen y and setting vertex 2's colour before its RecipCameraZ. Not kept.
void CSprite::Set4Vertices2D(RwIm2DVertex *maVertices, float x1, float y1, float x2, float y2, float x3, float y3,
                             float x4, float y4, const CRGBA &TopLeftrgba, const CRGBA &TopRightrgba,
                             const CRGBA &BottomLeftrgba, const CRGBA &BottomRightrgba)
{
    float fNearScreenZ = m_f2DNearScreenZ;
    float fRecipCameraZ = m_fRecipNearClipPlane;

    RwIm2DVertexSetScreenX(&maVertices[0], x3);
    RwIm2DVertexSetScreenY(&maVertices[0], y3);
    RwIm2DVertexSetScreenZ(&maVertices[0], fNearScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[0], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[0], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[0], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[0], BottomLeftrgba.red, BottomLeftrgba.green, BottomLeftrgba.blue, BottomLeftrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[1], x4);
    RwIm2DVertexSetScreenY(&maVertices[1], y4);
    RwIm2DVertexSetScreenZ(&maVertices[1], fNearScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[1], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[1], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[1], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[1], BottomRightrgba.red, BottomRightrgba.green, BottomRightrgba.blue, BottomRightrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[2], x2);
    RwIm2DVertexSetScreenY(&maVertices[2], y2);
    RwIm2DVertexSetScreenZ(&maVertices[2], fNearScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[2], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[2], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[2], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[2], TopRightrgba.red, TopRightrgba.green, TopRightrgba.blue, TopRightrgba.alpha);

    RwIm2DVertexSetScreenX(&maVertices[3], x1);
    RwIm2DVertexSetScreenY(&maVertices[3], y1);
    RwIm2DVertexSetScreenZ(&maVertices[3], fNearScreenZ);
    RwIm2DVertexSetRecipCameraZ(&maVertices[3], fRecipCameraZ);
    RwIm2DVertexSetU(&maVertices[3], 0.0f, fRecipCameraZ);
    RwIm2DVertexSetV(&maVertices[3], 1.0f, fRecipCameraZ);
    RwIm2DVertexSetIntRGBA(&maVertices[3], TopLeftrgba.red, TopLeftrgba.green, TopLeftrgba.blue, TopLeftrgba.alpha);
}

float CSprite::CalcHorizonCoors()
{
    CVector In, Result;
    float recipZ;

    In.x = TheCamera.GetPosition().x;
    In.y = TheCamera.GetPosition().y;

    In.x += TheCamera.CamFrontXNorm * 3000.0f;
    In.y += TheCamera.CamFrontYNorm * 3000.0f;
    In.z = 0.0f;

    Result = TheCamera.GetViewMatrix() * In;

    recipZ = 1.0f / Result.z;
    Result.y *= recipZ * RsGlobal.screenHeight;

    return Result.y;
}

inline void CSprite::CheckSpriteBufferLoad()
{
    // a sprite is a quad (4 vertices, 6 indices): PC flushes at 384 of them
    if (nSpriteBufferIndex >= 384)
        FlushSpriteBuffer();
}

void CSprite::RenderBufferedOneXLUSprite(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY, UInt8 R,
                                         UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ, UInt8 Alpha)
{
    CSprite::m_bFlushSpriteBufferSwitchZTest = false;

    RwReal x[4], y[4], u[4], v[4];

    x[0] = ScreenX - SizeX;
    x[1] = ScreenX - SizeX;
    x[2] = ScreenX + SizeX;
    x[3] = ScreenX + SizeX;

    y[0] = ScreenY - SizeY;
    y[1] = ScreenY + SizeY;
    y[2] = ScreenY + SizeY;
    y[3] = ScreenY - SizeY;

    u[0] = 0.0f;
    v[0] = 0.0f;
    u[1] = 0.0f;
    v[1] = 1.0f;
    u[2] = 1.0f;
    v[2] = 1.0f;
    u[3] = 1.0f;
    v[3] = 0.0f;

    for (int32 count = 0; count < 4; count++)
    {
        if (x[count] < 0.0f)
        {
            u[count] = x[count] / SizeX * -0.5f;
            x[count] = 0.0f;
        }

        if (x[count] > RsGlobal.screenWidth)
        {
            const float offset = x[count] - RsGlobal.screenWidth;
            u[count] = 1.0f - (offset * 0.5f) / SizeX;
            x[count] = RsGlobal.screenWidth;
        }

        if (y[count] < 0.0f)
        {
            v[count] = y[count] / SizeY * -0.5f;
            y[count] = 0.0f;
        }

        if (y[count] > RsGlobal.screenHeight)
        {
            const float offset = y[count] - RsGlobal.screenHeight;
            v[count] = 1.0f - (offset * 0.5f) / SizeY;
            y[count] = RsGlobal.screenHeight;
        }
    }

    RwIm2DVertex *verts = &TempVertexBuffer.m_2d[nSpriteBufferIndex * 4];

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (m_f2DFarScreenZ - m_f2DNearScreenZ) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             m_f2DNearScreenZ;

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    for (int32 i = 0; i < 4; i++)
    {
        RwIm2DVertex *pv = &verts[i];

        RwIm2DVertexSetScreenZ(pv, ZBufferVal);
        RwIm2DVertexSetRecipCameraZ(pv, RecipZ);
        RwIm2DVertexSetIntRGBA(pv, col.red, col.green, col.blue, col.alpha);
    }

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderBufferedOneXLUSprite_Rotate_Aspect(float ScreenX, float ScreenY, float ScreenZ, float SizeX,
                                                       float SizeY, UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16,
                                                       float RecipZ, float Rotation, UInt8 Alpha)
{
    m_bFlushSpriteBufferSwitchZTest = false;

    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    RwReal x[4], y[4], u[4], v[4];

    x[0] = (-CosRot - SinRot) * SizeX + ScreenX;
    x[1] = (SinRot - CosRot) * SizeX + ScreenX;
    x[2] = (SinRot + CosRot) * SizeX + ScreenX;
    x[3] = (CosRot - SinRot) * SizeX + ScreenX;

    y[0] = (SinRot - CosRot) * SizeY + ScreenY;
    y[1] = (SinRot + CosRot) * SizeY + ScreenY;
    y[2] = (CosRot - SinRot) * SizeY + ScreenY;
    y[3] = (-CosRot - SinRot) * SizeY + ScreenY;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertex *verts = &TempVertexBuffer.m_2d[nSpriteBufferIndex * 4];

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (m_f2DFarScreenZ - m_f2DNearScreenZ) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             m_f2DNearScreenZ;

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    for (int32 i = 0; i < 4; i++)
    {
        RwIm2DVertex *pv = &verts[i];

        RwIm2DVertexSetScreenZ(pv, ZBufferVal);
        RwIm2DVertexSetRecipCameraZ(pv, RecipZ);
        RwIm2DVertexSetIntRGBA(pv, col.red, col.green, col.blue, col.alpha);
    }

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderBufferedOneXLUSprite_Rotate_Dimension(float ScreenX, float ScreenY, float ScreenZ, float SizeX,
                                                          float SizeY, UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16,
                                                          float RecipZ, float Rotation, UInt8 Alpha)
{
    m_bFlushSpriteBufferSwitchZTest = false;

    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    RwReal x[4], y[4], u[4], v[4];

    x[0] = ScreenX - CosRot * SizeX - SinRot * SizeY;
    x[1] = ScreenX - CosRot * SizeX + SinRot * SizeY;
    x[2] = ScreenX + CosRot * SizeX + SinRot * SizeY;
    x[3] = ScreenX + CosRot * SizeX - SinRot * SizeY;

    y[0] = ScreenY - CosRot * SizeY + SinRot * SizeX;
    y[1] = ScreenY + CosRot * SizeY + SinRot * SizeX;
    y[2] = ScreenY + CosRot * SizeY - SinRot * SizeX;
    y[3] = ScreenY - CosRot * SizeY - SinRot * SizeX;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertex *verts = &TempVertexBuffer.m_2d[nSpriteBufferIndex * 4];

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (m_f2DFarScreenZ - m_f2DNearScreenZ) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             m_f2DNearScreenZ;

    RwRGBA col;
    col.red = R * Intensity16 >> 8;
    col.green = G * Intensity16 >> 8;
    col.blue = B * Intensity16 >> 8;
    col.alpha = Alpha;

    for (int32 i = 0; i < 4; i++)
    {
        RwIm2DVertex *pv = &verts[i];

        RwIm2DVertexSetScreenZ(pv, ZBufferVal);
        RwIm2DVertexSetRecipCameraZ(pv, RecipZ);
        RwIm2DVertexSetIntRGBA(pv, col.red, col.green, col.blue, col.alpha);
    }

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderBufferedOneXLUSprite_Rotate_2Colours(float ScreenX, float ScreenY, float ScreenZ, float SizeX,
                                                         float SizeY, UInt8 R1, UInt8 G1, UInt8 B1, UInt8 R2, UInt8 G2,
                                                         UInt8 B2, float ToColour1X, float ToColour1Y, float RecipZ,
                                                         float Rotation, UInt8 Alpha)
{
    m_bFlushSpriteBufferSwitchZTest = false;

    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    RwReal x[4], y[4], u[4], v[4];

    x[0] = (-CosRot - SinRot) * SizeX + ScreenX;
    x[1] = (SinRot - CosRot) * SizeX + ScreenX;
    x[2] = (SinRot + CosRot) * SizeX + ScreenX;
    x[3] = (CosRot - SinRot) * SizeX + ScreenX;

    y[0] = (SinRot - CosRot) * SizeY + ScreenY;
    y[1] = (SinRot + CosRot) * SizeY + ScreenY;
    y[2] = (CosRot - SinRot) * SizeY + ScreenY;
    y[3] = (-CosRot - SinRot) * SizeY + ScreenY;

    u[0] = 0.0f;
    u[1] = 0.0f;
    u[2] = 1.0f;
    u[3] = 1.0f;
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 1.0f;
    v[3] = 0.0f;

    if (x[0] < 0.0f && x[1] < 0.0f && x[2] < 0.0f && x[3] < 0.0f)
        return;
    if (y[0] < 0.0f && y[1] < 0.0f && y[2] < 0.0f && y[3] < 0.0f)
        return;
    if (x[0] > RsGlobal.screenWidth && x[1] > RsGlobal.screenWidth && x[2] > RsGlobal.screenWidth &&
        x[3] > RsGlobal.screenWidth)
        return;
    if (y[0] > RsGlobal.screenHeight && y[1] > RsGlobal.screenHeight && y[2] > RsGlobal.screenHeight &&
        y[3] > RsGlobal.screenHeight)
        return;

    RwIm2DVertex *verts = &TempVertexBuffer.m_2d[nSpriteBufferIndex * 4];

    RwIm2DVertexSetScreenX(&verts[0], x[0]);
    RwIm2DVertexSetScreenX(&verts[1], x[1]);
    RwIm2DVertexSetScreenX(&verts[2], x[2]);
    RwIm2DVertexSetScreenX(&verts[3], x[3]);

    RwIm2DVertexSetScreenY(&verts[0], y[0]);
    RwIm2DVertexSetScreenY(&verts[1], y[1]);
    RwIm2DVertexSetScreenY(&verts[2], y[2]);
    RwIm2DVertexSetScreenY(&verts[3], y[3]);

    const float ZBufferVal = (m_f2DFarScreenZ - m_f2DNearScreenZ) * (ScreenZ - CDraw::GetNearClipZ()) *
                                 CDraw::GetFarClipZ() / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * ScreenZ) +
                             m_f2DNearScreenZ;

    for (int32 i = 0; i < 4; i++)
    {
        RwIm2DVertex *pv = &verts[i];

        RwIm2DVertexSetScreenZ(pv, ZBufferVal);
        RwIm2DVertexSetRecipCameraZ(pv, RecipZ);
    }

    RwRGBA col;
    col.alpha = Alpha;

    float Colour1 = ((-CosRot - SinRot) * ToColour1X + (SinRot - CosRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = CMaths::Min(1.0f, CMaths::Max(Colour1, 0.0f));
    float Colour2 = 1.0f - Colour1;
    col.red = (Int32)(Colour1 * R1 + Colour2 * R2);
    col.green = (Int32)(Colour1 * G1 + Colour2 * G2);
    col.blue = (Int32)(Colour1 * B1 + Colour2 * B2);
    RwIm2DVertexSetIntRGBA(&verts[0], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((SinRot - CosRot) * ToColour1X + (SinRot + CosRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = CMaths::Min(1.0f, CMaths::Max(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = (Int32)(Colour1 * R1 + Colour2 * R2);
    col.green = (Int32)(Colour1 * G1 + Colour2 * G2);
    col.blue = (Int32)(Colour1 * B1 + Colour2 * B2);
    RwIm2DVertexSetIntRGBA(&verts[1], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((SinRot + CosRot) * ToColour1X + (CosRot - SinRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = CMaths::Min(1.0f, CMaths::Max(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = (Int32)(Colour1 * R1 + Colour2 * R2);
    col.green = (Int32)(Colour1 * G1 + Colour2 * G2);
    col.blue = (Int32)(Colour1 * B1 + Colour2 * B2);
    RwIm2DVertexSetIntRGBA(&verts[2], col.red, col.green, col.blue, col.alpha);

    Colour1 = ((CosRot - SinRot) * ToColour1X + (-CosRot - SinRot) * ToColour1Y) * 0.5f + 0.5f;
    Colour1 = CMaths::Min(1.0f, CMaths::Max(Colour1, 0.0f));
    Colour2 = 1.0f - Colour1;
    col.red = (Int32)(Colour1 * R1 + Colour2 * R2);
    col.green = (Int32)(Colour1 * G1 + Colour2 * G2);
    col.blue = (Int32)(Colour1 * B1 + Colour2 * B2);
    RwIm2DVertexSetIntRGBA(&verts[3], col.red, col.green, col.blue, col.alpha);

    RwIm2DVertexSetU(&verts[0], u[0], RecipZ);
    RwIm2DVertexSetV(&verts[0], v[0], RecipZ);
    RwIm2DVertexSetU(&verts[1], u[1], RecipZ);
    RwIm2DVertexSetV(&verts[1], v[1], RecipZ);
    RwIm2DVertexSetU(&verts[2], u[2], RecipZ);
    RwIm2DVertexSetV(&verts[2], v[2], RecipZ);
    RwIm2DVertexSetU(&verts[3], u[3], RecipZ);
    RwIm2DVertexSetV(&verts[3], v[3], RecipZ);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderBufferedOneXLUSprite2D(float ScreenX, float ScreenY, float SizeX, float SizeY,
                                           const RwRGBA &rgbaColor, int16 Intensity16, uint8 Alpha)
{
    m_bFlushSpriteBufferSwitchZTest = true;

    CRGBA color;
    color.red = rgbaColor.red * Intensity16 >> 8;
    color.green = rgbaColor.green * Intensity16 >> 8;
    color.blue = rgbaColor.blue * Intensity16 >> 8;
    color.alpha = Alpha;

    Set4Vertices2D(&TempVertexBuffer.m_2d[nSpriteBufferIndex * 4],
                   CRect(ScreenX - SizeX, ScreenY - SizeY, ScreenX + SizeX, ScreenY + SizeY), color, color, color,
                   color);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderOneXLUSprite2D(float ScreenX, float ScreenY, float SizeX, float SizeY, const RwRGBA &rgbaColor,
                                   int16 Intensity16, uint8 Alpha)
{
    CRGBA color;
    color.red = rgbaColor.red * Intensity16 >> 8;
    color.green = rgbaColor.green * Intensity16 >> 8;
    color.blue = rgbaColor.blue * Intensity16 >> 8;
    color.alpha = Alpha;

    Set4Vertices2D(verts, CRect(ScreenX - SizeX, ScreenY - SizeY, ScreenX + SizeX, ScreenY + SizeY), color, color,
                   color, color);

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
}

void CSprite::RenderBufferedOneXLUSprite2D_Rotate_Dimension(float ScreenX, float ScreenY, float SizeX, float SizeY,
                                                            const RwRGBA &rgbaColor, int16 Intensity16, float Rotation,
                                                            uint8 Alpha)
{
    m_bFlushSpriteBufferSwitchZTest = true;

    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    float x1 = ScreenX + CosRot * SizeX - SinRot * SizeY;
    float y1 = ScreenY - CosRot * SizeY - SinRot * SizeX;

    float x2 = ScreenX + CosRot * SizeX + SinRot * SizeY;
    float y2 = ScreenY + CosRot * SizeY - SinRot * SizeX;

    float x3 = ScreenX - CosRot * SizeX - SinRot * SizeY;
    float y3 = ScreenY - CosRot * SizeY + SinRot * SizeX;

    float x4 = ScreenX - CosRot * SizeX + SinRot * SizeY;
    float y4 = ScreenY + CosRot * SizeY + SinRot * SizeX;

    CRGBA color;
    color.red = rgbaColor.red * Intensity16 >> 8;
    color.green = rgbaColor.green * Intensity16 >> 8;
    color.blue = rgbaColor.blue * Intensity16 >> 8;
    color.alpha = Alpha;

    Set4Vertices2D(&TempVertexBuffer.m_2d[nSpriteBufferIndex * 4], x1, y1, x2, y2, x3, y3, x4, y4, color, color, color,
                   color);

    CSprite2d::AddTrilistIndices(&TempBufferRenderIndexList[nSpriteBufferIndex * 6], nSpriteBufferIndex * 4);

    nSpriteBufferIndex++;

    CheckSpriteBufferLoad();
}

void CSprite::RenderOneXLUSprite2D_Rotate_Dimension(float ScreenX, float ScreenY, float SizeX, float SizeY,
                                                    const RwRGBA &rgbaColor, int16 Intensity16, float Rotation,
                                                    uint8 Alpha)
{
    const float SinRot = CMaths::Sin(Rotation);
    const float CosRot = CMaths::Cos(Rotation);

    float x1 = ScreenX + CosRot * SizeX - SinRot * SizeY;
    float y1 = ScreenY - CosRot * SizeY - SinRot * SizeX;

    float x2 = ScreenX + CosRot * SizeX + SinRot * SizeY;
    float y2 = ScreenY + CosRot * SizeY - SinRot * SizeX;

    float x3 = ScreenX - CosRot * SizeX - SinRot * SizeY;
    float y3 = ScreenY - CosRot * SizeY + SinRot * SizeX;

    float x4 = ScreenX - CosRot * SizeX + SinRot * SizeY;
    float y4 = ScreenY + CosRot * SizeY + SinRot * SizeX;

    CRGBA color;
    color.red = rgbaColor.red * Intensity16 >> 8;
    color.green = rgbaColor.green * Intensity16 >> 8;
    color.blue = rgbaColor.blue * Intensity16 >> 8;
    color.alpha = Alpha;

    Set4Vertices2D(verts, x1, y1, x2, y2, x3, y3, x4, y4, color, color, color, color);

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRIFAN, verts, 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
}
