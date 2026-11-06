// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AnimBlendKeyFrame.h"
#include "../Core/dma.h"

class CAnimBlendSequence
{
protected:
    union
    {
        uint32 m_nameHashKey;
        int16 m_boneTag;
    };
    // SEQ_KEYFRAMES_HAVE_ROTATION and SEQ_KEYFRAMES_HAVE_TRANSLATION in a plain uint16 on Android, but the inlined
    // GetKeyFrame shifts a byte here
    uint16 m_bKeyFramesHaveRotation : 1;
    uint16 m_bKeyFramesHaveTranslation : 1;
    int16 m_iNumKeyFrames;
    uint8 *m_pKeyFrames;

public:
    // the name is ours; Android has IsFlagSet(SEQ_KEYFRAMES_HAVE_TRANSLATION)
    bool KeyFramesHaveTranslation() { return m_bKeyFramesHaveTranslation; }
    int32 GetNumKeyFrames() const { return m_iNumKeyFrames; }
    CAnimBlendKeyFrame &GetKeyFrame(int32 i);
};

inline CAnimBlendKeyFrame &CAnimBlendSequence::GetKeyFrame(int32 i)
{
    if (KeyFramesHaveTranslation())
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrame));
    else
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrameNoTrans));
}
