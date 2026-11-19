// Partial: declarations are added as decompiled units need them.
#pragma once

#include "AnimBlendKeyFrame.h"
#include "../Core/dma.h"

// windows.h defines this as a macro, and a file can include it before this header
#ifdef MoveMemory
#undef MoveMemory
#endif

// m_bitsFlag bits: the DWARF's names, from an anonymous enum of AnimBlendSequence.h; defines here, as an enum constant
// costs each including unit a symbol
#define ABS_FLAG_HASROTATION 1
#define ABS_FLAG_HASTRANSLATION 2
#define ABS_FLAG_ISCOMPRESSED 4
#define ABS_FLAG_DOESNT_OWN_KEYMEM 8  // the keyframes are in the animation block's memory
#define ABS_FLAG_USE_BONE_TAG 0x10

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
    // FAKEMATCH (#3258): libGTASA's DWARF and Android have a plain `uint16 m_bitsFlag`, tested with IsFlagSet. The
    // destructor (4d0c30), the bitfield's one user, shifts a byte as a bitfield's read does (`mov al, [ecx + 4]; shr al,
    // 3; test al, 1`), where IsFlagSet, with our body or Android's `!= 0`, gives `test byte ptr [ecx + 4], 8` (19 bytes)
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
    bool IsFlagSet(uint32 flag) { return (m_bitsFlag & flag) ? true : false; }
    // FAKEMATCH (#3258): libGTASA's CAnimBlendSequence has no such member; the DWARF and Android's text test
    // IsFlagSet(ABS_FLAG_DOESNT_OWN_KEYMEM) in place, as every other caller now does. CAnimBlendHierarchy::MoveMemory
    // (4cf800) alone still needs it: IsFlagSet there (with or without `i` at the top, as libGTASA declares it) is
    // 57 bytes off and the bitfield read in place 40, both in the copy loop's registers. Its body is in
    // AnimBlendHierarchy.cpp, its one user: in the class it cost every unit 2 more symbols, which with the precompiled
    // header's 2 put PedGroup.cpp's CTaskComplexSequence constructor out of 5f8180's window
    // (docs/journal/2026-11-18-1806-*)
    bool KeyFramesInBlock();
    void SetName(const char *pName);
    void SetNumFrames(int32 iNumKeyFrames, bool bHasTranslation, bool bCompressed, uint8 *pKeyMem);
    uint32 GetNameHashKey() { return m_nameHashKey; }
    bool HasBoneTag() { return IsFlagSet(ABS_FLAG_USE_BONE_TAG); }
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
    if (IsFlagSet(ABS_FLAG_HASTRANSLATION))
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrame));
    else
        return *(CAnimBlendKeyFrame *)(m_pKeyFrames + i * sizeof(CAnimBlendKeyFrameNoTrans));
}

inline CCompressedAnimBlendKeyFrame &CAnimBlendSequence::GetCompressedKeyFrame(int32 i)
{
    if (IsFlagSet(ABS_FLAG_HASTRANSLATION))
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
