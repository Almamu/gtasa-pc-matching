#include "AnimBlendHierarchy.h"
#include "AnimManager.h"
#include "../Core/KeyGen.h"
#include "../RwStuff/MemoryMgr.h"

CAnimBlendHierarchy::CAnimBlendHierarchy()
{
    m_pSequences = NULL;
    m_NumSequences = 0;
    m_bIsCompressed = false;
    m_bRunCompressed = false;
    m_animBlock = -1;
    m_fTotalTime = 0.0f;
    m_pLink = NULL;
}

CAnimBlendHierarchy::~CAnimBlendHierarchy()
{
    RemoveAnimSequences();
}

void CAnimBlendHierarchy::Shutdown()
{
    RemoveAnimSequences();
    m_bIsCompressed = false;
}

CAnimBlendSequence *CAnimBlendHierarchy::FindSequence(char *pName)
{
    uint32 key = CKeyGen::GetUppercaseKey(pName);

    for (int32 i = 0; i < m_NumSequences; i++)
    {
        if (m_pSequences[i].GetNameHashKey() == key)
            return &m_pSequences[i];
    }

    return NULL;
}

void CAnimBlendHierarchy::SetName(const char *pName)
{
    m_hashKey = CKeyGen::GetUppercaseKey(pName);
}

void CAnimBlendHierarchy::CalcTotalTime()
{
    int32 i, j;

    m_fTotalTime = 0.0f;

    for (i = 0; i < m_NumSequences; i++)
    {
        CAnimBlendSequence *pSequence = &m_pSequences[i];

        float fTime = pSequence->GetKeyFrame(pSequence->GetNumKeyFrames() - 1).m_fDeltaTime;
        if (fTime > m_fTotalTime)
            m_fTotalTime = fTime;

        for (j = pSequence->GetNumKeyFrames() - 1; j >= 1; j--)
            pSequence->GetKeyFrame(j).m_fDeltaTime =
                pSequence->GetKeyFrame(j).m_fDeltaTime - pSequence->GetKeyFrame(j - 1).m_fDeltaTime;
    }
}

void CAnimBlendHierarchy::CalcTotalTimeCompressed()
{
    int32 i, j;

    m_fTotalTime = 0.0f;

    for (i = 0; i < m_NumSequences; i++)
    {
        CAnimBlendSequence *pSequence = &m_pSequences[i];

        float fTime = DecompressKeyframeTimeFloat(
            pSequence->GetCompressedKeyFrame(pSequence->GetNumKeyFrames() - 1).m_fDeltaTime);
        if (fTime > m_fTotalTime)
            m_fTotalTime = fTime;

        for (j = pSequence->GetNumKeyFrames() - 1; j >= 1; j--)
            pSequence->GetCompressedKeyFrame(j).m_fDeltaTime =
                pSequence->GetCompressedKeyFrame(j).m_fDeltaTime - pSequence->GetCompressedKeyFrame(j - 1).m_fDeltaTime;
    }
}

void CAnimBlendHierarchy::RemoveQuaternionFlips()
{
    for (int32 i = 0; i < m_NumSequences; i++)
        m_pSequences[i].RemoveQuaternionFlips();
}

uint8 *CAnimBlendHierarchy::AllocSequenceBlock(bool bCompressed)
{
    int32 size = 0;
    for (int32 i = 0; i < m_NumSequences; i++)
        size += m_pSequences[i].GetDataSize(bCompressed);

    return (uint8 *)CMemoryMgr::Malloc(size, 0);
}

uint8 *CAnimBlendHierarchy::GetSequenceBlock()
{
    if (m_pSequences[0].IsFlagSet(ABS_FLAG_DOESNT_OWN_KEYMEM))
    {
        if (m_pSequences[0].IsFlagSet(ABS_FLAG_ISCOMPRESSED))
            return (uint8 *)&m_pSequences[0].GetCompressedKeyFrame(0);
        else
            return (uint8 *)&m_pSequences[0].GetKeyFrame(0);
    }

    return NULL;
}

void CAnimBlendHierarchy::RemoveAnimSequences()
{
    uint8 *pBlock = NULL;
    if (m_pSequences)
        pBlock = GetSequenceBlock();

    CAnimManager::RemoveFromUncompressedCache(this);

    if (m_pSequences)
        delete[] m_pSequences;

    m_pSequences = NULL;
    m_NumSequences = 0;
    m_fTotalTime = 0.0f;

    if (pBlock)
        CMemoryMgr::Free(pBlock);
}

void CAnimBlendHierarchy::Uncompress()
{
    uint8 *pNewBlock = AllocSequenceBlock(false);
    uint8 *pOldBlock = GetSequenceBlock();

    for (int32 i = 0; i < m_NumSequences; i++)
    {
        m_pSequences[i].Uncompress(pNewBlock);
        pNewBlock += m_pSequences[i].GetDataSize(false);
    }

    if (pOldBlock)
        CMemoryMgr::Free(pOldBlock);

    m_bIsCompressed = false;

    if (m_fTotalTime == 0.0f)
    {
        RemoveQuaternionFlips();
        CalcTotalTime();
    }
}

void CAnimBlendHierarchy::CompressKeyframes()
{
    uint8 *pNewBlock = AllocSequenceBlock(true);
    uint8 *pOldBlock = GetSequenceBlock();

    for (int32 i = 0; i < m_NumSequences; i++)
    {
        m_pSequences[i].CompressKeyframes(pNewBlock);
        pNewBlock += m_pSequences[i].GetDataSize(true);
    }

    if (pOldBlock)
        CMemoryMgr::Free(pOldBlock);
}

void CAnimBlendHierarchy::RemoveUncompressedData()
{
    uint8 *pNewBlock = AllocSequenceBlock(true);
    uint8 *pOldBlock = GetSequenceBlock();

    for (int32 i = 0; i < m_NumSequences; i++)
    {
        m_pSequences[i].RemoveUncompressedData(pNewBlock);
        pNewBlock += m_pSequences[i].GetDataSize(true);
    }

    if (pOldBlock)
        CMemoryMgr::Free(pOldBlock);

    m_bIsCompressed = true;
}

// FAKEMATCH (#3258): libGTASA has no such member (AnimBlendSequence.h says why it's here)
inline bool CAnimBlendSequence::KeyFramesInBlock()
{
    return IsFlagSet(ABS_FLAG_DOESNT_OWN_KEYMEM);
}

bool CAnimBlendHierarchy::MoveMemory()
{
    bool bMoved = false;
    int32 i;

    if (m_pSequences == NULL)
        return false;

    // FAKEMATCH (#3258): libGTASA and Android test IsFlagSet(ABS_FLAG_DOESNT_OWN_KEYMEM) here (inlined at 338); that
    // or the bitfield read keeps the block delta out of the copy loop's body
    if (m_pSequences[0].KeyFramesInBlock())
    {
        uint8 *pBlock = m_pSequences[0].m_pKeyFrames;
        if (pBlock)
        {
            uint8 *pNewBlock = (uint8 *)CMemoryMgr::MoveMemory(pBlock);
            if (pBlock != pNewBlock)
            {
                for (i = 0; i < GetNumSequences(); i++)
                    GetAnimSequence(i)->m_pKeyFrames += pNewBlock - pBlock;
                bMoved = true;
            }
        }
    }
    else
    {
        for (i = 0; i < GetNumSequences(); i++)
        {
            if (GetAnimSequence(i)->MoveMemory())
                bMoved = true;
        }
    }

    return bMoved;
}

void CAnimBlendHierarchy::Print()
{
    CAnimManager::UncompressAnimation(this);

    for (int32 i = 0; i < m_NumSequences; i++)
        m_pSequences[i].Print();
}
