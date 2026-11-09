#pragma once

#include "../Core/dma.h"

typedef struct
{
    float fMaxVelocity;
    float fChangeUpVelocity;
    float fChangeDownVelocity;
} tGearRatio;

class cTransmission
{
public:
    // public only for CAEVehicleAudioEntity::ProcessPlayerVehicleEngine: declaring Android's GetGearMaxVel here moves
    // CEventHandler::ComputePotentialPedCollideResponse (4c27d4)
    tGearRatio m_GearRatio[6];
    char m_nDriveType;
    char m_nEngineType;
    uint8 m_nNumberOfGears;
    uint32 m_nFlags;
    float m_fEngineAcceleration;
    float m_fEngineInertia;
    float m_fMaxVelocity;
    float m_fMaxFlatVelocity;
    float m_fMaxReverseVelocity;
    float m_fVelocity;
    cTransmission();
    void InitGearRatios();
    float CalculateDriveAcceleration(const float &fThrottleSetting, uint8 &nCurrentGear, float &fGearChangeCount,
                                     const float &v, float *pEngineRevs, float *pEngineForce,
                                     uint8 nDriveWheelsOnGround, uint8 nFasterCheat);
    void CalculateGearForSimpleCar(float CurrentVel, uint8 &nCurrentGear);
    float GetGearChangeUpVel(uint8 Gear) { return m_GearRatio[Gear].fChangeUpVelocity; }
    float GetGearChangeDownVel(uint8 Gear) { return m_GearRatio[Gear].fChangeDownVelocity; }
    void DisplayGearRatios();
};
