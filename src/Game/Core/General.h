#pragma once

#include <stdlib.h>
#include <string.h>
#include "dma.h"

inline int32 align4bytes(int32 value)
{
    return (value + 3) & ~3;
}

class CGeneral
{
public:
    static void SetRandomSeed(uint32 seed) { srand(seed); }
    static int32 GetRandomNumber16() { return rand() & 0xffff; }
    static int32 GetRandomNumber() { return rand(); }
    static bool GetRandomTrueFalse() { return GetRandomNumber() < RAND_MAX / 2; }
    // from this binary: its callers subtract from min, and multiply by min - max, where Android adds
    static float GetRandomNumberInRange(float min, float max)
    {
        float num = GetRandomNumber() / 32767.0f;
        return (num * (max - min)) + min;
    }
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
    static int faststrcmp(const char *pString1, const char *pString2) { return strcmp(pString1, pString2); }
    static int faststrncmp(const char *pString1, const char *pString2, UInt32 Num)
    {
        return strncmp(pString1, pString2, Num);
    }
    // Android's calls strcasecmp
    static int faststricmp(const char *pString1, const char *pString2) { return _stricmp(pString1, pString2); }
    static bool SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus);
};
