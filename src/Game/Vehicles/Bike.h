// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Vehicle.h"
#include "../Animation/AnimManager.h"
#include "../Maths/matrix.h"

// in Android's Vehicle.h
class CRideAnimData
{
public:
    AssocGroupId m_animGroup;  // 0x00
    float m_fBarSteerAngle;  // 0x04
    float m_fLeanAngle;  // 0x08
    float m_fDesiredLeanAngle;  // 0x0c
    float m_fLeanFwd;  // 0x10
    float m_fAnimLeanLeft;  // 0x14
    float m_fAnimLeanFwd;  // 0x18
    CRideAnimData();
    ~CRideAnimData();
};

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
    uint8 _pad5a0[0x2c];  // 0x5a0: not declared yet
    CMatrix m_LeanMatrix;  // 0x5cc
    CBikeFlags m_nBikeFlags;  // 0x614
    uint8 _pad615[0x2b];  // 0x615: not declared yet
    CRideAnimData RideAnimData;  // 0x640 (CShadows::StoreShadowForVehicle reads its lean angle at 0x648)

    void GetCorrectedWorldDoorPosition(CVector &vecResult, CVector vecAnimOffset, CVector vecSeatPosition);
    void PlaceOnRoadProperly();
};
