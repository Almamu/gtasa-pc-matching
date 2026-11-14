#pragma once

#include <rwcore.h>

#include "../Core/dma.h"

typedef enum
{
    MB_FX_WATERDROP_1,
    MB_FX_WATERDROP_2,
    MB_FX_BLOODDROP_1,
    MB_FX_BLOODDROP_2,
    MB_FX_HEATHAZE,
    MB_FX_WATER_HYDRANT_1,
    MB_FX_WATER_HYDRANT_2,
    MB_FX_WATER_HYDRANT_3,
    MB_FX_MAXNUM,
} FxType;

// Android's BlurOn, ms_bJustInitialised and pBufVertCount have no storage in this build, and neither do its
// Initialise, AddRenderFx, CheckWithinHudArea or PosInside: they're left out
class CMBlur
{
public:
    static float Drunkness;
    static RwRaster *pFrontBuffer;
    CMBlur();
    ~CMBlur();
    static void MotionBlurRender(RwCamera *camera, RwUInt32 m_BlurRed, RwUInt32 m_BlurGreen, RwUInt32 m_BlurBlue,
                                 RwUInt32 alpha, int BlurType, RwUInt32 AddAlpha);
    static RwBool MotionBlurOpen(RwCamera *camera);
    static RwBool MotionBlurClose();
    static void OverlayRenderFx(RwCamera *camera, RwRaster *ras);
    static void SetDrunkBlur(float value);
    static void ClearDrunkBlur();
private:
    static void OverlayRender(RwCamera *camera, RwRaster *ras, RwRGBA col, int Type, int ExtraAlpha);
    static void CreateImmediateModeData(RwCamera *camera, RwRect *rect);
    static void CreateImmediateModeData(RwCamera *camera, RwRect *rect, RwIm2DVertex *vertex, RwRGBA col, float du,
                                        float dv, float dU, float dV, float ZValue, RwBool Mask);
};
