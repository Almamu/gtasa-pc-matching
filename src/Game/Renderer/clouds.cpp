#include "clouds.h"
#include <rpworld.h>
#include <string.h>
#include "Coronas.h"
#include "specialfx.h"
#include "Draw.h"
#include "PostEffects.h"
#include "Sprite.h"
#include "weather.h"
#include "zonecull.h"
#include "../Core/Camera.h"
#include "../Core/Clock.h"
#include "../Core/Game.h"
#include "../Core/General.h"
#include "../Core/TimeCycle.h"
#include "../Effects/fx.h"
#include "../Core/player.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/lights.h"
#include "../RwStuff/setup.h"
#include "../Vehicles/Vehicle.h"

float CClouds::m_fVolumetricCloudDensity = 1.0f;
bool CClouds::m_bVolumetricCloudHeightSwitch = true;
float CClouds::m_fVolumetricCloudWindMoveFactor = 0.1f;

CRGBA CClouds::ms_colourTop;
CRGBA CClouds::ms_colourBottom;
// their implicit constructors' copies (712f80, 712f90) are this file's
CClouds::volumeClouds CClouds::ms_vc;
CClouds::movingFog CClouds::ms_mf;

static float LowCloudsX[12] = {1.0f, 0.7f, 0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 0.8f, -0.8f, 0.4f, -0.4f};
static float LowCloudsY[12] = {0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 1.0f, 0.7f, 0.4f, 0.4f, -0.8f, -0.8f};
static float LowCloudsZ[12] = {0.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.3f, 0.9f, 0.4f, 1.3f, 1.4f, 1.2f, 1.7f};

// only RenderBottomFromHeight's draft uses it so far. 8d5658, in .data here
static float RandomArray[80] = {
    0.36f, 0.12f, 0.94f, 0.34f, 0.83f, 0.75f, 0.28f, 0.1f,  0.03f, 0.85f, 0.52f, 0.92f, 0.36f, 0.83f, 0.09f, 0.26f,
    0.43f, 0.27f, 0.95f, 0.02f, 0.64f, 0.23f, 0.49f, 0.55f, 0.3f,  0.88f, 0.37f, 0.94f, 0.58f, 0.67f, 0.21f, 0.47f,
    0.38f, 0.03f, 0.26f, 0.96f, 0.74f, 0.66f, 0.99f, 0.11f, 0.85f, 0.29f, 0.58f, 0.3f,  0.3f,  0.36f, 0.39f, 0.08f,
    0.58f, 0.33f, 0.16f, 0.76f, 0.34f, 0.96f, 0.69f, 0.71f, 0.75f, 0.39f, 0.48f, 0.9f,  0.8f,  0.76f, 0.69f, 0.28f,
    0.23f, 0.29f, 0.75f, 0.72f, 0.14f, 0.73f, 0.59f, 0.35f, 0.9f,  0.18f, 0.77f, 0.04f, 0.48f, 0.37f, 0.81f, 0.67f};

static float fgMovingFogAlphaFader = 1.0f;

void CClouds::Init()
{
    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(CTxdStore::FindTxdSlot("particle"));
    gpCloudTex[0] = RwTextureRead("cloud1", NULL);
    gpCloudTex[1] = RwTextureRead("cloudmasked", NULL);
    gpMoonMask = RwTextureRead("lunar", "lunarm");
    ms_vc.pTexture[V_CLOUD_TEXTURE_1] = RwTextureRead("cloudhigh", "cloudhighm");
    CTxdStore::PopCurrentTxd();
    CloudRotation = 0.0f;
    VolumetricCloudsInit();
    MovingFogInit();
}

void CClouds::Shutdown()
{
    RwTextureDestroy(gpCloudTex[0]);
    gpCloudTex[0] = NULL;
    RwTextureDestroy(gpCloudTex[1]);
    gpCloudTex[1] = NULL;
    RwTextureDestroy(ms_vc.pTexture[V_CLOUD_TEXTURE_1]);
    ms_vc.pTexture[V_CLOUD_TEXTURE_1] = NULL;
}

void CClouds::Update()
{
    float AngleDiff = TheCamera.Orientation - 0.85f;

    CloudRotation += CMaths::Sin(AngleDiff) * 0.001f * CWeather::Wind;

    IndividualRotation += 60.0f * (CTimer::GetTimeStep() * CWeather::Wind * 0.5f + 0.3f);
}

static float StarCoorsX[9] = {0.0f, 0.05f, 0.13f, 0.4f, 0.7f, 0.6f, 0.27f, 0.55f, 0.75f};
static float StarCoorsY[9] = {0.0f, 0.45f, 0.9f, 1.0f, 0.85f, 0.52f, 0.48f, 0.35f, 0.2f};
static float StarSizes[9] = {1.0f, 1.4f, 0.9f, 1.0f, 0.6f, 1.5f, 1.3f, 1.0f, 0.8f};
static UInt8 BowRed[6] = {30, 30, 30, 10, 0, 15};
static UInt8 BowGreen[6] = {0, 15, 30, 30, 0, 0};
static UInt8 BowBlue[6] = {0, 0, 0, 10, 30, 30};

void CClouds::Render()
{
    static RwImVertexIndex LTrailIndices[2] = {0, 1};

    Int32 MoonBrightNess;
    RwV3d ScreenCoors;
    float ScaleX, ScaleY;

    if (!CGame::CanSeeOutSideFromCurrArea())
        return;

    CCoronas::SunBlockedByClouds = false;

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);

    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);

    CSprite::InitSpriteBuffer();

    MoonBrightNess = ABS(CClock::GetMinutesSinceMidnight() - 220.0f);
    if (MoonBrightNess < 220)
    {
        MoonBrightNess = 220 - MoonBrightNess;
        MoonBrightNess *= (1.0f - MAX(CWeather::CloudCoverage, CWeather::Foggyness));

        if (MoonBrightNess > 0)
        {
            CVector Coors(0.0f, -100.0f, 15.0f);
            Coors += TheCamera.GetPosition();

            if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
            {
                const float RecipZ = 1.0f / CDraw::GetFarClipZ();
                float LunarCycle = CClock::GetGameClockDays() / 31.0f;

                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
                RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);

                CSprite::RenderOneXLUSprite(ScreenCoors.x, ScreenCoors.y, CDraw::GetFarClipZ(),
                                            (4.0f + CCoronas::MoonSize * 2.0f) * ScaleX,
                                            (4.0f + CCoronas::MoonSize * 2.0f) * ScaleY, 0, 0, 0, 255,
                                            1.0f / CDraw::GetFarClipZ(), 255, 0, 0);

                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(gpMoonMask));
                RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);

                float ShadowTravelX = ScaleX * (4.0f + CCoronas::MoonSize * 2.0f) * 2.7f * 2.0f;
                LunarCycle = (LunarCycle - 0.5f) * ShadowTravelX;
                float ShadowTravelY = ScaleY * (4.0f + CCoronas::MoonSize * 2.0f) * 0.70000005f;

                CSprite::RenderOneXLUSprite(ScreenCoors.x + LunarCycle, ScreenCoors.y + ShadowTravelY,
                                            CDraw::GetFarClipZ(), ScaleX * (4.0f + CCoronas::MoonSize * 2.0f) * 1.7f,
                                            ScaleY * (4.0f + CCoronas::MoonSize * 2.0f) * 1.7f, 0, 0, 0, 0,
                                            1.0f / CDraw::GetFarClipZ(), 255, 0, 0);

                RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDDESTALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);

                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER,
                                 RwTextureGetRaster(gpCoronaTexture[CCoronas::CORONATYPE_MOON]));

                CSprite::RenderOneXLUSprite(
                    ScreenCoors.x, ScreenCoors.y, CDraw::GetFarClipZ(), (4.0f + CCoronas::MoonSize * 2.0f) * ScaleX,
                    (4.0f + CCoronas::MoonSize * 2.0f) * ScaleY, MoonBrightNess, MoonBrightNess, MoonBrightNess * 0.85f,
                    255, 1.0f / CDraw::GetFarClipZ(), 255, 0, 0);

                RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDONE);
            }
        }
    }

    Int32 StarsBrightNess, ThisStarsBrightNess;
    if (CClock::ms_nGameClockHours >= 22 || CClock::ms_nGameClockHours <= 5)
    {
        if (CClock::ms_nGameClockHours > 22 || CClock::ms_nGameClockHours < 5)
            StarsBrightNess = 255;
        else if (CClock::ms_nGameClockHours == 22)
            StarsBrightNess = 255 * CClock::ms_nGameClockMinutes / 60;
        else
            StarsBrightNess = 255 * (60 - CClock::ms_nGameClockMinutes) / 60;

        if (StarsBrightNess)
        {
            StarsBrightNess *= (1.0f - MAX(CWeather::CloudCoverage, CWeather::Foggyness));

            RwRenderStateSet(rwRENDERSTATETEXTURERASTER,
                             RwTextureGetRaster(gpCoronaTexture[CCoronas::CORONATYPE_SHINYSTAR]));

            // eleven stars from nine positions: the last two mirror the first two to the other side
            for (Int32 Stars = 0; Stars < 11; Stars++)
            {
                CVector Coors(100.0f, 0.0f, 10.0f);
                if (Stars >= 9)
                    Coors.x = -100.0f;
                Coors += TheCamera.GetPosition();

                Coors.y += StarCoorsX[Stars % 9] * -90.0f;
                Coors.z += StarCoorsY[Stars % 9] * 80.0f;

                if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
                {
                    const float RecipZ = 1.0f / ScreenCoors.z;
                    ThisStarsBrightNess = StarsBrightNess * (1.0f - (CGeneral::GetRandomNumber() & 31) * 0.015f);
                    CSprite::RenderBufferedOneXLUSprite(ScreenCoors.x, ScreenCoors.y, ScreenCoors.z,
                                                        StarSizes[Stars % 9] * 0.8f * ScaleX,
                                                        StarSizes[Stars % 9] * 0.8f * ScaleY, ThisStarsBrightNess,
                                                        ThisStarsBrightNess, ThisStarsBrightNess, 255, RecipZ, 255);
                }
            }

            // y is -0.0f in the original: the DWARF gives the inlined constructor's y (line 517) the constant 0x80000000,
            // where the loop's (line 485) has 0x0, so -0.0f + the camera's y folds away (#454). Whether it was written
            // -0.0f or as an expression that folds to it can't be told from the binary
            CVector Coors(100.0f, -0.0f, 10.0f);
            Coors += TheCamera.GetPosition();
            Coors.y += -90.0f;
            Coors.z += 0.0f;

            ThisStarsBrightNess = StarsBrightNess * ((CGeneral::GetRandomNumber() & 127) * 0.0015625f + 0.5f);

            if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
            {
                const float RecipZ = 1.0f / ScreenCoors.z;
                CSprite::RenderOneXLUSprite(ScreenCoors.x, ScreenCoors.y, ScreenCoors.z, ScaleX * 5.0f, ScaleY * 5.0f,
                                            ThisStarsBrightNess, ThisStarsBrightNess, ThisStarsBrightNess, 255, RecipZ,
                                            255, 0, 0);
            }

            CSprite::FlushSpriteBuffer();
        }
    }

    const float Cloudness = 1.0f - MAX(CWeather::ExtraSunnyness, MAX(CWeather::Foggyness, CWeather::CloudCoverage));
    const UInt8 CloudRed = CTimeCycle::GetLowCloudsRed() * Cloudness;
    const UInt8 CloudGreen = CTimeCycle::GetLowCloudsGreen() * Cloudness;
    const UInt8 CloudBlue = CTimeCycle::GetLowCloudsBlue() * Cloudness;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(gpCloudTex[0]));

    ms_cameraRoll = TheCamera.GetRoll();

    for (Int32 C = 0; C < 12; C++)
    {
        CVector Coors = TheCamera.GetPosition();
        Coors.x += LowCloudsX[C] * 800.0f;
        Coors.y += LowCloudsY[C] * 800.0f;
        Coors.z = LowCloudsZ[C] * 60.0f + 40.0f;

        if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
        {
            const float RecipZ = 1.0f / ScreenCoors.z;
            CSprite::RenderBufferedOneXLUSprite_Rotate_Dimension(ScreenCoors.x, ScreenCoors.y, ScreenCoors.z,
                                                                 ScaleX * 320.0f, ScaleY * 40.0f, CloudRed, CloudGreen,
                                                                 CloudBlue, 255, RecipZ, ms_cameraRoll, 255);
        }
    }
    CSprite::FlushSpriteBuffer();

    if (CWeather::Rainbow != 0.0f)
    {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER,
                         RwTextureGetRaster(gpCoronaTexture[CCoronas::CORONATYPE_SHINYSTAR]));

        for (Int32 Bit = 0; Bit < 6; Bit++)
        {
            CVector Coors(Bit * 1.5f, 100.0f, 5.0f);
            Coors += TheCamera.GetPosition();

            if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
            {
                const float RecipZ = 1.0f / ScreenCoors.z;
                CSprite::RenderBufferedOneXLUSprite(ScreenCoors.x, ScreenCoors.y, ScreenCoors.z, ScaleX * 2.0f,
                                                    ScaleY * 50.0f, BowRed[Bit] * CWeather::Rainbow,
                                                    BowGreen[Bit] * CWeather::Rainbow, BowBlue[Bit] * CWeather::Rainbow,
                                                    255, RecipZ, 255);
            }
        }
        CSprite::FlushSpriteBuffer();
    }

    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);

    if (CClock::GetGameClockHours() < 5 && IsExtraSunny(CWeather::OldWeatherType) &&
        IsExtraSunny(CWeather::NewWeatherType))
    {
        // a shooting star for 800 ms of every 8.192 s, its path picked by which period it is
        Int32 StarTime = CTimer::GetTimeInMilliseconds() & 8191;
        Int32 StarType = (CTimer::GetTimeInMilliseconds() >> 13) & 63;

        if (StarTime < 800)
        {
            CVector Coors = TheCamera.GetPosition();
            CVector Dir((StarType % 7 - 3) * 0.1f, (StarType % 8 - 4) * 0.1f, 1.0f);
            Dir.Normalise();
            CVector CoorsOffset(StarType % 9 - 5, StarType % 10 - 5, 0.1f);
            CoorsOffset.Normalise();
            Coors += CoorsOffset * 1000.0f;

            float AlongLine1 = (400 - StarTime) * 2.0f;
            float AlongLine2 = (400 - StarTime) * 2.0f + 50.0f;
            CVector Coors1 = Coors + AlongLine1 * Dir;
            CVector Coors2 = Coors + AlongLine2 * Dir;

            RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[0], 255, 255, 255, 225);
            RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[0], Coors1.x, Coors1.y, Coors1.z);
            RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[1], 255, 255, 255, 0);
            RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[1], Coors2.x, Coors2.y, Coors2.z);

            if (RwIm3DTransform(TempVertexBuffer.m_3d, 2, NULL, rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPEPOLYLINE, LTrailIndices, 2);
                RwIm3DEnd();
            }
        }
    }
}

void CClouds::SetUpOneSkyPoly(CVector Coors1, CVector Coors2, CVector Coors3, CVector Coors4, UInt8 R_1and2,
                              UInt8 G_1and2, UInt8 B_1and2, UInt8 R_3and4, UInt8 G_3and4, UInt8 B_3and4)
{
    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], R_1and2, G_1and2, B_1and2, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], Coors1.x, Coors1.y, Coors1.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], R_1and2, G_1and2, B_1and2, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], Coors2.x, Coors2.y, Coors2.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], R_3and4, G_3and4, B_3and4, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], Coors3.x, Coors3.y, Coors3.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 0.0f);

    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], R_3and4, G_3and4, B_3and4, 255);
    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], Coors4.x, Coors4.y, Coors4.z);
    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 0.0f);
    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 0.0f);

    TempBufferRenderIndexList[TempBufferIndicesStored + 0] = TempBufferVerticesStored + 0;
    TempBufferRenderIndexList[TempBufferIndicesStored + 1] = TempBufferVerticesStored + 2;
    TempBufferRenderIndexList[TempBufferIndicesStored + 2] = TempBufferVerticesStored + 1;
    TempBufferRenderIndexList[TempBufferIndicesStored + 3] = TempBufferVerticesStored + 1;
    TempBufferRenderIndexList[TempBufferIndicesStored + 4] = TempBufferVerticesStored + 2;
    TempBufferRenderIndexList[TempBufferIndicesStored + 5] = TempBufferVerticesStored + 3;

    TempBufferIndicesStored += 6;
    TempBufferVerticesStored += 4;
}

// Triage (tri3, 2026-11-13): region, M. As ch5's note below: the first difference (+30e) is the first poly's region
// break, 6 nodes later in the original; the missing #615 nodes are what's left to find.
// Draft, but outside #ifdef NONMATCHING: cl only emits the inline copies of CTimeCycle::GetBelowHorizonGreyRed, Green
// and Blue (712f50-712f70) for this function, so the matching build compiles it. Its asm is still what's linked
// (2026-11-11-1551).
// Draft: 1947 bytes differ, all of it the order of the same instructions. The frame (0x64), every stack slot and the
// instructions between each pair of calls are the original's, counted by kind, since ch5 (2026-11-13) wrote the two
// vectors the original keeps on the x87 stack as the expressions they are at each use: Right * 1.4f (no Right =
// Right * 1.4f, which gave Right new slots and a 0x84 frame, and no local for it either, 2600 bytes) and -Forward
// (-Forward + Right * 1.4f where Android has Right - Forward: the original negates Forward once, three fchs, and adds).
// cl keeps both across the calls because SetUpOneSkyPoly is defined above and uses no x87 register.
// What's left is the scheduler: from the grey colour on, the function is one block, scheduled in regions of 82 nodes
// counted from the block's start, and the original's regions start 6 nodes later than ours in the first poly (its
// second argument's last fxch, 71495c, starts a region there, and ends one here), so the integer instructions of the
// colour arguments are woven in four x87 instructions earlier. The nodes that differ are C2's #615 pseudo-instructions
// (the float copies it drops: two for each constructor an operator returns through), not instructions. A probe that
// adds six of them to the first poly's last argument (* 1.0f six times) moves the first difference from +30e to +48c,
// so the later polys are short of some too. Not found: the natural form that has them. Tried without a change of
// bytes: 1.4f * Right, 30.0f * (...), (...) * 30.0f + Center, Forward + Right * 1.4f, CVector(Right * 1.4f), the grey
// sums as products; and further off: Right * 1.4f + -Forward (1901 bytes, but 0xe3d of code), Right built already
// scaled, CVector(Right.x * 1.4f, Right.y * 1.4f, 0.0f) at each use.
// The clamp is Min(1.0f, ...) and Max(0.0f, ...), Android's arguments the other way round: the original stores the
// height ratio and compares the constant with it (fld 1.0; fcomp [esp+10]), as cl does for this order, and it reads
// the camera's position again for it where Android reads Center.z.
void CClouds::RenderSkyPolys()
{
    // this build's: no downConst, and no test of the player's height, vehicle or jetpack for the last poly, which it
    // always draws; and the bands are 0.1 and 0.3 deep where Android's are 0.05 and 0.15
    CVector VertexCoors;
    CVector Forward = TheCamera.GetForward();
    Forward.z = 0.0f;
    Forward.Normalise();
    CVector Right(Forward.y, -Forward.x, 0.0f);
    CVector Center = TheCamera.GetPosition();

    CRGBA InterpolatedGreyColour;
    float I = CMaths::Max(0.0f, CMaths::Min(1.0f, (TheCamera.GetPosition().z - 25.0f) / 80.0f));
    I = CMaths::Max(I, CWeather::Foggyness);
    InterpolatedGreyColour.red = CMaths::MultNorm(CTimeCycle::GetBelowHorizonGreyRed(), (1.0f - I)) +
                                 CMaths::MultNorm(CTimeCycle::GetFogRed(), I);
    InterpolatedGreyColour.green = CMaths::MultNorm(CTimeCycle::GetBelowHorizonGreyGreen(), (1.0f - I)) +
                                   CMaths::MultNorm(CTimeCycle::GetFogGreen(), I);
    InterpolatedGreyColour.blue = CMaths::MultNorm(CTimeCycle::GetBelowHorizonGreyBlue(), (1.0f - I)) +
                                  CMaths::MultNorm(CTimeCycle::GetFogBlue(), I);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);

    TempBufferIndicesStored = 0;
    TempBufferVerticesStored = 0;

    SetUpOneSkyPoly(Center + (Forward - Right * 1.4f + CVector(0.0f, 0.0f, 0.5f)) * 30.0f,
                    Center + (Right * 1.4f + Forward + CVector(0.0f, 0.0f, 0.5f)) * 30.0f, Center + (Forward - Right * 1.4f) * 30.0f,
                    Center + (Right * 1.4f + Forward) * 30.0f, CTimeCycle::GetSkyTopRed(), CTimeCycle::GetSkyTopGreen(),
                    CTimeCycle::GetSkyTopBlue(), CTimeCycle::GetFogRed(), CTimeCycle::GetFogGreen(),
                    CTimeCycle::GetFogBlue());

    SetUpOneSkyPoly(Center + (Forward - Right * 1.4f) * 30.0f, Center + (Right * 1.4f + Forward) * 30.0f,
                    Center + (Forward - Right * 1.4f - CVector(0.0f, 0.0f, 0.1f)) * 30.0f,
                    Center + (Right * 1.4f + Forward - CVector(0.0f, 0.0f, 0.1f)) * 30.0f, CTimeCycle::GetFogRed(),
                    CTimeCycle::GetFogGreen(), CTimeCycle::GetFogBlue(), CTimeCycle::GetFogRed(),
                    CTimeCycle::GetFogGreen(), CTimeCycle::GetFogBlue());

    SetUpOneSkyPoly(Center + (Forward - Right * 1.4f - CVector(0.0f, 0.0f, 0.1f)) * 30.0f,
                    Center + (Right * 1.4f + Forward - CVector(0.0f, 0.0f, 0.1f)) * 30.0f,
                    Center + (Forward - Right * 1.4f - CVector(0.0f, 0.0f, 0.3f)) * 30.0f,
                    Center + (Right * 1.4f + Forward - CVector(0.0f, 0.0f, 0.3f)) * 30.0f, CTimeCycle::GetFogRed(),
                    CTimeCycle::GetFogGreen(), CTimeCycle::GetFogBlue(), InterpolatedGreyColour.red,
                    InterpolatedGreyColour.green, InterpolatedGreyColour.blue);

    SetUpOneSkyPoly(Center + (Forward - Right * 1.4f + CVector(0.0f, 0.0f, 0.5f)) * 30.0f,
                    Center + (Right * 1.4f + Forward + CVector(0.0f, 0.0f, 0.5f)) * 30.0f,
                    Center + (-Forward - Right * 1.4f + CVector(0.0f, 0.0f, 0.5f)) * 30.0f,
                    Center + (-Forward + Right * 1.4f + CVector(0.0f, 0.0f, 0.5f)) * 30.0f, CTimeCycle::GetSkyTopRed(),
                    CTimeCycle::GetSkyTopGreen(), CTimeCycle::GetSkyTopBlue(), CTimeCycle::GetSkyTopRed(),
                    CTimeCycle::GetSkyTopGreen(), CTimeCycle::GetSkyTopBlue());

    SetUpOneSkyPoly(Center + (Forward - Right * 1.4f - CVector(0.0f, 0.0f, 0.3f)) * 30.0f,
                    Center + (Right * 1.4f + Forward - CVector(0.0f, 0.0f, 0.3f)) * 30.0f,
                    Center + (-Forward - Right * 1.4f - CVector(0.0f, 0.0f, 0.3f)) * 30.0f,
                    Center + (-Forward + Right * 1.4f - CVector(0.0f, 0.0f, 0.3f)) * 30.0f, InterpolatedGreyColour.red,
                    InterpolatedGreyColour.green, InterpolatedGreyColour.blue, InterpolatedGreyColour.red,
                    InterpolatedGreyColour.green, InterpolatedGreyColour.blue);

    CBrightLights::RenderOutGeometryBuffer();
}

// Android's, but this build's clouds are the time cycle's colour unscaled, the alpha unscaled, 28 of them and not 16,
// the random array is read modulo its size, the height alpha is an if/else, and the highlights are MIN(255.0f, c). The
// lift needs the literal 190.0f: with LayerTopHeight cl subtracts the 10.0f first, either way round.
// The first loop builds its vectors with constructors where Android assigns members: Coors from a temporary (the
// original builds it at esp+3c and copies it to esp+48), and Offset1 and Offset2 with their zero members, which is
// what leaves Coors.x - Offset1.x shared by two vertices and the other three sums computed twice.
void CClouds::RenderBottomFromHeight()
{
    Int32 i, Alpha2;
    float OurWindShift, HeightDiff, Distance, VecToY, VecToX, CloudSize;
    CVector Offset1, Offset2, Coors;

    Int32 CloudsR = CTimeCycle::GetFluffyCloudsBottomRed();
    Int32 CloudsG = CTimeCycle::GetFluffyCloudsBottomGreen();
    Int32 CloudsB = CTimeCycle::GetFluffyCloudsBottomBlue();

    Int32 CloudsR_Highlight = MIN(255.0f, CTimeCycle::GetFluffyCloudsBottomRed() * 2.0f + 20.0f);
    Int32 CloudsG_Highlight = MIN(255.0f, CTimeCycle::GetFluffyCloudsBottomGreen() * 1.5f);
    Int32 CloudsB_Highlight = MIN(255.0f, CTimeCycle::GetFluffyCloudsBottomBlue() * 1.5f);

    if (TheCamera.GetPosition().z < -90.0f)
        return;

    float LayerLowerHeight = 160.0f;
    float LayerTopHeight = 190.0f;

    float HeightLift = (TheCamera.GetPosition().z - 190.0f - 10.0f) * 0.3f;
    if (HeightLift > 0.0f)
    {
        LayerLowerHeight += HeightLift;
        LayerTopHeight += HeightLift;
    }

    static float WindShift;
    WindShift += CWeather::Wind * CTimer::GetTimeStep() * 0.25f;

    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, RwTextureGetRaster(gpCloudTex[1]));

    Int32 Alpha;

    Alpha2 = CTimeCycle::GetCloudAlpha();

    if (Alpha2 != 0)
    {
        TempBufferIndicesStored = 0;
        TempBufferVerticesStored = 0;

        for (i = 0; i < 28; i++)
        {
            OurWindShift = WindShift * (RandomArray[(i + 6) % 80] * 0.5f + 1.0f);

            VecToX = RandomArray[i % 80] * 512.0f + OurWindShift - TheCamera.GetPosition().x;
            VecToY = RandomArray[(i + 1) % 80] * 512.0f + OurWindShift - TheCamera.GetPosition().y;

            VecToX -= ((Int32)VecToX & ~511) + 256;
            VecToY -= ((Int32)VecToY & ~511) + 256;

            Coors = CVector(TheCamera.GetPosition().x + VecToX, TheCamera.GetPosition().y + VecToY,
                            LayerLowerHeight + (LayerTopHeight - LayerLowerHeight) * RandomArray[(i + 2) % 80]);

            HeightDiff = Coors.z - TheCamera.GetPosition().z;
            if (HeightDiff > 0.0f)
                Alpha = (1.0f - HeightDiff / 250.0f) * Alpha2;
            else
                Alpha = Alpha2;

            if (Alpha > 0)
            {
                Distance = MAX(ABS(TheCamera.GetPosition().x - Coors.x), ABS(TheCamera.GetPosition().y - Coors.y));
                Distance = Distance / 256.0f;

                if (Distance > 0.75f)
                {
                    Alpha = (1.0f - (Distance - 0.75f) * 4.0f) * Alpha;
                }
                if (Alpha > 0)
                {
                    Offset1 = CVector(RandomArray[(i + 3) % 80] * 100.0f + 60.0f, 0.0f, 0.0f);
                    Offset2 = CVector(0.0f, RandomArray[(i + 4) % 80] * 100.0f + 60.0f, 0.0f);

                    TempBufferRenderIndexList[TempBufferIndicesStored + 0] = TempBufferVerticesStored + 2;
                    TempBufferRenderIndexList[TempBufferIndicesStored + 1] = TempBufferVerticesStored + 1;
                    TempBufferRenderIndexList[TempBufferIndicesStored + 2] = TempBufferVerticesStored + 0;
                    TempBufferRenderIndexList[TempBufferIndicesStored + 3] = TempBufferVerticesStored + 2;
                    TempBufferRenderIndexList[TempBufferIndicesStored + 4] = TempBufferVerticesStored + 3;
                    TempBufferRenderIndexList[TempBufferIndicesStored + 5] = TempBufferVerticesStored + 1;

                    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], CloudsR_Highlight,
                                        CloudsG_Highlight, CloudsB_Highlight, Alpha);
                    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0],
                                       Coors.x - Offset1.x + Offset2.x, Coors.y - Offset1.y + Offset2.y, Coors.z);

                    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], CloudsR, CloudsG, CloudsB,
                                        Alpha);
                    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1],
                                       Coors.x + Offset1.x + Offset2.x, Coors.y + Offset1.y + Offset2.y, Coors.z);

                    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], CloudsR, CloudsG, CloudsB,
                                        Alpha);
                    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2],
                                       Coors.x - Offset1.x - Offset2.x, Coors.y - Offset1.y - Offset2.y, Coors.z);

                    RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], CloudsR, CloudsG, CloudsB,
                                        Alpha);
                    RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3],
                                       Coors.x + Offset1.x - Offset2.x, Coors.y + Offset1.y - Offset2.y, Coors.z);

                    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);
                    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 0], 0.0f);
                    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 0.0f);
                    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 1], 1.0f);
                    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 1.0f);
                    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 2], 0.0f);
                    RwIm3DVertexSetU(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 1.0f);
                    RwIm3DVertexSetV(&TempVertexBuffer.m_3d[TempBufferVerticesStored + 3], 1.0f);

                    TempBufferIndicesStored += 6;
                    TempBufferVerticesStored += 4;
                }
            }
        }

        if (TempBufferIndicesStored != 0)
        {
            if (RwIm3DTransform(TempVertexBuffer.m_3d, TempBufferVerticesStored, NULL,
                                rwIM3D_VERTEXUV | rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA))
            {
                RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, TempBufferRenderIndexList, TempBufferIndicesStored);
                RwIm3DEnd();
            }
        }

        TempBufferIndicesStored = 0;
        TempBufferVerticesStored = 0;
    }

    CSprite::InitSpriteBuffer();

    if (Alpha2 > 0)
    {
        static float FluffyCloudsY[30] = {54.0f,  105.0f, 203.0f, 65.0f,  213.0f, 154.0f, 169.0f, 54.0f,
                                          76.0f,  10.0f,  119.0f, 204.0f, 176.0f, 154.0f, 132.0f, 190.0f,
                                          200.0f, 37.0f,  193.0f, 154.0f, 71.0f,  111.0f, 234.0f, 12.0f,
                                          195.0f, 165.0f, 104.0f, 94.0f,  23.0f,  222.0f};
        static float FluffyCloudsX[30] = {100.0f, 50.0f,  156.0f, 123.0f, 232.0f, 12.0f,  76.0f,  203.0f,
                                          164.0f, 120.0f, 64.0f,  164.0f, 94.0f,  195.0f, 125.0f, 71.0f,
                                          243.0f, 123.0f, 176.0f, 65.0f,  132.0f, 54.0f,  94.0f,  12.0f,
                                          234.0f, 167.0f, 165.0f, 200.0f, 100.0f, 40.0f};

        for (Int32 C = 0; C < 30; C++)
        {
            VecToX = FluffyCloudsX[C] + WindShift * 0.5f - TheCamera.GetPosition().x;
            VecToY = FluffyCloudsY[C] + WindShift * 0.5f - TheCamera.GetPosition().y;

            VecToX -= ((Int32)VecToX & ~255) + 128;
            VecToY -= ((Int32)VecToY & ~255) + 128;

            Coors.x = TheCamera.GetPosition().x + VecToX;
            Coors.y = TheCamera.GetPosition().y + VecToY;
            Coors.z = LayerLowerHeight + (LayerTopHeight - LayerLowerHeight) * RandomArray[C % 80];

            Alpha = (1.0f - ABS(TheCamera.GetPosition().z - Coors.z) / 250.0f) * Alpha2;
            if (Alpha > 0)
            {
                CloudSize = (RandomArray[(C + 1) % 80] + 1.0f) * 12.0f;

                Distance = MAX(ABS(TheCamera.GetPosition().x - Coors.x), ABS(TheCamera.GetPosition().y - Coors.y));
                Distance = Distance / 128.0f;
                Distance = MIN(Distance, 1.0f);
                if (Distance > 0.75f)
                    Alpha = (1.0f - (Distance - 0.75f) * 4.0f) * Alpha;

                if (Distance > 0.05f)
                {
                    if (Distance < 0.1f)
                        Alpha = (Distance - 0.05f) * 20.0f * Alpha;

                    CVector ScreenCoors;
                    float ScaleX, ScaleY;
                    if (CSprite::CalcScreenCoors(Coors, &ScreenCoors, &ScaleX, &ScaleY, false, true))
                    {
                        const float RecipZ = 1.0f / ScreenCoors.z;
                        CSprite::RenderBufferedOneXLUSprite(ScreenCoors.x, ScreenCoors.y, ScreenCoors.z,
                                                            ScaleX * CloudSize, ScaleY * CloudSize, CloudsR, CloudsG,
                                                            CloudsB, 256, RecipZ, Alpha);
                    }
                }
            }
        }
    }
    CSprite::FlushSpriteBuffer();

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
}

void CClouds::VolumetricCloudsInit()
{
    float sizeX = 1.0f;
    float sizeY = 1.0f;
    float sizeZ = 1.0f;

    float halfSizeX = sizeX * 0.5f;
    float halfSizeY = sizeY * 0.5f;
    float halfSizeZ = sizeZ * 0.5f;

    Int32 n = 0;

    // quad facing y
    ms_vc.quadNormal[0].x = 0.0f;
    ms_vc.quadNormal[0].y = 1.0f;
    ms_vc.quadNormal[0].z = 0.0f;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = 0.0f;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    // quad facing z
    ms_vc.quadNormal[1].x = 0.0f;
    ms_vc.quadNormal[1].y = 0.0f;
    ms_vc.quadNormal[1].z = 1.0f;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = -halfSizeX;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = 0.0f;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    // quad facing x
    ms_vc.quadNormal[2].x = 1.0f;
    ms_vc.quadNormal[2].y = 0.0f;
    ms_vc.quadNormal[2].z = 0.0f;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 0.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 1.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    ms_vc.modelX[n] = 0.0f;
    ms_vc.modelY[n] = -halfSizeY;
    ms_vc.modelZ[n] = -halfSizeZ;
    ms_vc.modelU[n] = 0.0f;
    ms_vc.modelV[n] = 1.0f;
    n++;

    for (Int32 i = 0; i < NUM_VOLUMETRIC_CLOUDS; i++)
    {
        ms_vc.bUsed[i] = false;
        ms_vc.bJustCreated[i] = false;
    }
}

Int32 CClouds::VolumetricClouds_GetFirstFreeSlot()
{
    for (Int32 i = 0; i < m_VolumetricCloudsUsedNum; i++)
    {
        if (!ms_vc.bUsed[i])
            return i;
    }
    return -1;
}

void CClouds::VolumetricClouds_Delete(Int32 id)
{
    if (id < 0)
        id = 0;
    if (id > NUM_VOLUMETRIC_CLOUDS - 1)
        id = NUM_VOLUMETRIC_CLOUDS - 1;

    ms_vc.bUsed[id] = false;
    ms_vc.bJustCreated[id] = false;
}

Int32 CClouds::VolumetricClouds_Create(CVector *pPos)
{
    float fSizeFactor = CGeneral::GetRandomNumberInRange(1.0f, 5.0f);

    float minRandomSizeX = 20.0f * fSizeFactor;
    float maxRandomSizeX = 100.0f * fSizeFactor;

    float minRandomSizeY = 20.0f * fSizeFactor;
    float maxRandomSizeY = 100.0f * fSizeFactor;

    float minRandomSizeZ = 20.0f * fSizeFactor;
    float maxRandomSizeZ = 40.0f * fSizeFactor;

    if (pPos)
    {
        CVector pos = *pPos;
        Int32 numCloudModelsPerCloud = 5;
        Int32 randomPositionShift = fSizeFactor * 3.0f;

        for (Int32 n = 0; n < numCloudModelsPerCloud; n++)
        {
            Int32 i = VolumetricClouds_GetFirstFreeSlot();
            if (i == -1)
                return -1;

            ms_vc.bUsed[i] = true;
            ms_vc.bJustCreated[i] = true;

            ms_vc.alpha[i] = CGeneral::GetRandomNumberInRange(36, 128);

            ms_vc.size[i].x = CGeneral::GetRandomNumberInRange(minRandomSizeX, maxRandomSizeX);
            ms_vc.size[i].y = CGeneral::GetRandomNumberInRange(minRandomSizeY, maxRandomSizeY);
            ms_vc.size[i].z = CGeneral::GetRandomNumberInRange(minRandomSizeZ, maxRandomSizeZ);

            ms_vc.pos[i].x = pos.x + CGeneral::GetRandomNumberInRange(-randomPositionShift, randomPositionShift);
            ms_vc.pos[i].y = pos.y + CGeneral::GetRandomNumberInRange(-randomPositionShift, randomPositionShift);
            ms_vc.pos[i].z = pos.z + CGeneral::GetRandomNumberInRange(-randomPositionShift, randomPositionShift);

            // FAKEMATCH (#798): Android copies the whole vector, which here keeps
            // &ms_vc.pos[i] in a register and spills n
            pos.x = ms_vc.pos[i].x;
            pos.y = ms_vc.pos[i].y;
            pos.z = ms_vc.pos[i].z;
        }
    }
    else
    {
        float maxRandomDistanceX = m_fVolumetricCloudMaxDistance;
        float maxRandomDistanceY = m_fVolumetricCloudMaxDistance;
        // the global again, not maxRandomDistanceX as Android has: the asm loads it three times
        float maxRandomDistanceZ = m_fVolumetricCloudMaxDistance * 0.25f;

        CVector posMain = TheCamera.GetPosition();

        for (Int32 i = 0; i < NUM_VOLUMETRIC_CLOUDS; i++)
        {
            ms_vc.bUsed[i] = true;
            ms_vc.bJustCreated[i] = true;

            ms_vc.alpha[i] = CGeneral::GetRandomNumberInRange(36, 128);

            ms_vc.size[i].x = CGeneral::GetRandomNumberInRange(minRandomSizeX, maxRandomSizeX);
            ms_vc.size[i].y = CGeneral::GetRandomNumberInRange(minRandomSizeY, maxRandomSizeY);
            ms_vc.size[i].z = CGeneral::GetRandomNumberInRange(minRandomSizeZ, maxRandomSizeZ);

            ms_vc.pos[i].x = posMain.x + CGeneral::GetRandomNumberInRange(-maxRandomDistanceX, maxRandomDistanceX);
            ms_vc.pos[i].y = posMain.y + CGeneral::GetRandomNumberInRange(-maxRandomDistanceY, maxRandomDistanceY);
            ms_vc.pos[i].z = posMain.z + CGeneral::GetRandomNumberInRange(-maxRandomDistanceZ, maxRandomDistanceZ);
        }
    }

    return -1;
}

float CClouds::VolumetricCloudsGetMaxDistance()
{
    // not Android's CMaths::Min(farPlane, 600.0f): the asm loads 600 first and keeps a copy of farPlane
    float maxDistance = 600.0f;
    float farPlane = RwCameraGetFarClipPlane(Scene.camera);

    if (farPlane < maxDistance)
        maxDistance = farPlane;

    return maxDistance;
}

// Android's, but for this build's fade: fDist is worked out ahead of the test that uses it, the fade's own test is the
// other way round (no alpha left or past the far distance first, and the sum in the else), and a full buffer is only
// n == maxImmediateModeVerticesAvailable, as in MovingFogRender. With those the loop's registers are the original's,
// and so is Android's posCreate += pVehicle->GetPosition(): the address goes in esi in each arm of GetPosition, which
// keeps cl from folding the two arms into lea / jne / lea, and the call is laid out once in each.
void CClouds::VolumetricCloudsRender()
{
    if (CGame::currArea != AREA_MAIN_MAP || FindPlayerPed(-1)->GetAreaCode() != AREA_MAIN_MAP)
        return;

    FxQuality_e fxq = g_fx.GetFxQuality();

    m_fVolumetricCloudDensity = 1.0f;
    if (fxq == FX_QUALITY_MEDIUM)
        m_fVolumetricCloudDensity = 0.66f;
    if (fxq == FX_QUALITY_LOW)
        m_fVolumetricCloudDensity = 0.5f;

    m_VolumetricCloudsUsedNum = m_fVolumetricCloudDensity * NUM_VOLUMETRIC_CLOUDS;
    if (m_VolumetricCloudsUsedNum <= 0)
        return;
    if (m_VolumetricCloudsUsedNum > NUM_VOLUMETRIC_CLOUDS)
        m_VolumetricCloudsUsedNum = NUM_VOLUMETRIC_CLOUDS;

    m_fVolumetricCloudMaxDistance = VolumetricCloudsGetMaxDistance();

    CVector posCamera = TheCamera.GetPosition();
    static CVector gPosLastCamera;

    static float gfVolumetricCloudFader = 0.0f;

    if (m_bVolumetricCloudHeightSwitch)
    {
        if (posCamera.z < 220.0f)
        {
            gfVolumetricCloudFader += CTimer::GetTimeStep() * 4.0f;
            if (gfVolumetricCloudFader >= 255.0f)
            {
                gfVolumetricCloudFader = 255.0f;
                return;
            }
        }
        else
        {
            gfVolumetricCloudFader -= CTimer::GetTimeStep() * 4.0f;
            if (gfVolumetricCloudFader < 0.0f)
                gfVolumetricCloudFader = 0.0f;
        }
    }
    else
    {
        gfVolumetricCloudFader = 0.0f;
    }

    CPostEffects::ImmediateModeRenderStatesStore();
    CPostEffects::ImmediateModeRenderStatesSet();

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);

    RwTexture *pTexture = ms_vc.pTexture[V_CLOUD_TEXTURE_1];
    RwRaster *pRaster = RwTextureGetRaster(pTexture);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pRaster);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);

    RwUInt32 transformFlags = rwIM3D_VERTEXUV | rwIM3D_VERTEXXYZ;

    RwReal x, y, z;
    RwReal sx, sy, sz;

    CVehicle *pVehicle = FindPlayerVehicle(-1, false);

    CVector posPlayer = FindPlayerCoors(-1);
    static CVector gPosLastPlayer;

    bool bCreateCloud = false;

    if (posCamera != gPosLastCamera)
        bCreateCloud = true;
    if (posPlayer != gPosLastPlayer)
        bCreateCloud = true;

    gPosLastCamera = posCamera;
    gPosLastPlayer = posPlayer;

    if (bCreateCloud)
    {
        CVector posCreate;

        if (pVehicle)
        {
            posCreate = pVehicle->m_pMat->GetForward() * (m_fVolumetricCloudMaxDistance + 200.0f);
            posCreate += pVehicle->GetPosition();
        }
        else
        {
            posCreate = TheCamera.m_cameraMatrix.GetForward() * (m_fVolumetricCloudMaxDistance + 200.0f);
            posCreate += posCamera;
        }

        float createRandomX = 200.0f;
        float createRandomY = 200.0f;
        float createRandomZ = 50.0f;

        posCreate.x += CGeneral::GetRandomNumberInRange(-createRandomX, createRandomX);
        posCreate.y += CGeneral::GetRandomNumberInRange(-createRandomY, createRandomY);
        posCreate.z += CGeneral::GetRandomNumberInRange(-createRandomZ, createRandomZ);

        VolumetricClouds_Create(&posCreate);
    }

    Int32 intensity =
        (CTimeCycle::GetSkyTopRed() + CTimeCycle::GetSkyTopGreen() + CTimeCycle::GetSkyTopBlue() +
         CTimeCycle::GetSkyBottomRed() + CTimeCycle::GetSkyBottomGreen() + CTimeCycle::GetSkyBottomBlue()) /
        6;

    Int32 rgb = intensity + 64;
    if (rgb > 255)
        rgb = 255;

    const Int32 r = rgb;
    const Int32 g = rgb;
    const Int32 b = rgb;

    Int32 n = 0;

    Int32 maxImmediateModeVerticesAvailable = 2034;

    for (Int32 c = 0; c < m_VolumetricCloudsUsedNum; c++)
    {
        if (ms_vc.bUsed[c])
        {
            float fCloudDistance = (ms_vc.pos[c] - posCamera).Magnitude();

            ms_vc.pos[c].x += CWeather::WindDir.x * m_fVolumetricCloudWindMoveFactor;
            ms_vc.pos[c].y += CWeather::WindDir.y * m_fVolumetricCloudWindMoveFactor;

            if (!ms_vc.bJustCreated[c] && fCloudDistance > m_fVolumetricCloudMaxDistance)
            {
                VolumetricClouds_Delete(c);
                continue;
            }

            if (fCloudDistance < m_fVolumetricCloudMaxDistance ||
                fCloudDistance > m_fVolumetricCloudMaxDistance + 200.0f)
                ms_vc.bJustCreated[c] = false;

            Int32 alphaCloud = ms_vc.alpha[c];
            alphaCloud -= (Int32)gfVolumetricCloudFader;
            if (alphaCloud < 0)
                alphaCloud = 0;

            float fDist = m_fVolumetricCloudMaxDistance - 100.0f;
            if (fCloudDistance > fDist)
            {
                Int32 iAlphaOriginal = alphaCloud;
                float fAlpha = alphaCloud;

                if (alphaCloud == 0 || fCloudDistance > m_fVolumetricCloudMaxDistance)
                {
                    alphaCloud = 0;
                }
                else
                {
                    float fTemp = fCloudDistance - fDist;
                    fTemp = (m_fVolumetricCloudMaxDistance - fDist) - fTemp;
                    fAlpha = (Int32)(fTemp * fAlpha / (m_fVolumetricCloudMaxDistance - fDist));

                    alphaCloud = fAlpha;
                    if (alphaCloud < 0)
                        alphaCloud = 0;
                    if (alphaCloud > iAlphaOriginal)
                        alphaCloud = iAlphaOriginal;
                }

                if (alphaCloud == 0)
                    continue;
            }

            sx = ms_vc.size[c].x;
            sy = ms_vc.size[c].y;
            sz = ms_vc.size[c].z;
            x = ms_vc.pos[c].x;
            y = ms_vc.pos[c].y;
            z = ms_vc.pos[c].z;

            CVector cloudPos(x, y, z);

            Int32 colorIndex = 0;
            Int32 colorIndexCount = 0;

            Int32 alpha[3];

            for (Int32 a = 0; a < 3; a++)
            {
                CVector vect = cloudPos - posCamera;
                if (vect.x != 0.0f || vect.y != 0.0f || vect.z != 0.0f)
                    vect.Normalise();
                CVector norm = ms_vc.quadNormal[a];
                float dot = DotProduct(vect, norm);

                alpha[a] = CMaths::Abs(dot) * alphaCloud;
            }

            // an aggregate here: the asm stores the bytes, where Android calls CRGBA(r, g, b, a)
            RwRGBA color[3] = {{r, g, b, alpha[0]}, {r, g, b, alpha[1]}, {r, g, b, alpha[2]}};

            for (Int32 i = 0; i < NUM_VOLUMETRIC_CLOUD_VERTICES; i++)
            {
                RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[n], x + sx * ms_vc.modelX[i], y + sy * ms_vc.modelY[i],
                                   z + sz * ms_vc.modelZ[i]);
                RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[n], color[colorIndex].red, color[colorIndex].green,
                                    color[colorIndex].blue, color[colorIndex].alpha);

                colorIndexCount++;
                if (colorIndexCount == 6)
                {
                    colorIndex++;
                    colorIndexCount = 0;
                }

                RwIm3DVertexSetU(&TempVertexBuffer.m_3d[n], ms_vc.modelU[i]);
                RwIm3DVertexSetV(&TempVertexBuffer.m_3d[n], ms_vc.modelV[i]);

                n++;

                if (n == maxImmediateModeVerticesAvailable)
                {
                    if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
                    {
                        RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
                        RwIm3DEnd();
                    }
                    n = 0;
                }
            }
        }
    }

    if (n <= 0)
    {
    }
    else if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
    {
        RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
        RwIm3DEnd();
    }

    CPostEffects::ImmediateModeRenderStatesReStore();
}

void CClouds::MovingFogInit()
{
    ms_mf.quadVT[0] = 0;
    ms_mf.quadVT[1] = 1;
    ms_mf.quadVT[2] = 2;
    ms_mf.quadVT[3] = 0;
    ms_mf.quadVT[4] = 2;
    ms_mf.quadVT[5] = 3;

    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
        ms_mf.bUsed[i] = false;

    ms_mf.windVector.x = 0.06f;
    ms_mf.windVector.y = 0.06f;
    ms_mf.windVector.z = 0.0f;
}

float CClouds::MovingFog_GetFXIntensity()
{
    return CWeather::Foggyness_SF;
}

CVector CClouds::MovingFog_GetWind()
{
    return ms_mf.windVector;
}

Int32 CClouds::MovingFog_GetFirstFreeSlot()
{
    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
    {
        if (!ms_mf.bUsed[i])
            return i;
    }
    return -1;
}

void CClouds::MovingFog_Delete(Int32 id)
{
    if (id < 0)
        id = 0;
    if (id > NUM_MOVING_FOG - 1)
        id = NUM_MOVING_FOG - 1;

    ms_mf.bUsed[id] = false;
}

void CClouds::MovingFog_Create(CVector *pPos)
{
    Int32 i = MovingFog_GetFirstFreeSlot();
    if (i == -1)
        return;

    CVector posCreation = *pPos;

    ms_mf.pos[i].x = CGeneral::GetRandomNumberInRange(-58.0f, 58.0f);
    ms_mf.pos[i].y = CGeneral::GetRandomNumberInRange(-58.0f, 58.0f);
    ms_mf.pos[i].z = CGeneral::GetRandomNumberInRange(-5.0f, 5.0f);
    ms_mf.pos[i] += posCreation;

    ms_mf.fSize[i] = CGeneral::GetRandomNumberInRange(4.0f, 10.0f);
    ms_mf.fAlpha[i] = 1.0f;
    ms_mf.fAlphaMax[i] = CGeneral::GetRandomNumberInRange(8.0f, 20.0f);
    ms_mf.fSpeedFactor[i] = CGeneral::GetRandomNumberInRange(0.5f, 1.2f);

    ms_mf.bUsed[i] = true;
}

void CClouds::MovingFog_Update()
{
    if (MovingFog_GetFXIntensity() == 0.0f)
        return;

    CVector posCamera = TheCamera.GetPosition();

    float fDistanceMax = 60.0f;

    CVector wind = MovingFog_GetWind();

    for (Int32 i = 0; i < NUM_MOVING_FOG; i++)
    {
        float fDistance = (ms_mf.pos[i] - posCamera).Magnitude();

        if (ms_mf.bUsed[i])
        {
            ms_mf.pos[i].x += wind.x * ms_mf.fSpeedFactor[i];
            ms_mf.pos[i].y += wind.y * ms_mf.fSpeedFactor[i];

            if (fDistance > fDistanceMax)
            {
                ms_mf.fAlpha[i] -= CTimer::GetTimeStep();
                if (ms_mf.fAlpha[i] <= 0.0f)
                    MovingFog_Delete(i);
            }
            else
            {
                ms_mf.fAlpha[i] += CTimer::GetTimeStep();
                if (ms_mf.fAlpha[i] > ms_mf.fAlphaMax[i])
                    ms_mf.fAlpha[i] = ms_mf.fAlphaMax[i];
            }
        }
        else
        {
            MovingFog_Create(&posCamera);
        }
    }
}

void CClouds::MovingFogRender()
{
    if (MovingFog_GetFXIntensity() == 0.0f)
        return;

    if (CGame::currArea != AREA_MAIN_MAP || FindPlayerPed(-1)->GetAreaCode() != AREA_MAIN_MAP)
        return;

    float fadeSpeedFactor = 1.0f / 300.0f;
    float fadeValue = CTimer::GetTimeStep() * fadeSpeedFactor;

    if (!CCullZones::CamNoRain() || !CCullZones::PlayerNoRain())
    {
        fgMovingFogAlphaFader += fadeValue;
        if (fgMovingFogAlphaFader > 1.0f)
            fgMovingFogAlphaFader = 1.0f;
    }
    else
    {
        fgMovingFogAlphaFader -= fadeValue;
        if (fgMovingFogAlphaFader < 0.0f)
            fgMovingFogAlphaFader = 0.0f;
    }

    if (CWeather::UnderWaterness >= CPostEffects::GetWaterFXStartUnderWaterness())
        fgMovingFogAlphaFader = 0.0f;

    if (fgMovingFogAlphaFader == 0.0f)
        return;

    CVector posCamera = TheCamera.GetPosition();

    CVector camUp = TheCamera.GetUp();
    CVector camRight = TheCamera.GetRight();

    CPostEffects::ImmediateModeRenderStatesStore();
    CPostEffects::ImmediateModeRenderStatesSet();

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);

    RwTexture *pTexture = gpCloudTex[1];
    RwRaster *pRaster = RwTextureGetRaster(pTexture);

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, pRaster);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);

    RwUInt32 transformFlags = rwIM3D_VERTEXUV | rwIM3D_VERTEXXYZ;

    RwReal x, y, z;
    RwReal u, v;
    RwReal s;

    Int32 n = 0;

    Int32 maxImmediateModeVerticesAvailable = 2046;

    const Int32 intensity = 132;
    Int32 r = CTimeCycle::GetFogRed() + intensity;
    if (r > 255)
        r = 255;
    Int32 g = CTimeCycle::GetFogGreen() + intensity;
    if (g > 255)
        g = 255;
    Int32 b = CTimeCycle::GetFogBlue() + intensity;
    if (b > 255)
        b = 255;

    for (Int32 c = 0; c < NUM_MOVING_FOG; c++)
    {
        if (ms_mf.bUsed[c])
        {
            s = ms_mf.fSize[c];
            x = ms_mf.pos[c].x;
            y = ms_mf.pos[c].y;
            z = ms_mf.pos[c].z;

            CVector up, right;

            float width;
            float height;

            width = s * 0.5f;
            height = s * 0.5f;

            up.x = camUp.x * height;
            up.y = camUp.y * height;
            up.z = camUp.z * height;

            right.x = camRight.x * width;
            right.y = camRight.y * width;
            right.z = camRight.z * width;

            const Int32 a = ms_mf.fAlpha[c] * MovingFog_GetFXIntensity() * fgMovingFogAlphaFader;

            for (Int32 i = 0; i < NUM_MOVING_FOG_VERTICES; i++)
            {
                RwReal vx, vy, vz;

                // an if chain here, a switch in Android
                if (ms_mf.quadVT[i] == 0)
                {
                    vx = x + right.x + up.x;
                    vy = y + right.y + up.y;
                    vz = z + right.z + up.z;
                    u = 0.0f;
                    v = 0.0f;
                }
                else if (ms_mf.quadVT[i] == 1)
                {
                    vx = x + right.x - up.x;
                    vy = y + right.y - up.y;
                    vz = z + right.z - up.z;
                    u = 1.0f;
                    v = 0.0f;
                }
                else if (ms_mf.quadVT[i] == 2)
                {
                    vx = x - right.x - up.x;
                    vy = y - right.y - up.y;
                    vz = z - right.z - up.z;
                    u = 1.0f;
                    v = 1.0f;
                }
                else if (ms_mf.quadVT[i] == 3)
                {
                    vx = x - right.x + up.x;
                    vy = y - right.y + up.y;
                    vz = z - right.z + up.z;
                    u = 0.0f;
                    v = 1.0f;
                }

                RwIm3DVertexSetPos(&TempVertexBuffer.m_3d[n], vx, vy, vz);
                RwIm3DVertexSetRGBA(&TempVertexBuffer.m_3d[n], r, g, b, a);
                RwIm3DVertexSetU(&TempVertexBuffer.m_3d[n], u);
                RwIm3DVertexSetV(&TempVertexBuffer.m_3d[n], v);
                n++;

                if (n == maxImmediateModeVerticesAvailable)
                {
                    if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
                    {
                        RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
                        RwIm3DEnd();
                    }
                    n = 0;
                }
            }
        }
    }

    if (n > 0)
    {
        if (RwIm3DTransform(TempVertexBuffer.m_3d, n, NULL, transformFlags))
        {
            RwIm3DRenderPrimitive(rwPRIMTYPETRILIST);
            RwIm3DEnd();
        }
    }

    CPostEffects::ImmediateModeRenderStatesReStore();

    MovingFog_Update();
}

// RenderHorizon and IsEnvirinmentMappingSupprted sit among CCustomCarEnvMapPipeline's functions (5d8870, 5d8980), so they're
// probably that file's; config/functions.csv files them here

// the D3D9 SDK's, which isn't on the include path: as much of it as is used
typedef struct _D3DCOLORVALUE
{
    float r, g, b, a;
} D3DCOLORVALUE;

typedef struct _D3DLIGHT9
{
    Int32 Type;
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Ambient;
    RwV3d Position;
    RwV3d Direction;
    float Range;
    float Falloff;
    float Attenuation0;
    float Attenuation1;
    float Attenuation2;
    float Theta;
    float Phi;
} D3DLIGHT9;

typedef struct _D3DCAPS9
{
    UInt8 pad0[0x38];
    UInt32 ShadeCaps;  // 0x38
    UInt8 pad3c[0x54];
    UInt32 TextureOpCaps;  // 0x90
    Int32 MaxTextureBlendStages;  // 0x94: compared signed
    UInt32 MaxSimultaneousTextures;  // 0x98
} D3DCAPS9;

// no name in Android: the light CCustomCarEnvMapPipeline sets for the car's specular pass
extern D3DLIGHT9 unk_c02cb0;

void CClouds::RenderHorizon()
{
    memset(&unk_c02cb0, 0, sizeof(unk_c02cb0));

    RwMatrix *pMatrix = RwFrameGetMatrix(RpLightGetFrame(pDirect));
    CVector dir = pMatrix->at;
    dir.Normalise();
    unk_c02cb0.Direction = dir;

    unk_c02cb0.Type = 3;  // D3DLIGHT_DIRECTIONAL
    unk_c02cb0.Diffuse.r = 0.25f;
    unk_c02cb0.Diffuse.g = 0.25f;
    unk_c02cb0.Diffuse.b = 0.25f;
    unk_c02cb0.Diffuse.a = 1.0f;
    unk_c02cb0.Ambient.r = 0.75f;
    unk_c02cb0.Ambient.g = 0.75f;
    unk_c02cb0.Ambient.b = 0.75f;
    unk_c02cb0.Ambient.a = 1.0f;
    unk_c02cb0.Specular.r = 0.65f;
    unk_c02cb0.Specular.g = 0.65f;
    unk_c02cb0.Specular.b = 0.65f;
    unk_c02cb0.Specular.a = 1.0f;
    unk_c02cb0.Range = 1000.0f;
    unk_c02cb0.Falloff = 0.0f;
    unk_c02cb0.Attenuation0 = 1.0f;
    unk_c02cb0.Attenuation1 = 0.0f;
    unk_c02cb0.Attenuation2 = 0.0f;
}

#ifdef NONMATCHING
// (movzx, 2026-11-15) The movzx is folded by C2's demanded-bits pass (1072C8AB): a widening whose ONE use needs only its
// low byte becomes a copy when that use is in the same block or one visited earlier, and each block is visited once.
// So the original's `& 1` was in a later block than the widening at that pass, behind a join whose other edge died
// later (a join with one way in is merged first). The whole function MATCHES with this else arm:
// `RwBool r = (bool8)(pCaps->ShadeCaps >> 9); bool bDebug = false; if (bDebug) r = 0; return r & 1;` (an empty
// `for (i = 0; i < 0; i++)` loop works too, `if (0)` doesn't). Nothing backs that text (no libGTASA function), so it
// isn't applied (#2626's late-folded reader family).
// (fresh2, 2026-11-15) Checked against tonight's exact C2 rules. None of them reaches the movzx. The logging compile
// shows the original's layout already: the block order (#2564), `retarget known` on the blend test, the two `merge
// tail`s and the late layout pass (#2602), whose only action is a `copy` of the one-instruction epilogue (cost 1).
// ebx's save and restore inside the blend test is #2597's shrink-wrapping, and we match it. The IL of the last line
// already is `and (cvt (cvt (shr [ShadeCaps] 9))) 1`, so both conversions reach code selection. The original keeps the
// widening `movzx eax, al` ahead of the `and eax, 1`, and ours folds it away after the last logged stage. So the
// difference isn't in block layout, colouring, the scratch picker (#2612: a byte that is only tested takes al with no
// turn, as the three flags do here) or scheduling.
// (solo46, 2026-11-14) Also the movzx-first shape spelled with a byte of its own before the `& 1`: a fourth struct
// member, a UInt8 or char local, `ok` or `f.a` reused for it (assigned in the last arm, `return x & 1;`), and
// `(UInt8)((x >> 9) & 1)`: cl folds the movzx in all of them (1 instruction), and the member set in the first arm is 9.
// (solo19, 2026-11-14) Still 4 bytes, the movzx: cl folds it for the shade bit through the `ok` flag, a struct member
// assigned in the last arm, an inline taking a UInt8 or returning UInt8/bool8, Int8/char/UInt16 casts, `!= 0`, and
// `?:` forms (17 spellings).
// (s24, 2026-11-13) 23 -> 4 bytes, the block layout now the original's: the blend test sets a flag the next test reads
// (`ok`, FALSE unless the blend test passes, then the texture-count flag), so cl threads the blend test's failure
// straight to the count test's `return FALSE` (`retarget known`), which is laid out in place as in the original; with
// the c and b tests as separate ifs and the last return in an `else`, cross-jumping keeps that FIRST copy and the other
// two jump back to it. Every if/else/nesting layout without the flag (32 shapes) stays at 23. Left: the original's
// `movzx eax, al` ahead of `and eax, 1` on the shade bit; cl folds it for every form tried (UInt8/bool8/bool casts and
// locals, `& 1` after the cast, a 1-bit bitfield, a fourth struct member, the byte read through a UInt8 pointer).
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: xjump. unchanged since blk2: `merge tail`
// keeps the last (or with an else the first) of the four `return FALSE` copies, the original the second; plus the movzx
// the made-up struct can't keep [7/23]
// (blk2, 2026-11-13, block-layout log) The original keeps the SECOND of the four `return FALSE` copies (the texture-
// count test's, laid out where it falls), and the blend test jumps forward to it, the last two tests back. The log shows
// cl never keeps a middle copy: with separate `if (...) return FALSE;` the copies are cross-jumped by `merge tail` in
// the order of the epilogue label's jump list, which keeps the LAST copy when the function ends in a top-level
// `return` (`lines 23-23 ... kept jmp@25`) and the FIRST, the blend test's, when the tail sits in an `else`
// (`... kept jmp@17`, 9 instructions off); with `||` or a final `return FALSE` the copy before the epilogue label
// keeps them all (`merge sunk`, 19 off). 84 combinations of the blend test (early return, nested, else), the
// texture-count test (return, nested, else either way) and the last two (||, &&, separate, ternary, if/else, nested,
// else-if chains), a threaded flag (`retarget known` made a new block but `sunk` still took the last copy), a result
// local and a switch: none keeps the second copy.
// (brt, 2026-11-12) The original's one `return FALSE` sits right after the texture-count test, and the other two tests
// jump back to it; cl keeps it at the end for every layout tried: nested ifs, a positive && test, one test per if, an
// else-if chain, a ternary, a result local (67-70 bytes), the flags worked out before the blend test (56). Folding the
// tests into one flag first (`f.a = f.a && f.c && f.b;` or `if (f.a) f.a = f.c && f.b;`, then `if (!f.a) return FALSE;`)
// brings the return in line, but after the LAST test (18 bytes, the movzx still missing). A bool flag the count test sets
// and a second test of it (four forms, which moved CAEStreamingChannel::Service's arms) changes nothing here.
// Draft, 23 bytes off: the original works out the three tests of the caps into byte registers before testing any of them
// (cmp, sbb, inc for the texture count). Plain bool8 locals get folded into the tests (48 bytes off); the made-up struct
// below stops that and gives the original's first 0x33 bytes exactly. Still different: the original puts its return 0
// straight after the first test (jne over it) and returns the last flag as movzx eax, al; and eax, 1, where cl here jumps
// forward to a shared return 0 and gives a plain and eax, 1. Not tried: the three flags as an inlined helper's arguments.
// Also tried (n3c2): the tests as separate ifs, one && chain, nested; the last flag as (UInt8)/(bool) casts, `!= 0`, a fourth
// struct member or a UInt8 local: cl folds the movzx every time
// (p2f) The last flag as (UInt8)(ShadeCaps >> 9) & 1 or through a bool8 local, `(ShadeCaps & 0x200) != 0` with plain
// bool locals (42 bytes), the && test positive around the flag's return: no change
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: no change. Also the three flags as an in-function helper's UInt8/bool8/bool/RwBool arguments (21-32), as 1-bit bitfields, and the last test positive around the return: all 6 or worse.
RwBool IsEnvirinmentMappingSupprted()
{
    const D3DCAPS9 *pCaps = (const D3DCAPS9 *)RwD3D9GetCaps();

    struct { UInt8 a, b, c; } f;
    UInt8 ok = FALSE;
    if (pCaps->MaxTextureBlendStages > 1)
    {
        f.a = pCaps->MaxSimultaneousTextures >= 2;
        f.b = (pCaps->TextureOpCaps >> 24) & 1;
        f.c = (pCaps->TextureOpCaps >> 13) & 1;
        ok = f.a;
    }
    if (!ok)
        return FALSE;
    if (!f.c)
        return FALSE;
    if (!f.b)
        return FALSE;
    else
        return (bool8)(pCaps->ShadeCaps >> 9) & 1;
}
#endif
