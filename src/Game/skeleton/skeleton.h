// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

enum RsInputDeviceType
{
    rsKEYBOARD,
    rsMOUSE,
    rsPAD,
};

enum RsEventStatus
{
    rsEVENTERROR,
    rsEVENTPROCESSED,
    rsEVENTNOTPROCESSED,
};

enum RsEvent
{
    rsCAMERASIZE,
    rsCOMMANDLINE,
    rsFILELOAD,
    rsINITDEBUG,
    rsINPUTDEVICEATTACH,
    rsLEFTBUTTONDOWN,
    rsLEFTBUTTONUP,
    rsMOUSEMOVE,
    rsMOUSEWHEELMOVE,
    rsPLUGINATTACH,
    rsREGISTERIMAGELOADER,
    rsRIGHTBUTTONDOWN,
    rsRIGHTBUTTONUP,
    rsMIDDLEBUTTONDOWN,
    rsMIDDLEBUTTONUP,
    rsMOUSEWHEELMOVEDUP,
    rsMOUSEWHEELMOVEDDOWN,
    rsFIRST_XBUTTONUP,
    rsSECOND_XBUTTONUP,
    rsFIRST_XBUTTONDOWN,
    rsSECOND_XBUTTONDOWN,
    rsRWINITIALIZE,
    rsRWTERMINATE,
    rsSELECTDEVICE,
    rsINITIALIZE,
    rsTERMINATE,
    rsIDLE,
    rsFRONTENDIDLE,
    rsKEYDOWN,
    rsKEYUP,
    rsQUITAPP,
    rsPADBUTTONDOWN,
    rsPADBUTTONUP,
    rsPADANALOGUELEFT,
    rsPADANALOGUELEFTRESET,
    rsPADANALOGUERIGHT,
    rsPADANALOGUERIGHTRESET,
    rsPREINITCOMMANDLINE,
    rsACTIVATE,
    rsSETMEMORYFUNCS,
};

typedef RsEventStatus (*RsInputEventHandler)(RsEvent, void *);

enum RsKeyCodes
{
    rsESC = 1000,
    rsF1,
    rsF2,
    rsF3,
    rsF4,
    rsF5,
    rsF6,
    rsF7,
    rsF8,
    rsF9,
    rsF10,
    rsF11,
    rsF12,
    rsINS,
    rsDEL,
    rsHOME,
    rsEND,
    rsPGUP,
    rsPGDN,
    rsUP,
    rsDOWN,
    rsLEFT,
    rsRIGHT,
    rsNUMPAD_FRW_SLASH,
    rsNUMPAD_STAR,
    rsNUMPAD_PLUS_SIGN,
    rsNUMPAD_MINUS,
    rsNUMPAD_DOT,
    rsNUMPAD_ONE,
    rsNUMPAD_TWO,
    rsNUMPAD_THREE,
    rsNUMPAD_FOUR,
    rsNUMPAD_FIVE,
    rsNUMLOCK,
    rsNUMPAD_SIX,
    rsNUMPAD_SEVEN,
    rsNUMPAD_EIGHT,
    rsNUMPAD_NINE,
    rsNUMPAD_ZERO,
    rsNUMPAD_ENTER,
    rsSCROLL_LOCK,
    rsPAUSE_BREAK,
    rsBACKSP,
    rsTAB,
    rsCAPSLK,
    rsENTER,
    rsLSHIFT,
    rsRSHIFT,
    rsSHIFT,
    rsLCTRL,
    rsRCTRL,
    rsLALT,
    rsRALT,
    rsLEFT_WINDOW_KEY,
    rsRIGHT_WINDOW_KEY,
    rsRIGHT_CLICK_MENU,
    rsNULL,
};

RwUInt8 RsKeyFromScanCode(RwUInt8 scan, RwBool shiftKeyDown);

RwBool RsInputDeviceAttach(RsInputDeviceType inputDevice, RsInputEventHandler inputEventHandler);
RwUInt32 RsTimer();
RwImage *RsGrabScreen(RwCamera *camera);

typedef struct RsInputDevice RsInputDevice;

struct RsInputDevice
{
    RsInputDeviceType inputDeviceType;
    RwBool used;
    RsInputEventHandler inputEventHandler;
};

typedef struct RsGlobalType RsGlobalType;

// at 0xc17040: ConvertingTexturesScreen reads screenWidth at 0xc17044 and screenHeight at 0xc17048, and
// DealWithTxdWriteError quit at 0xc17050
struct RsGlobalType
{
    const RwChar *appName;
    RwInt32 screenWidth;
    RwInt32 screenHeight;
    RwInt32 maxFPS;
    RwBool quit;
    void *ps;
    RsInputDevice keyboard;
    RsInputDevice mouse;
    RsInputDevice pad;
};

extern RsGlobalType RsGlobal;
