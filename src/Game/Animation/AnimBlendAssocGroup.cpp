#include "AnimBlendAssocGroup.h"
#include "AnimBlendAssociation.h"
#include "AnimManager.h"
#include "../Core/KeyGen.h"
#include "../ModelInfo/ModelInfo.h"
#include <ctype.h>

/* The out-of-line copies of the inlines this file uses (4cdde0-4cde60: GetAnimBlock, CAnimBlendStaticAssociation's
   getters and setters, CAnimManager::GetAnimation and CModelInfo::ResetModelInfoSearch) are cl's, emitted before the
   file's own functions, and stay in asm */

CAnimBlendAssocGroup::CAnimBlendAssocGroup()
{
    m_pAnimBlock = NULL;
    m_aAssociationArray = NULL;
    m_numAssociations = 0;
    m_idOffset = 0;
    m_grpId = -1;
}

// Compare two names case-blind, where a digit on one side matches any digit, or the end, on the other
bool strcmpIgnoringDigits(const char *pStr1, const char *pStr2)
{
    while (*pStr1 != '\0' || *pStr2 != '\0')
    {
        // unsigned, as the original zero-extends them for islower and isdigit (Android's char is unsigned on ARM)
        uint8 a = *pStr1;
        uint8 b = *pStr2;

        if (islower(a))
            a -= 32;
        if (islower(b))
            b -= 32;

        if ((isdigit(a) || a == '\0') && (isdigit(b) || b == '\0'))
        {
        }
        else if (a != b)
        {
            return false;
        }

        if (a != '\0')
            pStr1++;
        if (b != '\0')
            pStr2++;
    }

    return true;
}

CBaseModelInfo *GetModelFromName(const char *pName)
{
    CModelInfo::ResetModelInfoSearch();
    return CModelInfo::GetModelInfo(pName, NULL);
}

void CAnimBlendAssocGroup::InitEmptyAssociations(RpClump *pClump)
{
    for (int32 i = 0; i < m_numAssociations; i++)
    {
        if (!m_aAssociationArray[i].IsValid())
            m_aAssociationArray[i].Init(pClump, m_aAssociationArray[i].GetAnimHierarchy());
    }
}

void CAnimBlendAssocGroup::DestroyAssociations()
{
    if (m_aAssociationArray)
    {
        delete[] m_aAssociationArray;
        m_aAssociationArray = NULL;
        m_numAssociations = 0;
    }
}

CAnimBlendStaticAssociation *CAnimBlendAssocGroup::GetAnimation(const char *pName)
{
    uint32 hashKey = CKeyGen::GetUppercaseKey(pName);

    for (int32 i = 0; i < m_numAssociations; i++)
    {
        if (m_aAssociationArray[i].GetAnimHashKey() == hashKey)
            return &m_aAssociationArray[i];
    }

    return NULL;
}

CAnimBlendStaticAssociation *CAnimBlendAssocGroup::GetAnimation(uint32 id)
{
    id -= m_idOffset;

    return &m_aAssociationArray[id];
}

CAnimBlendAssociation *CAnimBlendAssocGroup::CopyAnimation(const char *pName)
{
    CAnimBlendStaticAssociation *pAssoc = GetAnimation(pName);

    if (pAssoc == NULL)
        return NULL;

    CAnimManager::UncompressAnimation(pAssoc->GetAnimHierarchy());
    return new CAnimBlendAssociation(*pAssoc);
}
