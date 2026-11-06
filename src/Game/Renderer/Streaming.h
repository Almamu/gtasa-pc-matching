// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

// CStreamingInfo's flags
enum
{
    STRFLAG_ONHARDDRIVE = 0x1,
    STRFLAG_DONTDELETE = 0x2,
    STRFLAG_MISSION_REQUIRED = 0x4,
    STRFLAG_FORCE_LOAD = 0x8,
    STRFLAG_PRIORITY_LOAD = 0x10,
    STRFLAG_LOADSCENE = 0x20,
    STRFLAG_READFROMHD = 0x40,
    STRFLAG_CPU_TEXTURE = 0x80,
};

class CStreaming
{
public:
    static void RequestModel(int32 index, int32 flags);
    static void LoadAllRequestedModels(bool bPriorityRequestsOnly);
    static void SetMissionDoesntRequireModel(int32 index);
};
