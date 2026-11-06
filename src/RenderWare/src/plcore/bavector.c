#include "bavector.h"
#include "baerr.h"

#include <math.h>

#define RWVECTORGLOBAL(var) (RWPLUGINOFFSET(rwVectorGlobals, RwEngineInstance, vectorModule.globalsOffset)->var)

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwModuleInfo vectorModule;

static void SqrtTableDestroy(void)
{
    if (RWVECTORGLOBAL(SqrtTab))
    {
        RwFree(RWVECTORGLOBAL(SqrtTab));
        RWVECTORGLOBAL(SqrtTab) = NULL;
    }
}

/* The square root tables (_rwSqrt, _rwInvSqrt): 4096 entries indexed by the input's low exponent bit and its top 11
 * mantissa bits, [2, 4) first (an even exponent) and [1, 2) after it. Each holds the result's bits with the exponent's
 * bias taken off, for the caller to add half the input's exponent back. */
/* FAKEMATCH (#423): static in Android; _rwVectorOpen inlines it, and this cl only does with __forceinline */
static __forceinline RwBool SqrtTableCreate(void)
{
    RwUInt32 i;
    RwSplitBits *SqrtTab2to4;
    RwSplitBits *SqrtTab1to2;
    RwSplitBits spIn, spOut;

    SqrtTab2to4 = (RwSplitBits *)RwMalloc(4096 * sizeof(RwSplitBits), rwMEMHINTDUR_GLOBAL | rwID_VECTORMODULE);

    if (!SqrtTab2to4)
    {
        RWERRORCORE((E_RW_NOMEM, 4096 * sizeof(RwSplitBits)));
        return FALSE;
    }

    SqrtTab1to2 = &SqrtTab2to4[2048];

    spIn.nReal = 1.0f;

    for (i = 0; i < 2048; i++)
    {
        spOut.nReal = (RwReal)sqrt(spIn.nReal);
        spOut.nInt -= 0x1FC00000;
        SqrtTab1to2[i].nInt = spOut.nInt;
        spIn.nInt += 0x1000;
    }

    for (i = 0; i < 2048; i++)
    {
        spOut.nReal = (RwReal)sqrt(spIn.nReal);
        spOut.nInt -= 0x20000000;
        SqrtTab2to4[i].nInt = spOut.nInt;
        spIn.nInt += 0x1000;
    }

    RWVECTORGLOBAL(SqrtTab) = SqrtTab2to4;

    return TRUE;
}

static void InvSqrtTableDestroy(void)
{
    if (RWVECTORGLOBAL(InvSqrtTab))
    {
        RwFree(RWVECTORGLOBAL(InvSqrtTab));
        RWVECTORGLOBAL(InvSqrtTab) = NULL;
    }
}

/* FAKEMATCH (#423): static in Android; _rwVectorOpen inlines it, and this cl only does with __forceinline */
static __forceinline RwBool InvSqrtTableCreate(void)
{
    RwUInt32 i;
    RwSplitBits *InvSqrtTab1to2;
    RwSplitBits *InvSqrtTab2to4;
    RwSplitBits spIn, spOut;

    InvSqrtTab2to4 = (RwSplitBits *)RwMalloc(4096 * sizeof(RwSplitBits), rwMEMHINTDUR_GLOBAL | rwID_VECTORMODULE);

    if (!InvSqrtTab2to4)
    {
        RWERRORCORE((E_RW_NOMEM, 4096 * sizeof(RwSplitBits)));
        return FALSE;
    }

    InvSqrtTab1to2 = &InvSqrtTab2to4[2048];

    spIn.nReal = 1.0f;

    for (i = 0; i < 2048; i++)
    {
        spOut.nReal = (RwReal)(1.0f / sqrt(spIn.nReal));
        spOut.nInt -= 0x20000000;
        InvSqrtTab1to2[i].nInt = spOut.nInt;
        spIn.nInt += 0x1000;
    }

    for (i = 0; i < 2048; i++)
    {
        spOut.nReal = (RwReal)(1.0f / sqrt(spIn.nReal));
        spOut.nInt -= 0x1FC00000;
        InvSqrtTab2to4[i].nInt = spOut.nInt;
        spIn.nInt += 0x1000;
    }

    RWVECTORGLOBAL(InvSqrtTab) = InvSqrtTab2to4;

    return TRUE;
}

/* FAKEMATCH (#404): VectorMultPoints, VectorMultPoint, VectorMultVectors and VectorMultVector are static in Android; the
 * tools can't handle static here yet */
RwV3d *VectorMultPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix);
RwV3d *VectorMultPoint(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix);
RwV3d *VectorMultVectors(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix);
RwV3d *VectorMultVector(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix);

#ifdef NONMATCHING
/* VectorMultPoint and VectorMultVector differ where the original multiplies scale by a member of matrix with scale
 * held on the FPU stack: the first product is fld st(0), fmul right.x, as here, but the next ones load the member and
 * multiply it by scale (fld right.y, fmul st(2)), where this cl does fld st(1), fmul right.y whichever way round the
 * source writes it. VectorMultPoints and VectorMultVectors are the same loops, and differ from the start in which
 * registers hold what. The SDK's bavector.obj (rwcore.lib, 48 build 9044) has the game's bytes for all seven drafts here,
 * so it's that compiler's code generation (see RwV2dNormalize). */
RwV3d *VectorMultPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RwV3d *cachedOut = pointsOut;

    while (numPoints-- > 0)
    {
        RwReal scale;
        RwReal imageX, imageY, imageZ;

        scale = pointsIn->x;
        imageX = scale * matrix->right.x;
        imageY = scale * matrix->right.y;
        imageZ = scale * matrix->right.z;

        scale = pointsIn->y;
        imageX += scale * matrix->up.x;
        imageY += scale * matrix->up.y;
        imageZ += scale * matrix->up.z;

        scale = pointsIn->z;
        imageX += scale * matrix->at.x;
        imageY += scale * matrix->at.y;
        imageZ += scale * matrix->at.z;

        pointsOut->x = imageX + matrix->pos.x;
        pointsOut->y = imageY + matrix->pos.y;
        pointsOut->z = imageZ + matrix->pos.z;

        pointsIn++;
        pointsOut++;
    }

    return cachedOut;
}

RwV3d *VectorMultPoint(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix)
{
    RwReal scale;
    RwReal imageX;
    RwReal imageY;
    RwReal imageZ;

    scale = pointIn->x;
    imageX = scale * matrix->right.x;
    imageY = scale * matrix->right.y;
    imageZ = scale * matrix->right.z;

    scale = pointIn->y;
    imageX += scale * matrix->up.x;
    imageY += scale * matrix->up.y;
    imageZ += scale * matrix->up.z;

    scale = pointIn->z;
    imageX += scale * matrix->at.x;
    imageY += scale * matrix->at.y;
    imageZ += scale * matrix->at.z;

    pointOut->x = imageX + matrix->pos.x;
    pointOut->y = imageY + matrix->pos.y;
    pointOut->z = imageZ + matrix->pos.z;

    return pointOut;
}

RwV3d *VectorMultVectors(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RwV3d *cachedOut = pointsOut;

    while (numPoints-- > 0)
    {
        RwReal scale;
        RwReal imageX, imageY, imageZ;

        scale = pointsIn->x;
        imageX = scale * matrix->right.x;
        imageY = scale * matrix->right.y;
        imageZ = scale * matrix->right.z;

        scale = pointsIn->y;
        imageX += scale * matrix->up.x;
        imageY += scale * matrix->up.y;
        imageZ += scale * matrix->up.z;

        scale = pointsIn->z;

        pointsOut->x = imageX + scale * matrix->at.x;
        pointsOut->y = imageY + scale * matrix->at.y;
        pointsOut->z = imageZ + scale * matrix->at.z;

        pointsIn++;
        pointsOut++;
    }

    return cachedOut;
}

RwV3d *VectorMultVector(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix)
{
    RwReal scale;
    RwReal imageX;
    RwReal imageY;
    RwReal imageZ;

    scale = pointIn->x;
    imageX = scale * matrix->right.x;
    imageY = scale * matrix->right.y;
    imageZ = scale * matrix->right.z;

    scale = pointIn->y;
    imageX += scale * matrix->up.x;
    imageY += scale * matrix->up.y;
    imageZ += scale * matrix->up.z;

    scale = pointIn->z;

    pointOut->x = imageX + scale * matrix->at.x;
    pointOut->y = imageY + scale * matrix->at.y;
    pointOut->z = imageZ + scale * matrix->at.z;

    return pointOut;
}
#endif

RwBool _rwVectorSetMultFn(rwVectorMultFn multPoint, rwVectorsMultFn multPoints, rwVectorMultFn multVector,
                          rwVectorsMultFn multVectors)
{
    if (!multPoint)
    {
        multPoint = VectorMultPoint;
    }
    RWVECTORGLOBAL(multPoint) = multPoint;

    if (!multPoints)
    {
        multPoints = VectorMultPoints;
    }
    RWVECTORGLOBAL(multPoints) = multPoints;

    if (!multVector)
    {
        multVector = VectorMultVector;
    }
    RWVECTORGLOBAL(multVector) = multVector;

    if (!multVectors)
    {
        multVectors = VectorMultVectors;
    }
    RWVECTORGLOBAL(multVectors) = multVectors;

    return TRUE;
}

#ifdef NONMATCHING
/* Both differ only in scaling: the original does x as fld recip, fmul in->x, and y and z as fld in->y, fmul recip,
 * where this cl loads recip first for all three, as in RwV2dNormalize. The test is length <= 0 (test ah, 41h; jp),
 * where Android has !(length > 0). */
RwReal _rwV3dNormalize(RwV3d *out, const RwV3d *in)
{
    RwReal recip;

    _rwV3dNormalizeMacro(recip, out, in);

    return recip;
}

RwReal RwV3dNormalize(RwV3d *out, const RwV3d *in)
{
    RwReal length;

    RwV3dNormalizeMacro(length, out, in);

    if (length <= 0)
    {
        RWERRORCORE((E_RW_ZEROLENGTH));
    }

    return length;
}
#endif

RwReal RwV3dLength(const RwV3d *in)
{
    RwReal length;

    RwV3dLengthMacro(length, in);

    return length;
}

RwReal _rwSqrt(const RwReal num)
{
    RwSplitBits result;

    result.nReal = num;

    if (result.nInt)
    {
        const RwSplitBits *const SqrtTab = RWVECTORGLOBAL(SqrtTab);

        result.nInt += 1 << 11;
        result.nInt = SqrtTab[(result.nUInt & 0xFFF000UL) >> 12].nInt + ((result.nUInt >> 1) & 0x3FC00000);
    }

    return result.nReal;
}

RwReal _rwInvSqrt(const RwReal num)
{
    RwSplitBits result;

    result.nReal = num;

    if (result.nInt)
    {
        const RwSplitBits *const InvSqrtTab = RWVECTORGLOBAL(InvSqrtTab);

        result.nInt += 1 << 11;
        result.nInt = InvSqrtTab[(result.nUInt & 0xFFF000UL) >> 12].nInt + ((~result.nUInt >> 1) & 0x3FC00000);
    }

    return result.nReal;
}

RwReal RwV2dLength(const RwV2d *in)
{
    RwReal length;

    RwV2dLengthMacro(length, in);

    return length;
}

#ifdef NONMATCHING
/* All but one instruction pair matches: the original scales y as fld in->y, fmul recip, and x the other way round
 * (fld recip, fmul in->x). This cl loads recip first for both, whichever way round the source writes the products, and
 * the SDK's bavector.obj has the game's bytes, so it's code generation. _rwV3dNormalize and RwV3dNormalize have the
 * same pattern. The test is length <= 0 (test ah, 41h; jp), where Android has !(length > 0). */
RwReal RwV2dNormalize(RwV2d *out, const RwV2d *in)
{
    RwReal length;

    RwV2dNormalizeMacro(length, out, in);

    if (length <= 0)
    {
        RWERRORCORE((E_RW_ZEROLENGTH));
    }

    return length;
}
#endif

RwV3d *RwV3dTransformPoint(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix)
{
    RWVECTORGLOBAL(multPoint)(pointOut, pointIn, matrix);

    return pointOut;
}

RwV3d *RwV3dTransformPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RWVECTORGLOBAL(multPoints)(pointsOut, pointsIn, numPoints, matrix);

    return pointsOut;
}

RwV3d *RwV3dTransformVector(RwV3d *vectorOut, const RwV3d *vectorIn, const RwMatrix *matrix)
{
    RWVECTORGLOBAL(multVector)(vectorOut, vectorIn, matrix);

    return vectorOut;
}

RwV3d *RwV3dTransformVectors(RwV3d *vectorsOut, const RwV3d *vectorsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RWVECTORGLOBAL(multVectors)(vectorsOut, vectorsIn, numPoints, matrix);

    return vectorsOut;
}

void *_rwVectorClose(void *instance, RwInt32 offset, RwInt32 size)
{
    InvSqrtTableDestroy();
    SqrtTableDestroy();

    vectorModule.numInstances--;

    return instance;
}

void *_rwVectorOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    vectorModule.globalsOffset = offset;

    _rwVectorSetMultFn(NULL, NULL, NULL, NULL);

    if (!SqrtTableCreate())
    {
        return NULL;
    }

    if (!InvSqrtTableCreate())
    {
        return NULL;
    }

    vectorModule.numInstances++;

    return instance;
}
