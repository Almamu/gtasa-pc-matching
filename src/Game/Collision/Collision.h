// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"

class CColLine;
class CColSphere;
class CVector;

class CCollision
{
public:
    static bool TestLineSphere(const CColLine &line, const CColSphere &sphere);
    static float DistToLine(const CVector *pLineStart, const CVector *pLineEnd, const CVector *pPoint);
};
