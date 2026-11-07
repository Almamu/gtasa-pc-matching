#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

typedef int16 CompressedFloat;
typedef int8 CompressedFloat8;

struct CompressedVector
{
    CompressedFloat x;
    CompressedFloat y;
    CompressedFloat z;
};

struct CompressedQuat
{
    CompressedFloat x;
    CompressedFloat y;
    CompressedFloat z;
    CompressedFloat w;
};

inline CompressedFloat CompressNormalFloat(const float f)
{
    return f * 4096.0f;
}

inline float DecompressNormalFloat(const CompressedFloat i)
{
    return i / 4096.0f;
}

inline CompressedFloat8 CompressTranslationFloat8(const float f)
{
    return f * 8.0f;
}

inline float DecompressTranslationFloat8(const CompressedFloat8 i)
{
    return i / 8.0f;
}

// Android doesn't compress collision vectors, and has CollisionVector as a CVector and this as an inline copy. Here
// they're CompressedVectors, 1/128 to a unit, and this is a function of its own that CAutomobile::UpdateMovingCollision
// calls, where Android's calls CompressTranslationVector.
typedef CompressedVector CollisionVector;
typedef CompressedFloat CollisionFloat;

void CompressTranslationVector(CollisionVector &cv, const CVector &v);

// sub_411590 is an out-of-line copy of this: CGlass::CarWindscreenShatters inlines it
inline void DecompressTranslationVector(CVector &v, const CollisionVector &cv)
{
    v.x = cv.x / 128.0f;
    v.y = cv.y / 128.0f;
    v.z = cv.z / 128.0f;
}
