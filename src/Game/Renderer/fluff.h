// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"

class CEntity;
class CObject;

class CMovingThings
{
public:
    static void Init();
    static void Shutdown();
    static void Update();
    static void Render_BeforeClouds();
    static void Render();
};

// Android's fluff.h:25-49, from libGTASA's DWARF
class CScrollBar
{
public:
    UInt32 TimerInString;
    char *String;
    CVector Coors;
    UInt32 CurrCharInString;
    UInt32 NumCharsInCurrString;
    float dX;
    float dY;
    float dZ;
    float Brightness;
    UInt8 ScrollValues[40];
    UInt8 Type;
    bool Active;
    UInt8 R;
    UInt8 G;
    UInt8 B;
    float SpriteSize;
    static Int32 TonightsEvent;
    CScrollBar();
    void Init(CVector, CVector, UInt8, UInt8, UInt8, UInt8, float);
    void Update();
    void Render();
};

class CPlaneTrail
{
public:
    CVector aPoints[16];
    UInt32 aTimeWhenAdded[16];
    void Init();
    void Render(float WeatherAlpha);
    void RegisterPoint(CVector Coors);
};

class CPlaneTrails
{
public:
    static CPlaneTrail aArray[3];
    static void Init();
    static void Render();
    static void RegisterPoint(CVector Coors, UInt32 ID);
    static void Update();
};

class CPlaneBanner
{
public:
    void Init();
    void Render();
    void Update();
    void RegisterPoint(CVector Coors);
};

class CPlaneBanners
{
public:
    static void Init();
    static void Render();
    static void Update();
    static void RegisterPoint(CVector Coors, UInt32 ID);
};

// 0x150 bytes: CEscalators::Init steps through aArray by that
class CEscalator
{
public:
    CVector Point1;  // 0x0
    CVector Point2;  // 0xc
    CVector Point3;  // 0x18
    CVector Point4;  // 0x24
    CMatrix StepMatrix;  // 0x30
    bool bUsed;  // 0x78
    bool bActive;  // 0x79
    bool bGoingDown;  // 0x7a
    Int32 NumNormalStepsNeeded;  // 0x7c
    Int32 NumBiggerStepsNeeded1;  // 0x80
    Int32 NumBiggerStepsNeeded2;  // 0x84
    float FractionPoint2;
    float FractionPoint3;
    CVector SpriteCenter;  // 0x90
    float SpriteSize;  // 0x9c
    float StepShift;  // 0xa0
    CEntity *pOwnerEntity;  // 0xa4
    CObject *pSteps[42];  // 0xa8
    CEscalator()
    {
        bActive = false;
        for (Int32 C = 0; C < 42; C++)
            pSteps[C] = NULL;
    }
    ~CEscalator() {}
    void AddThisOne(const CVector &ArgPoint1, const CVector &ArgPoint2, const CVector &ArgPoint3,
                    const CVector &ArgPoint4, bool ArgGoingDown, CEntity *pOwner);
    void Update();
    void SwitchOff();
};

class CEscalators
{
public:
    static CEscalator aArray[32];
    static void Init();
    static void Update();
    static void Shutdown();
    static void AddOne(const CVector &Point1, const CVector &Point2, const CVector &Point3, const CVector &Point4,
                       bool ArgGoingDown, CEntity *pOwner);
};
