// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "../Core/dma.h"

struct RpHAnimBlendInterpFrame;
struct AnimBlendFrameData;

typedef void (*AnimBlendFrameCallback)(AnimBlendFrameData *, void *);

struct AnimBlendFrameData
{
    RwInt8 Flags;
    union
    {
        RwV3d posn;
        RwV3d bonePosition;
    };
    union
    {
        RwFrame *pFrame;
        RpHAnimBlendInterpFrame *pStdKeyFrame;
    };
    int32 boneTag;
};

class CAnimBlendClumpData
{
    char pad0[0x14];

public:
    // FAKEMATCH (#533): no exception handling around the new in RpAnimBlendAllocateData, which also matches with /GX-
    CAnimBlendClumpData() throw();
    ~CAnimBlendClumpData();
};
