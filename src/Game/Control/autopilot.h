// Partial: declarations are added as decompiled units need them.
#pragma once

#include "pathfind.h"
#include "../Maths/Vector.h"

// 0x98 bytes: it's at 0x390 in CVehicle, and m_nVehicleFlags follows at 0x428
class CAutoPilot
{
public:
    enum
    {
        DRIVINGMODE_STOPFORCARS,  // stops for cars, peds and objects; stops at lights
        DRIVINGMODE_SLOWDOWNFORCARS,  // slows down for cars, peds and objects; stops at lights
        DRIVINGMODE_AVOIDCARS,  // weaves round cars and peds at cruise speed; ignores lights
        DRIVINGMODE_PLOUGHTHROUGH,  // drives at cruise speed, round nothing; ignores lights
        DRIVINGMODE_STOPFORCARS_IGNORELIGHTS,  // as DRIVINGMODE_STOPFORCARS, but ignores lights
        DRIVINGMODE_AVOIDCARS_OBEYLIGHTS,  // as DRIVINGMODE_AVOIDCARS, but stops at lights
        DRIVINGMODE_AVOIDCARS_STOPFORPEDS_OBEYLIGHTS,
    };

    enum
    {
        MISSION_NONE,  // the rest not declared yet
        MISSION_FOLLOW_RECORDED_PATH = 34,
    };

    enum
    {
        TEMPACT_NONE,
        TEMPACT_WAIT,
        TEMPACT_EMPTYTOBEREUSED,
        TEMPACT_REVERSE,
        TEMPACT_HANDBRAKETURNLEFT,
        TEMPACT_HANDBRAKETURNRIGHT,
        TEMPACT_HANDBRAKESTRAIGHT,  // the rest not declared yet
    };

    CNodeAddress OldNode;
    CNodeAddress NewNode;
    CNodeAddress VeryOldNode;
    Int32 TimeToLeaveLink;
    Int32 TimeToGetToNextLink;
    CLinkAddress OldLink;
    CLinkAddress NewLink;
    CLinkAddress VeryOldLink;
    UInt32 LastTimeNotStuck;
    UInt32 LastTimeMoving;
    Int8 InvertDirVeryOldLink;
    Int8 InvertDirOldLink;
    Int8 InvertDirNewLink;
    Int8 OldLane;  // 0x27
    Int8 NewLane;  // 0x28
    Int8 DrivingMode;  // 0x29
    Int8 Mission;  // 0x2a
    Int8 TempAction;  // 0x2b
    UInt32 TempActionFinish;  // 0x2c
    UInt32 LastTimeWeStartedTempActReverse;  // 0x30
    UInt8 WhatToTryForReverse;  // 0x34
    UInt8 NumTimesWantingToChangeNodes;  // 0x35
    float ActualSpeed;  // 0x38
    float MaxSpeedBuffer;  // 0x3c
    UInt8 CruiseSpeed;  // 0x40
    uint8 _pad41[0xa];  // 0x41: not declared yet
    UInt8 SlowingDownForCar : 1;  // 0x4b
    UInt8 SlowingDownForPed : 1;
    UInt8 AvoidLevelTransitions : 1;
    UInt8 bAlwaysInFastLane : 1;
    UInt8 bAlwaysInSlowLane : 1;
    UInt8 bWarnTargetEntity : 1;
    UInt8 bDontGoAgainstTraffic : 1;
    UInt8 bLeaveAfterAWhile : 1;
    uint8 _pad4c[0x3];  // 0x4c: not declared yet
    uint8 TargetReachedDist;  // 0x4f
    uint8 _pad50[0xc];  // 0x50: not declared yet
    CVector TargetCoors;  // 0x5c
    uint8 _pad68[0x24];  // 0x68: not declared yet
    CEntity *pTargetEntity;  // 0x8c
    uint8 _pad90[0x4];  // 0x90: not declared yet
    Int8 RecordingNumber;  // 0x94
    uint8 _pad95[0x3];  // 0x95: not declared yet
};
