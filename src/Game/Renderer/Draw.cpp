#include "Draw.h"
// the original's file works out Camera.h's constants at startup (8546d0, #383)
#include "../Core/Camera.h"

extern "C" bool unk_ba6793;
extern "C" bool unk_b6f065;

float CDraw::ms_fNearClipZ;
float CDraw::ms_fFarClipZ;
float CDraw::ms_fLODDistance;
float CDraw::ms_fFOV = 45.0f;
float CDraw::ms_fAspectRatio;
int32 CDraw::Drawn;
int32 CDraw::NotDrawn;
UInt8 CDraw::FadeRed;
UInt8 CDraw::FadeGreen;
UInt8 CDraw::FadeBlue;
UInt8 CDraw::FadeValue;

void CDraw::SetFOV(float fFOV)
{
    ms_fFOV = fFOV;
}

float CDraw::CalculateAspectRatio()
{
    if (unk_ba6793)
    {
        // FAKEMATCH (#391): the original reads unk_b6f065 on this path too, but both arms being the same is odd
        if (unk_b6f065)
            ms_fAspectRatio = 16.0f / 9.0f;
        else
            ms_fAspectRatio = 16.0f / 9.0f;
    }
    else
    {
        if (unk_b6f065)
            ms_fAspectRatio = 5.0f / 4.0f;
        else
            ms_fAspectRatio = 4.0f / 3.0f;
    }

    return ms_fAspectRatio;
}
