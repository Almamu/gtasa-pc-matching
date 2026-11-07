#include "PtrList.h"
#include "Pools.h"

void *CPtrNodeSingleLink::operator new(size_t nSize)
{
    return CPools::GetPtrNodeSingleLinkPool().New();
}

void CPtrNodeSingleLink::operator delete(void *pVoid)
{
    CPools::GetPtrNodeSingleLinkPool().Delete((CPtrNodeSingleLink *)pVoid);
}

void *CPtrNodeDoubleLink::operator new(size_t nSize)
{
    return CPools::GetPtrNodeDoubleLinkPool().New();
}

void CPtrNodeDoubleLink::operator delete(void *pVoid)
{
    CPools::GetPtrNodeDoubleLinkPool().Delete((CPtrNodeDoubleLink *)pVoid);
}

void CPtrListSingleLink::Flush()
{
    CPtrNodeSingleLink *pNode = GetHeadPtr();
    while (pNode)
    {
        CPtrNodeSingleLink *pOldNode = pNode;
        pNode = (CPtrNodeSingleLink *)pNode->GetNextPtr();
        pOldNode->Remove(*this);
        delete pOldNode;
    }
}

void CPtrListDoubleLink::Flush()
{
    CPtrNodeDoubleLink *pNode = GetHeadPtr();
    while (pNode)
    {
        CPtrNodeDoubleLink *pOldNode = pNode;
        pNode = (CPtrNodeDoubleLink *)pNode->GetNextPtr();
        pOldNode->Remove(*this);
        delete pOldNode;
    }
}

Int32 CPtrList::CountElements()
{
    Int32 count = 0;
    for (CPtrNode *pNode = GetHeadPtr(); pNode; pNode = pNode->GetNextPtr())
        count++;
    return count;
}

bool CPtrList::IsMemberOfList(void *pMember)
{
    for (CPtrNode *pNode = GetHeadPtr(); pNode; pNode = pNode->GetNextPtr())
    {
        if (pMember == pNode->GetPtr())
            return true;
    }
    return false;
}
