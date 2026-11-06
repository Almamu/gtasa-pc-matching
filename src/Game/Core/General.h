#pragma once

class CGeneral
{
public:
    static float GetATanOfXY(float x, float y);
    static bool SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus);
};
