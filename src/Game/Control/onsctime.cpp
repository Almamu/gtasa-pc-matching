#include "onsctime.h"

#include <stdio.h>
#include <string.h>

#include "script.h"
#include "../Core/Camera.h"
#include "../Core/Timer.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (849ec0-849f60, #383)
#include "../Vehicles/handlingMgr.h"

class CAudioEngine
{
public:
    void ReportFrontendAudioEvent(int AudioEvent, float fVolumeOffsetdB, float fFrequencyScaling);
};

extern CAudioEngine AudioEngine;

class CHud
{
public:
    static bool m_Wants_To_Draw_Hud;
};

class CReplay
{
public:
    static uint8 Mode;
};

void COnscreenTimerEntry::ProcessForDisplayClock()
{
    Int32 TotalSeconds = *(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] / 1000;

    Int32 Minutes = TotalSeconds / 60;
    Int32 Seconds = TotalSeconds % 60;

    sprintf(ClockString, "%02d:%02d", Minutes % 100, Seconds);
}

void COnscreenCounterEntry::ProcessForDisplayCounter(UInt16 CounterDisplayMethod)
{
    Int32 CounterValue1 = *(Int32 *)&CTheScripts::ScriptSpace[CounterIndex];
    CounterValue1 = CounterValue1 < 0 ? 0 : CounterValue1;

    Int32 CounterValue2;
    if (CounterDisplayMethod == 2)
        CounterValue2 = *(Int32 *)&CTheScripts::ScriptSpace[CounterIndex2];

    switch (CounterDisplayMethod)
    {
    case 0:
    case 1:
        sprintf(CounterString, "%d", CounterValue1);
        break;
    case 2:
        sprintf(CounterString, "%d / %d", CounterValue1, CounterValue2);
        break;
    }
}

void COnscreenCounterEntry::SetColourID(uint8 iCol_id)
{
    iColour_id = iCol_id;
}

void COnscreenTimerEntry::Process()
{
    if (ClockIndex <= 0)
        return;

    Int32 TimeStep = CTimer::GetTimeElapsedInMilliseconds();
    Int32 OldTimeInSeconds = *(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] / 1000;

    if (bCountDown)
    {
        *(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] -= TimeStep;

        if (*(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] < 0)
        {
            *(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] = 0;
            ClockIndex = 0;
            ClockTextKey[0] = 0;
            Clock = false;
        }
        else if (OldTimeInSeconds < SecsToStartBeeping)
        {
            if (TheCamera.m_WideScreenOn == false)
                AudioEngine.ReportFrontendAudioEvent(33, 0.0f, 1.0f);
        }
    }
    else
    {
        *(Int32 *)&CTheScripts::ScriptSpace[ClockIndex] += TimeStep;
    }
}

void COnscreenTimer::Init()
{
    UInt16 loop, loop2;

    FreezeTimers = false;

    for (loop = 0; loop < 4; loop++)
    {
        CounterEntry[loop].CounterIndex = 0;
        CounterEntry[loop].CounterIndex2 = 0;
        for (loop2 = 0; loop2 < 10; loop2++)
            CounterEntry[loop].CounterTextKey[loop2] = 0;
        CounterEntry[loop].CounterDisplayMethod = 0;
        CounterEntry[loop].Counter = false;
        CounterEntry[loop].bFlashWhenFirstDisplayed = true;
    }

    for (loop = 0; loop < 1; loop++)
    {
        TimerEntry[loop].ClockIndex = 0;
        for (loop2 = 0; loop2 < 10; loop2++)
            TimerEntry[loop].ClockTextKey[loop2] = 0;
        TimerEntry[loop].Clock = false;
        TimerEntry[loop].bCountDown = true;
        TimerEntry[loop].SecsToStartBeeping = 12;
    }
}

#ifdef NONMATCHING
// Both helpers inline at the default limits once the one timer is processed in a loop of one, as Process does: that brings
// their weighted scores from 88 and 95 down to 57 and 73, against 74. What's left is the same in cl 13 and VC10: both
// originals keep a pointer to the counter entry for the CounterIndex test (ebp in cl 13's, ebx in Steam's) beside the one
// to CounterString, where this has only the one, and with that register free, the constant 1 goes in ebx and the stores
// of true, the cmp with 1 and the loop's decrement use it. Indexing the array instead of pTempCounter, for the test, the
// call or all of it, didn't change that.
// Tried (n4a): Android's text (the timer outside a loop: the helpers stop inlining, 0x63 bytes), and truthy or != 0
// index tests for either loop: the counter loop keeps one pointer and 1 in ebx.
void COnscreenTimer::ProcessForDisplay()
{
    UInt16 loop;
    COnscreenTimerEntry *pTempTimer;
    COnscreenCounterEntry *pTempCounter;

    if (CHud::m_Wants_To_Draw_Hud)
    {
        ClockOrCountersToDisplay = false;

        for (loop = 0; loop < 1; loop++)
        {
            pTempTimer = &TimerEntry[loop];
            pTempTimer->Clock = false;
            if (pTempTimer->ClockIndex > 0)
            {
                pTempTimer->ProcessForDisplayClock();
                pTempTimer->Clock = true;
                ClockOrCountersToDisplay = true;
            }
        }

        for (loop = 0; loop < 4; loop++)
        {
            pTempCounter = &CounterEntry[loop];
            pTempCounter->Counter = false;
            if (pTempCounter->CounterIndex > 0)
            {
                pTempCounter->ProcessForDisplayCounter(pTempCounter->CounterDisplayMethod);
                pTempCounter->Counter = true;
                ClockOrCountersToDisplay = true;
            }
        }
    }
}
#endif

void COnscreenTimer::Process()
{
    UInt16 loop;
    COnscreenTimerEntry *pTempEntry;

    if (CReplay::Mode == 1 || FreezeTimers)
        return;

    for (loop = 0; loop < 1; loop++)
    {
        pTempEntry = &TimerEntry[loop];
        pTempEntry->Process();
    }
}

void COnscreenTimer::AddClock(UInt32 NewClockIndex, Char *pTextKey, bool bCountdown)
{
    UInt16 loop = 0;
    COnscreenTimerEntry *pTempEntry = &TimerEntry[loop];

    while (loop < 1)
    {
        if (pTempEntry->ClockIndex == 0)
        {
            pTempEntry->ClockIndex = NewClockIndex;
            pTempEntry->bCountDown = bCountdown;
            if (pTextKey)
                strncpy(pTempEntry->ClockTextKey, pTextKey, 10);
            else
                pTempEntry->ClockTextKey[0] = 0;
            return;
        }
        loop++;
        pTempEntry++;
    }
}

// Equivalent: Two encodings only, which the same code in AddCounterCounter doesn't have: the lea's base and index are swapped, and the
// original's push 10 is the 5-byte form. See docs/symptoms/2026-11-06-2358-some-of-the-original-isnt-what-cl-emits.md
void COnscreenTimer::AddCounter(UInt32 NewCounterIndex, UInt16 DisplayMethod, Char *pTextKey, UInt16 CounterSlot)
{
    UInt16 loop;
    COnscreenCounterEntry *pTempEntry = &CounterEntry[CounterSlot];

    if (pTempEntry->CounterIndex == 0)
    {
        pTempEntry->CounterIndex = NewCounterIndex;
        if (pTextKey)
            strncpy(pTempEntry->CounterTextKey, pTextKey, 10);
        else
            pTempEntry->CounterTextKey[0] = 0;
        pTempEntry->CounterIndex2 = 0;
        pTempEntry->CounterDisplayMethod = DisplayMethod;
        pTempEntry->bFlashWhenFirstDisplayed = true;
        pTempEntry->SetColourID(3);
    }
}

void COnscreenTimer::AddCounterCounter(UInt32 NewCounterIndex1, UInt32 NewCounterIndex2, Char *pTextKey,
                                       UInt16 CounterSlot)
{
    UInt16 loop;
    COnscreenCounterEntry *pTempEntry = &CounterEntry[CounterSlot];

    if (pTempEntry->CounterIndex == 0)
    {
        pTempEntry->CounterIndex = NewCounterIndex1;
        pTempEntry->CounterIndex2 = NewCounterIndex2;
        if (pTextKey)
            strncpy(pTempEntry->CounterTextKey, pTextKey, 10);
        else
            pTempEntry->CounterTextKey[0] = 0;
        pTempEntry->CounterDisplayMethod = 2;
        pTempEntry->bFlashWhenFirstDisplayed = true;
    }
}

void COnscreenTimer::ClearClock(UInt32 ClockIndex)
{
    UInt16 loop;

    for (loop = 0; loop < 1; loop++)
    {
        if (TimerEntry[loop].ClockIndex == ClockIndex)
        {
            TimerEntry[loop].ClockIndex = 0;
            TimerEntry[loop].ClockTextKey[0] = 0;
            TimerEntry[loop].Clock = false;
            TimerEntry[loop].bCountDown = true;
        }
    }
}

void COnscreenTimer::ClearCounter(UInt32 CounterIndex)
{
    UInt16 loop;

    for (loop = 0; loop < 4; loop++)
    {
        if (CounterEntry[loop].CounterIndex == CounterIndex)
        {
            CounterEntry[loop].CounterIndex = 0;
            CounterEntry[loop].CounterIndex2 = 0;
            CounterEntry[loop].CounterTextKey[0] = 0;
            CounterEntry[loop].CounterDisplayMethod = 0;
            CounterEntry[loop].Counter = false;
        }
    }
}

void COnscreenTimer::SetCounterFlashWhenFirstDisplayed(UInt32 CounterIndex, Bool8 bFlash)
{
    UInt16 loop;

    for (loop = 0; loop < 4; loop++)
    {
        if (CounterEntry[loop].CounterIndex == CounterIndex)
            CounterEntry[loop].bFlashWhenFirstDisplayed = bFlash;
    }
}

void COnscreenTimer::SetClockBeepCountdownSecs(UInt32 TimerIndex, UInt32 Secs)
{
    UInt16 loop;

    // 4 here, past the one entry: Android has 1
    for (loop = 0; loop < 4; loop++)
    {
        if (TimerEntry[loop].ClockIndex == TimerIndex)
            TimerEntry[loop].SecsToStartBeeping = Secs;
    }
}

void COnscreenTimer::SetCounterColourID(UInt32 CounterIndex, uint8 ColourID)
{
    UInt16 loop;

    for (loop = 0; loop < 4; loop++)
    {
        if (CounterEntry[loop].CounterIndex == CounterIndex)
            CounterEntry[loop].SetColourID(ColourID);
    }
}
