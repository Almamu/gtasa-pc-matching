#include "PostEffects.h"
#include "../RwStuff/handy.h"
#include "../RwStuff/lights.h"
#include "../RwStuff/setup.h"
#include "../skeleton/skeleton.h"
#include "../Core/Timer.h"
#include "../Peds/Ped.h"
#include "../Pipes/MBR/CustomBuildingDNPipeline.h"
#include "../Vehicles/WaterLevel.h"
#include "weather.h"

void CPostEffects::ImmediateModeRenderStatesStore()
{
    RwRenderStateGet(rwRENDERSTATESRCBLEND, &ms_imf.blendSrc);
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &ms_imf.blendDst);
    RwRenderStateGet(rwRENDERSTATEFOGENABLE, &ms_imf.bFog);
    RwRenderStateGet(rwRENDERSTATECULLMODE, &ms_imf.cullMode);
    RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &ms_imf.bZTest);
    RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &ms_imf.bZWrite);
    RwRenderStateGet(rwRENDERSTATESHADEMODE, &ms_imf.shadeMode);
    RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &ms_imf.bVertexAlpha);
    RwRenderStateGet(rwRENDERSTATETEXTUREADDRESS, &ms_imf.textureAddress);
    RwRenderStateGet(rwRENDERSTATETEXTUREFILTER, &ms_imf.textureFilter);
}

void CPostEffects::ImmediateModeRenderStatesSet()
{
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERNEAREST);
}

void CPostEffects::ImmediateModeRenderStatesReStore()
{
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)ms_imf.blendSrc);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)ms_imf.blendDst);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)ms_imf.bFog);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)ms_imf.cullMode);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)ms_imf.bZTest);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)ms_imf.bZWrite);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)ms_imf.shadeMode);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)ms_imf.bVertexAlpha);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)ms_imf.textureAddress);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)ms_imf.textureFilter);
}

void CPostEffects::DrawQuad(RwReal xPos, RwReal yPos, RwReal xSize, RwReal ySize, RwUInt8 r, RwUInt8 g, RwUInt8 b,
                            RwUInt8 a, RwRaster *pRaster)
{
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pRaster);

    RwIm2DVertexSetScreenX(&ms_imf.quad[0], xPos);
    RwIm2DVertexSetScreenY(&ms_imf.quad[0], yPos);
    RwIm2DVertexSetScreenZ(&ms_imf.quad[0], ms_imf.screenZ);
    RwIm2DVertexSetIntRGBA(&ms_imf.quad[0], r, g, b, a);

    RwIm2DVertexSetScreenX(&ms_imf.quad[1], xPos + xSize);
    RwIm2DVertexSetScreenY(&ms_imf.quad[1], yPos);
    RwIm2DVertexSetScreenZ(&ms_imf.quad[1], ms_imf.screenZ);
    RwIm2DVertexSetIntRGBA(&ms_imf.quad[1], r, g, b, a);

    RwIm2DVertexSetScreenX(&ms_imf.quad[2], xPos);
    RwIm2DVertexSetScreenY(&ms_imf.quad[2], yPos + ySize);
    RwIm2DVertexSetScreenZ(&ms_imf.quad[2], ms_imf.screenZ);
    RwIm2DVertexSetIntRGBA(&ms_imf.quad[2], r, g, b, a);

    RwIm2DVertexSetScreenX(&ms_imf.quad[3], xPos + xSize);
    RwIm2DVertexSetScreenY(&ms_imf.quad[3], yPos + ySize);
    RwIm2DVertexSetScreenZ(&ms_imf.quad[3], ms_imf.screenZ);
    RwIm2DVertexSetIntRGBA(&ms_imf.quad[3], r, g, b, a);

    RwIm2DRenderPrimitive_BUGFIX(rwPRIMTYPETRISTRIP, ms_imf.quad, 4);
}

void CPostEffects::DrawQuadSetUVs(RwReal u1, RwReal v1, RwReal u2, RwReal v2, RwReal u3, RwReal v3, RwReal u4,
                                  RwReal v4)
{
    RwIm2DVertexSetU(&ms_imf.quad[0], u1, ms_imf.recipCameraZ);
    RwIm2DVertexSetV(&ms_imf.quad[0], v1, ms_imf.recipCameraZ);
    RwIm2DVertexSetU(&ms_imf.quad[1], u2, ms_imf.recipCameraZ);
    RwIm2DVertexSetV(&ms_imf.quad[1], v2, ms_imf.recipCameraZ);
    RwIm2DVertexSetU(&ms_imf.quad[2], u4, ms_imf.recipCameraZ);
    RwIm2DVertexSetV(&ms_imf.quad[2], v4, ms_imf.recipCameraZ);
    RwIm2DVertexSetU(&ms_imf.quad[3], u3, ms_imf.recipCameraZ);
    RwIm2DVertexSetV(&ms_imf.quad[3], v3, ms_imf.recipCameraZ);
}

void CPostEffects::DrawQuadSetPixelUVs(RwReal u1, RwReal v1, RwReal u2, RwReal v2, RwReal u3, RwReal v3, RwReal u4,
                                       RwReal v4)
{
    RwReal oosx = 1.0f / ms_imf.sizeDrawBufferX;
    RwReal oosy = 1.0f / ms_imf.sizeDrawBufferY;
    DrawQuadSetUVs(u1 * oosx, v1 * oosy, u2 * oosx, v2 * oosy, u3 * oosx, v3 * oosy, u4 * oosx, v4 * oosy);
}

void CPostEffects::DrawQuadSetDefaultUVs()
{
    DrawQuadSetUVs(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
}

void CPostEffects::Close()
{
    RwRasterDestroy(m_pGrainRaster);
    if (pRasterFrontBuffer)
    {
        RwRasterDestroy(pRasterFrontBuffer);
        pRasterFrontBuffer = NULL;
    }
}

void CPostEffects::ScriptResetForEffects()
{
    m_bNightVision = false;
    m_bInfraredVision = false;
    m_bHeatHazeFX = false;
    m_bDarknessFilter = false;
    m_bCCTV = false;
    CWaterLevel::ScriptWaterFogToggle(true);
}

void CPostEffects::ScriptNightVisionSwitch(bool n)
{
    if (n != false)
    {
        m_bNightVision = true;
        m_bInfraredVision = false;
    }
    else
        m_bNightVision = false;
}

void CPostEffects::ScriptInfraredVisionSwitch(bool n)
{
    if (n != false)
    {
        m_bInfraredVision = true;
        m_bNightVision = false;
    }
    else
        m_bInfraredVision = false;
}

void CPostEffects::ScriptHeatHazeFXSwitch(bool n)
{
    m_bHeatHazeFX = n;
}

void CPostEffects::ScriptDarknessFilterSwitch(bool n, Int32 alpha)
{
    m_bDarknessFilter = n;
    if (alpha == -1)
        m_DarknessFilterAlpha = m_DarknessFilterAlphaDefault;
    else
    {
        if (alpha < 0)
            alpha = 0;
        else if (alpha > 255)
            alpha = 255;
        m_DarknessFilterAlpha = alpha;
    }
}

void CPostEffects::ScriptCCTVSwitch(bool n)
{
    m_bCCTV = n;
}
