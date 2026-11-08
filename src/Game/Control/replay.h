// Partial: declarations are added as decompiled units need them.
// Android's replay.cpp has no code and no CReplay in its debug info, so everything here is from this binary. Only the
// names its labels give are used: CReplay's members, CAddressInReplayBuffer, CPacketVehicleUpdate, CPacketNewPed and
// CPacketPlayerClothes. Members nothing names are field_<offset>, and packets are told apart by their first byte.
#pragma once

#include "../Core/dma.h"
#include "../Core/player.h"
#include "../Maths/Vector.h"

class CPed;
class CVehicle;

// 0xc bytes: CReplay::Record at 97fb70 is one, and the one at 97fb64 is what playback reads (CreatePlayerPed reads its
// byte at 8, TriggerPlayback sets all three)
class CAddressInReplayBuffer
{
public:
    uint32 field_0;  // 0x0: the offset into the buffer
    uint8 *field_4;  // 0x4: the buffer
    uint8 field_8;  // 0x8: the buffer's index
};

// 0x34 bytes (CReplay::FindSizeOfPacket's size for type 1, and the derived packets' members start there)
class CPacketVehicleUpdate
{
public:
    uint8 field_0;  // 0x0: the packet type
    uint8 field_1;  // 0x1: the vehicle's index in the vehicle pool
    uint8 _pad2[0x18];
    Int16 field_1a;  // 0x1a: the model index (StreamAllNecessaryCarsAndPeds)
    uint8 _pad1c[0x18];
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// 8 bytes, type 3
class CPacketNewPed
{
public:
    uint8 field_0;  // 0x0: the packet type
    uint8 field_1;  // 0x1: the ped's index in the ped pool
    Int16 field_2;  // 0x2: the model index (StreamAllNecessaryCarsAndPeds)
    uint8 _pad4[0x4];
};

class CPacketPlayerClothes;

class CReplay
{
public:
    static uint8 Mode;
    static bool bReplayEnabled;
    static bool bAllowLookAroundCam;
    static bool bPlayingBackFromFile;
    static uint8 *pStoredCam;
    static CAddressInReplayBuffer Record;
    static uint8 Buffers[8][100000];
    static CPlayerInfo PlayerInfo;
    static int32 m_PedPoolConversion[140];
    static int32 m_VehiclePoolConversion[110];

    static void Init();
    static void DisableReplays();
    static void EnableReplays();
    static void Update();
    static void Display();
    static void RecordThisFrame();
    static void RecordVehicleDeleted(CVehicle *pVehicle);
    static void RecordPedDeleted(CPed *pPed);
    static void GoToNextBlock();
    static void MarkEverythingAsNew();
    static void EmptyReplayBuffer();
    static void SaveReplayToHD();
    static void TriggerPlayback(uint8 CamMode, float CamX, float CamY, float CamZ, bool bDontLoadScene);
    static void FinishPlayback();
    static void PlayBackThisFrame();
    static bool PlayBackThisFrameInterpolation(CAddressInReplayBuffer *pAddress, float Interpolation,
                                               uint32 *pTimeAdvanced);
    static bool FastForwardToTime(uint32 Time);
    static uint32 FindSizeOfPacket(uint8 Type);
    static void StoreStuffInMem();
    static void RestoreStuffFromMem();
    static void StorePlayerInfoVariables();
    static void RestorePlayerInfoVariables();
    static void EmptyPedsAndVehiclePools_NoDestructors();
    static void InitialisePoolConversionTables();
    static void InitialisePedPoolConversionTable();
    static void InitialiseVehiclePoolConversionTable();
    static bool IsThisPedUsedInRecording(int32 Index);
    static bool IsThisVehicleUsedInRecording(int32 Index);
    static void StreamAllNecessaryCarsAndPeds();
    static CPed *CreatePlayerPed();
    static int32 NumberFramesAvailableToPlay();
    static void FindFirstFocusCoordinate(CVector *pCoors);
    static void ProcessLookAroundCam();
    static void ProcessPedUpdate(CPed *pPed, float Interpolation, CAddressInReplayBuffer *pAddress);
    static CPed *DealWithNewPedPacket(CPacketNewPed *pPacket, bool bPlayer, CPacketPlayerClothes *pClothes);
};

void PlayReplayFromHD();
