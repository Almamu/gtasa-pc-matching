// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

enum eWeatherType
{
    WEATHER_EXTRASUNNY_LA,
    WEATHER_SUNNY_LA,
    WEATHER_EXTRASUNNY_SMOG_LA,
    WEATHER_SUNNY_SMOG_LA,
    WEATHER_CLOUDY_LA,
    WEATHER_SUNNY_SF,
    WEATHER_EXTRASUNNY_SF,
    WEATHER_CLOUDY_SF,
    WEATHER_RAINY_SF,
    WEATHER_FOGGY_SF,
    WEATHER_SUNNY_VEGAS,
    WEATHER_EXTRASUNNY_VEGAS,
    WEATHER_CLOUDY_VEGAS,
    WEATHER_EXTRASUNNY_COUNTRYSIDE,
    WEATHER_SUNNY_COUNTRYSIDE,
    WEATHER_CLOUDY_COUNTRYSIDE,
    WEATHER_RAINY_COUNTRYSIDE,
    WEATHER_EXTRASUNNY_DESERT,
    WEATHER_SUNNY_DESERT,
    WEATHER_SANDSTORM_DESERT,
    WEATHER_UNDERWATER,
    WEATHER_EXTRACOLOURS_1,
    WEATHER_EXTRACOLOURS_2,
    WEATHER_LAST,
};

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
    static Int16 OldWeatherType;
    static Int16 NewWeatherType;
    static float CloudCoverage;
    static float Foggyness;
    static float ExtraSunnyness;
    static float Rainbow;
    static float InterpolationValue;
    static float InTunnelness;
    static bool bScriptsForceRain;
    static float UnderWaterness;
    static float Wind;
    static float SunGlare;
    static float HeadLightsSpectrum;
    static bool LightningFlash;
    static float Foggyness_SF;
    static CVector WindDir;
    static float Rain;
    static float Sandstorm;
    static float WetRoads;
    static UInt32 LightningDuration;
};

// the countryside's test comes third here, sixth in Android's (CClouds::Render)
inline bool IsExtraSunny(Int16 WeatherType)
{
    return WeatherType == WEATHER_EXTRASUNNY_LA || WeatherType == WEATHER_EXTRASUNNY_SMOG_LA ||
           WeatherType == WEATHER_EXTRASUNNY_COUNTRYSIDE || WeatherType == WEATHER_EXTRASUNNY_SF ||
           WeatherType == WEATHER_EXTRASUNNY_VEGAS || WeatherType == WEATHER_EXTRASUNNY_DESERT;
}
