#pragma once

#include "dma.h"
#include "../Templates/Pool.h"

class CEntryInfoNode;

typedef class CPool<CEntryInfoNode, CEntryInfoNode> CEntryInfoNodePool;

class CPools
{
public:
    static CEntryInfoNodePool *ms_pEntryInfoNodePool;
    static CEntryInfoNodePool &GetEntryInfoNodePool() { return *ms_pEntryInfoNodePool; }
};
