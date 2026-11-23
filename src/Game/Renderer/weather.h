// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Audio/AEWeatherAudioEntity.h"
#include "../Core/dma.h"
#include "../Maths/Vector.h"

// The weather types (indices into timecyc.dat's columns)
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

// CWeather::WeatherRegion: the enumerators are the DWARF's (an anonymous enum of weather.h)
enum eWeatherRegion
{
    WEATHERREGION_DEFAULT,
    WEATHERREGION_LA,
    WEATHERREGION_SF,
    WEATHERREGION_VEGAS,
    WEATHERREGION_DESERT,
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
    static Int16 ForcedWeatherType;
    static Int32 WeatherTypeInList;
    static float WaterDepth;
    static float WindClipped;
    static float Wavyness;
    static float HeatHaze;
    static float HeatHazeFXControl;
    static float WaterFog;
    static float WaterFogFXControl;
    static bool LightningBurst;
    static UInt32 LightningStart;
    static UInt32 WhenToPlayLightningSound;
    static UInt32 LightningFlashLastChange;
    static Int32 LightningStartX;
    static Int32 LightningStartY;
    static Int32 CurrentRainParticleStrength;
    static float Earthquake;
    // Android's header has these five here (weather.h:87-91, the DWARF's too), as part of the count paid when the
    // precompiled header came to be made through #pragma hdrstop (#3750): its CPool instances' 18 symbols and sprite2d.h's
    // TempBufferRenderIndexList, now only where Android declares it (Sprite.h), left the .pch. These 10 and
    // loadingscreen.h's bLoadingScene give 11 of the 19 back to every unit; nothing PC has is left to pay the other 8
    // (hdr2's journal 2026-11-23-1400), so the change is held
    static Int16 Stored_OldWeatherType;
    static Int16 Stored_NewWeatherType;
    static float Stored_InterpolationValue;
    static float Stored_Rain;
    static bool Stored_StateStored;
    static Int32 StreamAfterRainTimer;
    static float TrafficLightsBrightness;
private:
    // Android's: PC defines them (c813ec, c8133c) but nothing reads them
    static CVector TwisterPos[3];
    static Int32 TwisterIndex;
    static CAEWeatherAudioEntity m_WeatherAudioEntity;
public:
    static void Init();
    static void Update();
    static void UpdateWeatherRegion(CVector *pCoors);
    static void UpdateInTunnelness();
    static void ForceWeather(Int16 Type);
    static void ForceWeatherNow(Int16 Type);
    static void ReleaseWeather();
    static Int8 *FindWeatherTypesList();
    static void SetWeatherToAppropriateTypeNow();
    static void AddStreamAfterRain();
    static void AddSandStormParticles();
    static void AddRain();
    static void AddHeatHaze();
    static void RenderRainStreaks();
    static bool ForecastWeather(Int32 WeatherType, Int32 HoursAhead);
    static bool IsRaining() { return Rain >= 0.2f; }
};

inline bool IsSandStorm(Int16 WeatherType)
{
    return WeatherType == WEATHER_SANDSTORM_DESERT;
}

// PC tests the types in another order than Android's for IsSunny, IsExtraSunny and IsCloudy (from the inlined copies
// in CWeather::Update and IsCloudy's own copy, 0x72a410)
inline bool IsSunny(Int16 WeatherType)
{
    return WeatherType == WEATHER_SUNNY_LA || WeatherType == WEATHER_SUNNY_SMOG_LA ||
           WeatherType == WEATHER_SUNNY_COUNTRYSIDE || WeatherType == WEATHER_SUNNY_SF ||
           WeatherType == WEATHER_SUNNY_VEGAS || WeatherType == WEATHER_SUNNY_DESERT;
}

// the countryside's test comes third here, sixth in Android's (CClouds::Render)
inline bool IsExtraSunny(Int16 WeatherType)
{
    return WeatherType == WEATHER_EXTRASUNNY_LA || WeatherType == WEATHER_EXTRASUNNY_SMOG_LA ||
           WeatherType == WEATHER_EXTRASUNNY_COUNTRYSIDE || WeatherType == WEATHER_EXTRASUNNY_SF ||
           WeatherType == WEATHER_EXTRASUNNY_VEGAS || WeatherType == WEATHER_EXTRASUNNY_DESERT;
}

inline bool IsCloudy(Int16 WeatherType)
{
    return WeatherType == WEATHER_CLOUDY_LA || WeatherType == WEATHER_CLOUDY_COUNTRYSIDE ||
           WeatherType == WEATHER_CLOUDY_VEGAS || WeatherType == WEATHER_CLOUDY_SF;
}

inline bool IsRainy(Int16 WeatherType)
{
    return WeatherType == WEATHER_RAINY_COUNTRYSIDE || WeatherType == WEATHER_RAINY_SF;
}

// Not in Android's header: weather.cpp's inline copies have it after IsRainy (0x72a460); its name is unknown
inline bool IsFoggy(Int16 WeatherType) // real name unknown: named from what it does, after IsRainy (was sub_72A460)
{
    return WeatherType == WEATHER_FOGGY_SF;
}
