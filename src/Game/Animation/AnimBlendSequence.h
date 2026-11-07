// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AnimBlendKeyFrame.h"
#include "../Core/dma.h"

// windows.h defines this as a macro, and a file can include it before this header
#ifdef MoveMemory
#undef MoveMemory
#endif

#define SEQ_KEYFRAMES_HAVE_ROTATION 1
#define SEQ_KEYFRAMES_HAVE_TRANSLATION 2
#define SEQ_KEYFRAMES_COMPRESSED 4
#define SEQ_KEYFRAMES_IN_BLOCK 8
#define SEQ_HAS_BONETAG 0x10

class CAnimBlendSequence
{
    friend class CAnimBlendHierarchy;
    friend class CAnimBlendNode;
    friend class CAnimManager;

protected:
    union
    {
        uint32 m_nameHashKey;
        int16 m_boneTag;
    };
    // a plain uint16 on Android, but what tests a flag here shifts a byte, as a bitfield's read does
    union
    {
        uint16 m_bitsFlag;
        struct
        {
            uint16 m_bKeyFramesHaveRotation : 1;
            uint16 m_bKeyFramesHaveTranslation : 1;
            uint16 m_bKeyFramesCompressed : 1;
            uint16 m_bKeyFramesInBlock : 1;
            uint16 m_bHasBoneTag : 1;
        };
    };
    int16 m_iNumKeyFrames;
    uint8 *m_pKeyFrames;

public:
    CAnimBlendSequence();
    ~CAnimBlendSequence();
    uint32 GetDataSize(bool bAsCompressed);
    void SetFlag(uint32 flag) { m_bitsFlag |= flag; }
    void ClearFlag(uint32 flag) { m_bitsFlag &= ~flag; }
    // the name is ours; Android has IsFlagSet(SEQ_KEYFRAMES_HAVE_ROTATION)
    bool KeyFramesHaveRotation() { return m_bKeyFramesHaveRotation; }
    // the name is ours; Android has IsFlagSet(SEQ_KEYFRAMES_HAVE_TRANSLATION)
    bool KeyFramesHaveTranslation() { return m_bKeyFramesHaveTranslation; }
    // the name is ours; Android has IsFlagSet(SEQ_KEYFRAMES_COMPRESSED)
    bool KeyFramesCompressed() { return m_bKeyFramesCompressed; }
    // the name is ours; Android has IsFlagSet(SEQ_KEYFRAMES_IN_BLOCK)
    bool KeyFramesInBlock() { return m_bKeyFramesInBlock; }
    void SetName(const char *pName);
    void SetNumFrames(int32 iNumKeyFrames, bool bHasTranslation, bool bCompressed, uint8 *pKeyMem);
    uint32 GetNameHashKey() { return m_nameHashKey; }
    // the name is ours; Android has IsFlagSet(SEQ_HAS_BONETAG)
    bool HasBoneTag() { return m_bHasBoneTag; }
    int32 GetBoneTag() { return m_boneTag; }
    void SetBoneTag(int32 tag);
    int32 GetNumKeyFrames() const { return m_iNumKeyFrames; }
    CAnimBlendKeyFrame &GetKeyFrame(int32 i);
    CCompressedAnimBlendKeyFrame &GetCompressedKeyFrame(int32 i);
    void RemoveQuaternionFlips();
    void Uncompress(uint8 *pDataBlock);
    void RemoveUncompressedData(uint8 *pDataBlock);
    void CompressKeyframes(uint8 *pDataBlock);
    void Print();
    bool MoveMemory();
};

inline CAnimBlendKeyFrame &CAnimBlendSequence::GetKeyFrame(int32 i)
{
    if (KeyFramesHaveTranslation())
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrame));
    else
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrameNoTrans));
}

inline CCompressedAnimBlendKeyFrame &CAnimBlendSequence::GetCompressedKeyFrame(int32 i)
{
    if (KeyFramesHaveTranslation())
        return *(CCompressedAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CCompressedAnimBlendKeyFrame));
    else
        return *(CCompressedAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CCompressedAnimBlendKeyFrameNoTrans));
}

inline CompressedFloat CompressKeyframeTimeFloat(const float f)
{
    return f * 60.0f + 0.5f;
}

inline float DecompressKeyframeTimeFloat(const CompressedFloat i)
{
    return i * (1.0f / 60.0f);
}

inline CompressedFloat CompressAnimTranslationFloat(const float f)
{
    return f * 1024.0f;
}

inline float DecompressAnimTranslationFloat(const CompressedFloat i)
{
    return i / 1024.0f;
}

inline void CompressAnimTranslationVector(CompressedVector &cv, const CVector &v)
{
    cv.x = CompressAnimTranslationFloat(v.x);
    cv.y = CompressAnimTranslationFloat(v.y);
    cv.z = CompressAnimTranslationFloat(v.z);
}

inline void DecompressAnimTranslationVector(CVector &v, const CompressedVector &cv)
{
    v.x = DecompressAnimTranslationFloat(cv.x);
    v.y = DecompressAnimTranslationFloat(cv.y);
    v.z = DecompressAnimTranslationFloat(cv.z);
}

inline void CompressQuaternion(CompressedQuat &cq, const QuaternionData &q)
{
    cq.x = CompressNormalFloat(q.v[0]);
    cq.y = CompressNormalFloat(q.v[1]);
    cq.z = CompressNormalFloat(q.v[2]);
    cq.w = CompressNormalFloat(q.v[3]);
}

inline void DecompressQuaternion(QuaternionData &q, const CompressedQuat &cq)
{
    q.v[0] = DecompressNormalFloat(cq.x);
    q.v[1] = DecompressNormalFloat(cq.y);
    q.v[2] = DecompressNormalFloat(cq.z);
    q.v[3] = DecompressNormalFloat(cq.w);
}
