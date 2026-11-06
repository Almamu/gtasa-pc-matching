#pragma once

#include "dma.h"

class CVehicle;
class CZone;

class COnscreenTimer
{
public:
    void Init();
    void Process();
};

class CPlaceName
{
    CZone *pNavZone;
    UInt16 Timer;
public:
    CPlaceName();
    void Init();
    void Process();
    void ProcessAfterFrontEndShutDown();
    void Display();
};

class CCurrentVehicle
{
    CVehicle *pCurrentVehicle;
public:
    CCurrentVehicle();
    void Init();
    void Process();
    void Display();
};

class CUserDisplay
{
public:
    static CPlaceName PlaceName;
    static COnscreenTimer OnscnTimer;
    static CCurrentVehicle CurrentVehicle;
    static void Init();
    static void Process();
};
