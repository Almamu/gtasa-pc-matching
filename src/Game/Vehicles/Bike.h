// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Vehicle.h"

class CBike : public CVehicle
{
public:
    struct CBikeFlags
    {
        UInt8 bShouldNotChangeColour : 1;
        UInt8 bPanelsAreThougher : 1;
        UInt8 bWaterTight : 1;
        UInt8 bGettingPickedUp : 1;
        UInt8 bOnSideStand : 1;
        UInt8 bPlayerBoost : 1;
        UInt8 bEngineOnFire : 1;
        UInt8 bWheelieForCamera : 1;
    };
    uint8 _pad5a0[0x74];  // 0x5a0: not declared yet
    CBikeFlags m_nBikeFlags;  // 0x614

    void GetCorrectedWorldDoorPosition(CVector &vecResult, CVector vecAnimOffset, CVector vecSeatPosition);
    void PlaceOnRoadProperly();
};
