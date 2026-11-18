#pragma once

#include <math.h>
#include "../Core/dma.h"

#define PI 3.1415927f
#define TWOPI (PI * 2.0f)
#define RADTODEG (180.0f / PI)
#define HALFPI (PI / 2.0f)

// Macros: the DWARF records no inlined call where they're used (CGeneral::GetATanOfXY, LimitRadianAngle); the names
// are unconfirmed
#define ABS(a) (((a) < 0) ? (-(a)) : (a))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define SIN_TABLE_SIZE 256  // one entry per 256th of a turn; name ours, not the original's (unconfirmed)

class CMaths
{
    static float ms_SinTable[SIN_TABLE_SIZE];

public:
    static void InitMathsTables();

    static float Sin(float f) { return sinf(f); }
    static float Cos(float f) { return cosf(f); }
    static float Tan(float f) { return tanf(f); }
    static float ASin(float f) { return asinf(f); }
    static float ACos(float f) { return acosf(f); }
    static float ATan(float x) { return atanf(x); }
    static float ATan2(float y, float x) { return atan2f(y, x); }

    static float Sqr(float f) { return f * f; }
    static float Sqrt(float f);
    static float RecipSqrt(float f) { return RecipSqrt(1.0f, f); }
    // sqrtf, not Sqrt: the original's copies record no CMaths::Sqrt in it (CVector::Normalise: Maths.h:191 only)
    static float RecipSqrt(float n, float d);
    static float Pow(float x, float y) { return powf(x, y); }
    static float Log10(float x) { return log10f(x); }
    static float Ceil(float f) { return ceilf(f); }
    static float Floor(float f) { return floorf(f); }
    static float Abs(float f);
    static float Min(float v1, float v2);
    static float Max(float v1, float v2);
    static float Clamp(const float val, const float minval, const float maxval);
    static bool Eq(const float val1, const float val2, const float epsilon);

    // FAKEMATCH (#2818): the brackets round the product are invented (Android's is `return a * b;`). Each one leaves
    // CClouds::RenderSkyPolys (714650) one more scheduler node per inlined call, which puts its 82-node region edges
    // where the original's are; its other users compile the same either way.
    static float MultNorm(float a, float b) { return (a * b); }
    static float NormalizeMultErr(float);

    // FAKEMATCH (#2968): two bodies, and the switch is invented. The kept copies (4a1340/4a1360, fxEmitter.obj's) take
    // radians, as Android's do, with the cosine's product bracketed (libGTASA's columns, Maths.h:93); sprite2d.cpp's
    // DrawCircleAtNearClip and WaterLevel.cpp's CalculateWavesForCoordinate only match against the table-unit body, so
    // only fxEmitter.cpp defines SINTABEL_RADIANS. 6e6ef0 does match Android's text (radians at the calls) against a
    // radians cosine without the brackets, which 4a1780 needs, so that would be a third body (#2968)
#ifdef SINTABEL_RADIANS
    static float SinTabel(float Arg) { return ms_SinTable[(Int32)(Arg * SIN_TABLE_SIZE / TWOPI) & 0xff]; }
    static float CosTabel(float Arg) { return ms_SinTable[(Int32)((Arg * SIN_TABLE_SIZE / TWOPI) + SIN_TABLE_SIZE / 4) & 0xff]; }
#else
    // a table lookup, with the angle in 256ths of a turn on PC, where Android's takes radians; the cosine is the sine a
    // quarter turn on
    static float SinTabel(float Arg) { return ms_SinTable[(Int32)Arg & 0xff]; }
    static float CosTabel(float Arg) { return ms_SinTable[(Int32)(Arg + SIN_TABLE_SIZE / 4) & 0xff]; }
#endif
};

// Defined after the class, where the original's line table has their code: Sqrt's sqrtf at Maths.h:186, RecipSqrt's at
// 191, Abs's fabsf at 210:9, Min's `<` and `return v1` at 215:9 and 216:3 (an if and an else, eight lines from 213),
// Max's at 223:9 and 224:3, Clamp's at 235-238 and Eq's `-` and `<` at 246:18 and 246:26, the in-class ones being on
// 48-69 (docs/symptoms/2026-11-14-0741-cmaths-min-*)
inline float CMaths::Sqrt(float f)
{
    return sqrtf(f);
}

inline float CMaths::RecipSqrt(float n, float d)
{
    return n / sqrtf(d);
}

inline float CMaths::Abs(float f)
{
    return fabsf(f);
}

inline float CMaths::Min(float v1, float v2)
{
    if (v1 < v2)
        return v1;
    else
        return v2;
}

inline float CMaths::Max(float v1, float v2)
{
    if (v1 > v2)
        return v1;
    else
        return v2;
}

inline float CMaths::Clamp(const float val, const float minval, const float maxval)
{
    return val < minval ? minval : (val > maxval ? maxval : val);
}

inline bool CMaths::Eq(const float val1, const float val2, const float epsilon)
{
    return Abs(val1 - val2) < epsilon;
}
