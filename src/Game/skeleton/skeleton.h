// Partial: declarations are added as decompiled units need them.
#pragma once

// RenderWare's basic types, until its headers are in src/.
typedef int RwInt32;
typedef RwInt32 RwBool;
typedef unsigned int RwUInt32;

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

RwBool RsInputDeviceAttach(RsInputDeviceType inputDevice, RsInputEventHandler inputEventHandler);
RwUInt32 RsTimer();
