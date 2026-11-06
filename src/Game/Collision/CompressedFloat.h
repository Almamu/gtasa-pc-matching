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

// Android doesn't compress collision vectors, and has CollisionVector as a CVector and this as an inline copy. Here
// they're CompressedVectors, 1/128 to a unit, and this is a function of its own that CAutomobile::UpdateMovingCollision
// calls, where Android's calls CompressTranslationVector.
typedef CompressedVector CollisionVector;

void CompressTranslationVector(CollisionVector &cv, const CVector &v);
