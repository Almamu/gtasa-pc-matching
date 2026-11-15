#include "AnimManager.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendAssociation.h"
#include "AnimBlendClumpData.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlendSequence.h"
#include "RpAnimBlend.h"
#include "../Core/KeyGen.h"
#include "../ModelInfo/BaseModelInfo.h"
#include "../ModelInfo/ModelInfo.h"
#include "../Renderer/Streaming.h"
#include "../RwStuff/handy.h"
#include "../RwStuff/MemoryMgr.h"
#include <stdio.h>
#include <string.h>

CAnimBlendHierarchy CAnimManager::ms_aAnimations[2500];
CAnimBlock CAnimManager::ms_aAnimBlocks[180];
int32 CAnimManager::ms_numAnimations;
int32 CAnimManager::ms_numAnimBlocks;
CAnimBlendAssocGroup *CAnimManager::ms_aAnimAssocGroups;
CLinkList<CAnimBlendHierarchy *> CAnimManager::ms_animCache;
int32 CAnimManager::ms_numAnimAssocDefinitions;

void CAnimManager::Shutdown()
{
    int32 i;
    for (i = 0; i < 180; i++)
        CStreaming::RemoveAnimations(i);

    for (i = 0; i < ms_numAnimations; i++)
    {
        ms_aAnimations[i].Shutdown();
    }

    ms_animCache.Shutdown();

    delete[] ms_aAnimAssocGroups;
}

void CAnimManager::UncompressAnimation(CAnimBlendHierarchy *pAnim)
{
    CLink<CAnimBlendHierarchy *> *pLink;

    if (pAnim->IsRunningCompressed())
    {
        if (pAnim->GetTotalTime() == 0.0f)
            pAnim->CalcTotalTimeCompressed();
        return;
    }

    if (pAnim->IsUncompressed())
    {
        pLink = pAnim->GetLinkPtr();
        if (pLink)
        {
            pLink->Remove();
            ms_animCache.GetFirst()->Insert(pLink);
        }
    }
    else
    {
        pLink = ms_animCache.Insert(pAnim);
        if (pLink == NULL)
        {
            CLink<CAnimBlendHierarchy *> *pOldLink = ms_animCache.GetLast()->GetPrevious();
            pOldLink->item->RemoveUncompressedData();
            ms_animCache.Remove(pOldLink);
            pOldLink->item->SetLinkPtr(NULL);
            pLink = ms_animCache.Insert(pAnim);
        }
        pAnim->SetLinkPtr(pLink);
        pAnim->Uncompress();
    }
}

void CAnimManager::RemoveFromUncompressedCache(CAnimBlendHierarchy *pAnim)
{
    if (pAnim->GetLinkPtr())
    {
        ms_animCache.Remove(pAnim->GetLinkPtr());
        pAnim->SetLinkPtr(NULL);
    }
}

CAnimBlock *CAnimManager::GetAnimationBlock(const char *pName)
{
    for (int32 i = 0; i < ms_numAnimBlocks; i++)
    {
        if (stricmp(ms_aAnimBlocks[i].m_name, pName) == 0)
            return &ms_aAnimBlocks[i];
    }
    return NULL;
}

int32 CAnimManager::GetAnimationBlockIndex(const char *pName)
{
    CAnimBlock *pAnimBlock = GetAnimationBlock(pName);
    if (pAnimBlock == NULL)
        return -1;

    return pAnimBlock - ms_aAnimBlocks;
}

AssocGroupId CAnimManager::GetFirstAssocGroup(const char *pName)
{
    int32 i;
    for (i = 0; i < 118; i++)
    {
        if (stricmp(ms_aAnimAssocDefinitions[i].pBlockName, pName) == 0)
            return (AssocGroupId)i;
    }
    return (AssocGroupId)118;
}

CAnimBlendHierarchy *CAnimManager::GetAnimation(const char *pName, const CAnimBlock *pAnimBlock)
{
    return GetAnimation(CKeyGen::GetUppercaseKey(pName), pAnimBlock);
}

CAnimBlendHierarchy *CAnimManager::GetAnimation(uint32 hashKey, const CAnimBlock *pAnimBlock)
{
    CAnimBlendHierarchy *pAnim = &ms_aAnimations[pAnimBlock->m_animIndex];
    for (int32 i = 0; i < pAnimBlock->m_numAnims; i++)
    {
        if (pAnim->GetHashKey() == hashKey)
            return pAnim;
        pAnim++;
    }
    return NULL;
}

const char *CAnimManager::GetAnimGroupName(AssocGroupId groupId)
{
    return ms_aAnimAssocDefinitions[groupId].pName;
}

const char *CAnimManager::GetAnimBlockName(AssocGroupId groupId)
{
    return ms_aAnimAssocDefinitions[groupId].pBlockName;
}

CAnimBlendAssociation *CAnimManager::CreateAnimAssociation(AssocGroupId groupId, AnimationId animId)
{
    return ms_aAnimAssocGroups[groupId].CopyAnimation(animId);
}

CAnimBlendStaticAssociation *CAnimManager::GetAnimAssociation(AssocGroupId groupId, AnimationId animId)
{
    return ms_aAnimAssocGroups[groupId].GetAnimation(animId);
}

CAnimBlendStaticAssociation *CAnimManager::GetAnimAssociation(AssocGroupId groupId, const char *pName)
{
    return ms_aAnimAssocGroups[groupId].GetAnimation(pName);
}

CAnimBlendAssociation *CAnimManager::AddAnimation(RpClump *pClump, AssocGroupId groupId, AnimationId animId)
{
    CAnimBlendAssociation *pAssociation = CreateAnimAssociation(groupId, animId);
    CAnimBlendAssociation *pSyncAnim;

    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA(pClump);

    if (pAssociation->IsFlagSet(ASSOC_MOVEMENT))
    {
        ListLink *pList = pAnimBlendClump->GetList();
        while ((pList = pList->pNext) != NULL)
        {
            pSyncAnim = ANIMBLENDASSOC_FROM_LINK(pList);
            if (pSyncAnim->IsFlagSet(ASSOC_MOVEMENT))
                break;
        }

        if (pList)
        {
            pAssociation->SyncAnimation(pSyncAnim);
            pAssociation->SetFlag(ASSOC_RUNNING);
        }
        else
        {
            pAssociation->Start(0.0f);
        }
    }
    else
    {
        pAssociation->Start(0.0f);
    }

    AddListLink(pAnimBlendClump->GetList(), pAssociation->GetList());
    return pAssociation;
}

CAnimBlendAssociation *CAnimManager::AddAnimation(RpClump *pClump, CAnimBlendHierarchy *pHier, int32 flags)
{
    CAnimBlendAssociation *pAssociation = new CAnimBlendAssociation(pClump, pHier);
    CAnimBlendAssociation *pSyncAnim;

    pAssociation->SetFlags(flags);
    pAssociation->ReferenceAnimBlock();
    UncompressAnimation(pHier);

    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA(pClump);

    if (pAssociation->IsFlagSet(ASSOC_MOVEMENT))
    {
        ListLink *pList = pAnimBlendClump->GetList();
        while ((pList = pList->pNext) != NULL)
        {
            pSyncAnim = ANIMBLENDASSOC_FROM_LINK(pList);
            if (pSyncAnim->IsFlagSet(ASSOC_MOVEMENT))
                break;
        }

        if (pList)
        {
            pAssociation->SyncAnimation(pSyncAnim);
            pAssociation->SetFlag(ASSOC_RUNNING);
        }
        else
        {
            pAssociation->Start(0.0f);
        }
    }
    else
    {
        pAssociation->Start(0.0f);
    }

    AddListLink(pAnimBlendClump->GetList(), pAssociation->GetList());
    return pAssociation;
}

CAnimBlendAssociation *CAnimManager::AddAnimationAndSync(RpClump *pClump, CAnimBlendAssociation *pSyncAnim,
                                                         AssocGroupId groupId, AnimationId animId)
{
    CAnimBlendAssociation *pAssociation = CreateAnimAssociation(groupId, animId);
    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA(pClump);

    if (pAssociation->IsFlagSet(ASSOC_MOVEMENT) && pSyncAnim)
    {
        pAssociation->SyncAnimation(pSyncAnim);
        pAssociation->SetFlag(ASSOC_RUNNING);
    }
    else
    {
        pAssociation->Start(0.0f);
    }

    AddListLink(pAnimBlendClump->GetList(), pAssociation->GetList());
    return pAssociation;
}

CAnimBlendAssociation *CAnimManager::BlendAnimation(RpClump *pClump, CAnimBlendHierarchy *pHier, int32 flags,
                                                    float delta)
{
    int32 numAnims = 0;
    CAnimBlendAssociation *pAnim;
    CAnimBlendAssociation *pNewAnim = NULL;
    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA(pClump);
    bool isPartial = (flags & ASSOC_PARTIAL) != 0;

    ListLink *pList = pAnimBlendClump->GetList();
    while ((pList = pList->pNext) != NULL)
    {
        pAnim = ANIMBLENDASSOC_FROM_LINK(pList);

        if (pAnim->GetAnimHierarchy() && pAnim->GetAnimHierarchy() == pHier)
        {
            pNewAnim = pAnim;
        }
        else if (pAnim->IsFlagSet(ASSOC_PARTIAL) == isPartial)
        {
            if (pAnim->GetBlendAmount() > 0.0f)
            {
                if (-delta * pAnim->GetBlendAmount() < pAnim->GetBlendDelta() || !isPartial ||
                    (pAnim->GetAnimHierarchy()->GetAnimBlock() == pHier->GetAnimBlock() &&
                     pAnim->GetAnimHierarchy()->GetAnimBlock()))
                {
                    pAnim->SetBlendDelta(CMaths::Min(-0.05f, -delta * pAnim->GetBlendAmount()));
                }
            }
            else
            {
                pAnim->SetBlendDelta(-1.0f);
            }
            pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
            numAnims = 1;
        }
    }

    if (pNewAnim == NULL)
    {
        pNewAnim = new CAnimBlendAssociation(pClump, pHier);
        pNewAnim->SetFlags(flags);
        pNewAnim->ReferenceAnimBlock();
        UncompressAnimation(pHier);
        AddListLink(pAnimBlendClump->GetList(), pNewAnim->GetList());
        pNewAnim->Start(0.0f);

        if (numAnims == 0 && !isPartial)
        {
            pNewAnim->SetBlendAmount(1.0f);
            return pNewAnim;
        }
        pNewAnim->SetBlendAmount(0.0f);
        pNewAnim->SetBlendDelta(delta);
    }
    else
    {
        pNewAnim->SetBlendDelta((1.0f - pNewAnim->GetBlendAmount()) * delta);
        if (pNewAnim->GetCurrentTime() == pNewAnim->GetTotalTime())
            pNewAnim->Start(0.0f);
    }

    UncompressAnimation(pNewAnim->GetAnimHierarchy());
    return pNewAnim;
}

CAnimBlendAssociation *CAnimManager::BlendAnimation(RpClump *pClump, AssocGroupId groupId, AnimationId animId,
                                                    float delta)
{
    int32 numAnims = 0;
    CAnimBlendAssociation *pAnim;
    CAnimBlendAssociation *pNewAnim = NULL;
    CAnimBlendAssociation *pSyncAnim = NULL;
    CAnimBlendClumpData *pAnimBlendClump = *RPANIMBLENDCLUMPDATA(pClump);
    bool isSync = GetAnimAssociation(groupId, animId)->IsFlagSet(ABA_FLAG_ISSYNCRONISED);
    bool isPartial = GetAnimAssociation(groupId, animId)->IsFlagSet(ABA_FLAG_ISPARTIAL);
    bool isFacial = GetAnimAssociation(groupId, animId)->IsFlagSet(ABA_FLAG_FACIAL);

    ListLink *pList = pAnimBlendClump->GetList();
    while ((pList = pList->pNext) != NULL)
    {
        pAnim = ANIMBLENDASSOC_FROM_LINK(pList);

        if (isSync && pAnim->IsFlagSet(ASSOC_MOVEMENT))
            pSyncAnim = pAnim;

        if (pAnim->GetAnimId() == animId && pAnim->GetAnimGrp() == groupId)
        {
            pNewAnim = pAnim;
        }
        else if (pAnim->IsFlagSet(ASSOC_PARTIAL) == isPartial)
        {
            bool8 blendOut = TRUE;
            if (isFacial)
            {
                if (!pAnim->IsFlagSet(ABA_FLAG_FACIAL))
                    blendOut = FALSE;
            }
            else
            {
                if (pAnim->IsFlagSet(ABA_FLAG_FACIAL))
                    blendOut = FALSE;
            }
            if (blendOut)
            {
                if (pAnim->GetBlendAmount() > 0.0f)
                {
                    if (-delta * pAnim->GetBlendAmount() < pAnim->GetBlendDelta() || !isPartial)
                        pAnim->SetBlendDelta(CMaths::Min(-0.05f, -delta * pAnim->GetBlendAmount()));
                }
                else
                {
                    pAnim->SetBlendDelta(-1.0f);
                }
                pAnim->SetFlag(ASSOC_DELETEFADEDOUT);
                numAnims = 1;
            }
        }
    }

    if (pNewAnim == NULL)
    {
        pNewAnim = AddAnimationAndSync(pClump, pSyncAnim, groupId, animId);

        if (numAnims == 0 && !isPartial)
        {
            pNewAnim->SetBlendAmount(1.0f);
            return pNewAnim;
        }
        pNewAnim->SetBlendAmount(0.0f);
        pNewAnim->SetBlendDelta(delta);
    }
    else
    {
        pNewAnim->SetBlendDelta((1.0f - pNewAnim->GetBlendAmount()) * delta);
        if (pNewAnim->GetCurrentTime() == pNewAnim->GetTotalTime())
            pNewAnim->Start(0.0f);
    }

    UncompressAnimation(pNewAnim->GetAnimHierarchy());
    return pNewAnim;
}

void CAnimManager::LoadAnimFiles()
{
    LoadAnimFile("ANIM\\PED.IFP");

    ms_aAnimAssocGroups = new CAnimBlendAssocGroup[ms_numAnimAssocDefinitions];

    CreateAnimAssocGroups();
}

CAnimManager::AnimAssocDefinition *CAnimManager::AddAnimAssocDefinition(const char *pName, const char *pFile,
                                                                        uint32 modelId, uint32 numAnims,
                                                                        CAnimManager::AnimDescriptor *pAnimDescs)
{
    while (ms_aAnimAssocDefinitions[ms_numAnimAssocDefinitions].pName[0] != '\0')
        ms_numAnimAssocDefinitions++;

    AnimAssocDefinition *pDef = &ms_aAnimAssocDefinitions[ms_numAnimAssocDefinitions];

    strcpy(pDef->pName, pName);
    strcpy(pDef->pBlockName, pFile);
    pDef->associatedClumpId = modelId;
    pDef->numReqAnims = numAnims;
    pDef->aAnimDesc = pAnimDescs;

    pDef->aReqAnims = new const char *[numAnims];
    char *pAnimNames = new char[numAnims * 24];
    for (int32 i = 0; i < numAnims; i++)
    {
        pDef->aReqAnims[i] = &pAnimNames[i * 24];
        ((char *)pDef->aReqAnims[i])[0] = '\0';
    }

    ms_numAnimAssocDefinitions++;
    if (ms_numAnimAssocDefinitions < 145)
        ms_aAnimAssocDefinitions[ms_numAnimAssocDefinitions].pName[0] = '\0';

    return pDef;
}

void CAnimManager::AddAnimToAssocDefinition(CAnimManager::AnimAssocDefinition *pDef, const char *pName)
{
    int32 i = 0;
    while (pDef->aReqAnims[i][0] != '\0')
        i++;

    strcpy((char *)pDef->aReqAnims[i], pName);
}

void CAnimManager::CreateAnimAssocGroups()
{
    for (int32 i = 0; i < ms_numAnimAssocDefinitions; i++)
    {
        CAnimBlock *pAnimBlock = GetAnimationBlock(ms_aAnimAssocDefinitions[i].pBlockName);
        if (pAnimBlock == NULL || !pAnimBlock->m_loaded)
            continue;

        if (ms_aAnimAssocGroups[i].IsCreated())
            continue;

        RpClump *pClump = NULL;
        int32 modelId = ms_aAnimAssocDefinitions[i].associatedClumpId;
        if (modelId != -1)
        {
            pClump = (RpClump *)CModelInfo::GetModelInfo(modelId)->CreateInstance();
            RpAnimBlendClumpInit(pClump);
        }

        ms_aAnimAssocGroups[i].SetGroupId(i);
        ms_aAnimAssocGroups[i].SetIdOffset(ms_aAnimAssocDefinitions[i].aAnimDesc[0].id);
        ms_aAnimAssocGroups[i].CreateAssociations(ms_aAnimAssocDefinitions[i].pBlockName, pClump,
                                                  ms_aAnimAssocDefinitions[i].aReqAnims,
                                                  ms_aAnimAssocDefinitions[i].numReqAnims);

        for (uint32 j = 0; j < ms_aAnimAssocGroups[i].GetNumAnimations(); j++)
        {
            CAnimManager::AnimDescriptor &animDesc = ms_aAnimAssocDefinitions[i].aAnimDesc[j];
            CAnimBlendStaticAssociation *pAssoc = ms_aAnimAssocGroups[i].GetAnimation(animDesc.id);
            pAssoc->SetFlag(animDesc.defaultFlags);
        }

        if (pClump)
        {
            if (IsClumpSkinned(pClump))
                RpClumpForAllAtomics(pClump, AtomicRemoveAnimFromSkinCB, NULL);
            RpClumpDestroy(pClump);
        }
    }
}

int32 CAnimManager::RegisterAnimBlock(const char *pName)
{
    CAnimBlock *pAnimBlock = GetAnimationBlock(pName);
    if (pAnimBlock == NULL)
    {
        pAnimBlock = &ms_aAnimBlocks[ms_numAnimBlocks++];
        pAnimBlock->SetName(pName);
        pAnimBlock->m_numAnims = 0;
        pAnimBlock->m_firstAssocGroup = GetFirstAssocGroup(pAnimBlock->m_name);
    }
    return pAnimBlock - ms_aAnimBlocks;
}

typedef struct
{
    char tag[4];
    int32 size;
} IFFBlockHeader;

#define ROUNDSIZE(size) \
    if ((size) & 3) \
    (size) += 4 - ((size) & 3)


// Draft, but outside #ifdef NONMATCHING: cl only emits the inline copies of CQuaternion::Invert (4d37d0) and
// CAnimBlendHierarchy::SetNumSequences, SetCompressed and SetRunCompressed (4d3800-4d3840) for this function, so the
// matching build compiles it. Its asm is still what's linked (2026-11-11-1551).
// (dupetail, 2026-11-15) The turn is not one a written-out copy can supply: every instruction up to the ANP3 reads is
// the original's, register for register (`lea edx` for iAllocSize's read, `lea eax` for iFlags'), and the original
// carries on round (cl for iFlags, edx for iAllocSize) where ours goes back to al/ecx, i.e. `iFlags & 1` takes al
// out of turn here. Writing `pAnimBlock->m_loaded = true;` out in each pAnimBlock arm (with an else) changes
// nothing there; Android's `if (pAnimBlock) { if (...) } else { ... }` order is worse.
// (w8g, 2026-11-14) Y6e (an aggregate local moves the scratch rotation) has no aggregate to use here: the DWARF has
// iAllocSize and iFlags as int32s (1092, 1093), and as an `int32 info[2]` probe they take 8 more bytes of frame (315
// masked). No change either from animIndex read before m_loaded's store (45 masked) or from `ms_numAnimBlocks++` and
// `animIndex++` as statements of their own (44). The turn is still taken somewhere ahead of the ANP3 reads.
// (solo22, 2026-11-14) 615 bytes differ, 48 instructions by shape, all in the ANP2/ANP3 path: the old format matches
// but for its relocations. libGTASA's DWARF has two pAnimBlocks, one declared in the ANP2/ANP3 block (line 1040) and
// one at the function's own scope (line 1263, in no lexical block, so not in an else), as Android has them, with the
// ANP2/ANP3 path ending in its own copy of the tail and a `return`; the list loop's `while` at depth 3 (below) is
// that scope too. That took the old format's induction and pAnimBlock reload below to the original's (1003 bytes and
// 71 before). Still to do: the scratch turn after the ANP3 reads (cl/edx where ours has al/ecx), and new's result in
// esi with pAnim reloaded. No change from SetCompressed's argument as `!= 0` or a ternary, or `size +=` on the reads;
// Malloc ahead of SetCompressed 620.
// (ch10, 2026-11-13) 0xdd4 bytes against the original's 0xde0 with 1003 bytes differing, where it was Android's code,
// 0xe74 bytes with 2444 differing. What the asm gave:
// - cl lays the old format out first by itself, and the two `new`s' EH states say the ANP2/ANP3 path is first in the
//   source (state 0);
// - `if (!pAnimBlock) { new block } else if (m_numAnims == 0)` in both paths;
// - no clamps in the old format's KRT0 keys (Android's six `if (Abs() > ...)` aren't in this binary);
// - the ANP2/ANP3 path as Android has it (pPreAlloc's NULL as its initialiser, the keys read through
//   &GetKeyFrame(0), whose dead flag test is in the asm), but with SetNumSequences ahead of SetAnimBlock and
//   SetRunCompressed, the order of the three stores.
// What's left is register allocation, with every instruction the original's otherwise:
// - old format: the original keeps the hierarchy pointer's induction (&ms_aAnimations[animIndex++]) in memory and
//   reloads pAnimBlock from its slot for the hoisted `pAnimBlock - ms_aAnimBlocks`; ours has both in esi (the log
//   gives the induction a weight of 2, so it's one unreferenced block from staying in memory), and the list loop
//   copies pLoadUncompressed through ecx;
// - ANP2/ANP3: the original has `new`'s result in esi and reloads pAnim into ecx for SetAnimSequences, and again into
//   eax for IsUncompressed; ours keeps pAnim in esi for both, which leaves eax, ecx and edx one turn behind through
//   the whole node loop (the first node's two SetCompressed arms have each other's register);
// - animIndex and iNumAnims have each other's slots, as do the block index and iAllocSize/iFlags (the sort's keys
//   follow the references above).
// Tried and no nearer: the hash compare's operands the other way round; a for loop, a walking pointer and a named key
// for the list loop; animIndex and iNumAnims declared elsewhere; SetCompressed's argument as `!= 0`, a ternary, a
// cast; the first node's flag as one expression (which gives the node loop's turn and a store through al the original
// doesn't have).
// (free3, 2026-11-13) Now 128 sequence-diff instructions (1003 each side). In the ANP3 block the original reads
// iFlags into cl and iAllocSize into edx (the scratch turn one ahead of ours, al/ecx) right after the second
// RwStreamRead, so something there takes a turn in the original (S2 shape). Not it, all exactly 128 or worse: Malloc
// ahead of SetCompressed (131), `size +=` on the two reads, a bool local for the flag, a copy of iAllocSize.
void CAnimManager::LoadAnimFile(RwStream *pStream, bool bLoadCompressed, const char (*pLoadUncompressed)[32])
{
    IFFBlockHeader anpkblock;
    IFFBlockHeader dganblock;
    IFFBlockHeader block;
    char blockData[256];
    // size and animSize only add up RwStreamRead's results and are never read (DW_AT_const_value 0 in the DWARF;
    // the columns of the reads, 10/11/15/16/17/19, are their 'size += ' and 'animSize += ' prefixes at each depth)
    int32 size, animSize;
    int32 animIndex;
    bool bLoadThisAnimCompressed;

    RwStreamRead(pStream, &anpkblock, sizeof(IFFBlockHeader));

    if (!strncmp(anpkblock.tag, "ANP2", 4) || !strncmp(anpkblock.tag, "ANP3", 4))
    {
        bool bBlockAllocInfo = false;

        // both function-local enums are in the DWARF (AnimKeyType at line 1026, the CANIMBLEN flags at 1096)
        enum AnimKeyType
        {
            TYPE_UNKNOWN,
            TYPE_ROT,
            TYPE_ROT_TRANS,
            TYPE_ROT_COMPRESSED,
            TYPE_ROT_TRANS_COMPRESSED
        };

        if (!strncmp(anpkblock.tag, "ANP3", 4))
            bBlockAllocInfo = true;

        char cNameBuffer[24];
        int32 iNumAnims;
        int32 i, j;
        CAnimBlock *pAnimBlock;

        RwStreamRead(pStream, cNameBuffer, 24);
        RwStreamRead(pStream, &iNumAnims, sizeof(int32));

        pAnimBlock = GetAnimationBlock(cNameBuffer);
        if (!pAnimBlock)
        {
            pAnimBlock = &ms_aAnimBlocks[ms_numAnimBlocks++];
            pAnimBlock->SetName(cNameBuffer);
            pAnimBlock->m_numAnims = iNumAnims;
            pAnimBlock->m_animIndex = ms_numAnimations;
            pAnimBlock->m_firstAssocGroup = GetFirstAssocGroup(pAnimBlock->m_name);
        }
        else if (pAnimBlock->m_numAnims == 0)
        {
            pAnimBlock->m_numAnims = iNumAnims;
            pAnimBlock->m_animIndex = ms_numAnimations;
        }

        pAnimBlock->m_loaded = true;

        animIndex = pAnimBlock->m_animIndex;

        for (i = 0; i < iNumAnims; i++)
        {
            int32 iNumNodes;
            int32 iAllocSize;
            int32 iFlags;
            uint8 *pPreAlloc = NULL;

            enum
            {
                CANIMBLEN_FLAG_NONE,
                CANIMBLEN_FLAG_COMPRESSED
            };

            CAnimBlendHierarchy *pAnim = &ms_aAnimations[animIndex++];

            RwStreamRead(pStream, cNameBuffer, 24);
            RwStreamRead(pStream, &iNumNodes, sizeof(int32));

            if (bBlockAllocInfo)
            {
                RwStreamRead(pStream, &iAllocSize, sizeof(int32));
                RwStreamRead(pStream, &iFlags, sizeof(int32));

                pAnim->SetCompressed(iFlags & CANIMBLEN_FLAG_COMPRESSED);

                pPreAlloc = (uint8 *)CMemoryMgr::Malloc(iAllocSize, 0);
            }

            pAnim->SetName(cNameBuffer);
            pAnim->SetNumSequences(iNumNodes);
            pAnim->SetAnimBlock(pAnimBlock - ms_aAnimBlocks);
            pAnim->SetRunCompressed(false);
            pAnim->SetAnimSequences(new CAnimBlendSequence[iNumNodes]);

            bool bFirstNode = true;

            for (j = 0; j < iNumNodes; j++)
            {
                int32 iNumKeys, iType, iBoneTag;

                RwStreamRead(pStream, cNameBuffer, 24);
                RwStreamRead(pStream, &iType, sizeof(int32));
                RwStreamRead(pStream, &iNumKeys, sizeof(int32));
                RwStreamRead(pStream, &iBoneTag, sizeof(int32));

                CAnimBlendSequence *pAnimSeq = pAnim->GetAnimSequence(j);

                pAnimSeq->SetName(cNameBuffer);
                pAnimSeq->SetBoneTag(iBoneTag);

                if (bFirstNode)
                {
                    bFirstNode = false;
                    // an if/else (lines 1152-1155): the DWARF keeps one inlined SetCompressed (line 1153) whose
                    // parameter is DW_OP_constu 0 (a 1-bit piece), as this gives; the columns (iType at 1152:11, the
                    // merged compare at the '||', 1152:30) fit the parenthesised compares
                    if ((iType == TYPE_ROT) || (iType == TYPE_ROT_TRANS))
                        pAnim->SetCompressed(false);
                    else
                        pAnim->SetCompressed(true);
                }

                switch (iType)
                {
                case TYPE_ROT:
                    pAnimSeq->SetNumFrames(iNumKeys, false, false, pPreAlloc);
                    RwStreamRead(pStream, &pAnimSeq->GetKeyFrame(0), iNumKeys * sizeof(CAnimBlendKeyFrameNoTrans));
                    if (bBlockAllocInfo)
                        pPreAlloc += iNumKeys * sizeof(CAnimBlendKeyFrameNoTrans);
                    break;
                case TYPE_ROT_TRANS:
                    pAnimSeq->SetNumFrames(iNumKeys, true, false, pPreAlloc);
                    RwStreamRead(pStream, &pAnimSeq->GetKeyFrame(0), iNumKeys * sizeof(CAnimBlendKeyFrame));
                    if (bBlockAllocInfo)
                        pPreAlloc += iNumKeys * sizeof(CAnimBlendKeyFrame);
                    break;
                case TYPE_ROT_COMPRESSED:
                    pAnimSeq->SetNumFrames(iNumKeys, false, true, pPreAlloc);
                    RwStreamRead(pStream, &pAnimSeq->GetCompressedKeyFrame(0),
                                 iNumKeys * sizeof(CCompressedAnimBlendKeyFrameNoTrans));
                    if (bBlockAllocInfo)
                        pPreAlloc += iNumKeys * sizeof(CCompressedAnimBlendKeyFrameNoTrans);
                    break;
                case TYPE_ROT_TRANS_COMPRESSED:
                    pAnimSeq->SetNumFrames(iNumKeys, true, true, pPreAlloc);
                    RwStreamRead(pStream, &pAnimSeq->GetCompressedKeyFrame(0),
                                 iNumKeys * sizeof(CCompressedAnimBlendKeyFrame));
                    if (bBlockAllocInfo)
                        pPreAlloc += iNumKeys * sizeof(CCompressedAnimBlendKeyFrame);
                    break;
                }

                if (bBlockAllocInfo)
                    pAnimSeq->SetFlag(SEQ_KEYFRAMES_IN_BLOCK);
            }

            if (pAnim->IsUncompressed())
            {
                pAnim->RemoveQuaternionFlips();
                pAnim->CalcTotalTime();
            }
        }

        if (animIndex > ms_numAnimations)
            ms_numAnimations = animIndex;
        return;
    }

    ROUNDSIZE(anpkblock.size);

    size = 0;
    size += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

    ROUNDSIZE(block.size);

    size += RwStreamRead(pStream, blockData, block.size);

    CAnimBlock *pAnimBlock = GetAnimationBlock(blockData + 4);
    if (!pAnimBlock)
    {
        pAnimBlock = &ms_aAnimBlocks[ms_numAnimBlocks++];
        pAnimBlock->SetName(blockData + 4);
        pAnimBlock->m_numAnims = *(int32 *)blockData;
        pAnimBlock->m_animIndex = ms_numAnimations;
        pAnimBlock->m_firstAssocGroup = GetFirstAssocGroup(pAnimBlock->m_name);
    }
    else if (pAnimBlock->m_numAnims == 0)
    {
        pAnimBlock->m_numAnims = *(int32 *)blockData;
        pAnimBlock->m_animIndex = ms_numAnimations;
    }

    pAnimBlock->m_loaded = true;

    animIndex = pAnimBlock->m_animIndex;

    for (int32 anim = 0; anim < pAnimBlock->m_numAnims; anim++)
    {
        size += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

        ROUNDSIZE(block.size);

        size += RwStreamRead(pStream, blockData, block.size);

        CAnimBlendHierarchy *pAnim = &ms_aAnimations[animIndex++];

        pAnim->SetName(blockData);
        pAnim->SetAnimBlock(pAnimBlock - ms_aAnimBlocks);

        bLoadThisAnimCompressed = bLoadCompressed;
        if (pLoadUncompressed)
        {
            // 'int32 i = 0;' on its own line (1313, i is const 0 in the DWARF) and a while loop (its condition at
            // column 10, 'while(' at depth 3): a for loop keeps the list pointer in registers instead of reloading
            // both spilled arguments in the loop's preheader
            int32 i = 0;
            while (pLoadUncompressed[i][0] != '\0')
            {
                if (CKeyGen::GetUppercaseKey(pLoadUncompressed[i]) == pAnim->GetHashKey())
                    bLoadThisAnimCompressed = false;
                i++;
            }
        }

        pAnim->SetCompressed(bLoadThisAnimCompressed);
        pAnim->SetRunCompressed(false);

        animSize = 0;
        size += RwStreamRead(pStream, &dganblock, sizeof(IFFBlockHeader));

        ROUNDSIZE(dganblock.size);

        animSize += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

        ROUNDSIZE(block.size);

        animSize += RwStreamRead(pStream, blockData, block.size);

        int32 iNumNodes = *(int32 *)blockData;

        pAnim->SetNumSequences(iNumNodes);
        pAnim->SetAnimSequences(new CAnimBlendSequence[iNumNodes]);

        for (int32 node = 0; node < iNumNodes; node++)
        {

            animSize += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

            ROUNDSIZE(block.size);

            animSize += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

            ROUNDSIZE(block.size);

            animSize += RwStreamRead(pStream, blockData, block.size);

            CIFFAnimData *pIFFAnimData = (CIFFAnimData *)blockData;
            CAnimBlendSequence *pAnimSeq = pAnim->GetAnimSequence(node);

            pAnimSeq->SetName(pIFFAnimData->NodeName);

            if (block.size == sizeof(CIFFAnimData))
                pAnimSeq->SetBoneTag(pIFFAnimData->BoneTag);

            if (pIFFAnimData->NFrames)
            {
                bool hasScaleAndTranslation = false, hasTranslation = false;

                animSize += RwStreamRead(pStream, &block, sizeof(IFFBlockHeader));

                if (!strncmp(block.tag, "KRTS", 4))
                {
                    hasScaleAndTranslation = true;
                    pAnimSeq->SetNumFrames(pIFFAnimData->NFrames, true, bLoadThisAnimCompressed, NULL);
                }
                else if (!strncmp(block.tag, "KRT0", 4))
                {
                    hasTranslation = true;
                    pAnimSeq->SetNumFrames(pIFFAnimData->NFrames, true, bLoadThisAnimCompressed, NULL);
                }
                else if (!strncmp(block.tag, "KR00", 4))
                {
                    pAnimSeq->SetNumFrames(pIFFAnimData->NFrames, false, bLoadThisAnimCompressed, NULL);
                }

                for (int32 keyframe = 0; keyframe < pAnimSeq->GetNumKeyFrames(); keyframe++)
                {
                    if (hasScaleAndTranslation)
                    {
                        CIFFRTSKey key;
                        CQuaternion q;

                        animSize += RwStreamRead(pStream, &key, sizeof(CIFFRTSKey));

                        q = CQuaternion(key.quatRotation);
                        q.Invert();

                        if (bLoadThisAnimCompressed)
                        {
                            CCompressedAnimBlendKeyFrame &compKey = pAnimSeq->GetCompressedKeyFrame(keyframe);

                            CompressQuaternion(compKey.m_quatRotation, (QuaternionData &)q);
                            CompressAnimTranslationVector(compKey.m_vecTranslation, key.vecTranslation);
                            compKey.m_fDeltaTime = CompressKeyframeTimeFloat(key.time);
                        }
                        else
                        {
                            CAnimBlendKeyFrame &key2 = pAnimSeq->GetKeyFrame(keyframe);

                            key2.m_quatRotation = (QuaternionData &)q;
                            key2.m_vecTranslation = key.vecTranslation;
                            key2.m_fDeltaTime = key.time;
                        }
                    }
                    else if (hasTranslation)
                    {
                        CIFFRTKey key;
                        CQuaternion q;

                        animSize += RwStreamRead(pStream, &key, sizeof(CIFFRTKey));

                        q = CQuaternion(key.quatRotation);
                        q.Invert();

                        if (bLoadThisAnimCompressed)
                        {
                            CCompressedAnimBlendKeyFrame &compKey = pAnimSeq->GetCompressedKeyFrame(keyframe);

                            CompressQuaternion(compKey.m_quatRotation, (QuaternionData &)q);

                            CompressAnimTranslationVector(compKey.m_vecTranslation, key.vecTranslation);
                            compKey.m_fDeltaTime = CompressKeyframeTimeFloat(key.time);
                        }
                        else
                        {
                            CAnimBlendKeyFrame &key2 = pAnimSeq->GetKeyFrame(keyframe);

                            key2.m_quatRotation = (QuaternionData &)q;
                            key2.m_vecTranslation = key.vecTranslation;
                            key2.m_fDeltaTime = key.time;
                        }
                    }
                    else
                    {
                        CIFFRKey key;
                        CQuaternion q;

                        animSize += RwStreamRead(pStream, &key, sizeof(CIFFRKey));

                        q = CQuaternion(key.quatRotation);
                        q.Invert();

                        if (bLoadThisAnimCompressed)
                        {
                            CCompressedAnimBlendKeyFrame &compKey = pAnimSeq->GetCompressedKeyFrame(keyframe);

                            CompressQuaternion(compKey.m_quatRotation, (QuaternionData &)q);
                            compKey.m_fDeltaTime = CompressKeyframeTimeFloat(key.time);
                        }
                        else
                        {
                            CAnimBlendKeyFrame &key2 = pAnimSeq->GetKeyFrame(keyframe);

                            key2.m_quatRotation = (QuaternionData &)q;
                            key2.m_fDeltaTime = key.time;
                        }
                    }
                }
            }
        }

        if (!bLoadThisAnimCompressed)
        {
            pAnim->RemoveQuaternionFlips();
            pAnim->CalcTotalTime();
        }
    }

    if (animIndex > ms_numAnimations)
        ms_numAnimations = animIndex;
}

void CAnimManager::LoadAnimFile(const char *pShortName)
{
    char pFilename[260];
    RwStream *pStream;

    sprintf(pFilename, "%s", pShortName);

    pStream = RwStreamOpen(rwSTREAMFILENAME, rwSTREAMREAD, pFilename);

    LoadAnimFile(pStream, true, NULL);

    RwStreamClose(pStream, NULL);
}

void CAnimManager::RemoveLastAnimFile()
{
    ms_numAnimBlocks--;
    ms_numAnimations = ms_aAnimBlocks[ms_numAnimBlocks].m_animIndex;
    for (int32 i = 0; i < ms_aAnimBlocks[ms_numAnimBlocks].m_numAnims; i++)
    {
        CAnimBlendHierarchy *pAnim = &ms_aAnimations[ms_aAnimBlocks[ms_numAnimBlocks].m_animIndex + i];
        pAnim->Shutdown();
    }
    ms_aAnimBlocks[ms_numAnimBlocks].m_loaded = false;
}

void CAnimManager::RemoveAnimBlock(int32 index)
{
    CAnimBlock *pAnimBlock = &ms_aAnimBlocks[index];
    int32 i;

    for (i = 0; i < ms_numAnimAssocDefinitions; i++)
    {
        if (ms_aAnimAssocGroups[i].GetAnimBlock() == pAnimBlock)
            ms_aAnimAssocGroups[i].DestroyAssociations();
    }

    for (i = 0; i < pAnimBlock->m_numAnims; i++)
    {
        CAnimBlendHierarchy *pAnim = &ms_aAnimations[pAnimBlock->m_animIndex + i];
        pAnim->Shutdown();
    }

    pAnimBlock->m_loaded = false;
    pAnimBlock->m_numRefs = 0;
}

void CAnimManager::AddAnimBlockRef(int32 index)
{
    CAnimBlock *pAnimBlock = &ms_aAnimBlocks[index];
    pAnimBlock->m_numRefs++;
}

void CAnimManager::RemoveAnimBlockRef(int32 index)
{
    CAnimBlock *pAnimBlock = &ms_aAnimBlocks[index];
    pAnimBlock->m_numRefs--;
}

void CAnimManager::RemoveAnimBlockRefWithoutDelete(int32 index)
{
    CAnimBlock *pAnimBlock = &ms_aAnimBlocks[index];
    pAnimBlock->m_numRefs--;
}

int32 CAnimManager::GetNumRefsToAnimBlock(int32 index)
{
    CAnimBlock *pAnimBlock = &ms_aAnimBlocks[index];
    return pAnimBlock->m_numRefs;
}

const char *ConvertBoneTag2BoneName(int32 boneTag)
{
    switch (boneTag)
    {
    case 5:
        return "Head";
    case 4:
        return "Neck";
    case 3:
        return "Spine1";
    case 2:
        return "Spine";
    case 1:
        return "Pelvis";
    case 0:
        return "Root";
    case 6:
        return "L Brow";
    case 7:
        return "R Brow";
    case 8:
        return "Jaw";
    case 21:
        return "Bip01 R Clavicle";
    case 22:
        return "R UpperArm";
    case 23:
        return "R Forearm";
    case 24:
        return "R Hand";
    case 25:
        return "R Fingers";
    case 26:
        return "R Finger01";
    case 31:
        return "Bip01 L Clavicle";
    case 32:
        return "L UpperArm";
    case 33:
        return "L Forearm";
    case 34:
        return "L Hand";
    case 35:
        return "L Fingers";
    case 36:
        return "L Finger01";
    case 41:
        return "L Thigh";
    case 42:
        return "L Calf";
    case 43:
        return "L Foot";
    case 44:
        return "L Toe";
    case 51:
        return "R Thigh";
    case 52:
        return "R Calf";
    case 53:
        return "R Foot";
    case 54:
        return "R Toe";
    case 302:
        return "L Breast";
    case 301:
        return "R Breast";
    case 201:
        return "Belly";
    }

    return NULL;
}

int32 ConvertPedNode2BoneTag(int32 nPedNode)
{
    int32 nBoneTag = -1;

    switch (nPedNode)
    {
    case 1:
        nBoneTag = 3;
        break;
    case 2:
        nBoneTag = 5;
        break;
    case 3:
        nBoneTag = 32;
        break;
    case 4:
        nBoneTag = 22;
        break;
    case 5:
        nBoneTag = 34;
        break;
    case 6:
        nBoneTag = 24;
        break;
    case 7:
        nBoneTag = 41;
        break;
    case 8:
        nBoneTag = 51;
        break;
    case 9:
        nBoneTag = 43;
        break;
    case 10:
        nBoneTag = 53;
        break;
    case 12:
        nBoneTag = 42;
        break;
    case 11:
        nBoneTag = 52;
        break;
    case 13:
        nBoneTag = 33;
        break;
    case 14:
        nBoneTag = 23;
        break;
    case 15:
        nBoneTag = 31;
        break;
    case 16:
        nBoneTag = 21;
        break;
    case 17:
        nBoneTag = 4;
        break;
    case 18:
        nBoneTag = 8;
        break;
    }

    return nBoneTag;
}
