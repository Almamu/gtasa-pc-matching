#include <windows.h>

#include "AEAudioUtility.h"
#include "../Core/General.h"
#include "../Core/Physical.h"
#include "../Core/World.h"
#include "../Core/player.h"
#include "../Maths/Maths.h"
#include "../Peds/PlayerPed.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84c2b0-84c350, #383)
#include "../Vehicles/handlingMgr.h"

int gScriptBanksLookup[30] = {352, 310, 296, 291, 242, 291, 222, 209, 291, 167, 163, 160, 265, 304, 158,
                              291, 291, 292, 171, 198, 226, 293, 319, 345, 351, 266, 183, 153, 298, 339};

float CAEAudioUtility::m_sfLogLookup[50][2];

// Placeholders: Android asks its OS layer for the time
LARGE_INTEGER Frequency;
extern uint64 unk_b610f8;

Int32 CAEAudioUtility::GetRandomNumberInRange(Int32 Min, Int32 Max)
{
    // FAKEMATCH (#589): the binary has two forms of this, and CGeneral's is the other one
    float num = CGeneral::GetRandomNumber16() / 32768.0f;
    return Min + (Int32)(num * (Max + 1 - Min));
}

float CAEAudioUtility::GetRandomNumberInRange(float Min, float Max)
{
    return CGeneral::GetRandomNumberInRange(Min, Max);
}

Bool8 CAEAudioUtility::ResolveProbability(float Probability)
{
    if (Probability >= 1.0f)
        return true;

    return GetRandomNumberInRange(0.0f, 1.0f) < Probability;
}

Bool8 CAEAudioUtility::GetBankAndSoundFromScriptSlotAudioEvent(tAudioEvent *pScriptSlotAudioEvent, int *pBankID,
                                                               int *pSoundID, int Slot)
{
    if (*pScriptSlotAudioEvent < 1800)
        return false;

    if (*pScriptSlotAudioEvent < 2000)
    {
        *pBankID = gScriptBanksLookup[*pScriptSlotAudioEvent - 1800];
        *pSoundID = -1;
    }
    else if (*pScriptSlotAudioEvent == 0xffff)
    {
        *pBankID = 291;

        if (Slot >= 0 && Slot < 4)
            *pSoundID = (Slot % 2) * 2;
        else
            *pSoundID = 0;
    }
    else
    {
        *pBankID = (int)CMaths::Floor((*pScriptSlotAudioEvent - 2000) / 200.0f) + 147;
        *pSoundID = (*pScriptSlotAudioEvent - 2000) % 200;
    }

    return true;
}

float CAEAudioUtility::GetPiecewiseLinear(float fRatio, Int16 Nodes, float (*Graph)[2])
{
    float fLinearRatio;
    float fOutput;
    Int16 i;

    if (fRatio > Graph[Nodes - 1][0])
        return Graph[Nodes - 1][1];

    if (fRatio <= Graph[0][0])
        return Graph[0][1];

    for (i = 0; i < Nodes; i++)
    {
        if (Graph[i][0] >= fRatio)
            break;
    }

    fLinearRatio = (fRatio - Graph[i - 1][0]) / (Graph[i][0] - Graph[i - 1][0]);

    fOutput = Graph[i - 1][1] + fLinearRatio * (Graph[i][1] - Graph[i - 1][1]);

    return fOutput;
}

CVehicle *CAEAudioUtility::FindVehicleOfPlayer()
{
    CVehicle *pVehicle;
    CPed *pPlayerPed;

    pVehicle = FindPlayerVehicle(CWorld::PlayerInFocus, true);
    pPlayerPed = FindPlayerPed(-1);

    if (!pVehicle && pPlayerPed && pPlayerPed->m_pAttachToEntity)
    {
        if (pPlayerPed->m_pAttachToEntity->GetIsTypeVehicle())
            pVehicle = (CVehicle *)pPlayerPed->m_pAttachToEntity;
    }

    return pVehicle;
}

float CAEAudioUtility::AudioLog10(float fRatio)
{
    if (fRatio >= 0.00001f)
        return CMaths::Log10(fRatio);

    return -5.0f;
}

uint64 CAEAudioUtility::GetCurrentTimeInMilliseconds()
{
    LARGE_INTEGER Counter;

    QueryPerformanceCounter(&Counter);

    return (uint64)((float)Counter.QuadPart / (float)Frequency.QuadPart * 1000.0f - unk_b610f8);
}

Int32 CAEAudioUtility::ConvertFromBytesToMS(UInt32 NumBytes, UInt32 SamplesPerSecond, UInt16 NumChannels)
{
    Int32 ReturnVal;

    ReturnVal = (Int32)CMaths::Floor(NumBytes / (SamplesPerSecond * NumChannels * 0.002f));

    return ReturnVal;
}

Int32 CAEAudioUtility::ConvertFromMSToBytes(UInt32 NumMilliseconds, UInt32 SamplesPerSecond, UInt16 NumChannels)
{
    Int32 ReturnVal;

    ReturnVal = (Int32)CMaths::Floor(NumMilliseconds * (SamplesPerSecond * NumChannels * 0.002f));

    ReturnVal += ReturnVal % (NumChannels * 2);

    return ReturnVal;
}
