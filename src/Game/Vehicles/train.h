#pragma once

#include "../Core/dma.h"
#include "Vehicle.h"
#include "door.h"

class CPed;
class CPtrList;
class CTrain;
class CTrainNode;
class CVector;

class CTrainNode
{
    Int16 CoorX;
    Int16 CoorY;
    Int16 CoorZ;
    UInt16 LengthFromStart;  // 0x6
    uint8 lighting;  // 0x8
    bool bLightingHasBeenCalculated;  // 0x9

public:
    CTrainNode() { bLightingHasBeenCalculated = false; }
    // No casts in the setters: libGTASA's train.h:44-46 (:57/:63/:65/:70) and :51 (:103/:105/:112) put the member, `=`,
    // the operand and the `*` where `CoorX = Coor * 8.0f;` has them, at one offset per line
    void SetCoorsX(float Coor) { CoorX = Coor * 8.0f; }
    void SetCoorsY(float Coor) { CoorY = Coor * 8.0f; }
    void SetCoorsZ(float Coor) { CoorZ = Coor * 8.0f; }
    float GetCoorsX() { return (CoorX / 8.0f); }
    float GetCoorsY() { return (CoorY / 8.0f); }
    float GetCoorsZ() { return (CoorZ / 8.0f); }
    CVector GetCoors() { return CVector(GetCoorsX(), GetCoorsY(), GetCoorsZ()); }
    void SetLengthFromStart(float Length) { LengthFromStart = Length * 3.0f; }
    float GetLengthFromStart() { return (LengthFromStart / 3.0f); }
    uint8 GetLightingFromCollision();
};

// The track files InitTrains reads, one per track
enum
{
    TTYPE_MAIN,
    TTYPE_SF,
    TTYPE_DOCKS,
    TTYPE_PARRALLEL_STRETCH,
    TTYPE_NUMBEROFTHEM,
};

// 0x6ac bytes
class CTrain : public CVehicle
{
public:
    // DoorState
    enum
    {
        DOORS_CLOSED,
        DOORS_OPENING,
        DOORS_OPEN,
        DOORS_CLOSING,
    };
    // m_PassengersMode, the steps of a stop at a station
    enum
    {
        EReadyToDisembark,
        EDisembarking,
        EReadyToBoard,
        EBoarding,
        EFinishedBoarding,
    };
    // GenTrain_Status
    enum
    {
        TGEN_NOTRAINPENDING,
        TGEN_TRAINPENDING,
    };
    UInt16 CurrentNode;  // 0x5a0
    float LinearSpeed;  // 0x5a4
    float PositionOnTrack;  // 0x5a8
    float OffsetFromLeader;  // 0x5ac
    float Gas;  // 0x5b0
    float Brake;  // 0x5b4
    struct CTrainFlags
    {
        UInt8 bDoorsReady : 1;
        UInt8 bAtStation : 1;
        UInt8 bPassengersCanBoard : 1;
        UInt8 bEngine : 1;
        UInt8 bCaboose : 1;
        UInt8 bMissionTrain : 1;
        UInt8 bDirection : 1;
        UInt8 bStopForStations : 1;
        UInt8 bDerailed : 1;
        UInt8 bIsForcedToSlowDown : 1;
        UInt8 bHasPassengerCarriages : 1;
    };
    CTrainFlags m_nTrainFlags;  // 0x5b8
    UInt32 m_StopAtStationTimer;  // 0x5bc
    UInt8 TrainType;  // 0x5c0
    uint32 m_nDoorTimer;  // 0x5c4
    Int16 DoorState;  // 0x5c8
    uint8 m_PassengersMode;  // 0x5ca
    uint8 m_NumPassengersOnTrain : 4;  // 0x5cb
    uint8 m_NumPassengersToBoard : 4;
    CPed *m_pRandomPedForTrain;  // 0x5cc
    CTrain *pLinkedToForward;  // 0x5d0
    CTrain *pLinkedToBackward;  // 0x5d4
    CDoor Door[6];  // 0x5d8
    RwFrame *m_aTrainNodes[17];  // 0x668

    static CVector aStationCoors[6];
    static bool bDisableRandomTrains;
    static Int32 GenTrain_Status;
    static Int32 GenTrain_GenerationNode;
    static bool GenTrain_Direction;
    static UInt32 GenTrain_TrainConfig;
    static Int32 GenTrain_Track;

    void AddPassenger(CPed *pPed);
    void RemovePassenger(CPed *pPed);
    void RemoveRandomPassenger();
    void AddNearbyPedAsRandomPassenger();
    CTrain(int, UInt8);
    // the virtuals are in the order of _ZTV6CTrain: cl puts each overload pair the other way round
    virtual ~CTrain();  // vtable 0
    virtual void SetModelIndex(uint32 index);  // vtable 5
    virtual void ProcessControl();  // vtable 10
    virtual void Teleport(CVector NewCoors, Bool8 bClearOrientation);  // vtable 14
    virtual void PreRender();  // vtable 17
    virtual void Render();  // vtable 18
    virtual void OpenDoor(CPed *pPed, int32 index, eDoors DoorID, float timeRatio,
                          bool bPlaySoundSample);  // vtable 27
    virtual float GetDooorAngleOpenRatio(const eDoors DoorId) const;  // vtable 30
    virtual float GetDooorAngleOpenRatio(uint32 iDoorIndex) const;  // vtable 29
    virtual bool IsRoomForPedToLeaveCar(uint32 nDoor, CVector *pvecCarJackOffset);  // vtable 45
    bool IsInTunnel();
    static void ReadAndInterpretTrackFile(char *pFileName, CTrainNode **ppTrackNodes, Int32 *pNumTrackNodes,
                                          float *pTotalLengthOfTrack, Int32 TrackType);
    static void InitTrains();
    static void Shutdown();
    static void UpdateTrains();
    static void DisableRandomTrains(bool bDisable);
    static void CreateMissionTrain(CVector StartCoors, bool bDirection, UInt32 TrainConfig, CTrain **ppEngine,
                                   CTrain **ppLastCarriage, Int32 Node, Int32 TrackType, bool bIsMissionTrain);
    static void RemoveMissionTrains();
    static void DoTrainGenerationAndRemoval();
    static void ReleaseMissionTrains();
    static void ReleaseOneMissionTrain(CTrain *pEngine);
    static void RemoveOneMissionTrain(CTrain *pEngine);
    static void RemoveAllTrains();
    static void SetTrainSpeed(CTrain *pTrain, float NewSpeed);
    static void SetTrainCruiseSpeed(CTrain *pTrain, float NewSpeed);
    static CTrain *FindCaboose(CTrain *pEngine);
    static CTrain *FindEngine(CTrain *pEngine);
    static CTrain *FindCarriage(CTrain *pEngine, UInt8 CarriageNumber);
    static void FindCoorsFromPositionOnTrack(float Position, Int32 Track, CVector *pCoors);
    static Int32 FindClosestTrackNode(CVector Coors, Int32 *pTrackType);
    static CTrain *FindNearestTrain(CVector Coors, bool bOnlyEngine);
    static void SetNewTrainPosition(CTrain *pEngine, CVector NewCoors);
    static bool IsNextStationAllowed(CTrain *pTrain);
    static void SkipToNextAllowedStation(CTrain *pTrain);
    static void FindNextStationPositionInDirection(bool bDir, float PosOnTrack, float *pResultPosOnTrack,
                                                   Int32 *pStation);
    void OpenTrainDoor(float timeRatio);
    // libGTASA's DWARF declares this (train.h:171); no libGTASA unit defines it: a payment (#3499)
    CVector GetNearestDoor(CVector);
    bool FindMaximumSpeedToStopAtStations(float *pMaxSpeed);
    Int32 FindNumCarriagesPulled();
    void FindPositionOnTrackFromCoors();
    bool FindSideStationIsOn();
};

void MarkSurroundingEntitiesForCollisionWithTrain(CVector CenterPoint, float Size, CEntity *pException,
                                                  bool bOnlyVehicles);
