#include "Pad.h"
#include "Camera.h"
#include "Timer.h"
#include "controllerconfig.h"
#include "player.h"
#include "../Animation/CutsceneMgr.h"
#include "../FrontEnd/Frontend.h"
#include "../Maths/Maths.h"
#include "../Vehicles/Vehicle.h"

CPad Pads[2];

void CPad::SetDrunkInputDelay(Int32 Delay)
{
    DrunkDrivingBufferUsed = Delay;
}

void CPad::StartShake(Int16 Duration, UInt8 Frequency, UInt32 DelayAfterThisOne)
{
    if (!FrontEndMenuManager.m_PrefsUseVibration)
        return;
    if (CCutsceneMgr::IsCutsceneRunning())
        return;

    if (Frequency == 0)
    {
        ShakeDur = 0;
        ShakeFreq = 0;
        return;
    }

    if (CTimer::GetTimeInMilliseconds() < NoShakeBeforeThis && Frequency <= NoShakeFreq)
        return;

    if (Duration > ShakeDur)
    {
        ShakeDur = Duration;
        ShakeFreq = Frequency;
    }
    NoShakeBeforeThis = CTimer::GetTimeInMilliseconds() + DelayAfterThisOne;
    NoShakeFreq = Frequency;
}

void CPad::StartShake_Distance(Int16 Duration, UInt8 Frequency, float X, float Y, float Z)
{
    if (!FrontEndMenuManager.m_PrefsUseVibration || CCutsceneMgr::IsCutsceneRunning())
        return;

    if (CMaths::Sqrt((TheCamera.GetPosition().x - X) * (TheCamera.GetPosition().x - X) +
                     (TheCamera.GetPosition().y - Y) * (TheCamera.GetPosition().y - Y) +
                     (TheCamera.GetPosition().z - Z) * (TheCamera.GetPosition().z - Z)) < 70.0f)
    {
        if (Frequency == 0)
        {
            ShakeDur = 0;
            ShakeFreq = 0;
        }
        else if (Duration > ShakeDur)
        {
            ShakeDur = Duration;
            ShakeFreq = Frequency;
        }
    }
}

void CPad::StopShaking(Int16 Id)
{
}

CPad *CPad::GetPad(int32 nPadNumber)
{
    return &Pads[nPadNumber];
}

int16 CPad::GetSteeringLeftRight()
{
    if (DisablePlayerControls)
        return 0;

    // FAKEMATCH (#884): a statement per case in this file, as stacked labels lose the original's jump table
    switch (Mode)
    {
    case 0:
        SteeringLeftRightBuffer[0] = NewState.LeftStickX;
        return SteeringLeftRightBuffer[DrunkDrivingBufferUsed];
    case 1:
        SteeringLeftRightBuffer[0] = NewState.LeftStickX;
        return SteeringLeftRightBuffer[DrunkDrivingBufferUsed];
    case 2:
        SteeringLeftRightBuffer[0] = NewState.LeftStickX;
        return SteeringLeftRightBuffer[DrunkDrivingBufferUsed];
    case 3:
        SteeringLeftRightBuffer[0] = NewState.LeftStickX;
        return SteeringLeftRightBuffer[DrunkDrivingBufferUsed];
    }
    return 0;
}

int16 CPad::GetSteeringUpDown()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
        return NewState.LeftStickY;
    case 1:
        return NewState.LeftStickY;
    case 2:
        return NewState.LeftStickY;
    case 3:
        return NewState.LeftStickY;
    }
    return 0;
}

Int16 CPad::GetCarGunUpDown()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        return NewState.RightStickY;
    case 3:
        return (NewState.DPadUp - NewState.DPadDown) / 2;
    }
    return 0;
}

Int16 CPad::GetCarGunLeftRight()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        return NewState.RightStickX;
    case 3:
        return (NewState.DPadRight - NewState.DPadLeft) / 2;
    }
    return 0;
}

int16 CPad::GetPedWalkLeftRight()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
        return NewState.LeftStickX;
    case 1:
        return NewState.LeftStickX;
    case 2:
        return NewState.LeftStickX;
    case 3:
        return NewState.LeftStickX;
    }
    return 0;
}

Int16 CPad::GetAnalogueLeftRight()
{
    switch (Mode)
    {
    case 0:
    case 2:
    {
        Int16 Stick = NewState.LeftStickX;
        Int16 DPad = (NewState.DPadRight - NewState.DPadLeft) / 2;
        if (ABS(Stick) > ABS(DPad))
            return Stick;
        return DPad;
    }
    case 1:
    case 3:
        return NewState.LeftStickX;
    }
    return 0;
}

int16 CPad::GetPedWalkUpDown()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
        return NewState.LeftStickY;
    case 1:
        return NewState.LeftStickY;
    case 2:
        return NewState.LeftStickY;
    case 3:
        return NewState.LeftStickY;
    }
    return 0;
}

Int16 CPad::GetAnalogueUpDown()
{
    switch (Mode)
    {
    case 0:
    case 2:
    {
        Int16 Stick = NewState.LeftStickY;
        Int16 DPad = (NewState.DPadDown - NewState.DPadUp) / 2;
        if (ABS(Stick) > ABS(DPad))
            return Stick;
        return DPad;
    }
    case 1:
    case 3:
        return NewState.LeftStickY;
    }
    return 0;
}

bool CPad::GetLookLeft()
{
    if (DisablePlayerControls)
        return false;

    if ((NewState.LeftShoulder2 && !OldState.LeftShoulder2) || (!NewState.RightShoulder2 && OldState.RightShoulder2))
        return false;

    return NewState.LeftShoulder2 && !NewState.RightShoulder2;
}

bool CPad::GetLookRight()
{
    if (DisablePlayerControls)
        return false;

    if ((NewState.RightShoulder2 && !OldState.RightShoulder2) || (!NewState.LeftShoulder2 && OldState.LeftShoulder2))
        return false;

    return NewState.RightShoulder2 && !NewState.LeftShoulder2;
}

Int16 CPad::GetLookLeftRight()
{
    if (DisablePlayerControls)
        return 0;

    return (NewState.RightShoulder2 - NewState.LeftShoulder2) / 2;
}

bool CPad::GetLookBehindForCar()
{
    if (DisablePlayerControls)
        return false;

    bool bLeft = NewState.LeftShoulder2 || OldState.LeftShoulder2;
    bool bRight = NewState.RightShoulder2 || OldState.RightShoulder2;
    return bLeft && bRight;
}

Bool8 CPad::GetLookBehindForPed()
{
    if (DisablePlayerControls)
        return false;

    return NewState.ShockButtonR != 0;
}

Bool8 CPad::GetHorn()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
        return NewState.ShockButtonL != 0;
    case 3:
        return NewState.ShockButtonL != 0;
    case 1:
        return NewState.LeftShoulder1 != 0;
    case 2:
        return NewState.RightShoulder1 != 0;
    }
    return false;
}

bool CPad::HornJustDown()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
        return LeftShockJustDown();
    case 1:
        return LeftShoulder1JustDown();
    case 2:
        return RightShoulder1JustDown();
    case 3:
        return LeftShockJustDown();
    }
    return false;
}

Bool8 CPad::GetHydraulicsJump()
{
    if (DisablePlayerControls)
        return false;

    return NewState.ShockButtonR != 0;
}

Int16 CPad::GetCarGunFired()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        if (NewState.ButtonCircle)
            return 1;
        if (!bDisablePlayerFireWeaponWithL1 && NewState.LeftShoulder1)
            return 2;
        break;
    case 3:
        if (NewState.RightShoulder1)
            return 1;
        break;
    }
    return 0;
}

Int16 CPad::CarGunJustDown()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        if (NewState.ButtonCircle && !OldState.ButtonCircle)
            return 1;
        if (!bDisablePlayerFireWeaponWithL1 && LeftShoulder1JustDown())
            return 2;
        break;
    case 3:
        if (NewState.RightShoulder1 && !OldState.RightShoulder1)
            return 1;
        break;
    }
    return 0;
}

Int16 CPad::GetHandBrake()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
    case 1:
        return NewState.RightShoulder1;
    case 2:
        return NewState.ButtonTriangle;
    case 3:
        return NewState.LeftShoulder1;
    }
    return 0;
}

#ifdef NONMATCHING
// Differs in the last case only: the original has and eax, ecx with no copy to ax, and here it's and ecx, eax; mov ax, cx
Int16 CPad::GetBrake()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
        return NewState.ButtonSquare;
    case 1:
        return NewState.ButtonSquare;
    case 2:
        return NewState.ButtonSquare;
    case 3:
    {
        Int16 nBrake = NewState.RightStickY * 2;
        return nBrake < 0 ? 0 : nBrake;
    }
    }
    return 0;
}
#endif

Bool8 CPad::GetExitVehicle()
{
    if (DisablePlayerControls || bDisablePlayerEnterCar)
        return false;

    switch (Mode)
    {
    case 0:
        return NewState.ButtonTriangle != 0;
    case 1:
        return NewState.ButtonTriangle != 0;
    case 2:
        return NewState.LeftShoulder1 != 0;
    case 3:
        return NewState.ButtonTriangle != 0;
    }
    return false;
}

bool CPad::ExitVehicleJustDown()
{
    if (DisablePlayerControls || bDisablePlayerEnterCar)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 3:
        return NewState.ButtonTriangle && !OldState.ButtonTriangle;
    case 2:
        return LeftShoulder1JustDown();
    }
    return false;
}

Int8 CPad::GetMeleeAttack(bool bAllAttacks)
{
    if (DisablePlayerControls)
        return 0;

    if (NewState.ButtonCircle)
        return 1;

    if (bAllAttacks)
    {
        if (NewState.ButtonCross)
            return 2;
        if (NewState.ButtonSquare)
            return 3;
        if (NewState.ButtonTriangle)
            return 4;
    }
    return 0;
}

#ifdef NONMATCHING
// The original calls CPad::ButtonTriangleJustDown (53ef40) for the last test, where this inlines it
Int8 CPad::MeleeAttackJustDown(bool bAllAttacks)
{
    if (DisablePlayerControls)
        return 0;

    if (NewState.ButtonCircle && !OldState.ButtonCircle)
        return 1;

    if (bAllAttacks)
    {
        if (NewState.ButtonCross && !OldState.ButtonCross)
            return 2;
        if (NewState.ButtonSquare)
            return 3;
        return ButtonTriangleJustDown() ? 4 : 0;
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// As GetBrake: only the registers of the mask in the last case differ
Int16 CPad::GetAccelerate()
{
    if (DisablePlayerControls)
        return 0;

    switch (Mode)
    {
    case 0:
        return NewState.ButtonCross;
    case 1:
        return NewState.ButtonCross;
    case 2:
        return NewState.ButtonCross;
    case 3:
    {
        int32 nAccelerate = -NewState.RightStickY * 2;
        nAccelerate = nAccelerate < 0 ? 0 : nAccelerate;
        return nAccelerate;
    }
    }
    return 0;
}
#endif

bool CPad::GetAccelerateJustDown()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 2:
        return NewState.ButtonCross && !OldState.ButtonCross;
    case 1:
        return ButtonCrossJustDown();
    case 3:
        return RightStickJustMoved();
    }
    return false;
}

bool CPad::CycleCameraModeUpJustDown()
{
    switch (Mode)
    {
    case 0:
    case 2:
    case 3:
        return NewState.Select && !OldState.Select;
    case 1:
        return NewState.DPadUp && !OldState.DPadUp;
    }
    return false;
}

bool CPad::CycleCameraModeDownJustDown()
{
    switch (Mode)
    {
    case 1:
        return NewState.DPadDown && !OldState.DPadDown;
    case 0:
    case 2:
    case 3:
        return false;
    }
    return false;
}

bool CPad::CycleCameraModeJustDown()
{
    return CycleCameraModeUpJustDown() || CycleCameraModeDownJustDown();
}

bool CPad::ChangeStationUpJustUp()
{
    if (DisablePlayerControls)
        return false;

    return !NewState.DPadUp && OldState.DPadUp;
}

bool CPad::ChangeStationDownJustUp()
{
    if (DisablePlayerControls)
        return false;

    return !NewState.DPadDown && OldState.DPadDown;
}

bool CPad::CycleWeaponLeftJustDown()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerCycleWeapon)
        return false;

    return NewState.LeftShoulder2 && !OldState.LeftShoulder2;
}

bool CPad::CycleWeaponRightJustDown()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerCycleWeapon)
        return false;

    return NewState.RightShoulder2 && !OldState.RightShoulder2;
}

Bool8 CPad::GetTarget()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        return NewState.RightShoulder1 != 0;
    case 3:
        return NewState.LeftShoulder1 != 0;
    }
    return false;
}

bool CPad::TargetJustDown()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 2:
        return NewState.RightShoulder1 && !OldState.RightShoulder1;
    case 3:
        return NewState.LeftShoulder1 && !OldState.LeftShoulder1;
    }
    return false;
}

Bool8 CPad::GetDuck()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerDuck)
        return false;

    return NewState.ShockButtonL != 0;
}

bool CPad::DuckJustDown()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerDuck)
        return false;

    return NewState.ShockButtonL && !OldState.ShockButtonL;
}

Bool8 CPad::GetJump()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerJump)
        return false;

    return NewState.ButtonSquare != 0;
}

bool CPad::JumpJustDown()
{
    if (DisablePlayerControls)
        return false;
    if (bDisablePlayerJump)
        return false;

    return NewState.ButtonSquare && !OldState.ButtonSquare;
}

Bool8 CPad::GetSprint()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
        return NewState.ButtonCross != 0;
    case 1:
        return NewState.ButtonCross != 0;
    case 2:
        return NewState.ButtonCircle != 0;
    case 3:
        return NewState.ButtonCross != 0;
    }
    return false;
}

bool CPad::SprintJustDown()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 3:
        return NewState.ButtonCross && !OldState.ButtonCross;
    case 2:
        return NewState.ButtonCircle && !OldState.ButtonCircle;
    }
    return false;
}

bool CPad::ShiftTargetLeftJustDown()
{
    if (DisablePlayerControls)
        return false;

    return NewState.LeftShoulder2 && !OldState.LeftShoulder2;
}

bool CPad::ShiftTargetRightJustDown()
{
    if (DisablePlayerControls)
        return false;

    return NewState.RightShoulder2 && !OldState.RightShoulder2;
}

bool CPad::GetAnaloguePadUp()
{
    static Int16 oldfStickY = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickY;
    if (Stick < -15 && oldfStickY >= -5)
    {
        oldfStickY = Stick;
        return true;
    }
    oldfStickY = Stick;
    return false;
}

bool CPad::GetAnaloguePadDown()
{
    static Int16 oldfStickY = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickY;
    if (Stick > 15 && oldfStickY <= 5)
    {
        oldfStickY = Stick;
        return true;
    }
    oldfStickY = Stick;
    return false;
}

bool CPad::GetAnaloguePadLeft()
{
    static Int16 oldfStickX = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickX;
    if (Stick < -15 && oldfStickX >= -5)
    {
        oldfStickX = Stick;
        return true;
    }
    oldfStickX = Stick;
    return false;
}

bool CPad::GetAnaloguePadRight()
{
    static Int16 oldfStickX = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickX;
    if (Stick > 15 && oldfStickX <= 5)
    {
        oldfStickX = Stick;
        return true;
    }
    oldfStickX = Stick;
    return false;
}

bool CPad::GetAnaloguePadLeftJustUp()
{
    static Int16 oldfStickX = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickX;
    if (Stick == 0 && oldfStickX < 0)
    {
        oldfStickX = Stick;
        return true;
    }
    oldfStickX = Stick;
    return false;
}

bool CPad::GetAnaloguePadRightJustUp()
{
    static Int16 oldfStickX = 0;

    Int16 Stick = GetPad(0)->NewState.LeftStickX;
    if (Stick == 0 && oldfStickX > 0)
    {
        oldfStickX = Stick;
        return true;
    }
    oldfStickX = Stick;
    return false;
}

bool CPad::CollectPickupJustDown()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
        return NewState.LeftShoulder1 && !OldState.LeftShoulder1;
    case 2:
        return NewState.ButtonTriangle && !OldState.ButtonTriangle;
    case 3:
        return NewState.ButtonCircle && !OldState.ButtonCircle;
    }
    return false;
}

Bool8 CPad::ForceCameraBehindPlayer()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
        return NewState.LeftShoulder1 != 0;
    case 2:
        return NewState.ButtonTriangle != 0;
    case 3:
        return NewState.ButtonCircle != 0;
    }
    return false;
}

Bool8 CPad::SniperZoomIn()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 3:
        // FAKEMATCH (#884): the cast is only there for mov eax, 1
        return (Int32)(NewState.LeftShoulder2 || NewState.ButtonSquare);
    case 2:
        return NewState.ButtonTriangle != 0;
    }
    return false;
}

Bool8 CPad::SniperZoomOut()
{
    if (DisablePlayerControls)
        return false;

    switch (Mode)
    {
    case 0:
    case 1:
    case 3:
        // FAKEMATCH (#884): the cast is only there for mov eax, 1
        return (Int32)(NewState.RightShoulder2 || NewState.ButtonCross);
    case 2:
        return NewState.ButtonSquare != 0;
    }
    return false;
}

void CPad::ClearKeyBoardHistory()
{
    NewKeyState.Clear();
    OldKeyState.Clear();
    TempKeyState.Clear();
}

void CPad::StopPadsShaking()
{
}

void CPad::FixPadsAfterSave()
{
    UpdatePads();
}

bool CPad::RightStickJustMoved()
{
    return NewState.RightStickY && !OldState.RightStickY;
}
