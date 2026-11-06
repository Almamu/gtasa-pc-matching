#include "AEAudioEnvironment.h"
#include "../Core/Camera.h"
#include "../Maths/Maths.h"

float CAEAudioEnvironment::GetDopplerRelativeFrequency(float fOldDistance, float fNewDistance,
                                                       UInt32 TimeOldDistanceUpdated, UInt32 TimeNewDistanceUpdated,
                                                       float fDopplerScale)
{
    float fDistanceChange;
    float fRelativeVelocityMpS;
    float fAbsRelativeVelocityMpS;
    UInt32 TimeStep;

    fDistanceChange = fNewDistance - fOldDistance;

    if (TheCamera.Get_Just_Switched_Status() || fDopplerScale == 0.0f || fDistanceChange == 0.0f ||
        TimeNewDistanceUpdated <= TimeOldDistanceUpdated)
        return 1.0f;

    TimeStep = TimeNewDistanceUpdated - TimeOldDistanceUpdated;

    fRelativeVelocityMpS = fDistanceChange * 1000.0 / (float)TimeStep * fDopplerScale;

    fAbsRelativeVelocityMpS = CMaths::Abs(fRelativeVelocityMpS);
    if (fAbsRelativeVelocityMpS >= 340.0f)
        return 1.0f;

    if (fRelativeVelocityMpS >= 0.0f)
    {
        fRelativeVelocityMpS = MIN(35.0f, fRelativeVelocityMpS);
        return 340.0f / (fRelativeVelocityMpS + 340.0f);
    }
    else
    {
        fRelativeVelocityMpS = MAX(-35.0f, fRelativeVelocityMpS);
        return 340.0f / (fRelativeVelocityMpS + 340.0f);
    }
}
