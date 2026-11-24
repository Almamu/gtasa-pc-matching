// PC only: the D3D9 texture and index buffer pools (TexturePool.cpp). libGTASA's TexturePool.cpp has no code, and
// Android has no header for it; these are the functions the other units call.
#pragma once

#include <rwcore.h>

// real names unknown: named from what they do (PC only, the Direct3D resource pools) (was sub_730830, sub_730900,
// sub_730a00, dummy_730AC0, sub_7305e0 and sub_730740)
void D3DPoolsInitialise();
void D3DPoolsShutdown();
void D3DPoolsClear();
void D3DPoolsSetEnabled(RwInt32 enabled);
void D3DPoolsReleaseTextures(RwInt32 count);
void D3DPoolsReleaseIndexBuffers(RwInt32 count);
