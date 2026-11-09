#include <stdio.h>
#include <string.h>
#include "record.h"
#include "../Core/Timer.h"
#include "../Maths/Maths.h"
#include "../Maths/matrix.h"
#include "../Renderer/Sprite.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/MemoryMgr.h"
#include "../Vehicles/Bike.h"
#include "../Vehicles/Vehicle.h"
#include "../Vehicles/train.h"
#include "replay.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84a300-84a3a0, #383)
#include "../Core/Camera.h"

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

void CVehicleRecording::SaveOrRetrieveDataForThisFrame()
{
    if (CReplay::Mode == 1)
        return;

    for (Int32 C = 0; C < MAX_PLAYBACKS; C++)
    {
        if (bPlaybackGoingOn[C])
        {
            if (pVehicleForPlayback[C] == NULL || pVehicleForPlayback[C]->m_nPhysicalFlags.bRenderScorched)
            {
                StopPlaybackWithIndex(C);
            }
            else if (!bUseCarAI[C])
            {
                if (!bPlaybackPaused[C])
                {
                    if (PlaybackSpeed[C] * (CTimer::GetTimeInMilliseconds() - CTimer::GetPPPPreviousTimeInMilliseconds()) *
                            0.25f >
                        500.0f)
                        printf("That's a really big step\n");
                    PlaybackRunningTime[C] +=
                        PlaybackSpeed[C] *
                        (CTimer::GetTimeInMilliseconds() - CTimer::GetPPPPreviousTimeInMilliseconds()) * 0.25f;
                }

                CVehicleStateEachFrame *pVehState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];
                CVehicleStateEachFrame *pVehNextState = pVehState + 1;

                while (PlaybackRunningTime[C] > pVehNextState->TimeInRecording &&
                       pVehNextState < (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackBufferSize[C]])
                {
                    PlaybackIndex[C] += sizeof(CVehicleStateEachFrame);
                    pVehState++;
                    pVehNextState++;
                }

                while (PlaybackRunningTime[C] < pVehState->TimeInRecording &&
                       pVehState > (CVehicleStateEachFrame *)pPlaybackBuffer[C])
                {
                    PlaybackIndex[C] -= sizeof(CVehicleStateEachFrame);
                    pVehState--;
                    pVehNextState--;
                }

                if (pVehNextState >= (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackBufferSize[C]])
                {
                    if (bPlaybackLooped[C])
                    {
                        PlaybackRunningTime[C] = 0.0f;
                        PlaybackIndex[C] = 0;
                    }
                    else
                    {
                        StopPlaybackRecordedCar(pVehicleForPlayback[C]);
                    }
                }
                else
                {
                    RestoreInfoForCar(pVehicleForPlayback[C], pVehState, false);
                    float Interpolation = (PlaybackRunningTime[C] - pVehState->TimeInRecording) /
                                          (pVehNextState->TimeInRecording - pVehState->TimeInRecording);
                    InterpolateInfoForCar(pVehicleForPlayback[C], pVehNextState, Interpolation);

                    if (pVehicleForPlayback[C]->GetVehicleType() == VEHICLE_TYPE_TRAIN)
                    {
                        ((CTrain *)pVehicleForPlayback[C])->FindPositionOnTrackFromCoors();
                    }

                    pVehicleForPlayback[C]->ProcessControlCollisionCheck(false);
                    pVehicleForPlayback[C]->RemoveAndAdd();
                    pVehicleForPlayback[C]->UpdateRwMatrix();
                    pVehicleForPlayback[C]->UpdateRwFrame();

                    MarkSurroundingEntitiesForCollisionWithTrain(pVehicleForPlayback[C]->GetPosition(), 5.0f,
                                                                 pVehicleForPlayback[C], true);
                }
            }
        }
    }
}

void CVehicleRecording::RestoreInfoForMatrix(CMatrix &mat, CVehicleStateEachFrame *pCarState)
{
    CVector ThirdVec;

    mat.xx = pCarState->Matrix_xx / VEHICLE_RECORDING_MATRIX_SCALE;
    mat.yx = pCarState->Matrix_yx / VEHICLE_RECORDING_MATRIX_SCALE;
    mat.zx = pCarState->Matrix_zx / VEHICLE_RECORDING_MATRIX_SCALE;
    mat.xy = pCarState->Matrix_xy / VEHICLE_RECORDING_MATRIX_SCALE;
    mat.yy = pCarState->Matrix_yy / VEHICLE_RECORDING_MATRIX_SCALE;
    mat.zy = pCarState->Matrix_zy / VEHICLE_RECORDING_MATRIX_SCALE;

    ThirdVec = CrossProduct(mat.GetRight(), mat.GetForward());
    mat.xz = ThirdVec.x;
    mat.yz = ThirdVec.y;
    mat.zz = ThirdVec.z;

    mat.tx = pCarState->CoorsX;
    mat.ty = pCarState->CoorsY;
    mat.tz = pCarState->CoorsZ;
}

void CVehicleRecording::RestoreInfoForCar(CVehicle *pCar, CVehicleStateEachFrame *pCarState, bool bAnimEnd)
{
    RestoreInfoForMatrix(pCar->GetMatrix(), pCarState);

    pCar->m_vecMoveSpeed.x = pCarState->GetSpeedX();
    pCar->m_vecMoveSpeed.y = pCarState->GetSpeedY();
    pCar->m_vecMoveSpeed.z = pCarState->GetSpeedZ();

    pCar->m_vecTurnSpeed.x = 0.0f;
    pCar->m_vecTurnSpeed.y = 0.0f;
    pCar->m_vecTurnSpeed.z = 0.0f;

    pCar->m_fSteerAngle = pCarState->SteerAngle / VEHICLE_RECORDING_STEER_SCALE;
    pCar->m_fGasPedal = pCarState->Gas / VEHICLE_RECORDING_PEDAL_SCALE;
    pCar->m_fBrakePedal = pCarState->Brake / VEHICLE_RECORDING_PEDAL_SCALE;
    if (pCarState->HandBrake)
        pCar->m_nVehicleFlags.bIsHandbrakeOn = true;
    else
        pCar->m_nVehicleFlags.bIsHandbrakeOn = false;

    if (bAnimEnd)
    {
        pCar->m_fGasPedal = 0.0f;
        pCar->m_fBrakePedal = 0.0f;
        pCar->m_vecMoveSpeed.x = 0.0f;
        pCar->m_vecMoveSpeed.y = 0.0f;
        pCar->m_vecMoveSpeed.z = 0.0f;
        pCar->m_nVehicleFlags.bIsHandbrakeOn = false;
    }

    if (pCar->GetBaseVehicleType() == VEHICLE_TYPE_BIKE)
    {
        ((CBike *)pCar)->m_nBikeFlags.bGettingPickedUp = false;
        ((CBike *)pCar)->m_nBikeFlags.bOnSideStand = false;
    }
}

#ifdef NONMATCHING
// 38 bytes differ: the original multiplies each recorded speed by 1/16383.5 and then by Interp, and this by Interp first.
// Interp * GetSpeedX() and GetSpeedX() as a multiply by (1.0f / 16383.5f) gave the same. One state of its unwind
// table differs too
void CVehicleRecording::InterpolateInfoForCar(CVehicle *pCar, CVehicleStateEachFrame *pCarState, float Interp)
{
    CMatrix TempMatr;
    CMatrix TempMatr2(pCar->GetMatrix());

    RestoreInfoForMatrix(TempMatr, pCarState);
    TempMatr.Scale(Interp);
    TempMatr.tx *= Interp;
    TempMatr.ty *= Interp;
    TempMatr.tz *= Interp;

    TempMatr2.Scale(1.0f - Interp);
    TempMatr2.tx *= 1.0f - Interp;
    TempMatr2.ty *= 1.0f - Interp;
    TempMatr2.tz *= 1.0f - Interp;

    pCar->GetMatrix() = TempMatr + TempMatr2;

    pCar->m_vecMoveSpeed.x = (1.0f - Interp) * pCar->m_vecMoveSpeed.x + pCarState->GetSpeedX() * Interp;
    pCar->m_vecMoveSpeed.y = (1.0f - Interp) * pCar->m_vecMoveSpeed.y + pCarState->GetSpeedY() * Interp;
    pCar->m_vecMoveSpeed.z = (1.0f - Interp) * pCar->m_vecMoveSpeed.z + pCarState->GetSpeedZ() * Interp;
}
#endif

void CVehicleRecording::SkipForwardInRecording(CVehicle *pCar, float Dist)
{
    Int32 C;
    CVehicleStateEachFrame *pOldState, *pNewState;
    bool bDone;

    for (C = 0; C < MAX_PLAYBACKS; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
            break;
    }

    bDone = false;
    pNewState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];

    while (!bDone)
    {
        if (Dist > 0.0f)
        {
            if (PlaybackIndex[C] < PlaybackBufferSize[C] - sizeof(CVehicleStateEachFrame))
            {
                pOldState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];
                PlaybackIndex[C] += sizeof(CVehicleStateEachFrame);
                pNewState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];
                Dist -= CMaths::Sqrt((pOldState->CoorsX - pNewState->CoorsX) * (pOldState->CoorsX - pNewState->CoorsX) +
                                     (pOldState->CoorsY - pNewState->CoorsY) * (pOldState->CoorsY - pNewState->CoorsY));

                if (Dist <= 0.0f)
                    bDone = true;
            }
            else
            {
                bDone = true;
            }
        }
        else
        {
            if (PlaybackIndex[C] > sizeof(CVehicleStateEachFrame))
            {
                pOldState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];
                PlaybackIndex[C] -= sizeof(CVehicleStateEachFrame);
                pNewState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];
                Dist += CMaths::Sqrt((pOldState->CoorsX - pNewState->CoorsX) * (pOldState->CoorsX - pNewState->CoorsX) +
                                     (pOldState->CoorsY - pNewState->CoorsY) * (pOldState->CoorsY - pNewState->CoorsY));

                if (Dist >= 0.0f)
                    bDone = true;
            }
            else
            {
                bDone = true;
            }
        }
    }

    PlaybackRunningTime[C] = pNewState->TimeInRecording;

    if (bUseCarAI[C])
    {
        pNewState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackIndex[C]];

        RestoreInfoForCar(pVehicleForPlayback[C], pNewState, false);
        pVehicleForPlayback[C]->ProcessControlCollisionCheck(false);
    }
}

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

void CVehicleRecording::StopPlaybackWithIndex(Int32 C)
{
    Int32 StreamingIndex;

    if (pVehicleForPlayback[C])
    {
        pVehicleForPlayback[C]->AutoPilot.RecordingNumber = -1;
        pVehicleForPlayback[C]->m_nPhysicalFlags.bInfiniteMass = false;
    }

    pVehicleForPlayback[C] = NULL;

    pPlaybackBuffer[C] = NULL;
    PlaybackBufferSize[C] = 0;
    bPlaybackGoingOn[C] = false;
    StreamingIndex = PlayBackStreamingIndex[C];
    StreamingArray[StreamingIndex].NumTimesUsed--;

    if (StreamingArray[StreamingIndex].NumTimesUsed == 0)
    {
        CMemoryMgr::Free(StreamingArray[StreamingIndex].pRecordingData);
        StreamingArray[StreamingIndex].pRecordingData = NULL;
        CStreaming::RemoveModel(StreamingIndex + RESOURCE_ID_RRR);
    }
}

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

void CVehicleRecording::ChangeCarPlaybackToUseAI(CVehicle *pVeh)
{
    Int32 C;

    for (C = 0; C < MAX_PLAYBACKS; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pVeh)
            break;
    }

    bUseCarAI[C] = true;
    pVeh->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOW_RECORDED_PATH;
    SetRecordingToPointClosestToCoors(C, pVeh->GetPosition());
    pVeh->m_nPhysicalFlags.bInfiniteMass = false;
    pVeh->ProcessControlCollisionCheck(false);
    pVeh->SetStatus(STATUS_PHYSICS);
}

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

void CVehicleRecording::SkipToEndAndStopPlaybackRecordedCar(CVehicle *pCar)
{
    Int32 C;

    for (C = 0; C < MAX_PLAYBACKS; C++)
    {
        if (bPlaybackGoingOn[C] && pVehicleForPlayback[C] == pCar)
            break;
    }

    if (C < MAX_PLAYBACKS)
    {
        pVehicleForPlayback[C]->m_nPhysicalFlags.bInfiniteMass = false;
        CVehicleStateEachFrame *pLastVehState = (CVehicleStateEachFrame *)&pPlaybackBuffer[C][PlaybackBufferSize[C]];
        pLastVehState--;
        RestoreInfoForCar(pVehicleForPlayback[C], pLastVehState, false);

        pVehicleForPlayback[C]->ProcessControlCollisionCheck(false);

        pVehicleForPlayback[C] = NULL;
        pPlaybackBuffer[C] = NULL;
        PlaybackBufferSize[C] = 0;
        bPlaybackGoingOn[C] = false;
        pCar->AutoPilot.RecordingNumber = -1;
        Int32 StreamingIndex = PlayBackStreamingIndex[C];
        StreamingArray[StreamingIndex].NumTimesUsed--;

        if (StreamingArray[StreamingIndex].NumTimesUsed == 0)
        {
            CMemoryMgr::Free(StreamingArray[StreamingIndex].pRecordingData);
            StreamingArray[StreamingIndex].pRecordingData = NULL;
            CStreaming::RemoveModel(StreamingIndex + RESOURCE_ID_RRR);
        }
    }
}

void CVehicleRecording::RenderLineSegment(Int32 &PointsStored)
{
    if (PointsStored > 1)
    {
        for (Int32 C = 0; C < PointsStored - 1; C++)
        {
            TempBufferRenderIndexList[C * 2] = C;
            TempBufferRenderIndexList[C * 2 + 1] = C + 1;
        }

        if (RwIm3DTransform(TempVertexBuffer.m_3d, PointsStored, NULL, 0))
        {
            RwIm3DRenderIndexedPrimitive(rwPRIMTYPELINELIST, TempBufferRenderIndexList, PointsStored * 2 - 2);
            RwIm3DEnd();
        }
    }

    PointsStored = 0;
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

void CVehicleRecording::RequestRecordingFile(Int32 FileNameNo)
{
    Int32 Index = FindIndexWithFileNameNumber(FileNameNo);
    CStreaming::RequestModel(Index + RESOURCE_ID_RRR, STRFLAG_MISSION_REQUIRED | STRFLAG_FORCE_LOAD);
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

#ifdef NONMATCHING
// One byte differs: the frame read is cmp [ecx + edx], 0 in the original and [edx + ecx] here, the swapped base and index
// of decompiling.md's rewritten-bytes row. ptr + i and i + ptr give the same
void CVehicleRecording::Load(RwStream *pStream, Int32 Index, Int32 FileSize)
{
    StreamingArray[Index].pRecordingData = (UInt8 *)CMemoryMgr::Malloc(FileSize, 0);
    StreamingArray[Index].RecordingDataSize = RwStreamRead(pStream, StreamingArray[Index].pRecordingData, 9999999);
    RwStreamClose(pStream, NULL);

    Int32 IndexInFile = 0;
    while (IndexInFile < StreamingArray[Index].RecordingDataSize)
    {
        CVehicleStateEachFrame *pVehState = &((CVehicleStateEachFrame *)StreamingArray[Index]
                                                  .pRecordingData)[IndexInFile / sizeof(CVehicleStateEachFrame)];

        if (pVehState->TimeInRecording == 0 && IndexInFile != 0)
        {
            StreamingArray[Index].RecordingDataSize = IndexInFile;
        }

        IndexInFile += sizeof(CVehicleStateEachFrame);
    }

    SmoothRecording(Index);
}
#endif

#ifdef NONMATCHING
// Right but for the inlined FindIndexWithFileNameNumber's loop padding: a 3-byte lea esp, [esp] (8d 24 24) where cl pads
// with 7, which decompiling.md lists as bytes rewritten in the shipped exe after compiling
void CVehicleRecording::StartPlaybackRecordedCar(CVehicle *pCar, UInt32 FileNum, bool bArgUseCarAI, bool bLooped)
{
    Int32 C;
    Int32 StreamingIndex = FindIndexWithFileNameNumber(FileNum);

    C = 0;
    while (C < MAX_PLAYBACKS && bPlaybackGoingOn[C])
        C++;

    // no load here if the recording isn't in memory, where Android requests it and loads it

    pVehicleForPlayback[C] = pCar;
    pCar->RegisterReference((CEntity **)&pVehicleForPlayback[C]);
    PlaybackIndex[C] = 0;
    PlaybackRunningTime[C] = 0.0f;
    PlaybackSpeed[C] = 1.0f;
    bPlaybackLooped[C] = bLooped;

    PlayBackStreamingIndex[C] = StreamingIndex;

    pPlaybackBuffer[C] = StreamingArray[StreamingIndex].pRecordingData;

    PlaybackBufferSize[C] = StreamingArray[StreamingIndex].RecordingDataSize;

    StreamingArray[StreamingIndex].NumTimesUsed++;

    bPlaybackGoingOn[C] = true;
    bPlaybackPaused[C] = false;
    bUseCarAI[C] = bArgUseCarAI;

    if (bArgUseCarAI)  // no == true here
    {
        pVehicleForPlayback[C]->AutoPilot.Mission = CAutoPilot::MISSION_FOLLOW_RECORDED_PATH;
        SetRecordingToPointClosestToCoors(C, pCar->GetPosition());
    }
    else
    {
        pVehicleForPlayback[C]->m_nPhysicalFlags.bInfiniteMass = true;
        pVehicleForPlayback[C]->m_nPhysicalFlags.bInfiniteMassFixed = false;
    }

    pVehicleForPlayback[C]->AutoPilot.RecordingNumber = C;
}
#endif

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
