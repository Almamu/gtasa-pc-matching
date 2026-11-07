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
};
