// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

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
    static float Wind;
    static float SunGlare;
    static float HeadLightsSpectrum;
    static bool LightningFlash;
    static float Rain;
    static float CloudCoverage;
    static float Foggyness;
    static float Sandstorm;
    static float WetRoads;
    static UInt32 LightningDuration;
};
