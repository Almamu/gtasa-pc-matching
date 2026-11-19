// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector2D.h"

class CAutomobile;
class CCopPed;

// CSetPiece::Type's values (the script's ADD_SET_PIECE passes them as numbers; the DWARF has no enum, Type is a plain
// UInt8). Real names unknown: named as Android's setpieces.h:12-20, which marks them its own, from what CSetPiece::Update
// does with each (were 0-8)
#define SETPIECE_NONE 0
#define SETPIECE_TWOCOPCARS_DRIVE_TO_PED 1  // two cop cars drive slowly at a player on foot
#define SETPIECE_COPCAR_BLOCKS_PLAYER 2  // a cop car comes out to block the player's car
#define SETPIECE_COPCAR_RAMS_PLAYER 3  // a cop car comes out to ram the player's car
#define SETPIECE_COPPED_RUNS_TO_POINT 4  // a cop runs at a player on foot
#define SETPIECE_TWOCOPPEDS_RUN_TO_POINT 5  // two cops run at a player on foot
#define SETPIECE_TWOCOPCARS_BLOCK_PLAYER 6  // two cop cars come out to block the player's car
#define SETPIECE_TWOCOPCARS_RAM_PLAYER 7  // two cop cars come out to ram the player's car
#define SETPIECE_TWOCOPCARS_DRIVE_FAST_TO_PED 8  // as SETPIECE_TWOCOPCARS_DRIVE_TO_PED, faster

// 0x20 bytes
class CSetPiece
{
public:
    UInt32 LastActivationTime;
    Int16 iActivationAreaMinX;
    Int16 iActivationAreaMinY;
    Int16 iActivationAreaMaxX;
    Int16 iActivationAreaMaxY;
    Int16 iGenerationCoors1X;
    Int16 iGenerationCoors1Y;
    Int16 iGenerationCoors2X;
    Int16 iGenerationCoors2Y;
    Int16 iHelperPoint1X;
    Int16 iHelperPoint1Y;
    Int16 iHelperPoint2X;
    Int16 iHelperPoint2Y;
    UInt8 Type;
    CSetPiece()
    {
        Type = SETPIECE_NONE;
        LastActivationTime = 0;
    }
    void SetActivationAreaMin(CVector2D NewVal)
    {
        iActivationAreaMinX = NewVal.x * 4.0f;
        iActivationAreaMinY = NewVal.y * 4.0f;
    }
    void SetActivationAreaMax(CVector2D NewVal)
    {
        iActivationAreaMaxX = NewVal.x * 4.0f;
        iActivationAreaMaxY = NewVal.y * 4.0f;
    }
    void SetGenerationCoors1(CVector2D NewVal)
    {
        iGenerationCoors1X = NewVal.x * 4.0f;
        iGenerationCoors1Y = NewVal.y * 4.0f;
    }
    void SetGenerationCoors2(CVector2D NewVal)
    {
        iGenerationCoors2X = NewVal.x * 4.0f;
        iGenerationCoors2Y = NewVal.y * 4.0f;
    }
    void SetHelperPoint1(CVector2D NewVal)
    {
        iHelperPoint1X = NewVal.x * 4.0f;
        iHelperPoint1Y = NewVal.y * 4.0f;
    }
    void SetHelperPoint2(CVector2D NewVal)
    {
        iHelperPoint2X = NewVal.x * 4.0f;
        iHelperPoint2Y = NewVal.y * 4.0f;
    }
    float GetActivationAreaMinX() { return (iActivationAreaMinX / 4.0f); }
    float GetActivationAreaMinY() { return (iActivationAreaMinY / 4.0f); }
    float GetActivationAreaMaxX() { return (iActivationAreaMaxX / 4.0f); }
    float GetActivationAreaMaxY() { return (iActivationAreaMaxY / 4.0f); }
    float GetGenerationCoors1X() { return (iGenerationCoors1X / 4.0f); }
    float GetGenerationCoors1Y() { return (iGenerationCoors1Y / 4.0f); }
    float GetGenerationCoors2X() { return (iGenerationCoors2X / 4.0f); }
    float GetGenerationCoors2Y() { return (iGenerationCoors2Y / 4.0f); }
    float GetHelperPoint1X() { return (iHelperPoint1X / 4.0f); }
    float GetHelperPoint1Y() { return (iHelperPoint1Y / 4.0f); }
    float GetHelperPoint2X() { return (iHelperPoint2X / 4.0f); }
    float GetHelperPoint2Y() { return (iHelperPoint2Y / 4.0f); }
    CVector2D GetGenerationCoors1() { return CVector2D(GetGenerationCoors1X(), GetGenerationCoors1Y()); }
    CVector2D GetGenerationCoors2() { return CVector2D(GetGenerationCoors2X(), GetGenerationCoors2Y()); }
    CVector2D GetHelperPoint1() { return CVector2D(GetHelperPoint1X(), GetHelperPoint1Y()); }
    CVector2D GetHelperPoint2() { return CVector2D(GetHelperPoint2X(), GetHelperPoint2Y()); }
    void Update();
    CAutomobile *TryToGenerateCopCar(CVector2D Coors, CVector2D DirectionPoint);
    CCopPed *TryToGenerateCopPed(CVector2D Coors);
};

#define NUM_SETPIECES (210)

class CSetPieces
{
public:
    static Int32 NumSetPieces;
    static bool bDebug;
    static CSetPiece aSetPieces[NUM_SETPIECES];
    static void Init();
    static void AddOne(UInt8 Type, CVector2D ActivationAreaMin, CVector2D ActivationAreaMax, CVector2D GenerationCoors1,
                       CVector2D HelperPoint1, CVector2D GenerationCoors2, CVector2D HelperPoint2);
    static void Update();
    static bool Save();
    static bool Load();
};
