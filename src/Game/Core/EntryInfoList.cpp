#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "Pools.h"
#include "../Collision/CompressedFloat.h"

void *CEntryInfoNode::operator new(size_t nSize)
{
    return CPools::GetEntryInfoNodePool().New();
}

void CEntryInfoNode::operator delete(void *pVoid)
{
    CPools::GetEntryInfoNodePool().Delete((CEntryInfoNode *)pVoid);
}

void CEntryInfoList::Flush()
{
    CEntryInfoNode *pNode = m_pHead;
    while (pNode)
    {
        CEntryInfoNode *pOldNode = pNode;
        pNode = pNode->GetNextPtr();
        pOldNode->Remove(*this);
        delete pOldNode;
    }
}

// This file's by placement only: CFileLoader's functions follow, and Android's FileLoader.cpp calls it too
void CompressTranslationVector(CollisionVector &cv, const CVector &v)
{
    cv.x = v.x * 128.0f;
    cv.y = v.y * 128.0f;
    cv.z = v.z * 128.0f;
}
