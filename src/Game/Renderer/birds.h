// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

// The DWARF's anonymous enum (birds.h:82): what a bird is doing (CBird::Activity)
enum
{
    CACT_NONE,
    CACT_FLYAWAYATRANDOM,
    CACT_FLYTOWARDSCAM,
};

// 0x44 bytes
class CBird
{
public:
    CVector Coors;  // 0x00
    CVector Speed;  // 0x0c
    CVector DesiredSpeed;  // 0x18
    float Orientation;  // 0x24
    UInt32 StartMovementTime;  // 0x28
    UInt32 FlapTime;  // 0x2c
    float Scale;  // 0x30
    float Range;  // 0x34
    UInt8 Activity;  // 0x38: CACT_*
    UInt8 R;  // 0x39
    UInt8 G;  // 0x3a
    UInt8 B;  // 0x3b
    UInt8 WingR;  // 0x3c
    UInt8 WingG;  // 0x3d
    UInt8 WingB;  // 0x3e
    bool bActive;  // 0x3f
    bool bCircle;  // 0x40
};

// the bird slots (CBirds::aBirds); name ours, not the original's (unconfirmed)
#define MAX_NUM_BIRDS 6

class CBirds
{
public:
    // The DWARF's anonymous enum in CBirds (birds.h:117): the bird types
    enum
    {
        SEAGULL,
        VULTURE,
        PIGEON,
    };
    static Int32 NumberOfBirds;
    static bool bHasBirdBeenShot;
    static CVector BirdShotAt;
    static CBird aBirds[MAX_NUM_BIRDS];
    static void Init();
    static void Update();
    static void CreateNumberOfBirds(CVector CreationCoors, CVector TargetCoors, Int32 NumBirdsToBeCreated, Int32 Type,
                                    bool bLineTest);
    static void Render();
    static void Shutdown();
    static void HandleGunShot(const CVector *pShotStart, const CVector *pShotEnd);
};
