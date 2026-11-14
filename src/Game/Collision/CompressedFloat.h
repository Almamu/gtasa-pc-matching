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

// The parentheses (this header's style) give CCollision::SphereCastVersusVsPoly and CGlass::CarWindscreenShatters
// the original's scheduling through CColTrianglePlane::GetNormal (#2213, #2214)
inline float DecompressNormalFloat(const CompressedFloat i)
{
    return (i / 4096.0f);
}

inline CompressedFloat8 CompressTranslationFloat8(const float f)
{
    return f * 8.0f;
}

// The parentheses bring the CustomCarEnvMapPipeline draft sub_5d8590 closer (#1706): re-tested 2026-11-13, it's 33
// instructions off with them and 41 without, and no matched function needs either form
inline float DecompressTranslationFloat8(const CompressedFloat8 i)
{
    return (i / 8.0f);
}

// Android doesn't compress collision vectors, and has CollisionVector as a CVector and this as an inline copy. Here
// they're CompressedVectors, 1/128 to a unit, and this is an inline too: CAutomobile::UpdateMovingCollision calls its
// out-of-line copy (536e90, emitted with FileLoader.cpp's functions), and only with the body in sight does cl know the
// call leaves its CVector alone (the original compares the vertex's z without reading it back).
typedef CompressedVector CollisionVector;
typedef CompressedFloat CollisionFloat;

// a CollisionFloat, 1/128 to a unit as the vectors' components: Collision.cpp's run has the copies of both (411580 and
// ColModel.cpp's 40ef90), and nothing on Android has them; the names are ours, after AnimBlendSequence.h's
// CompressAnimTranslationFloat pair
inline CollisionFloat CompressTranslationFloat(const float f)
{
    return f * 128.0f;
}

inline float DecompressTranslationFloat(const CollisionFloat i)
{
    return i / 128.0f;
}

inline void CompressTranslationVector(CollisionVector &cv, const CVector &v)
{
    cv.x = v.x * 128.0f;
    cv.y = v.y * 128.0f;
    cv.z = v.z * 128.0f;
}

// sub_411590 is an out-of-line copy of this: CGlass::CarWindscreenShatters inlines it
// The parentheses round each quotient change cl's scheduling of the short loads around the fmuls: with them
// CCollision::ProcessVerticalLineTriangle (4147e0) matches
inline void DecompressTranslationVector(CVector &v, const CollisionVector &cv)
{
    v.x = (cv.x / 128.0f);
    v.y = (cv.y / 128.0f);
    v.z = (cv.z / 128.0f);
}
