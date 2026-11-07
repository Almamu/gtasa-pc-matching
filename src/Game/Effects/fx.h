// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

enum FxQuality_e
{
    FX_QUALITY_LOW,
    FX_QUALITY_MEDIUM,
    FX_QUALITY_HIGH,
    FX_QUALITY_VERY_HIGH,
};

class FxSystem_c;

class Fx_c
{
public:
    FxSystem_c *m_fxSysBlood;
    FxSystem_c *m_fxSysBoatSplash;
    FxSystem_c *m_fxSysBubble;
    FxSystem_c *m_fxSysDebris;
    FxSystem_c *m_fxSysSmoke;
    FxSystem_c *m_fxSysGunshell;
    FxSystem_c *m_fxSysSand;
    FxSystem_c *m_fxSysSand2;
    FxSystem_c *m_fxSysSmokeHuge;
    FxSystem_c *m_fxSysSmoke2;
    FxSystem_c *m_fxSysSpark;
    FxSystem_c *m_fxSysSpark2;
    FxSystem_c *m_fxSysSplash;
    FxSystem_c *m_fxSysWake;
    FxSystem_c *m_fxSysWaterSplash;
    FxSystem_c *m_fxSysWheelDirt;
    FxSystem_c *m_fxSysGlass;
    FxQuality_e GetFxQuality();
};

extern Fx_c g_fx;
