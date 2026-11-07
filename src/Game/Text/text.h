// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CText
{
public:
    GxtChar *Get(const char *pKey);
};

extern CText TheText;
