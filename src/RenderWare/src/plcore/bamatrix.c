#include "bamatrix.h"
#include "baerr.h"

#include <math.h>

/* The SDK's own bamatrix.obj (rwcore.lib, stamped 48 build 9044) has the game's bytes for every function here, so where a
 * draft below differs, it's that compiler's code generation against cl 13's, as noted at each one. */

#define RWMATRIXGLOBAL(var) (RWPLUGINOFFSET(rwMatrixGlobals, RwEngineInstance, matrixModule.globalsOffset)->var)

static RwModuleInfo matrixModule;

static RwInt32 _rwMatrixFreeListBlockSize = 256;
static RwInt32 _rwMatrixFreeListPreallocBlocks = 1;

/* _rwMatrixSetMultFn to RwMatrixOptimize (7f12c0-7f189f) are this file's in Android, though config/functions.csv lists them
 * under baframe.cpp (#361). */

/* MatrixMultiply's a draft, so this is its label for the matching build */
void MatrixMultiply(RwMatrix *dstMat, const RwMatrix *matA, const RwMatrix *matB);

#ifdef NONMATCHING
/* VC6 log (rwl2, with #2254's operand-order lines): operand order. A leaf with the original's three pointer
   registers and no inlining; what differed is which operand of a product VC6 loads first, decided by rank: at.x's last
   product was [tv464] (matA->at.x, rank 1.0007) against [_matB$$1] (matB->right.x, 1.2007), so matB came first. One
   operand bracketed outranks the bare one (2.xxxx), and a greedy search over bracketing either operand of each of the
   36 products (first difference as late as possible, then fewest differing lines) took it from 22 lines by nd.py to 6,
   with the nine single-operand brackets below. Left: pos's middle products (matA->pos.y * matB->up.x/y/z) load
   matB->up first; bracketing any of them (26 combinations) makes it 10 to 16. The brackets would be FAKEMATCH-style
   (#1937) if it matched. */
/* (rw5a) A batched per-element search (six term orders, three groupings, each product bare, (a * b) or
   ((a) * (b)), operands swapped; 10368 forms for up.y alone) finds nothing below the 22 instructions below: up.y and
   up.z don't react to their own statement's form at all. */
/* 89 bytes differ, in which operand of each multiply the x87 code loads first. static in the SDK, but the matching
   functions here need its label. Still 89 under VC6 (#1832): the source's order of each sum's terms and of each
   product's operands, and bracketing the sums, give the same code; /G6, /Op, /Oa, /Ow, /Os and /Ox don't help.
   Bracketing each product and choosing each element's term order (a per-element search over orders, bracket shapes and
   operand swaps) takes it to 32 bytes, below: up.y and up.z still add the z product before the x one, at's x products
   load matB first and pos.y/pos.z keep their order */
void MatrixMultiply(RwMatrix *dstMat, const RwMatrix *matA, const RwMatrix *matB)
{
    dstMat->right.x = ((matA->right.x * matB->right.x) + (matA->right.z * matB->at.x)) + (matA->right.y * matB->up.x);
    dstMat->right.y = matA->right.x * matB->right.y + matA->right.y * matB->up.y + matA->right.z * matB->at.y;
    dstMat->right.z = matA->right.x * matB->right.z + matA->right.y * matB->up.z + matA->right.z * matB->at.z;
    dstMat->up.x = ((matA->up.x * matB->right.x) + (matA->up.z * matB->at.x)) + (matA->up.y * matB->up.x);
    dstMat->up.y = (((matA->up.x) * matB->right.y) + (matA->up.z * matB->at.y)) + (matA->up.y * matB->up.y);
    dstMat->up.z = (((matA->up.x) * matB->right.z) + (matA->up.z * matB->at.z)) + (matA->up.y * matB->up.z);
    dstMat->at.x = (((matA->at.y) * matB->up.x) + (matA->at.z * matB->at.x)) + (matA->at.x * matB->right.x);
    dstMat->at.y = ((matA->at.y * matB->up.y) + (matA->at.z * (matB->at.y))) + ((matA->at.x) * matB->right.y);
    dstMat->at.z = ((matA->at.y * matB->up.z) + (matA->at.z * (matB->at.z))) + ((matA->at.x) * matB->right.z);
    dstMat->pos.x = matB->pos.x + ((matA->pos.x * matB->right.x) + (matA->pos.y * matB->up.x) + (matA->pos.z * matB->at.x));
    dstMat->pos.y = matB->pos.y + ((matA->pos.x) * matB->right.y + matA->pos.y * matB->up.y + matA->pos.z * matB->at.y);
    dstMat->pos.z = matB->pos.z + ((matA->pos.x) * matB->right.z + matA->pos.y * matB->up.z + matA->pos.z * matB->at.z);
}
#endif

RwBool _rwMatrixSetMultFn(rwMatrixMultFn multMat)
{
    if (!multMat)
    {
        multMat = MatrixMultiply;
    }

    RWMATRIXGLOBAL(multMatrix) = multMat;

    return TRUE;
}

RwBool _rwMatrixSetOptimizations(RwInt32 optimizeFlags)
{
    RWMATRIXGLOBAL(matrixOptimizations) = optimizeFlags;

    return TRUE;
}

RwReal _rwMatrixDeterminant(const RwMatrix *matrix)
{
    RwReal result;
    const RwV3d *mx = &matrix->right;
    const RwV3d *my = &matrix->up;
    const RwV3d *mz = &matrix->at;
    RwV3d cross;

    RwV3dCrossProduct(&cross, my, mz);
    result = RwV3dDotProduct(&cross, mx);

    return result;
}

RwReal _rwMatrixOrthogonalError(const RwMatrix *matrix)
{
    RwReal result;
    const RwV3d *mx = &matrix->right;
    const RwV3d *my = &matrix->up;
    const RwV3d *mz = &matrix->at;
    RwV3d dot;

    dot.x = RwV3dDotProduct(my, mz);
    dot.y = RwV3dDotProduct(mz, mx);
    dot.z = RwV3dDotProduct(my, mx);
    result = RwV3dDotProduct(&dot, &dot);

    return result;
}

RwReal _rwMatrixNormalError(const RwMatrix *matrix)
{
    RwReal result;
    const RwV3d *x = &matrix->right;
    const RwV3d *y = &matrix->up;
    const RwV3d *z = &matrix->at;
    RwV3d dot;

    dot.x = RwV3dDotProduct(x, x) - ((RwReal)1);
    dot.y = RwV3dDotProduct(y, y) - ((RwReal)1);
    dot.z = RwV3dDotProduct(z, z) - ((RwReal)1);
    result = RwV3dDotProduct(&dot, &dot);

    return result;
}

#ifdef NONMATCHING
/* (rw3a, VC6) A per-line search of term orders and bracket shapes (every sum), brackets round lone operands,
   SDK-style bracketed products, and error vectors through RwV3dDotProduct didn't move it (42 instructions of 66). */
/* 82 bytes differ, in the order the error terms are loaded and summed */
RwReal _rwMatrixIdentityError(const RwMatrix *matrix)
{
    RwReal result;
    const RwV3d *mx = &matrix->right;
    const RwV3d *my = &matrix->up;
    const RwV3d *mz = &matrix->at;
    const RwV3d *mw = &matrix->pos;
    RwReal error_x;
    RwReal error_y;
    RwReal error_z;
    RwReal error_w;

    error_x = mx->x - ((RwReal)1);
    error_x = error_x * error_x + mx->y * mx->y + mx->z * mx->z;

    error_y = my->y - ((RwReal)1);
    error_y = my->x * my->x + error_y * error_y + my->z * my->z;

    error_z = mz->z - ((RwReal)1);
    error_z = error_z * error_z + (mz->x * mz->x + mz->y * mz->y);

    error_w = RwV3dDotProduct(mw, mw);

    result = error_x + error_y + error_z + error_w;

    return result;
}
#endif

void *_rwMatrixClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWMATRIXGLOBAL(matrixFreeList))
    {
        RwFreeListDestroy(RWMATRIXGLOBAL(matrixFreeList));
        RWMATRIXGLOBAL(matrixFreeList) = NULL;
    }

    matrixModule.numInstances--;

    return instance;
}

void RwMatrixSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwMatrixFreeListBlockSize = blockSize;
    _rwMatrixFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rwMatrixOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    static RwFreeList matrixFreeList;
    RwMatrixTolerance tolerance;

    matrixModule.globalsOffset = offset;

    RWMATRIXGLOBAL(matrixFreeList) =
        RwFreeListCreateAndPreallocateSpace(sizeof(RwMatrix), _rwMatrixFreeListBlockSize, rwMATRIXALIGNMENT,
                                            _rwMatrixFreeListPreallocBlocks, &matrixFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_MATRIX);
    if (!RWMATRIXGLOBAL(matrixFreeList))
    {
        return NULL;
    }

    RWMATRIXGLOBAL(matrixOptimizations) = rwMATRIXINTERNALIDENTITY;

    tolerance.Normal = 0.01f;
    tolerance.Orthogonal = 0.01f;
    tolerance.Identity = 0.01f;

    RWMATRIXGLOBAL(multMatrix) = MatrixMultiply;
    RWMATRIXGLOBAL(tolerance) = tolerance;

    matrixModule.numInstances++;

    return instance;
}

RwBool RwEngineGetMatrixTolerances(RwMatrixTolerance *const tolerance)
{
    *tolerance = RWMATRIXGLOBAL(tolerance);

    return TRUE;
}

RwBool RwEngineSetMatrixTolerances(const RwMatrixTolerance *const tolerance)
{
    RWMATRIXGLOBAL(tolerance) = *tolerance;

    return TRUE;
}

RwMatrix *RwMatrixOptimize(RwMatrix *matrix, const RwMatrixTolerance *tolerance)
{
    RwBool normal, orthogonal, identity;
    RwUInt32 flags;

    if (!tolerance)
    {
        tolerance = &RWMATRIXGLOBAL(tolerance);
    }

    normal = tolerance->Normal >= _rwMatrixNormalError(matrix);
    orthogonal = tolerance->Orthogonal >= _rwMatrixOrthogonalError(matrix);
    identity = normal && orthogonal && tolerance->Identity >= _rwMatrixIdentityError(matrix);

    flags = rwMatrixGetFlags(matrix);

    if (normal)
    {
        flags |= rwMATRIXTYPENORMAL;
    }
    else
    {
        flags &= ~rwMATRIXTYPENORMAL;
    }

    if (orthogonal)
    {
        flags |= rwMATRIXTYPEORTHOGONAL;
    }
    else
    {
        flags &= ~rwMATRIXTYPEORTHOGONAL;
    }

    if (identity)
    {
        flags |= rwMATRIXINTERNALIDENTITY;
    }
    else
    {
        flags &= ~rwMATRIXINTERNALIDENTITY;
    }

    rwMatrixSetFlags(matrix, flags);

    return matrix;
}

/* (rw3a, VC6) Only the frame is left (2 instructions by nd.py): the original gives rightRecip and upRecip slots of
   their own (0x3c frame) where VC6 puts them in shared/argument slots (0x34). length2 hoisted (shared or one per
   axis), the recips inline, Android's vInner/vOuter, the dots or recip at function level, pos copied at the end
   (much worse) didn't move it. */
/* 7f1930, which RwMatrixOrthoNormalize jumps to; a draft compiled in the matching build, though not linked, for that
 * call to reach it as a static. Closer with the
 * tests in the order the original has its branches (the three degenerate axes last, each test `and eax, 4100h; jne`)
 * and each fabs as `if (!(d >= 0)) d = -d` (`and eax, 100h; je`), but 0x13 bytes short: the original keeps two more
 * dwords of stack, the second product of the cross product's y loads the other operand first, and after the first
 * _rwInvSqrt it scales vpW's y and z as fld [mem], fmul st(1) and keeps them on the x87 stack for the second cross
 * product, where cl reloads them. */
static RwMatrix *MatrixOrthoNormalize(RwMatrix *dst, const RwMatrix *src)
{
    RwV3d right, up, at, pos;
    RwV3d *vpU, *vpV, *vpW;
    RwReal recip;
    RwReal rightRecip, upRecip, atRecip;

    right = src->right;
    up = src->up;
    at = src->at;
    pos = src->pos;

    {
        RwReal length2 = RwV3dDotProduct(&right, &right);
        rightRecip = _rwInvSqrt(length2);
        RwV3dScale(&right, &right, rightRecip);
    }
    {
        RwReal length2 = RwV3dDotProduct(&up, &up);
        upRecip = _rwInvSqrt(length2);
        RwV3dScale(&up, &up, upRecip);
    }
    {
        RwReal length2 = RwV3dDotProduct(&at, &at);
        atRecip = _rwInvSqrt(length2);
        RwV3dScale(&at, &at, atRecip);
    }

    if (rightRecip > 0)
    {
        if (upRecip > 0)
        {
            if (atRecip > 0)
            {
                RwReal dotUA = RwV3dDotProduct(&up, &at);
                RwReal dotRA;
                RwReal dotRU;

                if (!(dotUA >= 0))
                    dotUA = -dotUA;
                dotRA = RwV3dDotProduct(&right, &at);
                if (!(dotRA >= 0))
                    dotRA = -dotRA;
                dotRU = RwV3dDotProduct(&right, &up);
                if (!(dotRU >= 0))
                    dotRU = -dotRU;

                if (dotUA < dotRA)
                {
                    if (dotUA < dotRU)
                    {
                        vpU = &up;
                        vpV = &at;
                        vpW = &right;
                    }
                    else
                    {
                        vpU = &right;
                        vpV = &up;
                        vpW = &at;
                    }
                }
                else
                {
                    if (dotRA < dotRU)
                    {
                        vpU = &at;
                        vpV = &right;
                        vpW = &up;
                    }
                    else
                    {
                        vpU = &right;
                        vpV = &up;
                        vpW = &at;
                    }
                }
            }
            else
            {
                vpU = &right;
                vpV = &up;
                vpW = &at;
            }
        }
        else
        {
            vpU = &at;
            vpV = &right;
            vpW = &up;
        }
    }
    else
    {
        vpU = &up;
        vpV = &at;
        vpW = &right;
    }

    RwV3dCrossProduct(vpW, vpU, vpV);
    {
        RwReal length2 = RwV3dDotProduct(vpW, vpW);
        recip = _rwInvSqrt(length2);
        RwV3dScale(vpW, vpW, recip);
    }

    RwV3dCrossProduct(vpV, vpW, vpU);
    {
        RwReal length2 = RwV3dDotProduct(vpV, vpV);
        recip = _rwInvSqrt(length2);
        RwV3dScale(vpV, vpV, recip);
    }

    dst->right = right;
    dst->up = up;
    dst->at = at;
    dst->pos = pos;
    rwMatrixSetFlags(dst, (rwMatrixGetFlags(dst) & ~(rwMATRIXTYPEMASK | rwMATRIXINTERNALIDENTITY)) |
                              rwMATRIXTYPEORTHONORMAL);

    return dst;
}

static RwMatrix *MatrixInvertOrthoNormalized(RwMatrix *dst, const RwMatrix *src)
{
    dst->right.x = src->right.x;
    dst->right.y = src->up.x;
    dst->right.z = src->at.x;
    dst->up.x = src->right.y;
    dst->up.y = src->up.y;
    dst->up.z = src->at.y;
    dst->at.x = src->right.z;
    dst->at.y = src->up.z;
    dst->at.z = src->at.z;

    dst->pos.x = -RwV3dDotProduct(&src->pos, &src->right);
    dst->pos.y = -RwV3dDotProduct(&src->pos, &src->up);
    dst->pos.z = -RwV3dDotProduct(&src->pos, &src->at);

    rwMatrixSetFlags(dst, rwMATRIXTYPEORTHONORMAL);

    return dst;
}

/* (rw1) With the 3x3 part as rwplcore.h's rwMat03Inv (rows of dst and src, in order), 7 instructions of 125 are left
 * (13 before), all in the position's products: pos.y's middle product loads its operands the other way round, and the
 * original sums pos.z's terms y, x, z where this does z, y, x (pos.x's and pos.y's are z, y, x on both sides). Every
 * order and bracketing of each product in pos.y's and pos.z's line (64 each), and Android's plain lines (20), don't do
 * better than the lines here.
 * Draft, compiled in the matching build because RwMatrixQueryRotate (which inlines MatrixQueryRotate) only matches with
 * it defined above. The original loads the other operand first in most products (fld at.z, fmul up.y where this has fld up.y,
 * fmul at.z), keeps the determinant in its argument slot (esp + 8) rather than a frame of its own, and sums the
 * determinant and the position's products in another order. Under VC6 (#1832) the determinant's terms in any order
 * give the same code, and writing the cross products' operands the other way round moves only some of them.
 * (rw3a) With each product's operands bracketed as an SDK macro writes them, ((a) * (b)), and a per-product search of
 * forms (bare, one side bracketed, swapped), 12 instructions of 125 are left (45 bare): three products of the first
 * rows still load the other operand first and the position's z terms come in another order. */
static RwMatrix *MatrixInvertGeneric(RwMatrix *dst, const RwMatrix *src)
{
    rwMat03Inv(dst->right.x, dst->right.y, dst->right.z,
               dst->up.x, dst->up.y, dst->up.z,
               dst->at.x, dst->at.y, dst->at.z,
               src->right.x, src->right.y, src->right.z,
               src->up.x, src->up.y, src->up.z,
               src->at.x, src->at.y, src->at.z);

    dst->pos.x = -(((src->pos.x) * (dst->right.x)) + ((src->pos.y) * (dst->up.x)) + ((src->pos.z) * (dst->at.x)));
    dst->pos.y = -(((src->pos.x) * (dst->right.y)) + ((src->pos.y) * (dst->up.y)) + ((src->pos.z) * (dst->at.y)));
    dst->pos.z = -(src->pos.x * dst->right.z + src->pos.y * dst->up.z + ((src->pos.z) * (dst->at.z)));

    rwMatrixSetFlags(dst, 0);

    return dst;
}

static const RwMatrix *MatrixQueryRotateDegenerateUnitAxis(const RwMatrix *matrix, RwV3d *unitAxis)
{
    RwV3d vTwoSinThetaAxis;
    RwReal recip;

    if (matrix->right.x > matrix->up.y)
    {
        if (matrix->right.x > matrix->at.z)
        {
            vTwoSinThetaAxis.x = matrix->right.x + ((RwReal)1);
            vTwoSinThetaAxis.x = vTwoSinThetaAxis.x * ((RwReal)2);
            vTwoSinThetaAxis.y = matrix->right.y + matrix->up.x;
            vTwoSinThetaAxis.z = matrix->right.z + matrix->at.x;
        }
        else
        {
            vTwoSinThetaAxis.z = matrix->at.z + ((RwReal)1);
            vTwoSinThetaAxis.z = vTwoSinThetaAxis.z * ((RwReal)2);
            vTwoSinThetaAxis.x = matrix->at.x + matrix->right.z;
            vTwoSinThetaAxis.y = matrix->at.y + matrix->up.z;
        }
    }
    else
    {
        if (matrix->up.y > matrix->at.z)
        {
            vTwoSinThetaAxis.y = matrix->up.y + ((RwReal)1);
            vTwoSinThetaAxis.y = vTwoSinThetaAxis.y * ((RwReal)2);
            vTwoSinThetaAxis.z = matrix->up.z + matrix->at.y;
            vTwoSinThetaAxis.x = matrix->up.x + matrix->right.y;
        }
        else
        {
            vTwoSinThetaAxis.z = matrix->at.z + ((RwReal)1);
            vTwoSinThetaAxis.z = vTwoSinThetaAxis.z * ((RwReal)2);
            vTwoSinThetaAxis.x = matrix->at.x + matrix->right.z;
            vTwoSinThetaAxis.y = matrix->at.y + matrix->up.z;
        }
    }

    {
        RwReal length2 = RwV3dDotProduct(&vTwoSinThetaAxis, &vTwoSinThetaAxis);
        recip = _rwInvSqrt(length2);
    }

    RwV3dScale(unitAxis, &vTwoSinThetaAxis, recip);

    return matrix;
}

/* PC subtracts the matrix from the identity with RwV3dSub, and divides the angle by rwPI / 180: the original's
 * constant is that reciprocal folded at full precision, 0x42652ee1, where 180 / rwPI gives 0x42652ee0 */
static const RwMatrix *MatrixQueryRotate(const RwMatrix *matrix, RwV3d *unitAxis, RwReal *angle, RwV3d *center)
{
    RwReal nTwoCosTheta, nTwoSinTheta;
    RwV3d vTwoSinThetaAxis;
    RwReal nRadians;
    RwMatrix mISubMat;
    RwMatrix mISubMatInverse;

    rwMatrixInitialize(&mISubMat, rwMATRIXTYPENORMAL);
    rwMatrixInitialize(&mISubMatInverse, rwMATRIXTYPENORMAL);

    nTwoCosTheta = matrix->right.x + matrix->up.y + matrix->at.z - ((RwReal)1);
    vTwoSinThetaAxis.x = matrix->up.z - matrix->at.y;
    vTwoSinThetaAxis.y = matrix->at.x - matrix->right.z;
    vTwoSinThetaAxis.z = matrix->right.y - matrix->up.x;
    nTwoSinTheta = RwV3dLength(&vTwoSinThetaAxis);

    if (nTwoSinTheta > ((RwReal)0))
    {
        const RwReal recipLength = ((RwReal)1) / nTwoSinTheta;

        unitAxis->x = recipLength * vTwoSinThetaAxis.x;
        unitAxis->y = recipLength * vTwoSinThetaAxis.y;
        unitAxis->z = recipLength * vTwoSinThetaAxis.z;
    }
    else
    {
        unitAxis->x = ((RwReal)0);
        unitAxis->y = ((RwReal)0);
        unitAxis->z = ((RwReal)0);
    }

    nRadians = (RwReal)atan2(nTwoSinTheta, nTwoCosTheta);
    *angle = nRadians / (rwPI / ((RwReal)180));

    /* PC tests the sine first, where Android tests the cosine first */
    if ((nTwoSinTheta <= ((RwReal)0.01)) && (nTwoCosTheta <= ((RwReal)0)))
    {
        MatrixQueryRotateDegenerateUnitAxis(matrix, unitAxis);
    }

    RwMatrixSetIdentityMacro(&mISubMat);
    RwV3dSub(&mISubMat.right, &mISubMat.right, &matrix->right);
    RwV3dSub(&mISubMat.up, &mISubMat.up, &matrix->up);
    RwV3dSub(&mISubMat.at, &mISubMat.at, &matrix->at);
    /* PC reads mISubMatInverse's flags back and clears rwMATRIXINTERNALIDENTITY from them (and eax, 0xfffdffff), then
     * stores that in both, where Android sets both to rwMATRIXTYPENORMAL */
    rwMatrixSetFlags(&mISubMat, rwMatrixGetFlags(&mISubMatInverse) & ~rwMATRIXINTERNALIDENTITY);
    rwMatrixSetFlags(&mISubMatInverse, rwMatrixGetFlags(&mISubMat));

    MatrixInvertGeneric(&mISubMatInverse, &mISubMat);

    *center = mISubMatInverse.pos;
    RwV3dIncrementScaledMacro(center, &mISubMatInverse.right, matrix->pos.x);
    RwV3dIncrementScaledMacro(center, &mISubMatInverse.up, matrix->pos.y);
    RwV3dIncrementScaledMacro(center, &mISubMatInverse.at, matrix->pos.z);

    return matrix;
}

RwMatrix *RwMatrixUpdate(RwMatrix *matrix)
{
    rwMatrixSetFlags(matrix, rwMatrixGetFlags(matrix) & ~(rwMATRIXINTERNALIDENTITY | rwMATRIXTYPEORTHONORMAL));

    return matrix;
}

/* PC's skips the multiply when either matrix is flagged as the identity (and the engine optimises for it), copying the
 * other, where Android's always multiplies. */
RwMatrix *RwMatrixMultiply(RwMatrix *dst, const RwMatrix *src1, const RwMatrix *src2)
{
    const RwInt32 matrixIn1Flags = rwMatrixGetFlags(src1);
    const RwInt32 matrixIn2Flags = rwMatrixGetFlags(src2);
    const RwInt32 identityOptimization = RWMATRIXGLOBAL(matrixOptimizations) & rwMATRIXINTERNALIDENTITY;

    if (matrixIn1Flags & identityOptimization)
    {
        RwMatrixCopy(dst, src2);
        return dst;
    }

    if (matrixIn2Flags & identityOptimization)
    {
        RwMatrixCopy(dst, src1);
        return dst;
    }

    RWMATRIXGLOBAL(multMatrix)(dst, src1, src2);
    rwMatrixSetFlags(dst, matrixIn2Flags & matrixIn1Flags);

    return dst;
}

RwMatrix *RwMatrixOrthoNormalize(RwMatrix *dst, const RwMatrix *src)
{
    return MatrixOrthoNormalize(dst, src);
}

#ifdef NONMATCHING
/* (rw6b) With the position's three stores and the flags at every pair of places among the axis statements (17550
 * variants, chained either way, z-y-x, rwMatrixInitialize), the best is 3 instructions closer (position first, flags
 * after up.x: the flags store lands right) but the switch's combineOp load still comes one x87 latency slot late.
 * Deleting later axis statements moves the integer block later: VC6 places it from the block's end, not by source. */
/* Under VC6, 13 instructions off by nd.py (279 bytes before): each concatenation returns after its copy (the original
 * gives each its own epilogue), and vLeading's and vCrossed's products are written with each operand bracketed, as an
 * SDK macro expands them, which gives every float instruction of the original (rw3a; bare, 20 off). Left: the
 * original schedules mRotate's zero position, its flags and the switch's load of combineOp in among the axis stores,
 * where VC6 leaves them after: the four statements anywhere from the function's top to after the axes, the flags
 * apart, the position chained or with 0.0f didn't move them. */
RwMatrix *RwMatrixRotateOneMinusCosineSine(RwMatrix *matrix, const RwV3d *unitAxis, RwReal oneMinusCosine, RwReal sine,
                                           RwOpCombineType combineOp)
{
    RwMatrix mRotate;
    RwMatrix mLocal;
    RwV3d vLeading;
    RwV3d vScaled;
    RwV3d vCrossed;

    vLeading.x = ((RwReal)1) - ((unitAxis->x) * (unitAxis->x));
    vLeading.y = ((RwReal)1) - ((unitAxis->y) * (unitAxis->y));
    vLeading.z = ((RwReal)1) - ((unitAxis->z) * (unitAxis->z));
    RwV3dScale(&vLeading, &vLeading, oneMinusCosine);
    vCrossed.x = ((unitAxis->y) * (unitAxis->z));
    vCrossed.y = ((unitAxis->z) * (unitAxis->x));
    vCrossed.z = ((unitAxis->x) * (unitAxis->y));
    RwV3dScale(&vCrossed, &vCrossed, oneMinusCosine);
    RwV3dScale(&vScaled, unitAxis, sine);

    mRotate.right.x = ((RwReal)1) - vLeading.x;
    mRotate.right.y = vCrossed.z + vScaled.z;
    mRotate.right.z = vCrossed.y - vScaled.y;

    mRotate.up.x = vCrossed.z - vScaled.z;
    mRotate.up.y = ((RwReal)1) - vLeading.y;
    mRotate.up.z = vScaled.x + vCrossed.x;

    mRotate.at.x = vScaled.y + vCrossed.y;
    mRotate.at.y = vCrossed.x - vScaled.x;
    mRotate.at.z = ((RwReal)1) - vLeading.z;

    mRotate.pos.x = ((RwReal)0);
    mRotate.pos.y = ((RwReal)0);
    mRotate.pos.z = ((RwReal)0);
    rwMatrixSetFlags(&mRotate, rwMATRIXTYPEORTHONORMAL);

    switch (combineOp)
    {
    case rwCOMBINEREPLACE:
        RwMatrixCopy(matrix, &mRotate);
        break;
    case rwCOMBINEPRECONCAT:
        RwMatrixMultiply(&mLocal, &mRotate, matrix);
        RwMatrixCopy(matrix, &mLocal);
        return matrix;
    case rwCOMBINEPOSTCONCAT:
        RwMatrixMultiply(&mLocal, matrix, &mRotate);
        RwMatrixCopy(matrix, &mLocal);
        return matrix;
    default:
        RWERRORCORE((E_RW_BADPARAM, "Invalid combination type"));
        return NULL;
    }

    return matrix;
}
#endif

RwMatrix *RwMatrixRotate(RwMatrix *matrix, const RwV3d *axis, RwReal angle, RwOpCombineType combineOp)
{
    RwV3d unitAxis;
    RwReal sinVal, oneMinusCosVal;
    RwReal radians;
    RwReal recip;

    radians = angle * (rwPI / ((RwReal)180));

    {
        RwReal length2 = RwV3dDotProduct(axis, axis);
        recip = _rwInvSqrt(length2);
    }

    RwV3dScale(&unitAxis, axis, recip);

    sinVal = (RwReal)sin(radians);
    oneMinusCosVal = ((RwReal)1) - (RwReal)cos(radians);

    RwMatrixRotateOneMinusCosineSine(matrix, &unitAxis, oneMinusCosVal, sinVal, combineOp);

    return matrix;
}

/* Matches under VC6 with a return after each inversion; the inlined MatrixInvertOrthoNormalized takes its position
 * from RwV3dDotProduct (the SDK macro's brackets set the products' load order) */
RwMatrix *RwMatrixInvert(RwMatrix *dst, const RwMatrix *src)
{
    if (rwMatrixGetFlags(src) & RWMATRIXGLOBAL(matrixOptimizations) & rwMATRIXINTERNALIDENTITY)
    {
        RwMatrixCopy(dst, src);
        return dst;
    }

    if (rwMatrixTestFlags(src, rwMATRIXTYPEMASK) == rwMATRIXTYPEORTHONORMAL)
    {
        MatrixInvertOrthoNormalized(dst, src);
        return dst;
    }

    MatrixInvertGeneric(dst, src);
    return dst;
}


/* rwCOMBINEPRECONCAT is RwV3dScale; rwCOMBINEPOSTCONCAT's products are bracketed as a macro would give them, which steers
 * which operand VC6 loads first */
RwMatrix *RwMatrixScale(RwMatrix *matrix, const RwV3d *scale, RwOpCombineType combineOp)
{
    switch (combineOp)
    {
    case rwCOMBINEREPLACE:
        RwMatrixSetIdentityMacro(matrix);
        matrix->right.x = scale->x;
        matrix->up.y = scale->y;
        matrix->at.z = scale->z;
        break;
    case rwCOMBINEPRECONCAT:
        RwV3dScale(&matrix->right, &matrix->right, scale->x);
        RwV3dScale(&matrix->up, &matrix->up, scale->y);
        RwV3dScale(&matrix->at, &matrix->at, scale->z);
        break;
    case rwCOMBINEPOSTCONCAT:
        matrix->right.x = ((matrix->right.x) * (scale->x));
        matrix->right.y = ((matrix->right.y) * (scale->y));
        matrix->right.z = ((matrix->right.z) * (scale->z));
        matrix->up.x = ((matrix->up.x) * (scale->x));
        matrix->up.y = ((matrix->up.y) * (scale->y));
        matrix->up.z = ((matrix->up.z) * (scale->z));
        matrix->at.x = ((matrix->at.x) * (scale->x));
        matrix->at.y = ((matrix->at.y) * (scale->y));
        matrix->at.z = ((matrix->at.z) * (scale->z));
        matrix->pos.x = ((matrix->pos.x) * (scale->x));
        matrix->pos.y = ((matrix->pos.y) * (scale->y));
        matrix->pos.z = ((matrix->pos.z) * (scale->z));
        break;
    default:
        RWERRORCORE((E_RW_BADPARAM, "Invalid combination type"));
        matrix = NULL;
        break;
    }

    rwMatrixSetFlags(matrix, rwMatrixGetFlags(matrix) & ~(rwMATRIXTYPEORTHONORMAL | rwMATRIXINTERNALIDENTITY));

    return matrix;
}

/* The up and at products are summed first, and rwCOMBINEPOSTCONCAT is the SDK's RwV3dAddMacro (Android writes both
 * out flat, which VC6 schedules otherwise) */
RwMatrix *RwMatrixTranslate(RwMatrix *matrix, const RwV3d *translation, RwOpCombineType combineOp)
{
    switch (combineOp)
    {
    case rwCOMBINEREPLACE:
        RwMatrixSetIdentityMacro(matrix);
        matrix->pos.x = translation->x;
        matrix->pos.y = translation->y;
        matrix->pos.z = translation->z;
        break;
    case rwCOMBINEPRECONCAT:
        matrix->pos.x +=
            translation->x * matrix->right.x + (translation->y * matrix->up.x + translation->z * matrix->at.x);
        matrix->pos.y +=
            translation->x * matrix->right.y + (translation->y * matrix->up.y + translation->z * matrix->at.y);
        matrix->pos.z +=
            translation->x * matrix->right.z + (translation->y * matrix->up.z + translation->z * matrix->at.z);
        break;
    case rwCOMBINEPOSTCONCAT:
        RwV3dAddMacro(&matrix->pos, &matrix->pos, translation);
        break;
    default:
        RWERRORCORE((E_RW_BADPARAM, "Invalid combination type"));
        matrix = NULL;
        break;
    }

    rwMatrixSetFlags(matrix, rwMatrixGetFlags(matrix) & ~rwMATRIXINTERNALIDENTITY);

    return matrix;
}

RwMatrix *RwMatrixTransform(RwMatrix *matrix, const RwMatrix *transform, RwOpCombineType combineOp)
{
    switch (combineOp)
    {
    case rwCOMBINEREPLACE:
        RwMatrixCopy(matrix, transform);
        break;
    case rwCOMBINEPRECONCAT:
    {
        RwMatrix mTmp;

        RwMatrixMultiply(&mTmp, transform, matrix);
        RwMatrixCopy(matrix, &mTmp);
        break;
    }
    case rwCOMBINEPOSTCONCAT:
    {
        RwMatrix mTmp;

        RwMatrixMultiply(&mTmp, matrix, transform);
        RwMatrixCopy(matrix, &mTmp);
        break;
    }
    default:
        RWERRORCORE((E_RW_BADPARAM, "Invalid combination type"));
        matrix = NULL;
        break;
    }

    return matrix;
}

/* MatrixQueryRotate inlined; VC6 only gives the original's code with MatrixInvertGeneric defined above */
const RwMatrix *RwMatrixQueryRotate(const RwMatrix *matrix, RwV3d *unitAxis, RwReal *angle, RwV3d *center)
{
    MatrixQueryRotate(matrix, unitAxis, angle, center);

    return matrix;
}

RwBool RwMatrixDestroy(RwMatrix *matrix)
{
    RwFreeListFree(RWMATRIXGLOBAL(matrixFreeList), matrix);

    return TRUE;
}

RwMatrix *RwMatrixCreate(void)
{
    RwMatrix *matrix;

    matrix = (RwMatrix *)RwFreeListAlloc(RWMATRIXGLOBAL(matrixFreeList), rwMEMHINTDUR_EVENT | rwID_MATRIX);
    if (matrix)
    {
        rwMatrixInitialize(matrix, rwMATRIXTYPEORTHONORMAL);
        RwMatrixSetIdentityMacro(matrix);
    }

    return matrix;
}
