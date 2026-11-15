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

/* A point and a normal through a transposed bone matrix */
#define D3D9SKINBLENDPOINT(_out, _in, _m)                                                                              \
    (_out)->x = (_m)->_11 * (_in)->x + (_m)->_12 * (_in)->y + (_m)->_13 * (_in)->z + (_m)->_14;                    \
    (_out)->y = (_m)->_21 * (_in)->x + (_m)->_22 * (_in)->y + (_m)->_23 * (_in)->z + (_m)->_24;                    \
    (_out)->z = (_m)->_31 * (_in)->x + (_m)->_32 * (_in)->y + (_m)->_33 * (_in)->z + (_m)->_34

#define D3D9SKINBLENDNORMAL(_out, _in, _m)                                                                             \
    (_out)->x = (_m)->_11 * (_in)->x + (_m)->_12 * (_in)->y + (_m)->_13 * (_in)->z;                                \
    (_out)->y = (_m)->_21 * (_in)->x + (_m)->_22 * (_in)->y + (_m)->_23 * (_in)->z;                                \
    (_out)->z = (_m)->_31 * (_in)->x + (_m)->_32 * (_in)->y + (_m)->_33 * (_in)->z

/* A weight compared by its bits: positive floats order as their bits do */
#define WEIGHTBITS(_w) (*(const RwInt32 *)&(_w))

/* 1.0f's bits */
#define WEIGHTONEBITS 0x3f800000

/* A point and a normal through a transposed bone matrix, scaled by a weight, set or added to a sum */
#define D3D9SKINWEIGHTPOINT(_out, _op, _in, _m, _w)                                                                    \
    (_out).x _op ((_m)->_11 * (_in)->x + (_m)->_12 * (_in)->y + (_m)->_13 * (_in)->z + (_m)->_14) * (_w);          \
    (_out).y _op ((_m)->_21 * (_in)->x + (_m)->_22 * (_in)->y + (_m)->_23 * (_in)->z + (_m)->_24) * (_w);          \
    (_out).z _op ((_m)->_31 * (_in)->x + (_m)->_32 * (_in)->y + (_m)->_33 * (_in)->z + (_m)->_34) * (_w)

#define D3D9SKINWEIGHTNORMAL(_out, _op, _in, _m, _w)                                                                   \
    (_out).x _op ((_m)->_11 * (_in)->x + (_m)->_12 * (_in)->y + (_m)->_13 * (_in)->z) * (_w);                      \
    (_out).y _op ((_m)->_21 * (_in)->x + (_m)->_22 * (_in)->y + (_m)->_23 * (_in)->z) * (_w);                      \
    (_out).z _op ((_m)->_31 * (_in)->x + (_m)->_32 * (_in)->y + (_m)->_33 * (_in)->z) * (_w)

#ifdef NONMATCHING
/* (rword, 2026-11-13) Not the function order (#2285): the original has the four blends ahead of
   _rwD3D9MatrixMultiplyTranspose and _rwD3D9MatrixCopyTranspose, which they don't call; with those two moved below
   Blend2Weights all four blends compile to the same bytes */
/* (tri4, 2026-11-13, VC6) Operand and term order only: under VC6 every register and the frame are already the
   original's (Blend1Matrix: all 4 integer registers and both pointer steps line up); what differs is which product of
   each sum comes first and which operand of each product is loaded, and no VC6 log stage covers that (the log has the
   constants, the allocator and the inliner). Each line wants its own order (point x: x, z, y terms; normal x: y, x, z;
   normal y: z, y, x), as if VC6 sorted the terms by a hash of their operands as cl 13's optimiser does (1070eea3); the
   lever would be the operands' symbol numbers, which needs that sort found in VC6's C2 first */
/* Not matching, as the other generic blends: the 9044 compiler adds each coordinate's products in another order and
   loads the other operand of some of them first, which cl 13 can't be made to. The flow is the original's: a vertex
   whose first weight is 1 goes through its first bone alone, and the third and fourth bones only count when their
   weights are over 0 */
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
        const D3DMATRIX *matrix = &matrixArray[matrixIndices & 0xff];

        if (WEIGHTBITS(matrixWeightsMap->w0) >= WEIGHTONEBITS)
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

            D3D9SKINWEIGHTPOINT(vertex, =, originalVertices, matrix, matrixWeightsMap->w0);

            if (normals)
            {
                D3D9SKINWEIGHTNORMAL(normal, =, originalNormals, matrix, matrixWeightsMap->w0);
            }

            matrix = &matrixArray[(matrixIndices >> 8) & 0xff];

            D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeightsMap->w1);

            if (normals)
            {
                D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeightsMap->w1);
            }

            if (WEIGHTBITS(matrixWeightsMap->w2) > 0)
            {
                matrix = &matrixArray[(matrixIndices >> 16) & 0xff];

                D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeightsMap->w2);

                if (normals)
                {
                    D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeightsMap->w2);
                }

                if (WEIGHTBITS(matrixWeightsMap->w3) > 0)
                {
                    matrix = &matrixArray[matrixIndices >> 24];

                    D3D9SKINWEIGHTPOINT(vertex, +=, originalVertices, matrix, matrixWeightsMap->w3);

                    if (normals)
                    {
                        D3D9SKINWEIGHTNORMAL(normal, +=, originalNormals, matrix, matrixWeightsMap->w3);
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

        matrixWeightsMap++;
    }
}
#endif

#ifdef NONMATCHING
/* (rwheld, 2026-11-15) The same sibling-local probe as Blend1Matrix's note: copies of originalVertices and
   originalNormals at the top and loop-local output pointers (20 forms) give 37 at best (`nin` copied, both outputs in
   locals) but one instruction longer; those that keep the size stay at 45. */
/* (rwcom, 2026-11-13) The register swap (vertices in esi where the SDK object has edx, originalNormals in edx for esi)
   stays under every form of the bone lookup tried: the index read into its own local first
   (`const RwUInt32 matrixIndex = *matrixIndexMap & 0xff;`, 45 -> 38 with the macros as they are, but by term order
   only), `*matrixIndexMap++` inside the index, `matrixArray + index`, or matrixIndexMap stepped at the loop's end (74)
   or no matrix local at all (181). Blend1Matrix's point forms (RwV3dDotProduct rows; its bracket descent's best) give
   52-58 here, so the two one-bone blends' best bracket texts differ too */
/* (rwsdk3, 2026-11-13) Not a scheduling case: against rpskin.lib's object (= the exe) the integer instructions already
   sit where the SDK object has them; what differs is each sum's term order and each product's first operand, i.e.
   VC6's commute sort of [tv<n>+0] reads by n mod 4 (see Blend1Matrix's note), plus vertices in esi for edx. With the
   macros written out here, coordinate descent over 0/1 brackets per product gets 45 -> 28 lines, best (point lines,
   then normal lines; 1 = that product bracketed) x 001, y 111, z 111, normal x 011, y 000, z 100. Not kept (probe
   brackets, macros shared with MatrixBlend) */
/* (rword, 2026-11-13) Not the function order (#2285): the original has the four blends ahead of
   _rwD3D9MatrixMultiplyTranspose and _rwD3D9MatrixCopyTranspose, which they don't call; with those two moved below
   Blend2Weights all four blends compile to the same bytes */
/* (tri4, 2026-11-13, VC6) Operand and term order only: under VC6 every register and the frame are already the
   original's (Blend1Matrix: all 4 integer registers and both pointer steps line up); what differs is which product of
   each sum comes first and which operand of each product is loaded, and no VC6 log stage covers that (the log has the
   constants, the allocator and the inliner). Each line wants its own order (point x: x, z, y terms; normal x: y, x, z;
   normal y: z, y, x), as if VC6 sorted the terms by a hash of their operands as cl 13's optimiser does (1070eea3); the
   lever would be the operands' symbol numbers, which needs that sort found in VC6's C2 first */
/* (rw7) 45 instructions off. Each product of D3D9SKINBLENDPOINT bracketed: 40 here and 22 in Blend1Matrix, but the
   two drafts sharing the macros get worse (MatrixBlend 531 -> 575); term order never changes VC6's code, and the
   matrix read as m[r][c] or as a float array compiles the same */
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which add each coordinate's
   products in another order and load the other operand of some of them first; cl 13 orders the terms of a float sum
   its own way whatever the source says. It also keeps another argument in edx. Under VC6, bracketing each product in
   D3D9SKINBLENDPOINT/NORMAL (what matched _rwD3D9MatrixMultiplyTranspose) and a per-line search of term orders and
   bracket shapes take this and the other one-bone blend from 71 + 64 to 78 bytes together, but not the argument
   registers (vertices in esi where the original has edx) */
void
_rpD3D9SkinGenericMatrixBlend1Weight(RwInt32 numVertices, const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray,
                                     RwUInt8 *vertices, const RwV3d *originalVertices, RwUInt8 *normals,
                                     const RwV3d *originalNormals, RwUInt32 stride)
{
    do
    {
        const D3DMATRIX *matrix = &matrixArray[*matrixIndexMap & 0xff];

        matrixIndexMap++;

        D3D9SKINBLENDPOINT((RwV3d *)vertices, originalVertices, matrix);
        vertices += stride;
        originalVertices++;

        if (normals)
        {
            D3D9SKINBLENDNORMAL((RwV3d *)normals, originalNormals, matrix);
            normals += stride;
            originalNormals++;
        }
    } while (--numVertices);
}
#endif

#ifdef NONMATCHING
/* (rwtag, 2026-11-15) Each product's FIRST-loaded operand read through `*(volatile const RwReal *)&...` (both
   macros written out here, the SDK object's operand per product) gives every product the SDK's operand order:
   42 -> 28. What's left is the terms' order in each sum, and that doesn't follow the source at all (all six orders of
   each line give the same 28): volatile reads in one expression have no sequence point between them, so VC6 still
   sorts the terms by rank. */
/* (rwheld, 2026-11-15) AA1's sibling locals, under VC6 against rpskin.lib's object: local copies of the pointer
   parameters renumber their symbols and so turn products round (each product's operands and terms sort by the
   symbols' hashes), but no combination is the original's. Of 126 forms (copies of matrix, originalVertices and
   originalNormals at the top in every order, crossed with loop locals for the matrix and the two output pointers) the
   best are 28 instructions off (from 42): `const D3DMATRIX *m = matrix;` at the top with a loop-local normal output
   pointer, or the matrix copied at the top and again in the loop; copies of the input pointers make it worse. */
/* (rword, 2026-11-13) Not the function order (#2285): the original has the four blends ahead of
   _rwD3D9MatrixMultiplyTranspose and _rwD3D9MatrixCopyTranspose, which they don't call; with those two moved below
   Blend2Weights all four blends compile to the same bytes */
/* (rwcom, 2026-11-13) Each line as the SDK's RwV3dDotProduct of the row, `RwV3dDotProduct((const RwV3d *)&matrix->_11,
   originalVertices) + matrix->_14` (either argument order): 42 -> 22, with normal x and z and point z's term order the
   SDK object's. But the macro nests ((x + y) + z), so its z term always comes last, and the SDK object adds point x
   and y as x, z, y and normal y as z, y, x: those lines at least are flat sums, not the macro. From rwsdk3's point
   form below (normals bare, 14), a descent over each normal product's brackets ((m * v), (m) * v, m * (v), ((m * v)),
   (m) * (v)) reaches 10 with normal x written `(m->_11 * in->x) + m->_12 * in->y + (m->_13) * (in->z)`; none of the
   shapes is a natural text, so not kept. 1-3 bracket pairs round a whole normal line's right-hand side change
   nothing; round a point line's, 30-40. Blend1Weight with the same forms: 52-58 */
/* (rwsdk3, 2026-11-13) Against rpskin.lib's object (= the exe), 42 lines off. With the two macros written out here and
   each product of the three POINT lines bracketed, except the y line's second and third, `(m->_21 * in->x) +
   m->_22 * in->y + m->_23 * in->z + m->_24` (x and z lines: all three bracketed), the point half is the SDK object's
   instruction for instruction: 42 -> 14, all 14 in the normal half (x line: in.y * m12 first, then x, then z; y line:
   in.y loaded before m22). Coordinate descent over 0/1 brackets per product in all six lines found nothing better, nor
   did bracketing the normals' y operand (`m->_12 * (in->y)`) or product. Not kept: a different bracket shape per line
   is a probe of VC6's [tv<n>+0] ranks (n mod 4), not the original's text, and the macros are shared with two other
   drafts */
/* (rwop, VC6 commute log, #2254) 64 bytes. The sort is now logged: every product is two member reads, most through
   VC6's own address temporaries ([tv<n>+0], rank n mod 4), and in each line the products tie (point lines 103.c03e,
   103.803e, 103.003e; normal lines 103.403e for the one product reading through originalNormals itself and 103.003e for
   both others), so ties keep the order VC6 made the temporaries in. The normals reuse the point lines' matrix
   temporaries (tv224/225/231/232). The original's per-line orders (point x: x, z, y terms; y: x, z, y; z: y, x, z;
   normal x: y, x, z; y: z, y, x; z: y, x, z) differ line by line under one macro text, so no change to the shared
   macros alone can give them, and the macros are also used by MatrixBlend and Blend1Weight (drafts too). Not searched
   further */
/* (tri4, 2026-11-13, VC6) Operand and term order only: under VC6 every register and the frame are already the
   original's (Blend1Matrix: all 4 integer registers and both pointer steps line up); what differs is which product of
   each sum comes first and which operand of each product is loaded, and no VC6 log stage covers that (the log has the
   constants, the allocator and the inliner). Each line wants its own order (point x: x, z, y terms; normal x: y, x, z;
   normal y: z, y, x), as if VC6 sorted the terms by a hash of their operands as cl 13's optimiser does (1070eea3); the
   lever would be the operands' symbol numbers, which needs that sort found in VC6's C2 first */
/* (rw7) 42 instructions off; 20 with the points' products bracketed and the normals' first line bare and second line
   with each operand bracketed (no consistent form); with every product bracketed the point's x and z lines are the
   original's and its y line and the normals are not. Statement order: stepping the normal pointers before the macro
   (wrong, but telling) gives 15, so the operand order follows the addresses' offsets */
/* (rw3a, VC6) The two macros written out in this function alone, with each product's operands bracketed as an SDK
   macro does and a per-line search of term order and grouping, come to 25 bytes (each line a different shape, so not
   kept); bare, per line, 33. */
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which add each coordinate's
   products in another order and load the other operand of some of them first; cl 13 orders the terms of a float sum
   its own way whatever the source says. It also keeps another argument in edx. Under VC6, bracketing each product in
   D3D9SKINBLENDPOINT/NORMAL (what matched _rwD3D9MatrixMultiplyTranspose) and a per-line search of term orders and
   bracket shapes take this and the other one-bone blend from 71 + 64 to 78 bytes together, but not the argument
   registers (vertices in esi where the original has edx) */
/* (rwsweep, 2026-11-15) All four blends (this, 1Weight, 2Weights, the general blend) are OPERAND RANK (commute)
   gaps, not store order: their fstp stores already come in the SDK object's order and offsets (point x, y, z, then
   normal x, y, z), and what differs is each sum's term order and each product's first operand. So #2618's stepped
   pointer (stores through one pointer get no dependence edges) has nothing to order here. Measured anyway with a
   stepped RwReal pointer in D3D9SKINBLENDPOINT/NORMAL: this one 42 -> 36 (it renumbers the temporaries), 1Weight
   45 -> 51, 2Weights 136 -> 164, the general blend 578 -> 593; nothing backs the form, so it isn't kept. Requirement:
   VC6's [tv<n>+0] ranks per sum (n mod 4), as the notes below say */
void
_rpD3D9SkinGenericMatrixBlend1Matrix(RwInt32 numVertices, const D3DMATRIX *matrix, RwUInt8 *vertices,
                                     const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                     RwUInt32 stride)
{
    do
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
    } while (--numVertices);
}
#endif

#ifdef NONMATCHING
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

            if (normals)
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

            if (normals)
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
