#include "../skeleton/skeleton.h"
#include "../Core/Pad.h"
#include "../Core/controllerconfig.h"
#include "../Core/Camera.h"
#include "../FrontEnd/Frontend.h"

#ifndef TRUE
#define TRUE 1
#endif

// PC's, still in asm (743df0, 7443c0): KeyboardHandler calls them with the standard convention
RsEventStatus HandleKeyDown(RsKeyStatus *pKeyStatus);
RsEventStatus HandleKeyUp(RsKeyStatus *pKeyStatus);

// PC's: not in Android's event.cpp
static RsEventStatus KeyboardHandler(RsEvent event, void *param)
{
    switch (event)
    {
    case rsKEYDOWN:
        return HandleKeyDown((RsKeyStatus *)param);

    case rsKEYUP:
        return HandleKeyUp((RsKeyStatus *)param);

    default:
        return rsEVENTNOTPROCESSED;
    }
}

// Android's HandlePadDown. PC's reads one row of button states, sends a button straight to the controller state
// unless the menu is up or pad one is mapped to pad two, and uses 0 for PadID when it isn't mapped.
// Draft, kept out of NONMATCHING as PadHandler passes it pPadID in eax: the original lays the `else` (`xor edi, edi`)
// out after the loop, jumping back, where this has it in line. Writing the else first, a ternary, a second test of
// UsingDebugPad and PadID = 0 before the test didn't move it. HandlePadButtonUp differs the same way.
static RsEventStatus HandlePadButtonDown(RwInt32 *pPadID)
{
    bool UsingDebugPad = false;
    RwInt32 PadID;
    eJOY_BUTTONS JoyButtonPressed;
    RwInt32 ButtonNum;

    PadID = *pPadID;
    CPad::GetPad(PadID);

    if (CPad::m_bMapPadOneToPadTwo)
    {
        PadID = 1;
        UsingDebugPad = true;
    }
    else
    {
        PadID = 0;
    }

    ControlsManager.UpdateJoyButtonState(PadID);

    for (ButtonNum = 0; ButtonNum < 16; ButtonNum++)
    {
        JoyButtonPressed = NO_JOYBUTTONS;
        if (ControlsManager.m_arrJoyButtonState[ButtonNum] == true)
            JoyButtonPressed = (eJOY_BUTTONS)(ButtonNum + 1);

        if (!FrontEndMenuManager.m_field5c && !UsingDebugPad)
            ControlsManager.AffectControllerStateOn_ButtonDown(JoyButtonPressed, JOY_STICK);
        else
            ControlsManager.UpdateJoyInConfigMenus_ButtonDown(JoyButtonPressed, PadID);
    }

    return rsEVENTPROCESSED;
}

// Android's HandlePadUp, with PC's tests as in HandlePadButtonDown, and none of it during a fixed or fly-by camera.
// Draft, kept out of NONMATCHING for the same reason, and off only in where the `else` goes, as HandlePadButtonDown is.
static RsEventStatus HandlePadButtonUp(RwInt32 *pPadID)
{
    bool UsingDebugPad = false;
    bool InCutScene = false;
    RwInt32 PadID;
    eJOY_BUTTONS JoyButtonReleased;
    RwInt32 ButtonNum;

    PadID = *pPadID;
    CPad::GetPad(PadID);

    if (CPad::m_bMapPadOneToPadTwo)
    {
        PadID = 1;
        UsingDebugPad = true;
    }
    else
    {
        PadID = 0;
    }

    if (TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FLYBY ||
        TheCamera.Cams[TheCamera.ActiveCam].Mode == CCam::MODE_FIXED)
        InCutScene = true;

    ControlsManager.UpdateJoyButtonState(PadID);

    for (ButtonNum = 1; ButtonNum < 16; ButtonNum++)
    {
        JoyButtonReleased = NO_JOYBUTTONS;
        if (ControlsManager.m_arrJoyButtonState[ButtonNum] == false)
            JoyButtonReleased = (eJOY_BUTTONS)(ButtonNum + 1);

        if (!FrontEndMenuManager.m_field5c && !UsingDebugPad && !InCutScene)
            ControlsManager.AffectControllerStateOn_ButtonUp(JoyButtonReleased, JOY_STICK);
        else
            ControlsManager.UpdateJoyInConfigMenus_ButtonUp(JoyButtonReleased, PadID);
    }

    return rsEVENTPROCESSED;
}

static RsEventStatus PadHandler(RsEvent event, void *param)
{
    switch (event)
    {
    case rsPADBUTTONDOWN:
    {
        return HandlePadButtonDown((RwInt32 *)param);
    }

    case rsPADBUTTONUP:
    {
        return HandlePadButtonUp((RwInt32 *)param);
    }

    default:
    {
        return rsEVENTNOTPROCESSED;
    }
    }
}

RwBool AttachInputDevices()
{
    RsInputDeviceAttach(rsKEYBOARD, KeyboardHandler);
    RsInputDeviceAttach(rsPAD, PadHandler);

    return TRUE;
}
