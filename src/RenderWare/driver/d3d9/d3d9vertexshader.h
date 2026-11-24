#pragma once

#include <rwcore.h>

/* functions and globals (defined in d3d9vertexshader.c) that other files use, not in the SDK's headers */
void _rpD3D9VertexShaderCacheOpen(void);
extern RwV4d _rxD3D9VertexShaderConstants[128];
extern RwUInt32 _rwD3D9VertexShaderMaxConstants;
