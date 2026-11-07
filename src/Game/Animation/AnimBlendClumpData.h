// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>
#include <rpworld.h>
#include "List.h"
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
    ListLink m_list;
    union
    {
        int32 m_numFrames;
        int32 m_numBones;
    };
    float *m_pExtractedVelocity;
    AnimBlendFrameData *m_pFrameDataArray;

public:
    // FAKEMATCH (#533): no exception handling around the new in RpAnimBlendAllocateData, which also matches with /GX-
    CAnimBlendClumpData() throw();
    ~CAnimBlendClumpData();
    void SetNumberOfBones(int32 num);
    AnimBlendFrameData *GetFrameDataArray() { return m_pFrameDataArray; }
    void SetVelocityPtr(float *pVelocity) { m_pExtractedVelocity = pVelocity; }
    // its one user (CCutsceneObject::SetModelIndex) sets the first frame's 0x10 flag; the clearing branch is unconfirmed
    void SetExtract3dVelocity(bool extract)
    {
        if (extract)
            m_pFrameDataArray[0].Flags |= 0x10;
        else
            m_pFrameDataArray[0].Flags &= ~0x10;
    }
    void ForAllFrames(AnimBlendFrameCallback cb, void *pData);
    void LoadFramesIntoSPR();
    void ForAllFramesInSPR(AnimBlendFrameCallback cb, void *pData, uint32 addr);
};
