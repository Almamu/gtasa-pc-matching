// Partial: declarations are added as decompiled units need them.
// Android's replay.cpp has no code and no CReplay in its debug info, so everything here is from this binary. Only the
// names its labels give are used: CReplay's members, CAddressInReplayBuffer, CPacketVehicleUpdate, CPacketNewPed and
// CPacketPlayerClothes. Members nothing names are field_<offset>, and packets are told apart by their first byte.
#pragma once

#include "../Core/dma.h"
#include "../Core/player.h"
#include "../Maths/Vector.h"
#include "../Maths/matrix.h"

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

// 0x34 bytes (CReplay::FindSizeOfPacket's size for type 1, and the derived packets' members start there). What each
// member holds is from Fill, which fills one from a vehicle, and Extract, which puts it back.
class CPacketVehicleUpdate
{
public:
    uint8 field_0;  // 0x0: the packet type
    uint8 field_1;  // 0x1: the vehicle's index in the vehicle pool
    uint8 field_2;  // 0x2: m_nHealth / 4
    uint8 field_3;  // 0x3: m_fGasPedal * 100
    CCompressedMatrixNotAligned field_4;  // 0x4: the vehicle's matrix
    int8 field_18[2];  // 0x18: an automobile's Door[2] and Door[3]'s m_fAngle
    Int16 field_1a;  // 0x1a: the model index (StreamAllNecessaryCarsAndPeds)
    uint32 field_1c;  // 0x1c: an automobile's Damage.m_Panels
    int8 field_20[3];  // 0x20: m_vecMoveSpeed
    int8 field_23;  // 0x23: m_fSteerAngle, or GunOrientation for model 432
    int8 field_24[4];  // 0x24: an automobile's m_aWheelRatios
    int8 field_28[4];  // 0x28: an automobile's m_aWheelPitchAngles
    uint8 field_2c;  // 0x2c: an automobile's missing doors, a bit each
    uint8 field_2d;  // 0x2d: m_colour1
    uint8 field_2e;  // 0x2e: m_colour2
    uint8 field_2f_0 : 1;  // 0x2f: bRenderScorched
    uint8 field_2f_1 : 1;  // bIsVisible
    uint8 field_2f_2 : 1;  // bTunnel
    uint8 field_2f_3 : 1;  // bTunnelTransition
    uint8 field_30;  // 0x30: m_vehicleType
    uint8 _pad31[0x3];

    // real name unknown: named from what it does, after Extract, which puts it back (was sub_45b730)
    void Fill(CVehicle *pVehicle, uint8 Index);
    void Extract(CVehicle *pVehicle, float Interpolation);
    // The packets of the other vehicle types are this one with members after it, and these fill and extract them. Their
    // classes have no names, so the functions are declared here and reach those members by offset.
    // real name unknown: named from what it does for a car (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45BF70)
    void FillCar(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a car (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45BF80)
    void ExtractCar(CVehicle *pVehicle, float Interpolation);
    // real name unknown: named from what it does for a BMX (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45bf90)
    void FillBmx(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a BMX (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45bff0)
    void ExtractBmx(CVehicle *pVehicle, float Interpolation);
    // real name unknown: named from what it does for a bike (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45c070)
    void FillBike(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a bike (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45c0d0)
    void ExtractBike(CVehicle *pVehicle, float Interpolation);
    // real name unknown: named from what it does for a plane (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C150)
    void FillPlane(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a plane (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C180)
    void ExtractPlane(CVehicle *pVehicle, float Interpolation);
    // real name unknown: named from what it does for a heli (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C1B0)
    void FillHeli(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a heli (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C1E0)
    void ExtractHeli(CVehicle *pVehicle, float Interpolation);
    // real name unknown: named from what it does for a train (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45cd10)
    void FillTrain(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a train (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45cdb0)
    void ExtractTrain(CVehicle *pVehicle, float Interpolation);
};

// 8 bytes, type 3
class CPacketNewPed
{
public:
    uint8 field_0;  // 0x0: the packet type
    uint8 field_1;  // 0x1: the ped's index in the ped pool
    Int16 field_2;  // 0x2: the model index (StreamAllNecessaryCarsAndPeds)
    uint8 field_4;  // 0x4: the ped type, 0 for the player
    uint8 _pad5[0x3];
};

// 0x78 bytes, type 19: the player's clothes, as StorePlayerClothes fills it from a CPedClothesDesc and RestorePlayerClothes puts it back
class CPacketPlayerClothes
{
public:
    uint8 field_0;  // 0x0: the packet type
    uint8 _pad1[0x3];
    uint32 field_4[10];  // 0x4: the model keys
    uint32 field_2c[18];  // 0x2c: the texture keys
    Int16 field_74;  // 0x74: the fat stat
    Int16 field_76;  // 0x76: the strength stat
};

// real names unknown: named from their use in CReplay::Update, SaveReplayToHD and GoToNextBlock (were 8, 100000, and
// CReplay::Mode's 0 and 1)
#define REPLAY_NUM_BUFFERS 8
#define REPLAY_BUFFER_SIZE 100000
#define REPLAY_MODE_RECORD 0
#define REPLAY_MODE_PLAYBACK 1

class CReplay
{
public:
    static uint8 Mode;  // REPLAY_MODE_RECORD or REPLAY_MODE_PLAYBACK
    static bool bReplayEnabled;
    static bool bAllowLookAroundCam;
    static bool bPlayingBackFromFile;
    static uint8 *pStoredCam;
    static CAddressInReplayBuffer Record;
    static uint8 Buffers[REPLAY_NUM_BUFFERS][REPLAY_BUFFER_SIZE];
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
