#include "mblur.h"

// the original's file works out Camera.h's MIN_HORIZONTAL_ACCEL at startup (854ff0, #383)
#include "../Core/Camera.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"

// .data 8d5d5c-8d5d63 in definition order (libGTASA's DIEs put BlurOn's definition ahead of drunkColor's). drunkColor
// is Android's `static CRGBA drunkColor(128, 128, 128, 255)` (libGTASA, mblur.cpp:83); PC has it as constant .data with
// no initialiser or atexit stub, which only a destructor-less aggregate gives under cl, so it's an RwRGBA here (RV:
// libGTASA's CRGBA is mobile's form; #3689). Nothing in this build reads either. The unread 0, 1, 2, 0, 2, 3 ahead of
// them and the 1 after them have no name in libGTASA or Android, and stay in asm/
bool CMBlur::BlurOn = true;
// real name unknown: nothing in the original refers to c73c5c-c73c5f, between Drunkness and the header constants, so
// it's defined first, as the precompiled header lays out the last defined first (was unk_c73c5c)
int32 mblurUnreferencedWord;
float CMBlur::Drunkness;
RwRaster *CMBlur::pFrontBuffer;

static RwRGBA drunkColor = {128, 128, 128, 255};

CMBlur::CMBlur()
{
    pFrontBuffer = NULL;
}

// it inlines MotionBlurClose, defined below, so cl puts it after the file's last function (71d7a0, a bare ret)
CMBlur::~CMBlur()
{
    MotionBlurClose();
}

// Motion blur is compiled out of this build too: these keep their signatures and do nothing
void CMBlur::CreateImmediateModeData(RwCamera *camera, RwRect *rect)
{
}

void CMBlur::CreateImmediateModeData(RwCamera *camera, RwRect *rect, RwIm2DVertex *vertex, RwRGBA col, float du,
                                     float dv, float dU, float dV, float ZValue, RwBool Mask)
{
}

void CMBlur::OverlayRender(RwCamera *camera, RwRaster *ras, RwRGBA col, int Type, int ExtraAlpha)
{
}

void CMBlur::OverlayRenderFx(RwCamera *camera, RwRaster *ras)
{
}

void CMBlur::MotionBlurRender(RwCamera *camera, RwUInt32 m_BlurRed, RwUInt32 m_BlurGreen, RwUInt32 m_BlurBlue,
                              RwUInt32 alpha, int BlurType, RwUInt32 AddAlpha)
{
}

RwBool CMBlur::MotionBlurOpen(RwCamera *camera)
{
    RwRect rect;

    return TRUE;
}

RwBool CMBlur::MotionBlurClose()
{
    return TRUE;
}

// value is clamped to [0, 1]: Android tests it with two ifs, and only MIN then MAX give this build's order of the tests
void CMBlur::SetDrunkBlur(float value)
{
    value = MIN(value, 1.0f);
    value = MAX(value, 0.0f);

    Drunkness = value;
}

void CMBlur::ClearDrunkBlur()
{
    CTimer::SetTimeScale(1.0f);
    Drunkness = 0.0f;
}
