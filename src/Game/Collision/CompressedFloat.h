#pragma once

#include "../Core/dma.h"
#include "../Maths/Vector.h"

typedef int16 CompressedFloat;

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

// Android doesn't compress collision vectors, and has CollisionVector as a CVector and this as an inline copy. Here
// they're CompressedVectors, 1/128 to a unit, and this is a function of its own that CAutomobile::UpdateMovingCollision
// calls, where Android's calls CompressTranslationVector.
typedef CompressedVector CollisionVector;

void CompressTranslationVector(CollisionVector &cv, const CVector &v);
