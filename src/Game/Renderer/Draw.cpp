#include "Draw.h"
// the original's file works out Camera.h's constants at startup (8546d0, #383)
#include "../Core/Camera.h"
#include "../FrontEnd/Frontend.h"

// The number left bare in this file (#4452) is ms_fFOV's 45.0f to start with, as Android has it. Named since: the wide
// screen aspect ratios (Draw.h)
#include "../skeleton/skeleton.h"

int32 CDraw::Drawn;
int32 CDraw::NotDrawn;
UInt8 CDraw::FadeValue;
UInt8 CDraw::FadeBlue;
UInt8 CDraw::FadeGreen;
UInt8 CDraw::FadeRed;
float CDraw::ms_fAspectRatio;
float CDraw::ms_fNearClipZ;
float CDraw::ms_fFarClipZ;
float CDraw::ms_fLODDistance;
float CDraw::ms_fFOV = 45.0f;
// Android's Draw.cpp:19-22. Nothing on PC reads them, but the original's .bss has their 8 bytes at c3ef90-c3ef97,
// ahead of ms_fLODDistance (the precompiled header lays out the last defined first), which LINK 7.0 needs (#3736)
extern "C" int32 gnNumSimple;
extern "C" int32 gnNumMLO;
int32 gnNumSimple;
int32 gnNumMLO;

void CDraw::SetFOV(float fFOV)
{
    ms_fFOV = fFOV;
}

float CDraw::CalculateAspectRatio()
{
    if (IsWideScreen())
    {
        // the setting (#5554): 4:3, from which the vertical field of view is worked out, cutscene borders or not; the
        // screen's extra width is GetWideScreenScale's. PC's 16:9 here was its row's Vert- world
        ms_fAspectRatio = DEFAULT_ASPECTRATIO;
    }
    else
    {
        if (TheCamera.m_WideScreenOn)
            ms_fAspectRatio = WIDESCREEN_BORDERS_ASPECTRATIO;
        else
            ms_fAspectRatio = DEFAULT_ASPECTRATIO;
    }

    return ms_fAspectRatio;
}

bool CDraw::IsWideScreen()
{
    return FrontEndMenuManager.m_PrefsUseWideScreen != false;
}

float CDraw::GetWideScreenScale()
{
    if (!IsWideScreen() || RsGlobal.screenWidth <= 0 || RsGlobal.screenHeight <= 0)
        return 1.0f;

    return (float)RsGlobal.screenWidth / RsGlobal.screenHeight / DEFAULT_ASPECTRATIO;
}

float HudWideScreenScale()
{
    const float scale = CDraw::GetWideScreenScale();
    return scale > 1.0f ? scale : 1.0f;
}
