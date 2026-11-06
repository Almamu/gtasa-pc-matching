#pragma once

#include <string.h>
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
    static int faststrcmp(const char *pString1, const char *pString2) { return strcmp(pString1, pString2); }
    static bool SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus);
};
