// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include "../Core/dma.h"

// The shared immediate-mode buffers' sizes. Names ours, not the original's (unconfirmed)
#define TEMPBUFFERVERTSIZE 2048
#define TEMPBUFFERINDEXSIZE 4096

typedef struct
{
    RwIm3DVertex m_3d[TEMPBUFFERVERTSIZE];
    RwIm2DVertex m_2d[TEMPBUFFERVERTSIZE];
} VertexBuffer;

extern VertexBuffer TempVertexBuffer;
extern RwImVertexIndex TempBufferRenderIndexList[TEMPBUFFERINDEXSIZE];
extern Int32 TempBufferIndicesStored;
extern Int32 TempBufferVerticesStored;

class CSprite
{
public:
    static bool CalcScreenCoors(const RwV3d &In, RwV3d *pResult, float *pScaleX, float *pScaleY, bool ClipFarPlane,
                                bool ClipNearPlane);
    static void RenderOneXLUSprite_Rotate_Aspect(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY,
                                                 UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ,
                                                 float Rotation, UInt8 Alpha);
    static void RenderBufferedOneXLUSprite(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY,
                                           UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ, UInt8 Alpha);
    static void RenderBufferedOneXLUSprite2D(float ScreenX, float ScreenY, float SizeX, float SizeY,
                                             const RwRGBA &rgbaColor, int16 Intensity16, uint8 Alpha);
    static void RenderOneXLUSprite(float ScreenX, float ScreenY, float ScreenZ, float SizeX, float SizeY, UInt8 R,
                                   UInt8 G, UInt8 B, Int16 Intensity16, float RecipZ, UInt8 Alpha, bool8 FlipU,
                                   bool8 FlipV);  // no uvPad1 and uvPad2 here: CClouds::Render pushes two arguments fewer
    static void RenderBufferedOneXLUSprite_Rotate_Dimension(float ScreenX, float ScreenY, float ScreenZ, float SizeX,
                                                            float SizeY, UInt8 R, UInt8 G, UInt8 B, Int16 Intensity16,
                                                            float RecipZ, float Rotation, UInt8 Alpha);
    static void InitSpriteBuffer();
    static void FlushSpriteBuffer();
};
