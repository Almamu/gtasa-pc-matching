/* Direct3D 9 first, so that rwcore.h gives the driver's macros */
#include "../../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>
#include <rphanim.h>

#include "../skin.h"
#include "skind3d9.h"

/* x86matbl.obj */
RwMatrix *_rpSkinPrepareAtomicMatrix(RpAtomic *atomic, RpSkin *skin, RpHAnimHierarchy *hierarchy);

/* still in asm here */
void _rwD3D9MatrixMultiplyTranspose(D3DMATRIX *dstMat, const RwMatrix *matA, const RwMatrix *matB);

/* The skin plugin's D3D9 bone matrices and generic (C) vertex blending (the SDK's plugin/skin2/d3d9/skind3d9generic.obj
   in rpskin.lib, stamped 48 build 9044, which has the game's bytes). Android's x86matbl.cpp has the generic blend for
   its own driver, so only the names and signatures come from the SDK, and the bodies come from the asm. The matrices
   the vertex shaders are given are D3D ones, transposed: three rows of four, a row per output coordinate */

/* Each product bracketed: VC6 orders the terms of the sums as the original does only then */
void
_rwD3D9MatrixMultiplyTranspose(D3DMATRIX *dstMat, const RwMatrix *matA, const RwMatrix *matB)
{
    dstMat->_11 = (matA->right.x * matB->right.x) + (matA->right.y * matB->up.x) + (matA->right.z * matB->at.x);
    dstMat->_21 = (matA->right.x * matB->right.y) + (matA->right.y * matB->up.y) + (matA->right.z * matB->at.y);
    dstMat->_31 = (matA->right.x * matB->right.z) + (matA->right.y * matB->up.z) + (matA->right.z * matB->at.z);

    dstMat->_12 = (matA->up.x * matB->right.x) + (matA->up.y * matB->up.x) + (matA->up.z * matB->at.x);
    dstMat->_22 = (matA->up.x * matB->right.y) + (matA->up.y * matB->up.y) + (matA->up.z * matB->at.y);
    dstMat->_32 = (matA->up.x * matB->right.z) + (matA->up.y * matB->up.z) + (matA->up.z * matB->at.z);

    dstMat->_13 = (matA->at.x * matB->right.x) + (matA->at.y * matB->up.x) + (matA->at.z * matB->at.x);
    dstMat->_23 = (matA->at.x * matB->right.y) + (matA->at.y * matB->up.y) + (matA->at.z * matB->at.y);
    dstMat->_33 = (matA->at.x * matB->right.z) + (matA->at.y * matB->up.z) + (matA->at.z * matB->at.z);

    dstMat->_14 = (matA->pos.x * matB->right.x) + (matA->pos.y * matB->up.x) + (matA->pos.z * matB->at.x) + matB->pos.x;
    dstMat->_24 = (matA->pos.x * matB->right.y) + (matA->pos.y * matB->up.y) + (matA->pos.z * matB->at.y) + matB->pos.y;
    dstMat->_34 = (matA->pos.x * matB->right.z) + (matA->pos.y * matB->up.z) + (matA->pos.z * matB->at.z) + matB->pos.z;
}

void
_rwD3D9MatrixCopyTranspose(D3DMATRIX *dstMat, const RwMatrix *mat)
{
    dstMat->_11 = mat->right.x;
    dstMat->_21 = mat->right.y;
    dstMat->_31 = mat->right.z;

    dstMat->_12 = mat->up.x;
    dstMat->_22 = mat->up.y;
    dstMat->_32 = mat->up.z;

    dstMat->_13 = mat->at.x;
    dstMat->_23 = mat->at.y;
    dstMat->_33 = mat->at.z;

    dstMat->_14 = mat->pos.x;
    dstMat->_24 = mat->pos.y;
    dstMat->_34 = mat->pos.z;
}

/* A point and a normal through a transposed bone matrix, each sum unbracketed (a bracket round a whole sum is a
   paren node to VC6's scheduler). FAKEMATCH (#2762): the brackets and the volatile reads in
   these four macros. VC6 orders each sum's terms and each product's operands by its address temporaries' ranks, not by
   the source; these texts, one per line and the same at all five places the general blend uses them, were found by
   compiling every bracketing, operand order and term order (and, for the normals, which operands are read through a
   volatile) against rpskin.lib's object */
/* unbracketed, as a bracket round it changes the order */
#define D3D9SKINVOLATILE(_x) *(volatile const RwReal *)&(_x)

#define D3D9SKINPOINTX(_in, _m) ((_m)->_11 * (_in)->x) + (_m)->_12 * (_in)->y + ((_m)->_13 * (_in)->z) + (_m)->_14
#define D3D9SKINPOINTY(_in, _m) ((_m)->_21 * (_in)->x) + (_m)->_22 * (_in)->y + (_m)->_23 * (_in)->z + (_m)->_24
#define D3D9SKINPOINTZ(_in, _m) ((_m)->_31 * (_in)->x) + ((_m)->_32) * ((_in)->y) + (_m)->_33 * (_in)->z + (_m)->_34

#define D3D9SKINNORMALX(_in, _m)                                                                                       \
    (D3D9SKINVOLATILE((_m)->_11) * (_in)->x) + ((_m)->_12 * D3D9SKINVOLATILE((_in)->y)) +                              \
        (_m)->_13 * D3D9SKINVOLATILE((_in)->z)
#define D3D9SKINNORMALY(_in, _m) (_m)->_21 * (_in)->x + (_m)->_22 * ((_in)->y) + (_m)->_23 * ((_in)->z)
#define D3D9SKINNORMALZ(_in, _m)                                                                                       \
    (_m)->_31 * D3D9SKINVOLATILE((_in)->x) + ((_m)->_32 * D3D9SKINVOLATILE((_in)->y)) +                                \
        (_m)->_33 * D3D9SKINVOLATILE((_in)->z)

#define D3D9SKINBLENDPOINT(_out, _in, _m)                                                                              \
    (_out)->x = D3D9SKINPOINTX(_in, _m);                                                                               \
    (_out)->y = D3D9SKINPOINTY(_in, _m);                                                                               \
    (_out)->z = D3D9SKINPOINTZ(_in, _m)

#define D3D9SKINBLENDNORMAL(_out, _in, _m)                                                                             \
    (_out)->x = D3D9SKINNORMALX(_in, _m);                                                                              \
    (_out)->y = D3D9SKINNORMALY(_in, _m);                                                                              \
    (_out)->z = D3D9SKINNORMALZ(_in, _m)

/* A weight compared by its bits: positive floats order as their bits do */
#define WEIGHTBITS(_w) (*(const RwInt32 *)&(_w))

/* 1.0f's bits */
#define WEIGHTONEBITS 0x3f800000

/* A point and a normal through a transposed bone matrix, scaled by a weight, set or added to a sum */
#define D3D9SKINWEIGHTPOINT(_out, _op, _in, _m, _w)                                                                    \
    (_out).x _op (D3D9SKINPOINTX(_in, _m)) * (_w);                                                                       \
    (_out).y _op (D3D9SKINPOINTY(_in, _m)) * (_w);                                                                       \
    (_out).z _op (D3D9SKINPOINTZ(_in, _m)) * (_w)

#define D3D9SKINWEIGHTNORMAL(_out, _op, _in, _m, _w)                                                                   \
    (_out).x _op (D3D9SKINNORMALX(_in, _m)) * (_w);                                                                      \
    (_out).y _op (D3D9SKINNORMALY(_in, _m)) * (_w);                                                                      \
    (_out).z _op (D3D9SKINNORMALZ(_in, _m)) * (_w)

/* The flow is the original's: a vertex whose first weight is 1 goes through its first bone alone, and the third and
   fourth bones only count when their weights are over 0. As in Android's x86matbl.cpp, the weights are read through
   &matrixWeightsMap[i] and the weighted arm tests originalNormals (the SDK object's tests read the register its
   products read through); the one-bone arm and the last store test normals, as the object's do. The sums' text is the
   macros' (FAKEMATCH #2762, above). Earlier notes (rword, tri4): the term and operand orders don't follow the source */
void
_rpD3D9SkinGenericMatrixBlend(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                              const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray, RwUInt8 *vertices,
                              const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                              RwUInt32 stride)
{
    RwInt32 i;

    for (i = 0; i < numVertices; i++)
    {
        const RwUInt32 matrixIndices = matrixIndexMap[i];
        const RwMatrixWeights *matrixWeights = &matrixWeightsMap[i];
        const D3DMATRIX *matrix = &matrixArray[matrixIndices & 0xff];

        if (WEIGHTBITS(matrixWeights->w0) >= WEIGHTONEBITS)
        {
            D3D9SKINBLENDPOINT((RwV3d *)vertices, originalVertices, matrix);
            vertices += stride;
            originalVertices++;

            if (normals)
            {
                D3D9SKINBLENDNORMAL((RwV3d *)normals, originalNormals, matrix);
                normals += stride;
                originalNormals++;
            }
        }
        else
        {
            RwV3d vertex;
            RwV3d normal;

            D3D9SKINWEIGHTPOINT(vertex, =, originalVertices, matrix, matrixWeights->w0);

            if (originalNormals)
            {
                D3D9SKINWEIGHTNORMAL(normal, =, originalNormals, matrix, matrixWeights->w0);
            }

            matrix = &matrixArray[(matrixIndices >> 8) & 0xff];

            D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeights->w1);

            if (originalNormals)
            {
                D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeights->w1);
            }

            if (WEIGHTBITS(matrixWeights->w2) > 0)
            {
                matrix = &matrixArray[(matrixIndices >> 16) & 0xff];

                D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeights->w2);

                if (originalNormals)
                {
                    D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeights->w2);
                }

                if (WEIGHTBITS(matrixWeights->w3) > 0)
                {
                    matrix = &matrixArray[matrixIndices >> 24];

                    D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeights->w3);

                    if (originalNormals)
                    {
                        D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeights->w3);
                    }
                }
            }

            *(RwV3d *)vertices = vertex;
            vertices += stride;
            originalVertices++;

            if (normals)
            {
                *(RwV3d *)normals = normal;
                normals += stride;
                originalNormals++;
            }
        }

    }
}

/* The matrix index read into its own local first, as the general blend reads matrixIndices (and Android's): only
   then does vertices' priority pass originalNormals' (VC6's colour log: 164 against 176 with the index read inline),
   which gives the SDK object's registers (vertices in edx, originalNormals in esi). The sums are bracketed as in
   Blend1Matrix, found the same way (#2715) */
void
_rpD3D9SkinGenericMatrixBlend1Weight(RwInt32 numVertices, const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray,
                                     RwUInt8 *vertices, const RwV3d *originalVertices, RwUInt8 *normals,
                                     const RwV3d *originalNormals, RwUInt32 stride)
{
    do
    {
        const RwUInt32 matrixIndices = *matrixIndexMap++;
        const D3DMATRIX *matrix = &matrixArray[matrixIndices & 0xff];

        /* FAKEMATCH (#2715): every bracket in these six sums, and the volatile read in the normal's y */
        ((RwV3d *)vertices)->x = matrix->_11 * originalVertices->x + (matrix->_12 * originalVertices->y) +
                                 (matrix->_13 * originalVertices->z) + matrix->_14;
        ((RwV3d *)vertices)->y = ((matrix->_21 * originalVertices->x)) + (matrix->_22) * (originalVertices->y) +
                                 matrix->_23 * originalVertices->z + matrix->_24;
        ((RwV3d *)vertices)->z = matrix->_31 * originalVertices->x + (matrix->_32 * originalVertices->y) +
                                 matrix->_33 * (originalVertices->z) + matrix->_34;
        vertices += stride;
        originalVertices++;

        if (normals)
        {
            ((RwV3d *)normals)->x = matrix->_11 * originalNormals->x + ((matrix->_12 * originalNormals->y)) +
                                    matrix->_13 * originalNormals->z;
            ((RwV3d *)normals)->y = matrix->_21 * *(volatile const RwReal *)&originalNormals->x +
                                    (matrix->_22 * originalNormals->y) + matrix->_23 * originalNormals->z;
            ((RwV3d *)normals)->z = matrix->_31 * originalNormals->x + matrix->_32 * originalNormals->y +
                                    matrix->_33 * originalNormals->z;
            normals += stride;
            originalNormals++;
        }
    } while (--numVertices);
}

/* Each sum written out here with brackets that change nothing in C: VC6 sorts a sum's terms and a product's operands
   by its address temporaries' ranks ([tv<n>+0], n mod 4, VC6's commute log), and the brackets only move which
   temporary each read gets. The form was found by compiling every bracketing and order of each line against
   rpskin.lib's skind3d9generic.obj (= the exe) and keeping the fewest brackets that give its bytes; Android's
   x86matbl.cpp writes the same sums bare. Earlier notes: the term orders don't follow the source, volatile first
   operands (rwtag) give the operand order but not the term order, and local copies of the pointers (rwheld) renumber
   the temporaries but reach no exact form */
void
_rpD3D9SkinGenericMatrixBlend1Matrix(RwInt32 numVertices, const D3DMATRIX *matrix, RwUInt8 *vertices,
                                     const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                     RwUInt32 stride)
{
    do
    {
        /* FAKEMATCH (#2715): every bracket in these six sums */
        ((RwV3d *)vertices)->x = (matrix->_11 * originalVertices->x) + matrix->_12 * (originalVertices->y) +
                                 matrix->_13 * (originalVertices->z) + matrix->_14;
        ((RwV3d *)vertices)->y = ((matrix->_21 * originalVertices->x)) + matrix->_22 * (originalVertices->y) +
                                 (matrix->_23) * (originalVertices->z) + matrix->_24;
        ((RwV3d *)vertices)->z = (matrix->_31 * originalVertices->x) + ((matrix->_32 * originalVertices->y)) +
                                 matrix->_33 * (originalVertices->z) + matrix->_34;
        vertices += stride;
        originalVertices++;

        if (normals)
        {
            ((RwV3d *)normals)->x = matrix->_11 * originalNormals->x + (matrix->_12) * (originalNormals->y) +
                                    matrix->_13 * originalNormals->z;
            ((RwV3d *)normals)->y = matrix->_21 * originalNormals->x + matrix->_22 * originalNormals->y +
                                    (matrix->_23) * originalNormals->z;
            ((RwV3d *)normals)->z = (matrix->_31 * originalNormals->x) + (matrix->_32) * originalNormals->y +
                                    matrix->_33 * originalNormals->z;
            normals += stride;
            originalNormals++;
        }
    } while (--numVertices);
}

#ifdef NONMATCHING
/* (asm6, 2026-11-16) The weighted arm's tests now read originalNormals, as the SDK object's do (test edi, the register
   its normal products read through) and Android's x86matbl.cpp does: 439 -> 174 bytes off rpskin.lib's object, with
   the integer code and registers the object's (vertices in edx, normals in memory). It now shares the general
   blend's sum macros (#2762), which don't fit here. Left: float order, which a per-line search (each sum's
   bracketings, operand orders and term orders, matrix0's point x sum searched as one text since VC6 hoists it into
   both arms) took to 67 bytes but not past the arm-1 point y line: its `add esi, 12` is scheduled one node early. VC6
   folds the step over the later [esi+4] read unless a reader is ready within a cycle, which needs the faddp before
   it a cycle sooner, i.e. one paren node fewer ahead of it */
/* (rwsdk3, 2026-11-13) Against rpskin.lib's object (= the exe): 136 lines off, 109 with registers masked. Both arms
   start with matrix0's point x sum, which VC6 hoists above the weight test in both objects; in the SDK object the
   weight's load and compare are scheduled after that sum's second product, and the term orders differ line by line as
   in the one-bone blends (VC6's [tv<n>+0] ranks, see Blend1Matrix's note). Not searched: the one-bone blends' bracket
   descents (42 -> 14, 45 -> 28) suggest the same partial result here */
/* (rword, 2026-11-13) Not the function order (#2285): the original has the four blends ahead of
   _rwD3D9MatrixMultiplyTranspose and _rwD3D9MatrixCopyTranspose, which they don't call; with those two moved below
   Blend2Weights all four blends compile to the same bytes */
/* (tri4, 2026-11-13, VC6) Operand and term order only: under VC6 every register and the frame are already the
   original's (Blend1Matrix: all 4 integer registers and both pointer steps line up); what differs is which product of
   each sum comes first and which operand of each product is loaded, and no VC6 log stage covers that (the log has the
   constants, the allocator and the inliner). Each line wants its own order (point x: x, z, y terms; normal x: y, x, z;
   normal y: z, y, x), as if VC6 sorted the terms by a hash of their operands as cl 13's optimiser does (1070eea3); the
   lever would be the operands' symbol numbers, which needs that sort found in VC6's C2 first */
/* (rw25, VC6) A plain for loop, with matrixWeightsMap stepped in its increments, gives the original's prologue (i
   cleared and stored before the count test) and loop tail; the do/while behind a test was for cl 13, which unrolled
   the for. 90 instructions off, all float term order and operand order inside the sums, and vertices and normals in
   each other's places (the original keeps vertices in edx and normals in memory). A search over every product's
   brackets ((a * b), (a) * (b), both), operand order and term order, per macro use (the two blends, the two weighted
   sums and the two matrix1 sums), got to 88 at best. */
/* Not matching, as the other generic blends: the 9044 compiler's order of a float sum's terms, which cl 13 can't be
   made to follow. The flow is the original's: a vertex whose first weight is 1 goes through its first bone alone */
void
_rpD3D9SkinGenericMatrixBlend2Weights(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                                      const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray, RwUInt8 *vertices,
                                      const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                      RwUInt32 stride)
{
    RwInt32 i;

    for (i = 0; i < numVertices; i++, matrixWeightsMap++)
    {
        const RwUInt32 matrixIndices = matrixIndexMap[i];
        const D3DMATRIX *matrix0 = &matrixArray[matrixIndices & 0xff];
        const D3DMATRIX *matrix1 = &matrixArray[(matrixIndices >> 8) & 0xff];

        if (WEIGHTBITS(matrixWeightsMap->w0) >= WEIGHTONEBITS)
        {
            D3D9SKINBLENDPOINT((RwV3d *)vertices, originalVertices, matrix0);
            vertices += stride;
            originalVertices++;

            if (normals)
            {
                D3D9SKINBLENDNORMAL((RwV3d *)normals, originalNormals, matrix0);
                normals += stride;
                originalNormals++;
            }
        }
        else
        {
            RwV3d vertex;
            RwV3d normal;

            D3D9SKINWEIGHTPOINT(vertex, =, originalVertices, matrix0, matrixWeightsMap->w0);

            if (originalNormals)
            {
                D3D9SKINWEIGHTNORMAL(normal, =, originalNormals, matrix0, matrixWeightsMap->w0);
            }

            ((RwV3d *)vertices)->x =
                (matrix1->_11 * originalVertices->x + matrix1->_12 * originalVertices->y +
                 matrix1->_13 * originalVertices->z + matrix1->_14) * matrixWeightsMap->w1 + vertex.x;
            ((RwV3d *)vertices)->y =
                (matrix1->_21 * originalVertices->x + matrix1->_22 * originalVertices->y +
                 matrix1->_23 * originalVertices->z + matrix1->_24) * matrixWeightsMap->w1 + vertex.y;
            ((RwV3d *)vertices)->z =
                (matrix1->_31 * originalVertices->x + matrix1->_32 * originalVertices->y +
                 matrix1->_33 * originalVertices->z + matrix1->_34) * matrixWeightsMap->w1 + vertex.z;
            vertices += stride;
            originalVertices++;

            if (originalNormals)
            {
                ((RwV3d *)normals)->x = (matrix1->_11 * originalNormals->x + matrix1->_12 * originalNormals->y +
                                         matrix1->_13 * originalNormals->z) * matrixWeightsMap->w1 + normal.x;
                ((RwV3d *)normals)->y = (matrix1->_21 * originalNormals->x + matrix1->_22 * originalNormals->y +
                                         matrix1->_23 * originalNormals->z) * matrixWeightsMap->w1 + normal.y;
                ((RwV3d *)normals)->z = (matrix1->_31 * originalNormals->x + matrix1->_32 * originalNormals->y +
                                         matrix1->_33 * originalNormals->z) * matrixWeightsMap->w1 + normal.z;
                normals += stride;
                originalNormals++;
            }
        }

    }
}
#endif

RwMatrix *
_rwD3D9SkinPrepareMatrix(RpAtomic *atomic, RpSkin *skin, RpHAnimHierarchy *hierarchy)
{
    if (_rpSkinGlobals.platform.lastHierarchy != hierarchy ||
        _rpSkinGlobals.platform.lastRenderFrame != RWSRCGLOBAL(renderFrame) ||
        _rpSkinGlobals.platform.lastFrame != RpAtomicGetFrame(atomic))
    {
        RwMatrix *matrixArray;
        RwInt32 i;

        _rpSkinPrepareAtomicMatrix(atomic, skin, hierarchy);

        matrixArray = _rpSkinGlobals.matrixCache.aligned;

        for (i = 0; i < hierarchy->numNodes; i++)
        {
            matrixArray->flags = 0;
            matrixArray->pad1 = 0;
            matrixArray->pad2 = 0;
            matrixArray->pad3 = 0;
            matrixArray++;
        }

        _rpSkinGlobals.platform.lastHierarchy = hierarchy;
        _rpSkinGlobals.platform.lastRenderFrame = RWSRCGLOBAL(renderFrame);
        _rpSkinGlobals.platform.lastFrame = RpAtomicGetFrame(atomic);
    }

    return _rpSkinGlobals.matrixCache.aligned;
}

RwMatrix *
_rwD3D9SkinPrepareMatrixTransposed(RpAtomic *atomic, RpSkin *skin, RpHAnimHierarchy *hierarchy)
{
    if (_rpSkinGlobals.platform.lastHierarchy != hierarchy ||
        _rpSkinGlobals.platform.lastRenderFrame != RWSRCGLOBAL(renderFrame) ||
        _rpSkinGlobals.platform.lastFrame != RpAtomicGetFrame(atomic))
    {
        if (hierarchy)
        {
            D3DMATRIX *matrixArray = (D3DMATRIX *)_rpSkinGlobals.matrixCache.aligned;
            const RwMatrix *skinToBone = RpSkinGetSkinToBoneMatrices(skin);
            RwInt32 i;
            RwMatrix inverseAtomicLTM;
            RwMatrix temmatrix;

            if (hierarchy->flags & rpHANIMHIERARCHYNOMATRICES)
            {
                RwMatrixInvert(&inverseAtomicLTM, RwFrameGetLTM(RpAtomicGetFrame(atomic)));

                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    RwMatrix *ltm = RwFrameGetLTM(hierarchy->pNodeInfo[i].pFrame);

                    RwMatrixMultiply(&temmatrix, &skinToBone[i], ltm);
                    _rwD3D9MatrixMultiplyTranspose(&matrixArray[i], &temmatrix, &inverseAtomicLTM);
                }
            }
            else if (hierarchy->flags & rpHANIMHIERARCHYLOCALSPACEMATRICES)
            {
                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    _rwD3D9MatrixMultiplyTranspose(&matrixArray[i], &skinToBone[i], &hierarchy->pMatrixArray[i]);
                }
            }
            else
            {
                RwMatrixInvert(&inverseAtomicLTM, RwFrameGetLTM(RpAtomicGetFrame(atomic)));

                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    RwMatrixMultiply(&temmatrix, &skinToBone[i], &hierarchy->pMatrixArray[i]);
                    _rwD3D9MatrixMultiplyTranspose(&matrixArray[i], &temmatrix, &inverseAtomicLTM);
                }
            }
        }

        _rpSkinGlobals.platform.lastHierarchy = hierarchy;
        _rpSkinGlobals.platform.lastRenderFrame = RWSRCGLOBAL(renderFrame);
        _rpSkinGlobals.platform.lastFrame = RpAtomicGetFrame(atomic);
    }

    return _rpSkinGlobals.matrixCache.aligned;
}
