// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

struct tVehicleAudioSettings;

class CAERadioTrackManager
{
public:
    void Service(int TrackPlayTime);
    void Reset();
    void ResetStatistics();
    void StartRadio(Int8 Station, Int8 BassSetting, float BassFactor, Bool8 bSkipTrack);
    void StartRadio(tVehicleAudioSettings *pSettings);
    void StopRadio(tVehicleAudioSettings *pSettings, Bool8 bForceStop);
    void RetuneRadio(Int8 Station);
    void SetRadioAutoRetuneOnOff(Bool8 On);
    void SetBassEnhanceOnOff(Bool8 On);
    void SetBassSetting(Int8 Setting, float BassFactor);
    void InitialiseRadioStationID(Int8 Station);
    Bool8 IsRadioOn();
    Bool8 HasRadioRetuneJustStarted();
    GxtChar *GetRadioStationName(Int8 Station);
    void GetRadioStationNameKey(Int8 Station, char *KeyName);
    Int32 *GetRadioStationListenTimes();
    void DisplayRadioStationName();
    Int8 GetCurrentRadioStationID();
    Bool8 IsVehicleRadioActive();
    static bool Save();
    static bool Load();
};

extern CAERadioTrackManager AERadioTrackManager;
