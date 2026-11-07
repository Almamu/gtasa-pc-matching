// Partial: declarations are added as decompiled units need them.
#pragma once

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
    static float WetRoads;
    static float CloudCoverage;
    static float Foggyness;
    static float Rain;
    static float Wind;
    static float SunGlare;
    static float HeadLightsSpectrum;
    static bool LightningFlash;
};
