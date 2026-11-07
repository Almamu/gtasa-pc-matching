// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

typedef struct
{
    RwIm3DVertex m_3d[2048];
    RwIm2DVertex m_2d[2048];
} VertexBuffer;

extern VertexBuffer TempVertexBuffer;
extern RwImVertexIndex TempBufferRenderIndexList[4096];
extern Int32 TempBufferIndicesStored;
extern Int32 TempBufferVerticesStored;
