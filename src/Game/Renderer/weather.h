// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

enum eWeatherRegion
{
    WEATHER_REGION_DEFAULT,
    WEATHER_REGION_LA,
    WEATHER_REGION_SF,
    WEATHER_REGION_VEGAS,
    WEATHER_REGION_DESERT,
};

class CWeather
{
public:
    static short WeatherRegion;
    static float UnderWaterness;
    static bool LightningFlash;
    static float Rain;
    static float CloudCoverage;
    static float Foggyness;
    static float Sandstorm;
    static float Wind;
    static CVector WindDir;
    static UInt32 LightningDuration;
};
