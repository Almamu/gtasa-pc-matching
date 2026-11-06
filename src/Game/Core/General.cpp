#include "General.h"
#include "../Maths/Maths.h"

float CGeneral::GetAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2)
{
    return GetRadianAngleBetweenPoints(fX1, fY1, fX2, fY2) * (180.0f / PI);
}

float CGeneral::GetRadianAngleBetweenPoints(float fX1, float fY1, float fX2, float fY2)
{
    float fYdiff;
    float fXdiff;

    fXdiff = fX2 - fX1;
    fYdiff = fY2 - fY1;

    if (fYdiff == 0.0f)
        fYdiff = 0.0001f;

    if (fXdiff > 0.0f)
    {
        if (fYdiff > 0.0f)
            return PI / 2.0f - CMaths::ATan(fXdiff / fYdiff) + PI / 2.0f;
        else
            return PI / 2.0f - (CMaths::ATan(fXdiff / fYdiff) + PI / 2.0f);
    }
    else
    {
        if (fYdiff > 0.0f)
            return -PI / 2.0f - (CMaths::ATan(fXdiff / fYdiff) + PI / 2.0f);
        else
            return PI / 2.0f - CMaths::ATan(fXdiff / fYdiff) - PI / 2.0f;
    }
}

float CGeneral::LimitAngle(float fLimitAngle)
{
    while (fLimitAngle >= 180.0f)
        fLimitAngle -= 360.0f;
    while (fLimitAngle < -180.0f)
        fLimitAngle += 360.0f;
    return fLimitAngle;
}

float CGeneral::LimitRadianAngle(float fLimitAngle)
{
    // FAKEMATCH (#471): Android has MIN(MAX(fLimitAngle, -25.0f), 25.0f), which compares in another order
    fLimitAngle = (-25.0f > fLimitAngle) ? -25.0f : MIN(25.0f, fLimitAngle);
    while (fLimitAngle >= PI)
        fLimitAngle -= TWOPI;
    while (fLimitAngle < -PI)
        fLimitAngle += TWOPI;
    return fLimitAngle;
}

// FAKEMATCH (#470): Android has -X / Y, X / -Y, Y / -X and -Y / X, which compile to X / Y with a sign change
float CGeneral::GetATanOfXY(float X, float Y)
{
    float Value;

    if (X == 0.0f && Y == 0.0f)
        return 0.0f;

    if (ABS(X) < ABS(Y))
    {
        if (Y > 0.0f)
        {
            if (X > 0.0f)
                Value = 0.5f * PI - CMaths::ATan(X / Y);
            else
                Value = 0.5f * PI + CMaths::ATan(X * (-1.0f / Y));
        }
        else
        {
            if (X > 0.0f)
                Value = 1.5f * PI + CMaths::ATan(X * (-1.0f / Y));
            else
                Value = 1.5f * PI - CMaths::ATan(-X / -Y);
        }
    }
    else
    {
        if (Y > 0.0f)
        {
            if (X > 0.0f)
                Value = CMaths::ATan(Y / X);
            else
                Value = PI - CMaths::ATan(Y * (-1.0f / X));
        }
        else
        {
            if (X > 0.0f)
                Value = 2.0f * PI - CMaths::ATan(Y * (-1.0f / X));
            else
                Value = PI + CMaths::ATan(-Y / -X);
        }
    }

    return Value;
}

uint16 CGeneral::GetNodeHeadingFromVector(float x, float y)
{
    float fHeading = GetRadianAngleBetweenPoints(x, y, 0.0f, 0.0f);

    if (fHeading < 0.0f)
        fHeading += TWOPI;

    fHeading = TWOPI - fHeading + PI / 8.0f;

    if (fHeading >= TWOPI)
        fHeading -= TWOPI;

    return CMaths::Floor(8.0f * (fHeading / TWOPI));
}

bool CGeneral::SolveQuadratic(const float a, const float b, const float c, float &xminus, float &xplus)
{
    float alpha = b * b - 4.0f * a * c;
    if (alpha < 0.0f)
        return false;

    {
        float beta = CMaths::Sqrt(alpha);
        xplus = (-b + beta) * 0.5f / a;
        xminus = (-b - beta) * 0.5f / a;
    }

    return true;
}
