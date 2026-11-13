#include "bavector.h"
#include "baerr.h"

#include <math.h>

#define RWVECTORGLOBAL(var) (RWPLUGINOFFSET(rwVectorGlobals, RwEngineInstance, vectorModule.globalsOffset)->var)

static RwModuleInfo vectorModule;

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
static RwBool SqrtTableCreate(void)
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

static RwBool InvSqrtTableCreate(void)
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

/* drafts: the matching build needs the asm's */
#ifdef NONMATCHING
static
#endif
RwV3d *VectorMultPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix);
static RwV3d *VectorMultPoint(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix);
static RwV3d *VectorMultVectors(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix);
static RwV3d *VectorMultVector(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix);

#ifdef NONMATCHING
/* (t5) The steps' place is a scheduler-region count (docs/symptoms/2026-11-13-1532-*): dummy statements
   `g[k].x = g[k].y + g[k].z;` ahead of the steps, wherever they go in the body, put the three steps after the last
   store as the original has them with exactly 12 or 13 nodes more (four bare, three bracketed, or four with one
   bracketed; 9-11 and 14 on aren't it), every x87 instruction staying the original's. So the original's body has 12-13
   more nodes ahead of the steps than this, about one per product and per pos sum. Not found in source: bracketing
   the pointsIn reads or each `+=` as `image = (image + ...)` (512 forms: no node, or code changes), the products'
   and pos sums' bracket shapes (56), `(&matrix->right)->x`, an RwV3d image with the SDK macros (frame grows), the
   products reading pointsIn directly (scale is a real variable: its y and z are copied to a slot), named scales,
   one-statement sums, the locals outside the loop, a for statement, `(pointsOut++)->z` */
/* VC6 log (rwl2): scheduling, which VC6's log doesn't cover (a leaf: no inlining; the allocator's registers are the
   original's). Up to three redundant bracket pairs round each pos sum leave the schedule as it is (9 lines by nd.py),
   so VC6 has no bracket-counted region cut here like cl 13's (#2122); unbracketed sums are worse (17). */
/* (rw6a) A batch over the loop (while, for, a guarded do-while, `numPoints-- > 0`), the steps' order, the locals at
   function level and four forms of the pos sums (accumulated then stored, in the stores, pos first, added into the
   images): VC6 keeps the steps in the body (10) */
/* (rw4) VectorMultPoints is 10 instructions off with VectorMultVectors' form (products bracketed as the SDK macros write
   them, `while (--numPoints >= 0)`) and VectorMultPoint's bracketed sums: everything matches except that VC6 schedules
   the two pointer steps and the count's dec into the middle of the body, where the original has them after the last
   store. Tried: either order of the steps, steps inside the body or in a for statement's increment, post-increments,
   locals hoisted to the top, indexing, one-expression sums with pos in every order, and calling VectorMultPoint
   (plain static and static __inline: VC6 inlines the __inline copy to the same code) */
/* (rw3b) Under VC6 (VectorMultPoint 80 bytes): the original loads each matrix member and multiplies by scale (in
   memory from the second row on); swapping every product's or sum's operands and the parentheses search (pg2, every
   assignment and product) change nothing */
static RwV3d *VectorMultPoints(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RwV3d *cachedOut = pointsOut;

    while (--numPoints >= 0)
    {
        RwReal scale;
        RwReal imageX, imageY, imageZ;

        scale = pointsIn->x;
        imageX = ((matrix->right.x) * (scale));
        imageY = ((matrix->right.y) * (scale));
        imageZ = ((matrix->right.z) * (scale));

        scale = pointsIn->y;
        imageX += ((matrix->up.x) * (scale));
        imageY += ((matrix->up.y) * (scale));
        imageZ += ((matrix->up.z) * (scale));

        scale = pointsIn->z;
        imageX += ((matrix->at.x) * (scale));
        imageY += ((matrix->at.y) * (scale));
        imageZ += ((matrix->at.z) * (scale));

        pointsOut->x = ((imageX) + (matrix->pos.x));
        pointsOut->y = ((imageY) + (matrix->pos.y));
        pointsOut->z = ((imageZ) + (matrix->pos.z));

        pointsOut++;
        pointsIn++;
    }

    return cachedOut;
}

#endif

/* VectorMultPoint and VectorMultVector match under VC6 as VectorMultVectors does, each product written as the SDK
 * macros expand it, and VectorMultPoint's sums with pos as RwV3dAddMacro writes them, ((image) + (pos)) (FAKEMATCH #1937) */
static RwV3d *VectorMultPoint(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix)
{
    RwReal scale;
    RwReal imageX;
    RwReal imageY;
    RwReal imageZ;

    scale = pointIn->x;
    /* FAKEMATCH (#1937): the SDK macros' brackets round each operand set VC6's load order */
    imageX = ((matrix->right.x) * (scale));
    imageY = ((matrix->right.y) * (scale));
    imageZ = ((matrix->right.z) * (scale));

    scale = pointIn->y;
    imageX += ((matrix->up.x) * (scale));
    imageY += ((matrix->up.y) * (scale));
    imageZ += ((matrix->up.z) * (scale));

    scale = pointIn->z;
    imageX += ((matrix->at.x) * (scale));
    imageY += ((matrix->at.y) * (scale));
    imageZ += ((matrix->at.z) * (scale));

    /* FAKEMATCH (#1937): RwV3dAddMacro's brackets round each operand set VC6's load order */
    pointOut->x = ((imageX) + (matrix->pos.x));
    pointOut->y = ((imageY) + (matrix->pos.y));
    pointOut->z = ((imageZ) + (matrix->pos.z));

    return pointOut;
}

/* VectorMultVectors matches under VC6 with the count decremented before its test and each product written as the SDK's
 * RwV3dScaleMacro/RwV3dIncrementScaledMacro expand it, ((member) * (scale)): VC6 then loads each member and multiplies
 * by scale on the FPU stack, as the original does (FAKEMATCH #1937) */
static RwV3d *VectorMultVectors(RwV3d *pointsOut, const RwV3d *pointsIn, RwInt32 numPoints, const RwMatrix *matrix)
{
    RwV3d *cachedOut = pointsOut;

    while (--numPoints >= 0)
    {
        RwReal scale;
        RwReal imageX, imageY, imageZ;

        scale = pointsIn->x;
        /* FAKEMATCH (#1937): the SDK macros' brackets round each operand set VC6's load order */
        imageX = ((matrix->right.x) * (scale));
        imageY = ((matrix->right.y) * (scale));
        imageZ = ((matrix->right.z) * (scale));

        scale = pointsIn->y;
        imageX += ((matrix->up.x) * (scale));
        imageY += ((matrix->up.y) * (scale));
        imageZ += ((matrix->up.z) * (scale));

        scale = pointsIn->z;

        pointsOut->x = imageX + ((matrix->at.x) * (scale));
        pointsOut->y = imageY + ((matrix->at.y) * (scale));
        pointsOut->z = imageZ + ((matrix->at.z) * (scale));

        pointsIn++;
        pointsOut++;
    }

    return cachedOut;
}

static RwV3d *VectorMultVector(RwV3d *pointOut, const RwV3d *pointIn, const RwMatrix *matrix)
{
    RwReal scale;
    RwReal imageX;
    RwReal imageY;
    RwReal imageZ;

    scale = pointIn->x;
    /* FAKEMATCH (#1937): the SDK macros' brackets round each operand set VC6's load order */
    imageX = ((matrix->right.x) * (scale));
    imageY = ((matrix->right.y) * (scale));
    imageZ = ((matrix->right.z) * (scale));

    scale = pointIn->y;
    imageX += ((matrix->up.x) * (scale));
    imageY += ((matrix->up.y) * (scale));
    imageZ += ((matrix->up.z) * (scale));

    scale = pointIn->z;

    pointOut->x = imageX + ((matrix->at.x) * (scale));
    pointOut->y = imageY + ((matrix->at.y) * (scale));
    pointOut->z = imageZ + ((matrix->at.z) * (scale));

    return pointOut;
}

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

/* The test is length <= 0 (test ah, 41h; jp), where Android has !(length > 0) */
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

/* The test is length <= 0 (test ah, 41h; jp), where Android has !(length > 0) */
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
