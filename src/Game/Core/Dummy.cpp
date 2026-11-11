#include "Dummy.h"
#include "Pools.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (84dab0-84db50, #383)
#include "Camera.h"
#include "../Vehicles/handlingMgr.h"

CDummy::CDummy()
{
    SetTypeDummy();
}

CDummy::~CDummy()
{
}

void *CDummy::operator new(size_t nSize)
{
    return CPools::GetDummyPool().New();
}

void CDummy::operator delete(void *pVoid)
{
    CPools::GetDummyPool().Delete((CDummy *)pVoid);
}

bool IsDummyPointerValid_NotInWorld(CDummy *pDummy)
{
    if (!pDummy)
        return false;
    int32 Index = CPools::GetDummyPool().GetJustIndex(pDummy);
    return Index >= 0 && Index <= CPools::GetDummyPool().GetSize();
}

// original bug: both checks accept GetSize() itself, one slot past the pool (<= rather than <)
bool IsDummyPointerValid(CDummy *pDummy)
{
    // written as Android's IsObjectPointerValid is, where Android's IsDummyPointerValid writes the test out
    if (!IsDummyPointerValid_NotInWorld(pDummy))
        return false;
    return true;
}
