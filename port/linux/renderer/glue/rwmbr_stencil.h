// PC D3D9: the stencil test, for PC's stencil shadows (src/Game/Renderer/StencilShadows.cpp, #4451). PC sets it through
// RenderWare's stencil render states (D3D9's D3DRS_STENCIL*); RWMBR kept those states but sent none of them to GL,
// as Android's game draws no stencil. barstate.cpp's render states call these, which queue the state for the render
// queue's thread (renderer/glue/rwmbr_stencil.cpp).
#pragma once

#include <rwcore.h>

// D3DRS_STENCILENABLE
void PortStencilEnable(RwBool on);
// D3DRS_STENCILFUNC, D3DRS_STENCILREF, D3DRS_STENCILMASK
void PortStencilFunc(RwStencilFunction func, RwInt32 ref, RwUInt32 mask);
// D3DRS_STENCILFAIL, D3DRS_STENCILZFAIL, D3DRS_STENCILPASS
void PortStencilOp(RwStencilOperation fail, RwStencilOperation zFail, RwStencilOperation zPass);
// D3DRS_STENCILWRITEMASK
void PortStencilWriteMask(RwUInt32 mask);
