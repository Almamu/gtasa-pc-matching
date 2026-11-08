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

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which add each element's three
   products in another order, and load the other operand of some of them first; cl 13 puts the terms of a float sum in
   an order of its own whatever order the source has them in (written in the SDK's order, nothing changed) */
void
_rwD3D9MatrixMultiplyTranspose(D3DMATRIX *dstMat, const RwMatrix *matA, const RwMatrix *matB)
{
    dstMat->_11 = matA->right.x * matB->right.x + matA->right.y * matB->up.x + matA->right.z * matB->at.x;
    dstMat->_21 = matA->right.x * matB->right.y + matA->right.y * matB->up.y + matA->right.z * matB->at.y;
    dstMat->_31 = matA->right.x * matB->right.z + matA->right.y * matB->up.z + matA->right.z * matB->at.z;

    dstMat->_12 = matA->up.x * matB->right.x + matA->up.y * matB->up.x + matA->up.z * matB->at.x;
    dstMat->_22 = matA->up.x * matB->right.y + matA->up.y * matB->up.y + matA->up.z * matB->at.y;
    dstMat->_32 = matA->up.x * matB->right.z + matA->up.y * matB->up.z + matA->up.z * matB->at.z;

    dstMat->_13 = matA->at.x * matB->right.x + matA->at.y * matB->up.x + matA->at.z * matB->at.x;
    dstMat->_23 = matA->at.x * matB->right.y + matA->at.y * matB->up.y + matA->at.z * matB->at.y;
    dstMat->_33 = matA->at.x * matB->right.z + matA->at.y * matB->up.z + matA->at.z * matB->at.z;

    dstMat->_14 = matA->pos.x * matB->right.x + matA->pos.y * matB->up.x + matA->pos.z * matB->at.x + matB->pos.x;
    dstMat->_24 = matA->pos.x * matB->right.y + matA->pos.y * matB->up.y + matA->pos.z * matB->at.y + matB->pos.y;
    dstMat->_34 = matA->pos.x * matB->right.z + matA->pos.y * matB->up.z + matA->pos.z * matB->at.z + matB->pos.z;
}
#endif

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

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which add each coordinate's
   products in another order and load the other operand of some of them first; cl 13 orders the terms of a float sum
   its own way whatever the source says (see _rwD3D9MatrixMultiplyTranspose). It also keeps another argument in edx */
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
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which add each coordinate's
   products in another order and load the other operand of some of them first; cl 13 orders the terms of a float sum
   its own way whatever the source says (see _rwD3D9MatrixMultiplyTranspose). It also keeps another argument in edx */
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

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9generic.obj (48 build 9044) has the game's bytes, which push ebx, ebp and edi before
   the hierarchy test and swap ebx and ebp in the second loop; cl 13 pushes them only once the hierarchy isn't NULL, and
   puts the temporary matrices in the other order (`*renderwares-compiler-saves-registers-and-returns-differently*`) */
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

            if (hierarchy->flags & rpHANIMHIERARCHYNOMATRICES)
            {
                RwMatrix inverseAtomicLTM;
                RwMatrix temmatrix;

                RwMatrixInvert(&inverseAtomicLTM, RwFrameGetLTM(RpAtomicGetFrame(atomic)));

                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    RwMatrixMultiply(&temmatrix, &skinToBone[i], RwFrameGetLTM(hierarchy->pNodeInfo[i].pFrame));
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
                RwMatrix inverseAtomicLTM;
                RwMatrix temmatrix;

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
#endif
