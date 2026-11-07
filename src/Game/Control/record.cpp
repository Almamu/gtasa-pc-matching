#include <stdio.h>
#include <string.h>
#include "record.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/MemoryMgr.h"
#include "../Vehicles/Vehicle.h"

CVehicle *CVehicleRecording::pVehicleForPlayback[16];
UInt8 *CVehicleRecording::pPlaybackBuffer[16];
Int32 CVehicleRecording::PlaybackIndex[16];
Int32 CVehicleRecording::PlaybackBufferSize[16];
float CVehicleRecording::PlaybackRunningTime[16];
float CVehicleRecording::PlaybackSpeed[16];
bool CVehicleRecording::bPlaybackGoingOn[16];
bool CVehicleRecording::bPlaybackLooped[16];
bool CVehicleRecording::bPlaybackPaused[16];
bool CVehicleRecording::bUseCarAI[16];
UInt8 CVehicleRecording::DisplayMode[16];
Int32 CVehicleRecording::PlayBackStreamingIndex[16];
CVehicleRecordingStreaming CVehicleRecording::StreamingArray[475];
Int32 CVehicleRecording::NumPlayBackFiles;

void CVehicleRecording::InitAtStartOfGame()
{
    for (Int32 C = 0; C < 475; C++)
    {
        StreamingArray[C].pRecordingData = NULL;
    }

    Init();
}

void CVehicleRecording::Init()
{
    Int32 C;

    for (C = 0; C < 16; C++)
    {
        pVehicleForPlayback[C] = NULL;
        pPlaybackBuffer[C] = NULL;
        bPlaybackGoingOn[C] = false;
        bPlaybackPaused[C] = false;
    }

    for (C = 0; C < 475; C++)
    {
        StreamingArray[C].pRecordingData = NULL;
        StreamingArray[C].NumTimesUsed = 0;
    }
}

#ifdef NONMATCHING
// the same but for the loop's padding: the original has a 3-byte lea where cl pads with 7 bytes, and junk after its ret
void CVehicleRecording::ShutDown()
{
    for (Int32 C = 0; C < 475; C++)
    {
        if (StreamingArray[C].pRecordingData)
        {
            CMemoryMgr::Free(StreamingArray[C].pRecordingData);
            StreamingArray[C].pRecordingData = NULL;
            CStreaming::RemoveModel(C + RESOURCE_ID_RRR);
        }
    }
}
#endif

void CVehicleRecording::SetRecordingToPointClosestToCoors(Int32 C, CVector Coors)
{
    float NearestDist = 999999.9f;

    for (Int32 IndexInRecording = 0; IndexInRecording < PlaybackBufferSize[C];
         IndexInRecording += sizeof(CVehicleStateEachFrame))
    {
        CVehicleStateEachFrame *pVehState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][IndexInRecording];
        float Distance = (Coors - CVector(pVehState->CoorsX, pVehState->CoorsY, pVehState->CoorsZ)).Magnitude();
        if (Distance < NearestDist)
        {
            PlaybackIndex[C] = IndexInRecording;
            NearestDist = Distance;
        }
    }
}

#ifdef NONMATCHING
// the original has this loop unrolled, 16 times over
void CVehicleRecording::StopPlaybackRecordedCar(CVehicle *pCar)
{
    for (Int32 C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
        {
            StopPlaybackWithIndex(C);
            return;
        }
    }
}
#endif

#ifdef NONMATCHING
// the original has this loop unrolled, 16 times over
bool CVehicleRecording::IsPlaybackGoingOnForCar(CVehicle *pCar)
{
    for (Int32 C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
        {
            return true;
        }
    }
    return false;
}
#endif

bool CVehicleRecording::IsPlaybackPausedForCar(CVehicle *pCar)
{
    for (Int32 C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
        {
            break;
        }
    }
    return false;
}

#ifdef NONMATCHING
// the original has this loop unrolled, 16 times over
void CVehicleRecording::SetPlaybackSpeed(CVehicle *pCar, float Speed)
{
    for (Int32 C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
        {
            PlaybackSpeed[C] = Speed;
            return;
        }
    }
}
#endif

void CVehicleRecording::PausePlaybackRecordedCar(CVehicle *pCar)
{
    Int32 C;

    for (C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
            break;
    }

    bPlaybackPaused[C] = true;
}

void CVehicleRecording::UnpausePlaybackRecordedCar(CVehicle *pCar)
{
    Int32 C;

    for (C = 0; C < 16; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
            break;
    }

    bPlaybackPaused[C] = false;
}

void CVehicleRecording::Render()
{
}

#ifdef NONMATCHING
// the original increments NumPlayBackFiles between the two stores
Int32 CVehicleRecording::RegisterRecordingFile(const char *pFilename)
{
    Int32 FileNameNo = 850;

    if (sscanf(pFilename, "carrec%d", &FileNameNo) == 0)
    {
        sscanf(pFilename, "CARREC%d", &FileNameNo);
    }

    StreamingArray[NumPlayBackFiles].FileNameNumber = FileNameNo;
    StreamingArray[NumPlayBackFiles].pRecordingData = NULL;
    return NumPlayBackFiles++;
}
#endif

Int32 CVehicleRecording::FindIndexWithFileNameNumber(Int32 ArgFileNameNumber)
{
    for (Int32 C = 0; C < NumPlayBackFiles; C++)
    {
        if (StreamingArray[C].FileNameNumber == ArgFileNameNumber)
        {
            return C;
        }
    }

    return 0;
}

bool CVehicleRecording::HasRecordingFileBeenLoaded(Int32 FileNameNo)
{
    return StreamingArray[FindIndexWithFileNameNumber(FileNameNo)].pRecordingData != NULL;
}

void CVehicleRecording::RemoveRecordingFile(Int32 FileNameNo)
{
    for (Int32 C = 0; C < 475; C++)
    {
        if (StreamingArray[C].FileNameNumber == FileNameNo && StreamingArray[C].pRecordingData &&
            StreamingArray[C].NumTimesUsed == 0)
        {
            CMemoryMgr::Free(StreamingArray[C].pRecordingData);
            StreamingArray[C].pRecordingData = NULL;
            CStreaming::RemoveModel(C + RESOURCE_ID_RRR);
        }
    }
}

void CVehicleRecording::SmoothRecording(Int32 Index)
{
    UInt8 *pRecording = StreamingArray[Index].pRecordingData;

    Int32 IndexInArray = sizeof(CVehicleStateEachFrame);
    while (IndexInArray < StreamingArray[Index].RecordingDataSize - sizeof(CVehicleStateEachFrame))
    {
        CVehicleStateEachFrame *pOldState =
            (CVehicleStateEachFrame *)&pRecording[IndexInArray - sizeof(CVehicleStateEachFrame)];
        CVehicleStateEachFrame *pCurrentState = (CVehicleStateEachFrame *)&pRecording[IndexInArray];
        CVehicleStateEachFrame *pNewState =
            (CVehicleStateEachFrame *)&pRecording[IndexInArray + sizeof(CVehicleStateEachFrame)];

        pCurrentState->TimeInRecording = (pOldState->TimeInRecording + pNewState->TimeInRecording) * 0.5f;
        IndexInArray += sizeof(CVehicleStateEachFrame);
    }
}

#ifdef NONMATCHING
// the same but for the loop's padding, as in ShutDown
void CVehicleRecording::RemoveAllRecordingsThatArentUsed()
{
    for (Int32 C = 0; C < 475; C++)
    {
        if (StreamingArray[C].pRecordingData && StreamingArray[C].NumTimesUsed == 0)
        {
            CMemoryMgr::Free(StreamingArray[C].pRecordingData);
            StreamingArray[C].pRecordingData = NULL;
            CStreaming::RemoveModel(C + RESOURCE_ID_RRR);
        }
    }
}
#endif
