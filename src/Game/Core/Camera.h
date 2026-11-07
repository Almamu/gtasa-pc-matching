// Partial: declarations are added as decompiled units need them.
#pragma once

#include "Placeable.h"
#include "dma.h"
#include "../Maths/Vector.h"

// One of the cutscene camera's splines: its number of points, then each point's floats (cutscenecamera.cpp)
class CCamPathSplines
{
public:
    float *m_arr_PathData;
    CCamPathSplines() { m_arr_PathData = NULL; }
    ~CCamPathSplines() {}
};

class CCam
{
public:
    uint8 _pad0[0x10];
    UInt32 m_uiFinishTime;  // 0x10
    uint8 _pad14[0x7c];
    float m_fTimeElapsedFloat;  // 0x90
    uint8 _pad94[0x20];
    float FOV;  // 0xb4
    uint8 _padb8[0x90];
    CVector m_cvecTargetCoorsForFudgeInter;  // 0x148
    uint8 _pad154[0x3c];
    CVector Front;  // 0x190
    CVector Source;  // 0x19c
    CVector SourceBeforeLookBehind;  // 0x1a8
    CVector Up;  // 0x1b4

    void Process_FlyBy(const CVector &ThisCamsTarget, float TargetOrientation, float SpeedVar, float SpeedVarDesired);
};

class CCamera : public CPlaceable
{
public:
    uint8 _pad18[0x5];
    bool m_bcutsceneFinished;  // 0x1d
    uint8 _pad1e[0x15];
    bool8 m_bStartingSpline;  // 0x33
    uint8 _pad34[0xbc];
    float LODDistMultiplier;  // 0xf0
    uint8 _padf4[0x4c];
    float m_fPositionAlongSpline;  // 0x140
    uint8 _pad144[0x81c];
    CCamPathSplines m_arrPathArray[4];  // 0x960

    Bool8 Get_Just_Switched_Status();
};

extern CCamera TheCamera;
