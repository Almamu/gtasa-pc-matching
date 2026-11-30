// Partial: declarations are added as decompiled units need them.
// Android's replay.cpp has no code and no CReplay in its debug info, so everything here is from this binary. Only the
// names its labels give are used: CReplay's members, CAddressInReplayBuffer, CPacketVehicleUpdate, CPacketNewPed and
// CPacketPlayerClothes. Members nothing names are field_<offset> here; the other packets' classes are
// named from their use (#3299). Packets are told apart by their first byte.
#pragma once

#include "../Core/dma.h"
#include "../Core/player.h"
#include "../Core/Pools.h"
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
    // The car packet is this class alone; the other vehicle types' packets are classes derived from it (below)
    // real name unknown: named from what it does for a car (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45BF70)
    void FillCar(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a car (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45BF80)
    void ExtractCar(CVehicle *pVehicle, float Interpolation);
};

// The packet types this binary's labels don't name, each a class of its own (#1062). Real names unknown: the classes and
// their members are named from their use in RecordThisFrame, which writes them, and PlayBackThisFrameInterpolation,
// which reads them (they were reached by offset). FindSizeOfPacket gives their sizes.

// real name unknown: named from its use (was packet type 2, 0x38 bytes): the ride animation's angles after the vehicle's
class CPacketBikeUpdate : public CPacketVehicleUpdate
{
public:
    int8 m_nLeanAngle;  // 0x34: m_fLeanAngle * 50
    int8 m_nBarSteerAngle;  // 0x35: m_fBarSteerAngle * 50
    uint8 _pad36[2];

    // real name unknown: named from what it does for a bike (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45c070)
    void Fill(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a bike (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45c0d0)
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// real name unknown: named from its use (was packet type 15, 0x38 bytes): the ride animation's angles after the vehicle's
class CPacketBmxUpdate : public CPacketVehicleUpdate
{
public:
    int8 m_nLeanAngle;  // 0x34: m_fLeanAngle * 50
    int8 m_nBarSteerAngle;  // 0x35: m_fBarSteerAngle * 50
    uint8 _pad36[2];

    // real name unknown: named from what it does for a BMX (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45bf90)
    void Fill(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a BMX (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45bff0)
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// real name unknown: named from its use (was packet type 16, 0x38 bytes)
class CPacketHeliUpdate : public CPacketVehicleUpdate
{
public:
    float m_fWheelAngularVelocity;  // 0x34: CHeli's m_aWheelAngularVelocity[1]

    // real name unknown: named from what it does for a heli (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C1B0)
    void Fill(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a heli (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C1E0)
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// real name unknown: named from its use (was packet type 17, 0x3c bytes)
class CPacketPlaneUpdate : public CPacketVehicleUpdate
{
public:
    float m_fEngineSpeed;  // 0x34
    float m_fPropellerAngle;  // 0x38

    // real name unknown: named from what it does for a plane (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C150)
    void Fill(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a plane (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45C180)
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// real name unknown: named from its use (was packet type 18, 0x4c bytes)
class CPacketTrainUpdate : public CPacketVehicleUpdate
{
public:
    float m_fLinearSpeed;  // 0x34
    float m_fPositionOnTrack;  // 0x38
    float m_fOffsetFromLeader;  // 0x3c
    uint32 m_nLinkedToForward;  // 0x40: the linked train's index in the vehicle pool plus one, or 0
    uint32 m_nLinkedToBackward;  // 0x44: as m_nLinkedToForward
    uint8 m_nTrainType;  // 0x48
    uint8 _pad49[3];

    // real name unknown: named from what it does for a train (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45cd10)
    void Fill(CVehicle *pVehicle, uint8 Index);
    // real name unknown: named from what it does for a train (RecordThisFrame's dispatch; each Extract is its Fill's neighbour) (was sub_45cdb0)
    void Extract(CVehicle *pVehicle, float Interpolation);
};

// real name unknown: named from its use in StorePedAnimations and RestorePedAnimations (was offset 4 of the ped update
// packet): for the main, second and partial animations, the id, the current time, the speed and the group, and the
// blend amount of the second and partial ones
class CStoredAnimationState
{
public:
    uint16 m_nAnimId;  // 0x0
    uint8 m_nTime;  // 0x2: the current time * 63.75
    uint8 m_nSpeed;  // 0x3: the speed * 85
    uint8 m_nGroupId;  // 0x4
    uint8 _pad5;
    uint16 m_nSecondAnimId;  // 0x6
    uint8 m_nSecondTime;  // 0x8
    uint8 m_nSecondSpeed;  // 0x9
    uint8 m_nSecondBlend;  // 0xa: the blend amount * 127.5
    uint8 m_nSecondGroupId;  // 0xb
    uint16 m_nPartialAnimId;  // 0xc
    uint8 m_nPartialTime;  // 0xe
    uint8 m_nPartialSpeed;  // 0xf
    uint8 m_nPartialBlend;  // 0x10
    uint8 m_nPartialGroupId;  // 0x11
};

// real name unknown: named from its use in StorePedUpdatePacket and CReplay::ProcessPedUpdate (was packet type 4, 0x34
// bytes)
class CPacketPedUpdate
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 m_nIndex;  // 0x1: the ped's index in the ped pool
    int8 m_nHeading;  // 0x2: m_fCurrentHeading * 40.764328
    uint8 m_nVehicleIndex;  // 0x3: the ped's vehicle's index in the vehicle pool plus one, or 0
    CStoredAnimationState m_AnimState;  // 0x4
    uint8 _pad16[2];
    CCompressedMatrixNotAligned m_Matrix;  // 0x18
    Int16 m_nWeaponModel;  // 0x2c: WeaponModelInHand
    Int16 m_nMotionAnimGroup;  // 0x2e
    uint8 m_nLighting;  // 0x30: m_lightingFromCollision * 100
    uint8 m_nFlags;  // 0x31: bIsVisible, bTunnel and bTunnelTransition, a bit each
    uint8 _pad32[2];
};

// real name unknown: named from its use (was packet type 5, 0x58 bytes): the camera's matrix and what it looks at
class CPacketCamera
{
public:
    uint8 m_nType;  // 0x0: the packet type
    bool8 m_bInRemoteVehicle;  // 0x1: the player's in a remote-controlled vehicle (turns the look-around camera off)
    uint8 _pad2[2];
    CMatrix m_Matrix;  // 0x4: the camera's matrix
    CVector m_vecPlayerCoors;  // 0x4c: the player's position, which the replay camera looks at
};

// real name unknown: named from its use (was packet type 6, 4 bytes)
class CPacketClock
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 m_nHours;  // 0x1
    uint8 m_nMinutes;  // 0x2
    uint8 _pad3;
};

// real name unknown: named from its use (was packet type 7, 8 bytes)
class CPacketWeather
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 m_nOldWeatherType;  // 0x1
    uint8 m_nNewWeatherType;  // 0x2
    uint8 _pad3;
    float m_fInterpolationValue;  // 0x4
};

// real name unknown: named from its use (was packet type 9, 8 bytes)
class CPacketTimer
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 _pad1[3];
    uint32 m_nTimeInMilliseconds;  // 0x4
};

// real name unknown: named from its use (was packet type 10, 0x1c bytes): one of CBulletTraces::aTraces
class CPacketBulletTrace
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 _pad1[2];
    uint8 m_nIndex;  // 0x3: the trace's index in CBulletTraces::aTraces
    CVector m_vecStart;  // 0x4
    CVector m_vecEnd;  // 0x10
};

// real name unknown: named from its use (was packet type 12, 0x10 bytes): the camera shake, the video and lift cameras
// and the area
class CPacketMisc
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 _pad1[3];
    uint32 m_nCamShakeStart;  // 0x4
    float m_fCamShakeForce;  // 0x8
    uint8 m_nCurrArea;  // 0xc
    uint8 m_nFlags;  // 0xd: CSpecialFX's bVideoCam and bLiftCam, a bit each
    uint8 _padE[2];
};

// real name unknown: named from its use (was packet type 13, 4 bytes)
class CPacketDeletedVehicle
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 _pad1;
    Int16 m_nIndex;  // 0x2: the vehicle's index in the vehicle pool
};

// real name unknown: named from its use (was packet type 14, 4 bytes)
class CPacketDeletedPed
{
public:
    uint8 m_nType;  // 0x0: the packet type
    uint8 _pad1;
    Int16 m_nIndex;  // 0x2: the ped's index in the ped pool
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
    // real name unknown: named from its use in streaming.cpp, whose copy is the only one in the binary (was sub_4073E0)
    static bool IsPlayingBack() { return Mode == REPLAY_MODE_PLAYBACK; }
    static bool bReplayEnabled;
    static bool bAllowLookAroundCam;
    static bool bPlayingBackFromFile;
    static uint8 *pStoredCam;
    static CAddressInReplayBuffer Record;
    static uint8 Buffers[REPLAY_NUM_BUFFERS][REPLAY_BUFFER_SIZE];
    static CPlayerInfo PlayerInfo;
    static int32 m_PedPoolConversion[NUM_PEDS];
    static int32 m_VehiclePoolConversion[NUM_VEHICLES];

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
bool8 replayNotInProgress();
