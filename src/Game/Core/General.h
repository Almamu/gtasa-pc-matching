#pragma once

#include <stdlib.h>
#include "dma.h"

class CGeneral
{
public:
    static float GetAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2);
    static float GetRadianAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2);
    static float LimitAngle(float fLimitAngle);
    static float LimitRadianAngle(float fLimitAngle);
    static float GetATanOfXY(float X, float Y);
    static uint16 GetNodeHeadingFromVector(float x, float y);
    static int32 GetRandomNumber() { return rand(); }
    static bool SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus);
};
