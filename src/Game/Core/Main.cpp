#include <stdio.h>
#include <string.h>
#include <rwcore.h>
#include <rpworld.h>
#include "Camera.h"
#include "Game.h"
#include "Pad.h"
#include "TimeCycle.h"
#include "Timer.h"
#include "World.h"
#include "player.h"
#include "../Audio/AudioEngine.h"
#include "../FrontEnd/Frontend.h"
#include "../Maths/Maths.h"
#include "../Maths/Rect.h"
#include "../Peds/PlayerPed.h"
#include "../Renderer/Draw.h"
#include "../Renderer/color.h"
#include "../Renderer/pointlights.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/sprite2d.h"
#include "../RwStuff/setup.h"
#include "../skeleton/skeleton.h"
#include "../Templates/LinkList.h"
#include "../Control/replay.h"
#include "../FrontEnd/loadingscreen.h"
#include "../Renderer/specialfx.h"
#include "../Pipes/PC_PlantsMgr.h"
#include "Renderer.h"
#include "../RwStuff/TxdStore.h"
#include "../Renderer/weather.h"

// a size on a 640x448 screen scaled to this one, as in hud.cpp: the names are ours
#define HUD_X(a) ((a) * (RsGlobal.screenWidth / 640.0f))
#define HUD_Y(a) ((a) * (RsGlobal.screenHeight / 448.0f))

// What Main.cpp only calls, for classes whose own headers don't have these yet
class C2dEffect { public: static bool PluginAttach(); };
class CBirds { public: static void Render(); };
class CCarFXRenderer { public: static RwBool RegisterPlugins(); };
class CClouds
{
public:
    static void MovingFogRender();
    static void Render();
    static void RenderBottomFromHeight();
    static void RenderSkyPolys();
    static void VolumetricCloudsRender();
};
class CCollisionPlugin { public: static bool PluginAttach(); };
class CCoronas { public: static void Render(); static void RenderReflections(); static void RenderSunReflection(); };
class CCustomBuildingRenderer { public: static RwBool PluginAttach(); };
class CDarkel { public: static void DrawMessages(); };
class CDebug { public: static void DebugDisplayTextBuffer(); };
class CFont { public: static void InitPerFrame(); static void SetAlphaFade(float fAlpha); };
class CGarages { public: static void PrintMessages(); };
class CGlass { public: static void Render(); };
class CHeli
{
public:
    static UInt32 NumberOfSearchLights;
    static UInt32 GetNumberOfHeliSearchLights() { return NumberOfSearchLights; }
    static void Pre_SearchLightCone();
    static void Post_SearchLightCone();
    static void RenderAllHeliSearchLights();
};
class CHud { public: static void Draw(); static void DrawAfterFade(); };
class CMessages { public: static void Display(uint8 bAfterFade); };
class CMovingThings { public: static void Render(); static void Render_BeforeClouds(); };
class COnscreenTimer { public: void ProcessForDisplay(); };
class CPickups { public: static void RenderPickUpText(); };
class CPopCycle { public: static void Display(); };
class CPostEffects { public: static void Render(); };
class CRealTimeShadowManager { public: void Update(); };
class CRopes { public: static void Render(); };
class CShadows { public: static void RenderStaticShadows(); static void RenderStoredShadows(); static void UpdateStaticShadows(); };
class CSkidmarks { public: static void Render(); };
class CTheScripts
{
public:
    static UInt16 NumberOfScriptSearchLights;
    static UInt16 GetNumberOfSearchLights() { return NumberOfScriptSearchLights; }
    static void RenderAllSearchLights();
};
// after CHeli and CTheScripts: the original emits their inline copies first (Heli.h and script.h before credits.h)
class CCredits
{
public:
    static bool bCreditsGoing;
    static void RenderCredits();
    static void Render()
    {
        if (bCreditsGoing && !FrontEndMenuManager.m_field5c)
            RenderCredits();
    }
};
class CUserDisplay { public: static COnscreenTimer OnscnTimer; };
class CVehicleRecording { public: static void Render(); };
class CVisibilityPlugins
{
    static CLinkList<CPed *> ms_weaponPedsForPC;
public:
    static RwBool PluginAttach();
    static void RenderReallyDrawLastObjects();
    static void RenderWeaponPedsForPC();
    static void ResetWeaponPedsForPC() { ms_weaponPedsForPC.Clear(); }
    static void SetRenderWareCamera(RwCamera *pCamera);
};
class CWaterCannons { public: static void Render(); };
class CWaterLevel { public: static void RenderWater(); static void RenderWaterFog(); };
class CWeapon_ { public: };
class CWeaponEffects { public: static void Render(); };
class CWorldPeds { public: };

class BreakManager_c { public: void Render(uint8 bPartial); };
class Fx_c { public: void Render(RwCamera *pCamera, uint8 bHeatHaze); };

extern BreakManager_c g_breakMan;
extern Fx_c g_fx;
extern CRealTimeShadowManager g_realTimeShadowMan;

// the gamma ramp that was in use before the game changed it, and whether it has
struct D3DGAMMARAMP;
struct IDirect3DDevice9
{
    virtual long __stdcall QueryInterface(const void *riid, void **ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall TestCooperativeLevel() = 0;
    virtual unsigned int __stdcall GetAvailableTextureMem() = 0;
    virtual long __stdcall EvictManagedResources() = 0;
    virtual long __stdcall GetDirect3D(void **ppD3D9) = 0;
    virtual long __stdcall GetDeviceCaps(void *pCaps) = 0;
    virtual long __stdcall GetDisplayMode(unsigned int iSwapChain, void *pMode) = 0;
    virtual long __stdcall GetCreationParameters(void *pParameters) = 0;
    virtual long __stdcall SetCursorProperties(unsigned int XHotSpot, unsigned int YHotSpot, void *pCursorBitmap) = 0;
    virtual void __stdcall SetCursorPosition(int X, int Y, unsigned long Flags) = 0;
    virtual int __stdcall ShowCursor(int bShow) = 0;
    virtual long __stdcall CreateAdditionalSwapChain(void *pPresentationParameters, void **pSwapChain) = 0;
    virtual long __stdcall GetSwapChain(unsigned int iSwapChain, void **pSwapChain) = 0;
    virtual unsigned int __stdcall GetNumberOfSwapChains() = 0;
    virtual long __stdcall Reset(void *pPresentationParameters) = 0;
    virtual long __stdcall Present(const void *pSourceRect, const void *pDestRect, void *hDestWindowOverride,
                                   const void *pDirtyRegion) = 0;
    virtual long __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, int Type,
                                         void **ppBackBuffer) = 0;
    virtual long __stdcall GetRasterStatus(unsigned int iSwapChain, void *pRasterStatus) = 0;
    virtual long __stdcall SetDialogBoxMode(int bEnableDialogs) = 0;
    virtual void __stdcall SetGammaRamp(unsigned int iSwapChain, unsigned long Flags, const D3DGAMMARAMP *pRamp) = 0;
};

#define D3DSGR_CALIBRATE 0x00000001L  // SetGammaRamp's Flags, the D3D9 SDK's (d3d9.h)

extern "C" D3DGAMMARAMP savedGamma;
// defined in osw.cpp
extern bool8 bGammaSaved;

extern "C" void *RwD3D9GetCurrentD3DDevice();

RwBool RpWorldPluginAttach();
extern "C" RwBool RpSkinPluginAttach();
extern "C" RwBool RtAnimInitialize();
RwBool RpHAnimPluginAttach();
RwBool NodeNamePluginAttach();
RwBool RpAnimBlendPluginAttach();
RwBool RpMatFXPluginAttach();
extern "C" RwBool RpUVAnimPluginAttach();
RwBool RpAnisotPluginAttach();
RwBool BreakablePluginAttach();
RwBool PipelinePluginAttach();
RwBool Initialise3D(void *param);
RwBool AttachInputDevices();
RwImage *RtBMPImageWrite(RwImage *pImage, const RwChar *pFilename);
void CameraSize(RwCamera *pCamera, RwRect *pRect, float ViewWindow, float AspectRatio);
void DefinedState();
void DoRWRenderHorizon();
void FlushObrsPrintfs();
void RenderFontBuffer();
void SecuromStateDisplay();
void SetLightsWithTimeOfDayColour(RpWorld *pWorld);
void RenderStencilShadows();

// Android's order (Main.cpp:112-125); under the precompiled header cl writes them last defined first, which is where
// the original has them (b72c28-b72c88)
// real name unknown: nothing reads it, and Android has nothing there; named from its place ahead of SkipAllMPEGs (was
// unk_b72c78)
uint8 MainUnusedBss[16];
RwBool SkipAllMPEGs;
extern "C" bool8 g_bUsingAnimViewer;
bool8 g_bUsingAnimViewer;
float gHorZ;
CRGBA gColourTop;
CRGBA gColourBottom;
uint16 version_number;
char version_name[64];
extern uint32 TimeToStayFadedBeforeFadeOut;
extern bool JustLoadedDontFadeInYet;
extern bool StillToFadeOut;
extern uint32 TimeStartedCountingForFade;

bool DoRWStuffStartOfFrame_Horizon(Int16 TopRed, Int16 TopGreen, Int16 TopBlue, Int16 BottomRed, Int16 BottomGreen,
                                   Int16 BottomBlue, Int16 alpha);

// PC-only stubs with no name or use in any source (was FAKEMATCH #2912; closed as unimprovable, maintainer 2026-11-19)
// EmptyMainFunction1, EmptyMainFunction2 and EmptyMainFunction3 are written as free functions with
// invented names:
// nothing in the exe refers to any of them, so their class, names and parameters are unknown, and only their addresses
// put them here.
void EmptyMainFunction1() // real name unknown: an empty function nothing calls (was sub_53D480)
{
}

void EmptyMainFunction2() // real name unknown: an empty function nothing calls (was sub_53D5D0)
{
}

void EmptyMainFunction3() // real name unknown: an empty function nothing calls (was sub_53D5E0)
{
}

void IdleThread(void *pData)
{
    while (true)
        ;
}

void CreateIdleThread()
{
}

RwBool RwGrabScreen(RwCamera *camera, RwChar *filename)
{
    char temp[255];
    RwImage *pImage = RsGrabScreen(camera);
    RwBool rt = TRUE;

    if (pImage)
    {
        strcpy(temp, filename);

        if (!RtBMPImageWrite(pImage, temp))
            rt = FALSE;

        RwImageDestroy(pImage);

        return rt;
    }
    return FALSE;
}

// Android returns ms_bTakePhoto as it is; the original normalises it (test al, al / setne al), as this form does
bool TakeJPegPhoto(RwCamera *pCamera)
{
    if (CWeapon::ms_bTakePhoto)
        return true;
    return false;
}

bool DoRWStuffStartOfFrame(Int16 TopRed, Int16 TopGreen, Int16 TopBlue, Int16 BottomRed, Int16 BottomGreen,
                           Int16 BottomBlue, Int16 alpha)
{
    CDraw::CalculateAspectRatio();
    CRGBA ColourTop;
    CRGBA ColourBottom;

    CFont::SetAlphaFade(255.0f);

    ColourTop.red = TopRed;
    ColourTop.green = TopGreen;
    ColourTop.blue = TopBlue;
    ColourTop.alpha = alpha;
    ColourBottom.red = BottomRed;
    ColourBottom.green = BottomGreen;
    ColourBottom.blue = BottomBlue;
    ColourBottom.alpha = alpha;

    float ViewWindow = CMaths::Tan(CDraw::GetFOV() * (PI / 360.0f));

    CameraSize(Scene.camera, NULL, ViewWindow, CDraw::GetAspectRatio());

    CVisibilityPlugins::SetRenderWareCamera(Scene.camera);

    RwCameraClear(Scene.camera, (RwRGBA *)&ColourTop, rwCAMERACLEARZ);

    if (!RsCameraBeginUpdate(Scene.camera))
        return false;

    CSprite2d::InitPerFrame();

    if (alpha != 0)
    {
        CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth, RsGlobal.screenHeight), ColourBottom, ColourBottom,
                            ColourTop, ColourTop);
    }

    return true;
}

// ViewWindow's product is bracketed whole: without, cl loads the aspect ratio ahead of the fld and pushes it before the
// fptan (7 bytes). With it, Android's and the DWARF's form (the tangent in ViewWindow's initialiser, inlined at 1169)
// matches: cl folds the one-use float into CameraSize's argument past CalculateAspectRatio (fm-b5, #2808). libGTASA has
// one column on the line (1169:51, the multiply), which a bracket shifts like any other character
bool DoRWStuffStartOfFrame_Horizon(Int16 TopRed, Int16 TopGreen, Int16 TopBlue, Int16 BottomRed, Int16 BottomGreen,
                                   Int16 BottomBlue, Int16 alpha)
{
    // Accepted as the original's: UB, a bracket libGTASA's columns can't see
    // (maintainer, 2026-11-20, #3296; was FAKEMATCH #2808).
    // The whole-product bracket. libGTASA's one column on 1169 is the multiply at 51; with the
    // original's tab, Android's unbracketed text puts it at 49 and this bracket at 50, so nothing backs it. Without it
    // (or with `(CDraw::GetFOV()) *`, which would put the multiply at 51) it's 7 bytes off at +18
    float ViewWindow = CMaths::Tan((CDraw::GetFOV() * (PI / 360.0f)));

    CDraw::CalculateAspectRatio();

    CameraSize(Scene.camera, NULL, ViewWindow, CDraw::GetAspectRatio());

    CVisibilityPlugins::SetRenderWareCamera(Scene.camera);

    // RV: libGTASA declares CRGBA clearColor (DWARF line 1188, the sky-top colour mobile clears with); declared, it
    // calls PC's out-of-line CRGBA::CRGBA(r, g, b, a) (7170c0), and PC's function makes no such call (it clears with
    // gColourTop), so PC's source didn't have it
    RwCameraClear(Scene.camera, (RwRGBA *)&gColourTop, rwCAMERACLEARZ | rwCAMERACLEARSTENCIL);

    if (!RsCameraBeginUpdate(Scene.camera))
        return false;

    DefinedState();
    TheCamera.UpdateViewMatrix();

    CClouds::RenderSkyPolys();

    return true;
}

void PrintMetrics()
{
}

void DoRWStuffEndOfFrame()
{
    CDebug::DebugDisplayTextBuffer();

    FlushObrsPrintfs();

    RwCameraEndUpdate(Scene.camera);

    RsCameraShowRaster(Scene.camera);
}


RwBool PluginAttach()
{
    if (!RpWorldPluginAttach())
        return FALSE;

    if (!RpSkinPluginAttach())
        return FALSE;

    if (!RtAnimInitialize())
        return FALSE;

    if (!RpHAnimPluginAttach())
        return FALSE;

    if (!NodeNamePluginAttach())
        return FALSE;

    if (!CVisibilityPlugins::PluginAttach())
        return FALSE;

    if (!RpAnimBlendPluginAttach())
        return FALSE;

    if (!CTxdStore::PluginAttach())
        return FALSE;

    if (!RpMatFXPluginAttach())
        return FALSE;

    if (!RpUVAnimPluginAttach())
        return FALSE;

    if (!CCustomBuildingRenderer::PluginAttach())
        return FALSE;

    if (!CCarFXRenderer::RegisterPlugins())
        return FALSE;

    RpAnisotPluginAttach();

    if (!BreakablePluginAttach())
        return FALSE;

    if (!CCollisionPlugin::PluginAttach())
        return FALSE;

    if (!C2dEffect::PluginAttach())
        return FALSE;

    if (!PipelinePluginAttach())
        return FALSE;

    return TRUE;
}

void Terminate3D(void *param)
{
    CGame::ShutdownRenderWare();

    if (bGammaSaved)
    {
        IDirect3DDevice9 *pDevice = (IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice();
        if (pDevice)
            pDevice->SetGammaRamp(0, D3DSGR_CALIBRATE, &savedGamma);
        bGammaSaved = false;
    }

    RsRwTerminate();
}

RwCamera *NewTileRendererCB(RwCamera *camera, RwInt32 x, RwInt32 y, void *data)
{
    RwCamera *SaveCamera = Scene.camera;
    Scene.camera = camera;
    CDraw::CalculateAspectRatio();

    RpWorld *CamTileWorld = RpWorldAddCamera(Scene.world, Scene.camera);

    UInt8 alpha;
    CVisibilityPlugins::SetRenderWareCamera(Scene.camera);

    RwCameraClear(Scene.camera, (RwRGBA *)&gColourTop, rwCAMERACLEARZ | rwCAMERACLEARSTENCIL);

    RsCameraBeginUpdate(Scene.camera);

    gHorZ = CSprite::CalcHorizonCoors();

    if (gHorZ < 0.0f)
    {
        gColourTop.red = CTimeCycle::GetFogRed();
        gColourTop.green = CTimeCycle::GetFogGreen();
        gColourTop.blue = CTimeCycle::GetFogBlue();
        gColourTop.alpha = 255;
        gColourBottom.red = CTimeCycle::GetFogRed();
        gColourBottom.green = CTimeCycle::GetFogGreen();
        gColourBottom.blue = CTimeCycle::GetFogBlue();
        gColourBottom.alpha = 255;

        CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth, RsGlobal.screenHeight), gColourBottom,
                            gColourBottom, gColourTop, gColourTop);
    }
    else if (gHorZ > RsGlobal.screenHeight)
    {
        gColourTop.red = CTimeCycle::GetSkyTopRed();
        gColourTop.green = CTimeCycle::GetSkyTopGreen();
        gColourTop.blue = CTimeCycle::GetSkyTopBlue();
gColourTop.alpha = 255;
        gColourBottom.red = CTimeCycle::GetSkyBottomRed();
        gColourBottom.green = CTimeCycle::GetSkyBottomGreen();
        gColourBottom.blue = CTimeCycle::GetSkyBottomBlue();
gColourBottom.alpha = 255;

        CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth, gHorZ), gColourBottom, gColourBottom, gColourTop,
                            gColourTop);
    }
    else
    {
        if (y == 1)
        {
            gColourTop.red = CTimeCycle::GetSkyTopRed();
            gColourTop.green = CTimeCycle::GetSkyTopGreen();
            gColourTop.blue = CTimeCycle::GetSkyTopBlue();
gColourTop.alpha = 255;
            gColourBottom.red = CTimeCycle::GetSkyBottomRed();
            gColourBottom.green = CTimeCycle::GetSkyBottomGreen();
            gColourBottom.blue = CTimeCycle::GetSkyBottomBlue();
gColourBottom.alpha = 255;

            CSprite2d::DrawRect(CRect(0.0f, -RsGlobal.screenHeight, RsGlobal.screenWidth,
                                      gHorZ + 4.0f < RsGlobal.screenWidth ? gHorZ + 4.0f : RsGlobal.screenWidth),
                                gColourBottom, gColourBottom, gColourTop, gColourTop);
        }
        else
        {
            gColourTop.red = CTimeCycle::GetSkyTopRed();
            gColourTop.green = CTimeCycle::GetSkyTopGreen();
            gColourTop.blue = CTimeCycle::GetSkyTopBlue();
gColourTop.alpha = 255;
            gColourBottom.red = CTimeCycle::GetSkyBottomRed();
            gColourBottom.green = CTimeCycle::GetSkyBottomGreen();
            gColourBottom.blue = CTimeCycle::GetSkyBottomBlue();
gColourBottom.alpha = 255;

            CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth,
                                      gHorZ + 4.0f < RsGlobal.screenWidth ? gHorZ + 4.0f : RsGlobal.screenWidth),
                                gColourBottom, gColourBottom, gColourTop, gColourTop);
        }

        gColourTop.red = CTimeCycle::GetFogRed();
        gColourTop.green = CTimeCycle::GetFogGreen();
        gColourTop.blue = CTimeCycle::GetFogBlue();
        gColourBottom.red = CTimeCycle::GetFogRed();
        gColourBottom.green = CTimeCycle::GetFogGreen();
        gColourBottom.blue = CTimeCycle::GetFogBlue();
    }

    DefinedState();

    RwCameraSetFarClipPlane(Scene.camera, CTimeCycle::GetFarClip());
    Scene.camera->fogPlane = CTimeCycle::GetFogStart();

    CMovingThings::Render_BeforeClouds();

    CClouds::Render();

    CRenderer::RenderRoads();

    CCoronas::RenderReflections();

    DefinedState();

    RwCameraSetFarClipPlane(Scene.camera, CTimeCycle::GetFarClip());
    Scene.camera->fogPlane = CTimeCycle::GetFogStart();

    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEFOGTYPE, (void *)rwFOGTYPELINEAR);
    RwRenderStateSet(rwRENDERSTATEFOGCOLOR, (void *)RWRGBALONG(CTimeCycle::GetFogRed(), CTimeCycle::GetFogGreen(),
                                                               CTimeCycle::GetFogBlue(), 255));

    CRenderer::RenderEverythingBarRoads();

    DefinedState();

    CWaterLevel::RenderWater();

    // the function's statics in libGTASA's DWARF: gDegreeShadowZBufferFix (1993; was gBufferFixAmount, which is
    // RenderScene's) and smallestZUnit (1994), unused by mobile's code; PC reads them at 8cd4d8 and 8cd4d4
    static float gDegreeShadowZBufferFix = 2.0f;
    static float smallestZUnit = 1.0f / 16777216.0f;
    {
        float shadowZ = smallestZUnit * gDegreeShadowZBufferFix;
        float clipNearOld = RwCameraGetNearClipPlane(Scene.camera);
        float clipFarOld = RwCameraGetFarClipPlane(Scene.camera);
        float z = TheCamera.Cams[TheCamera.ActiveCam].Front.z;
        z = z > 0.0f ? 0.0f : -z;
        float n = (shadowZ + (shadowZ * 0.25f - shadowZ) * z) * (clipFarOld - clipNearOld);

        RwCameraSetNearClipPlane(Scene.camera, clipNearOld + n);
        RwCameraSetFarClipPlane(Scene.camera, clipFarOld + n);

        CShadows::UpdateStaticShadows();
        if (!CMirrors::bRenderingReflection)
            CShadows::RenderStaticShadows();
        if (!CMirrors::bRenderingReflection)
            CShadows::RenderStoredShadows();

        RwCameraSetNearClipPlane(Scene.camera, clipNearOld);
        RwCameraSetFarClipPlane(Scene.camera, clipFarOld);
    }

    CBirds::Render();
    CGlass::Render();
    CWaterCannons::Render();
    CSpecialFX::Render();
    CRopes::Render();
    CVehicleRecording::Render();

    if (CHeli::GetNumberOfHeliSearchLights() || CTheScripts::GetNumberOfSearchLights())
    {
        CHeli::Pre_SearchLightCone();
        CHeli::RenderAllHeliSearchLights();
        CTheScripts::RenderAllSearchLights();
        CHeli::Post_SearchLightCone();
    }

    CSkidmarks::Render();

    CWeaponEffects::Render();
    CPointLights::RenderFogEffect();
    CMovingThings::Render();

    g_fx.Render(TheCamera.m_pRwCamera, false);

    RwCameraEndUpdate(Scene.camera);

    RpWorldRemoveCamera(Scene.world, Scene.camera);

    Scene.camera = SaveCamera;

    return camera;
}

char *GetLevelSplashScreen(int32 level)
{
    static char *splashScreens[4] = {NULL, "splash1", "splash2", "splash3"};

    return splashScreens[level];
}

void LoadingScreen(const char *pMsg, const char *pMsg2, const char *pSplashName)
{
    if (pMsg)
        CLoadingScreen::SetLoadingBarMsg(pMsg, pMsg2);

    CLoadingScreen::NewChunkLoaded();
}

void PrintRwUsageInfo()
{
}

void MemoryCardVersionCheck()
{
}

void TheGame()
{
    printf("Into TheGame!!!\n");

    CTimer::Initialise();

    CGame::Initialise("DATA\\GTA.DAT");

    LoadingScreen("Starting Game", NULL, NULL);
}

void RenderScene()
{
    bool bUnderWater = CWeather::UnderWaterness > 0.0f;

    // statics of the function in libGTASA's DWARF (3278, 3283), not of the file; mobile's code doesn't use them
    static float gBufferFixAmount = 2.0f;
    static float smallestZUnit = 1.0f / 16777216.0f;

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)NULL);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)FALSE);

    if (CMirrors::TypeOfMirror == CMirrors::MIRTYPE_NONE)
    {
        CMovingThings::Render_BeforeClouds();
        CClouds::Render();
    }

    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, (void *)rwSHADEMODEGOURAUD);

    DoRWRenderHorizon();

    CRenderer::RenderRoads();

    CCoronas::RenderReflections();

    CRenderer::RenderEverythingBarRoads();

    g_breakMan.Render(false);

    CRenderer::RenderFadingInUnderwaterEntities();

    if (!bUnderWater)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
        CWaterLevel::RenderWater();
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
    }

    CRenderer::RenderFadingInEntities();

    if (!CMirrors::bRenderingReflection)
    {
        float zFix = smallestZUnit * gBufferFixAmount;
        float clipNearOld = RwCameraGetNearClipPlane(Scene.camera);
        float lookDownAmount = TheCamera.Cams[TheCamera.ActiveCam].Front.z;
        lookDownAmount = lookDownAmount > 0.0f ? 0.0f : -lookDownAmount;
        float n = (zFix + (zFix * 0.25f - zFix) * lookDownAmount) * (RwCameraGetFarClipPlane(Scene.camera) - clipNearOld);

        RwCameraEndUpdate(Scene.camera);
        RwCameraSetNearClipPlane(Scene.camera, clipNearOld + n);
        RwCameraBeginUpdate(Scene.camera);

        CShadows::UpdateStaticShadows();
        CShadows::RenderStaticShadows();
        CShadows::RenderStoredShadows();

        RwCameraEndUpdate(Scene.camera);
        RwCameraSetNearClipPlane(Scene.camera, clipNearOld);
        RwCameraBeginUpdate(Scene.camera);
    }

    g_breakMan.Render(true);

    CPlantMgr::Render();

    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);

    if (CMirrors::TypeOfMirror == CMirrors::MIRTYPE_NONE)
    {
        CClouds::RenderBottomFromHeight();
        CWeather::RenderRainStreaks();
        CCoronas::RenderSunReflection();
    }

    if (bUnderWater)
    {
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);
        CWaterLevel::RenderWater();
        RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLBACK);
    }

    RenderStencilShadows();
}

void RenderDebugShit()
{
}

void RenderEffects()
{
    CBirds::Render();

    CSkidmarks::Render();

    CRopes::Render();

    CGlass::Render();

    CMovingThings::Render();

    CVisibilityPlugins::RenderReallyDrawLastObjects();

    CCoronas::Render();

    g_fx.Render(TheCamera.m_pRwCamera, false);

    CWaterCannons::Render();

    CWaterLevel::RenderWaterFog();

    CClouds::MovingFogRender();
    CClouds::VolumetricCloudsRender();

    if (CHeli::GetNumberOfHeliSearchLights() || CTheScripts::GetNumberOfSearchLights())
    {
        CHeli::Pre_SearchLightCone();
        CHeli::RenderAllHeliSearchLights();
        CTheScripts::RenderAllSearchLights();
        CHeli::Post_SearchLightCone();
    }

    CWeaponEffects::Render();

    if (CReplay::Mode != REPLAY_MODE_PLAYBACK && !CPad::GetPad(0)->IsDisabled())
        FindPlayerPed()->DrawTriangleForMouseRecruitPed();

    CSpecialFX::Render();
    CVehicleRecording::Render();

    CPointLights::RenderFogEffect();

    CRenderer::RenderFirstPersonVehicle();

    CPostEffects::Render();
}

// the scaled sizes go through HUD_X and HUD_Y: written out as `h / 2 + 170.0f * (h / 448.0f)`, cl does each sum's fiadd
// after the first argument's push, and the macro's brackets round the product put it where the original has it
void Render2dStuff()
{
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);

    RwRenderStateSet(rwRENDERSTATECULLMODE, (void *)rwCULLMODECULLNONE);

    CReplay::Display();

    CPopCycle::Display();

    CPickups::RenderPickUpText();

    if (TheCamera.m_WideScreenOn && !FrontEndMenuManager.m_PrefsUseWideScreen)
    {
        TheCamera.DrawBordersForWideScreen();
    }

    eWeaponType weaponType;
    CPed *pPed = FindPlayerPed();
    if (pPed)
        weaponType = pPed->GetWeapon()->m_eWeaponType;

    Int16 mode = TheCamera.Cams[TheCamera.ActiveCam].Mode;
    bool bFirstPersonWeapon = false;
    if (mode == CCam::MODE_SNIPER || mode == CCam::MODE_SNIPER_RUNABOUT || mode == CCam::MODE_ROCKETLAUNCHER ||
        mode == CCam::MODE_ROCKETLAUNCHER_RUNABOUT || mode == CCam::MODE_CAMERA ||
        mode == CCam::MODE_HELICANNON_1STPERSON)
        bFirstPersonWeapon = true;

    if ((weaponType == WEAPONTYPE_SNIPERRIFLE || weaponType == WEAPONTYPE_ROCKET) && bFirstPersonWeapon)
    {
        CRGBA black(0, 0, 0, 255);

        if (weaponType == WEAPONTYPE_ROCKET)
        {
            CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth,
                                      RsGlobal.screenHeight / 2 - HUD_Y(180.0f)),
                                black);
            CSprite2d::DrawRect(CRect(0.0f, RsGlobal.screenHeight / 2 + HUD_Y(170.0f),
                                      RsGlobal.screenWidth, RsGlobal.screenHeight),
                                black);
        }
        else
        {
            CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth,
                                      RsGlobal.screenHeight / 2 - HUD_Y(210.0f)),
                                black);
            CSprite2d::DrawRect(CRect(0.0f, RsGlobal.screenHeight / 2 + HUD_Y(210.0f),
                                      RsGlobal.screenWidth, RsGlobal.screenHeight),
                                black);
        }
        CSprite2d::DrawRect(CRect(0.0f, 0.0f, RsGlobal.screenWidth / 2 - HUD_X(210.0f),
                                  RsGlobal.screenHeight),
                            black);
        CSprite2d::DrawRect(CRect(RsGlobal.screenWidth / 2 + HUD_X(210.0f), 0.0f,
                                  RsGlobal.screenWidth, RsGlobal.screenHeight),
                            black);
    }

    AudioEngine.DisplayRadioStationName();

    CHud::Draw();

    CSpecialFX::Render2DFXs();
    CUserDisplay::OnscnTimer.ProcessForDisplay();
    CMessages::Display(true);
    CDarkel::DrawMessages();
    CGarages::PrintMessages();
    RenderFontBuffer();
}

void drawMenu()
{
    if (FrontEndMenuManager.m_field5c)
        FrontEndMenuManager.DrawFrontEnd();
}

void Render2dStuffAfterFade()
{
    CHud::DrawAfterFade();

    CMessages::Display(false);
    RenderFontBuffer();
    CCredits::Render();
}

// libGTASA's DWARF declares MultiPlayerMapDatFiles (4739, no location), as Android's text does. With no parameters
// its DIE's place can't tell a removed static from a local (#3549). This exe has no table of map .dat names that an
// initialised static would leave (an uninitialised one cl drops too), so it's written as Android's unused local
void InitialiseGame()
{
    char *MultiPlayerMapDatFiles[8];

    version_number = 78;

    CGame::Initialise("DATA\\GTA.DAT");

    AudioEngine.Restart();

    if (FrontEndMenuManager.WantsToLoad)
    {
        FrontEndMenuManager.m_WantsToRestartGame = true;
    }
}

void DoFade()
{
    if (TIMER_PAUSED)
        return;

    if (JustLoadedDontFadeInYet == true)
    {
        TimeStartedCountingForFade = CTimer::GetTimeInMilliseconds();
        JustLoadedDontFadeInYet = false;
    }

    if (StillToFadeOut == true)
    {
        if (CTimer::GetTimeInMilliseconds() - TimeStartedCountingForFade > TimeToStayFadedBeforeFadeOut)
        {
            StillToFadeOut = false;
            TheCamera.Fade(3.0f, 1);
            TheCamera.ProcessFade();
            TheCamera.ProcessMusicFade();
        }
        else
        {
            TheCamera.SetFadeColour(0, 0, 0);
            TheCamera.Fade(0.0f, 0);
            TheCamera.ProcessFade();
        }
    }

    if (CDraw::FadeValue != 0)
    {
        CRGBA FadeColour;
        Int32 FadeVal32 = CDraw::FadeValue;
        CRect ScreenRect;

        if (TheCamera.m_FadeTargetIsSplashScreen)
            FadeVal32 = 0;

        if (FadeVal32 == 0)
        {
            FadeColour.alpha = 0;
            FadeColour.blue = 0;
            FadeColour.green = 0;
            FadeColour.red = 0;
        }
        else
        {
            FadeColour.red = CDraw::FadeRed * FadeVal32 / FadeVal32;
            FadeColour.green = CDraw::FadeGreen * FadeVal32 / FadeVal32;
            FadeColour.blue = CDraw::FadeBlue * FadeVal32 / FadeVal32;
            FadeColour.alpha = FadeVal32 < 0 ? 0 : FadeVal32;
        }

        ScreenRect.left = -5.0f;
        ScreenRect.right = RsGlobal.screenWidth + 5;
        ScreenRect.top = -5.0f;
        ScreenRect.bottom = RsGlobal.screenHeight + 5;

        CSprite2d::DrawRect(ScreenRect, FadeColour);
    }
}

void FrontendIdle()
{
    CDraw::CalculateAspectRatio();
    CTimer::Update();
    CSprite2d::SetRecipNearClip();
    CSprite2d::InitPerFrame();
    CFont::InitPerFrame();
    CPad::UpdatePads();

    if (FrontEndMenuManager.m_field33)
        FrontEndMenuManager.m_field5c = true;

    FrontEndMenuManager.Process();

    if (RsGlobal.quit)
        return;

    AudioEngine.Service();

    float ViewWindow = CMaths::Tan(CDraw::GetFOV() * (PI / 360.0f));
    CameraSize(Scene.camera, NULL, ViewWindow, CDraw::GetAspectRatio());
    CVisibilityPlugins::SetRenderWareCamera(Scene.camera);
    RwCameraClear(Scene.camera, (RwRGBA *)&gColourTop, rwCAMERACLEARZ);
    if (!RsCameraBeginUpdate(Scene.camera))
        return;

    DefinedState();

    drawMenu();

    SecuromStateDisplay();

    DoFade();
    Render2dStuffAfterFade();
    RenderFontBuffer();
    DoRWStuffEndOfFrame();
}

void Idle(void *param)
{
    static uint32 lastTickTime;
    uint32 timeNow = CTimer::GetCurrentTimeInMilleseconds();

    while (CTimer::GetCurrentTimeInMilleseconds() - lastTickTime < 14)
        ;
    lastTickTime = CTimer::GetCurrentTimeInMilleseconds();

    CTimer::Update();

    CSprite2d::InitPerFrame();
    CFont::InitPerFrame();

    CPointLights::InitForFrame();

    CGame::Process();

    AudioEngine.Service();

    SetLightsWithTimeOfDayColour(Scene.world);

    if (param == NULL)
        return;

    if (!FrontEndMenuManager.m_field5c && TheCamera.GetScreenFadeStatus() != DARK_SCREEN)
    {
        RwV2d pos;
        pos.x = RsGlobal.screenWidth * 0.5f;
        pos.y = RsGlobal.screenHeight * 0.5f;
        RsMouseSetPos(&pos);

        CRenderer::ConstructRenderList();

        CRenderer::PreRender();
        CWorld::ProcessPedsAfterPreRender();

        g_realTimeShadowMan.Update();

        CMirrors::BeforeMainRender();

        if (CWeather::LightningFlash)
        {
            CTimeCycle::SetFogRed(255);
            CTimeCycle::SetFogGreen(255);
            CTimeCycle::SetFogBlue(255);
            if (!DoRWStuffStartOfFrame_Horizon(255, 255, 255, 255, 255, 255, 255))
                return;
        }
        else
        {
            if (!DoRWStuffStartOfFrame_Horizon(
                    CTimeCycle::m_CurrentColours.m_nSkyTopRed, CTimeCycle::m_CurrentColours.m_nSkyTopGreen,
                    CTimeCycle::m_CurrentColours.m_nSkyTopBlue, CTimeCycle::m_CurrentColours.m_nSkyBottomRed,
                    CTimeCycle::m_CurrentColours.m_nSkyBottomGreen, CTimeCycle::m_CurrentColours.m_nSkyBottomBlue, 255))
                return;
        }

        DefinedState();

        RwCameraSetFarClipPlane(Scene.camera, CTimeCycle::GetFarClip());
        Scene.camera->fogPlane = CTimeCycle::GetFogStart();

        CMirrors::RenderMirrorBuffer();

        RenderScene();

        CVisibilityPlugins::RenderWeaponPedsForPC();
        CVisibilityPlugins::ResetWeaponPedsForPC();

        RenderEffects();

        if ((TheCamera.GetBlurType() == 0 || TheCamera.GetBlurType() == 2) && TheCamera.m_ScreenReductionPercentage > 0.0f)
            TheCamera.SetMotionBlurAlpha(150);

        TheCamera.RenderMotionBlur();

        Render2dStuff();
    }
    else
    {
        CDraw::CalculateAspectRatio();
        CameraSize(Scene.camera, NULL, CMaths::Tan(CDraw::GetFOV() * (PI / 360.0f)), CDraw::GetAspectRatio());
        CVisibilityPlugins::SetRenderWareCamera(Scene.camera);
        RwCameraClear(Scene.camera, (RwRGBA *)&gColourTop, rwCAMERACLEARZ);
        if (!RsCameraBeginUpdate(Scene.camera))
            return;
    }

    drawMenu();

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (void *)NULL);
    DoFade();

    Render2dStuffAfterFade();
    CCredits::Render();

    DoRWStuffEndOfFrame();
}

RsEventStatus AppEventHandler(RsEvent event, void *param)
{
    switch (event)
    {
    case rsINITIALIZE:
        CGame::InitialiseOnceBeforeRW();
        return RsInitialize() ? rsEVENTPROCESSED : rsEVENTERROR;

    case rsCAMERASIZE:
    {
        float ViewWindow = CMaths::Tan(CDraw::GetFOV() * (PI / 360.0f));
        CameraSize(Scene.camera, (RwRect *)param, ViewWindow, 4.0f / 3.0f);
        return rsEVENTPROCESSED;
    }

    case rsRWINITIALIZE:
    {
        RwBool rt = Initialise3D(param);
        return rt ? rsEVENTPROCESSED : rsEVENTERROR;
    }

    case rsRWTERMINATE:
        Terminate3D(param);
        return rsEVENTPROCESSED;

    case rsTERMINATE:
        CGame::FinalShutdown();
        return rsEVENTPROCESSED;

    case rsPLUGINATTACH:
        return PluginAttach() ? rsEVENTPROCESSED : rsEVENTERROR;

    case rsINPUTDEVICEATTACH:
        AttachInputDevices();
        return rsEVENTPROCESSED;

    case rsIDLE:
        Idle(param);
        return rsEVENTPROCESSED;

    case rsFRONTENDIDLE:
        FrontendIdle();
        return rsEVENTPROCESSED;

    case rsACTIVATE:
        return rsEVENTPROCESSED;

    default:
        return rsEVENTNOTPROCESSED;
    }
}
