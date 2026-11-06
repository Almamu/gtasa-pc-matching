#pragma once

#include <stdlib.h>
#include "dma.h"

class CGeneral
{
public:
    static int32 GetRandomNumber16() { return rand() & 0xffff; }
    static int32 GetRandomNumber() { return rand(); }
    // from this binary: its callers subtract from min, and multiply by min - max, where Android adds
    static int32 GetRandomNumberInRange(int32 min, int32 max)
    {
        float num = GetRandomNumber16() * (1.0f / 32768.0f);
        return min - (int32)(num * (min - max));
    }
    static float GetAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2);
    static float GetRadianAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2);
    static float LimitAngle(float fLimitAngle);
    static float LimitRadianAngle(float fLimitAngle);
    static float GetATanOfXY(float X, float Y);
    static uint16 GetNodeHeadingFromVector(float x, float y);
    static int32 GetRandomNumber16() { return rand() & 0xffff; }
    static int32 GetRandomNumber() { return rand(); }
    static int32 GetRandomNumberInRange(int32 min, int32 max)
    {
        float num = GetRandomNumber16() / 32768.0f;
        return min + (int32)(num * (max - min));
    }
    static bool SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus);
};
