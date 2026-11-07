// Partial: declarations are added as decompiled units need them.
#pragma once

#include "PtrList.h"

// 8 bytes: CWorld::ms_aSectors' stride (CShadows::GeneratePolysForStaticShadow)
class CSector
{
protected:
    CPtrListSingleLink m_buildingPtrListArray;
    CPtrListDoubleLink m_dummyPtrListArray;
public:
    CPtrListSingleLink &GetOverlapBuildingPtrList() { return m_buildingPtrListArray; }
    CPtrListDoubleLink &GetOverlapDummyPtrList() { return m_dummyPtrListArray; }
};
