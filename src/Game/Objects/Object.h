// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/Physical.h"

class CDummyObject;

class CObject : public CPhysical
{
public:
    static CObject *Create(CDummyObject *pDummyObject);
};
