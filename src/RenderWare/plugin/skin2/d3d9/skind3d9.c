#include <stdlib.h>
#include <string.h>

/* Direct3D 9 first, so that rwcore.h gives the driver's macros */
#include "../../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>

#include "../skin.h"
#include "skind3d9.h"

/* The skin plugin's D3D9 platform code (the SDK's plugin/skin2/d3d9/skind3d9.obj in rpskin.lib, which has the game's
   bytes). Android's mbr/skinmbr.cpp is its OpenGL driver's, so only the names and signatures come from it, and the
   bodies come from the asm. */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the skin plugin's ID */
#define rwPLUGIN_ID rwID_SKINPLUGIN

#define RWERROR(ecode)                                  \
do                                                      \
{                                                       \
    RwError _rwErrorCode;                               \
                                                        \
    _rwErrorCode.pluginID = rwPLUGIN_ID;                \
    _rwErrorCode.errorCode = _rwerror ecode;            \
                                                        \
    RwErrorSet(&_rwErrorCode);                          \
}                                                       \
while (0)

/* A float compared by its bits: positive floats order as their bits do */
#define FLOATASINT(f) (*((const RwInt32 *)&(f)))

/* weights are compared by their bits: positive floats order as their bits do */
#define WEIGHTBITS(_w) (*(const RwInt32 *)&(_w))

SkinGlobals _rpSkinGlobals;

/* (solo98, 2026-11-15) 76 lines off to 5 (355 bytes to 33) with the no-matrices loop's `RwFrame *node` and
   `RwMatrix *ltm` locals, as libGTASA's sibling has them (below; since the bone-row helper, node alone gives the same):
   the scratch registers are now the original's in all three loops. Left,
   in each loop, the order of two pairs of the bone rows' stores and where the calls' `add esp` goes: VC6's scheduler
   issues [esi-0ch] (eax, height 11) ahead of [esi-10h] (edx, height 10), as the eax store has the loop counter's reload
   into eax after it, where the original stores them in address order; `ltm` alone is 76 */
/* (solo73, 2026-11-14) libGTASA's sibling _rpSkinPrepareAtomicMatrix (x86matbl.cpp) has `RwFrame *node` and
   `RwMatrix *ltm` locals in its no-matrices loop (DWARF lines 168-169); the same two locals here are 110, worse */
/* (rw4) Under VC6: 185 of 219 instructions off, same 0xc4 frame. The original keeps skinToBone in ebx without storing it,
   reads hierarchy->pNodeInfo into esi before _rwD3D9VSGetInverseWorldMatrix and uses ebp for the zero; VC6 here
   stores skinToBone to a slot and uses ebx for the zero */
/* Not matching: the SDK's skind3d9.obj (48 build 9044) has the game's bytes, which push all four registers on entry,
   keep the hierarchy test's zero in ebp and give each of the three loops its own epilogue; cl 13 pushes ebp and esi
   after the first test, uses ebx for the zero and lays the locals out in another order
   (`*renderwares-compiler-saves-registers-and-returns-differently*`). The flow is the same */
/* (free3, 2026-11-13) 218 -> 78 sequence-diff instructions (504 -> 502 bytes), four forms read off the original:
   hierarchy->pMatrixArray is read into a slot after the no-matrices test fails and BEFORE the local-space test
   (mov edx, [edi+8] ahead of `test ah, 40h`), so it is a local of the else, with the local-space test nested in it;
   the no-matrices arm reads pNodeInfo into esi ahead of _rwD3D9VSGetInverseWorldMatrix (a local) and stores a zero to
   temmatrix's flags word (mov [esp+60h], ebp, temmatrix at 54h as the multiplies' leas put it), so
   `temmatrix.flags = 0;`; and the shader constants are written through one biased induction pointer with i kept in
   memory, which `&shaderConstantPtr[i * 3]` gives and `shaderConstantPtr += 3;` doesn't. Left: the bias (VC6 picks
   +8 for ours, the original +28h, so its stores are [esi-28h]..[esi+4] in order), and ours spills nodeInfo to a slot
   (frame 0xc8 against 0xc4) where the original walks &nodeInfo[0].pFrame in ebx straight from esi. Per-row
   `(_dst)++` in the macro gives the order but steps the pointer each row (149). The bias is the offset of the second or
   third store the macro writes (+28h with the rows reversed, 143), but no order tried gives both +28h and the
   original's ascending stores (symptom 2026-11-13-1821-vc6-a-biased-*). */
/* (solo93, 2026-11-15) With the rows written through an inlined helper's own pointer (above), the bias and the stores'
   order are the original's: 229 instructions as the original, 8 lines off with registers masked (78 before), 355 bytes
   (502). Left: the scratch registers are one turn off in each loop (ecx, edx, eax where the original starts at eax),
   and the local-space and inverse loops add the matrices' difference into its own register (add eax, ebx) where the
   original takes a new one (lea ecx, [ebx + eax]); matrixArray + i or i first in either sum don't move it */
/* A bone matrix as the vertex shader takes it: transposed, three rows of four. An inlined helper (a placeholder name),
   stepping its own copy of the pointer a row at a time: VC6 then biases the loops' induction pointer by the third
   row's offset (+28h, the original's [esi-28h]..[esi+4] stores in order), where a macro indexing the caller's pointer
   gave +8, and one stepping it moved the caller's pointer (solo93, 2026-11-15) */
/* (rwext, 2026-11-15) The last 10 lines were SCHEDULING, not rotation or range numbering: the registers were already the
   original's and the scheduler log had the row's [esi-10h] store (edx, height 10) and [esi-0ch] store (eax, height 11,
   the loop counter's reload into eax behind it) independent of each other, so the higher one went first. VC6 tells
   stores through one pointer apart by their member offsets, and only a stepped pointer starts a new alias class, so
   stepping a row at a time left the four stores of a row unordered. Stepping a float pointer one constant at a time
   chains all twelve stores in address order (each store is through a new pointer value), which is the original's
   order in all three loops and puts each call's `add esp` where the original has it: 0 against rpskin.lib's
   skind3d9.obj. The helper itself is still FAKEMATCH #2547. */
/* FAKEMATCH (#2547): a helper with no evidence the original had it, where the SDK headers have nothing for it either.
   An inlined helper leaves no symbol in the SDK object, and libGTASA's skin plugin is OpenGL (x86matbl.cpp's
   _rpSkinPrepareAtomicMatrix and skinmbr.cpp have no such inline) (solo97, 2026-11-15) */
static __inline void
sub_7c78a0_inline(RwV4d *dst, const RwMatrix *m)
{
    RwReal *constant = (RwReal *)dst;

    *constant++ = m->right.x;
    *constant++ = m->up.x;
    *constant++ = m->at.x;
    *constant++ = m->pos.x;
    *constant++ = m->right.y;
    *constant++ = m->up.y;
    *constant++ = m->at.y;
    *constant++ = m->pos.y;
    *constant++ = m->right.z;
    *constant++ = m->up.z;
    *constant++ = m->at.z;
    *constant = m->pos.z;
}

void _rpD3D9SkinVertexShaderMatrixUpdate(RwV4d *shaderConstantPtr, RpAtomic *atomic, RpSkin *skin)
{
    RpHAnimHierarchy *hierarchy = RPSKINATOMICGETDATA(atomic)->hierarchy;

    /* The cache's renderFrame is inverted, to tell these matrices from _rwD3D9SkinPrepareMatrix's */
    if (hierarchy && (_rpSkinGlobals.platform.lastHierarchy != hierarchy ||
                      _rpSkinGlobals.platform.lastRenderFrame != ~(RwUInt32)RWSRCGLOBAL(renderFrame) ||
                      _rpSkinGlobals.platform.lastFrame != RpAtomicGetFrame(atomic)))
    {
        const RwMatrix *skinToBone;
        RwMatrix result;
        RwMatrix temmatrix;
        RwMatrix inverseWorld;
        RwInt32 i;

        _rpSkinGlobals.platform.lastHierarchy = hierarchy;
        _rpSkinGlobals.platform.lastRenderFrame = ~(RwUInt32)RWSRCGLOBAL(renderFrame);
        _rpSkinGlobals.platform.lastFrame = RpAtomicGetFrame(atomic);

        skinToBone = RpSkinGetSkinToBoneMatrices(skin);

        if (hierarchy->flags & rpHANIMHIERARCHYNOMATRICES)
        {
            RpHAnimNodeInfo *nodeInfo = hierarchy->pNodeInfo;

            temmatrix.flags = 0;
            _rwD3D9VSGetInverseWorldMatrix(&inverseWorld);

            for (i = 0; i < hierarchy->numNodes; i++)
            {
                RwFrame *node = nodeInfo[i].pFrame;
                RwMatrix *ltm = RwFrameGetLTM(node);

                RwMatrixMultiply(&temmatrix, &skinToBone[i], ltm);
                RwMatrixMultiply(&result, &temmatrix, &inverseWorld);

                sub_7c78a0_inline(&shaderConstantPtr[i * 3], &result);
            }
        }
        else
        {
            RwMatrix *matrixArray = hierarchy->pMatrixArray;

            if (hierarchy->flags & rpHANIMHIERARCHYLOCALSPACEMATRICES)
            {
                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    RwMatrixMultiply(&result, &skinToBone[i], &matrixArray[i]);

                    sub_7c78a0_inline(&shaderConstantPtr[i * 3], &result);
                }
            }
            else
            {
                _rwD3D9VSGetInverseWorldMatrix(&inverseWorld);

                for (i = 0; i < hierarchy->numNodes; i++)
                {
                    RwMatrixMultiply(&temmatrix, &skinToBone[i], &matrixArray[i]);
                    RwMatrixMultiply(&result, &temmatrix, &inverseWorld);

                    sub_7c78a0_inline(&shaderConstantPtr[i * 3], &result);
                }
            }
        }
    }
}

/* skind3d9generic.obj's and ssematbl.obj's */
RwMatrix *_rwD3D9SkinPrepareMatrix(RpAtomic *atomic, RpSkin *skin, RpHAnimHierarchy *hierarchy);
RwMatrix *_rwD3D9SkinPrepareMatrixTransposed(RpAtomic *atomic, RpSkin *skin, RpHAnimHierarchy *hierarchy);
void _rpSkinIntelSSEMatrixBlend(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                                const RwUInt32 *matrixIndexMap, const RwMatrix *matrixArray, RwUInt8 *vertices,
                                const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                RwUInt32 stride);
void _rpSkinIntelSSEMatrixBlend2Weights(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                                        const RwUInt32 *matrixIndexMap, const RwMatrix *matrixArray, RwUInt8 *vertices,
                                        const RwV3d *originalVertices, RwUInt8 *normals,
                                        const RwV3d *originalNormals, RwUInt32 stride);
void _rpSkinIntelSSEMatrixBlend1Matrix(RwInt32 numVertices, const RwMatrix *matrix, RwUInt8 *vertices,
                                       const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                       RwUInt32 stride);
void _rpSkinIntelSSEMatrixBlend1Weight(RwInt32 numVertices, const RwUInt32 *matrixIndexMap,
                                       const RwMatrix *matrixArray, RwUInt8 *vertices, const RwV3d *originalVertices,
                                       RwUInt8 *normals, const RwV3d *originalNormals, RwUInt32 stride);
void _rpD3D9SkinGenericMatrixBlend(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                                   const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray, RwUInt8 *vertices,
                                   const RwV3d *originalVertices, RwUInt8 *normals, const RwV3d *originalNormals,
                                   RwUInt32 stride);
void _rpD3D9SkinGenericMatrixBlend2Weights(RwInt32 numVertices, const RwMatrixWeights *matrixWeightsMap,
                                           const RwUInt32 *matrixIndexMap, const D3DMATRIX *matrixArray,
                                           RwUInt8 *vertices, const RwV3d *originalVertices, RwUInt8 *normals,
                                           const RwV3d *originalNormals, RwUInt32 stride);
void _rpD3D9SkinGenericMatrixBlend1Matrix(RwInt32 numVertices, const D3DMATRIX *matrix, RwUInt8 *vertices,
                                          const RwV3d *originalVertices, RwUInt8 *normals,
                                          const RwV3d *originalNormals, RwUInt32 stride);
void _rpD3D9SkinGenericMatrixBlend1Weight(RwInt32 numVertices, const RwUInt32 *matrixIndexMap,
                                          const D3DMATRIX *matrixArray, RwUInt8 *vertices,
                                          const RwV3d *originalVertices, RwUInt8 *normals,
                                          const RwV3d *originalNormals, RwUInt32 stride);

/* d3d9device.c's */
extern RwBool _rwD3D9CPUSupportsSSE;

/* What the original's code shows of its source (rw4, 2026-11-13): the private data is read ahead of the atomic (their
   stores are in that order); the mesh header is read from the geometry again ahead of the instancing call, as
   D3D9AtomicAllInOneNode does; the CPU path takes the resource entry in a local and adds the header's offset once,
   after the two arms (one add ebx, 18h behind them); and the dynamic buffer's offset is a local, whose division by
   the stride is done once ahead of the meshes' loop, from the register the product is still in */
RwBool
_rwSkinD3D9AtomicAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params)
{
    _rxD3D9SkinInstanceNodeData *privateData;
    RpAtomic *atomic;
    RpGeometry *geometry;
    RwResEntry *resEntry;
    RpMeshHeader *meshHeader;
    RwUInt32 geomFlags;
    RpSkin *skin;
    RpHAnimHierarchy *hierarchy;

    privateData = (_rxD3D9SkinInstanceNodeData *)self->privateData;
    atomic = (RpAtomic *)RxPipelineNodeParamGetData(params);
    geometry = RpAtomicGetGeometry(atomic);

    /* If there aren't any vertices or meshes there's nothing to render */
    if (geometry->numVertices > 0)
    {
        meshHeader = geometry->mesh;
        if (meshHeader->numMeshes > 0)
        {
            /* Morphing atomics keep their own instance data */
            if (RpGeometryGetNumMorphTargets(geometry) != 1)
            {
                resEntry = atomic->repEntry;
            }
            else
            {
                resEntry = geometry->repEntry;
            }

            /* If the meshes have changed we should re-instance */
            if (resEntry)
            {
                RxD3D9ResEntryHeader *resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);

                if (resEntryHeader->serialNumber != meshHeader->serialNum)
                {
                    /* Destroy resources to force reinstance */
                    RwResourcesFreeResEntry(resEntry);
                    resEntry = NULL;
                }
            }

            geomFlags = RpGeometryGetFlags(geometry);

            if (!resEntry)
            {
                void *owner;
                RwResEntry **resEntryPointer;

                meshHeader = geometry->mesh;
                if (RpGeometryGetNumMorphTargets(geometry) != 1)
                {
                    owner = (void *)atomic;
                    resEntryPointer = &atomic->repEntry;
                }
                else
                {
                    owner = (void *)geometry;
                    resEntryPointer = &geometry->repEntry;
                }

                /* Create vertex buffers and instance */
                resEntry = _rxD3D9SkinInstance(atomic, owner, resEntryPointer, meshHeader);
                if (!resEntry)
                {
                    return FALSE;
                }

                /* The geometry is up to date */
                geometry->lockedSinceLastInst = 0;
            }
            else
            {
                /* We have a resEntry so use it */
                RwResourcesUseResEntry(resEntry);
            }

            skin = *RPSKINGEOMETRYGETDATA(geometry);
            hierarchy = RPSKINATOMICGETDATA(atomic)->hierarchy;

            /* Skinned by the CPU: blend the vertices into the vertex buffer */
            if (skin && !skin->platformData.useVertexShader && hierarchy)
            {
                RxD3D9ResEntryHeader *resEntryHeader;
                RwResEntry *repEntry;
                const RwV3d *originalNormals;
                const RwV3d *originalVertices;
                LPDIRECT3DVERTEXBUFFER9 vertexBuffer;
                RwUInt8 *lockedVertexBuffer;
                RwUInt32 stride;

                if (RpGeometryGetNumMorphTargets(geometry) != 1)
                {
                    repEntry = atomic->repEntry;
                }
                else
                {
                    repEntry = geometry->repEntry;
                }

                resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);

                originalVertices = geometry->morphTarget[0].verts;

                if (RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS)
                {
                    originalNormals = geometry->morphTarget[0].normals;
                }
                else
                {
                    originalNormals = NULL;
                }

                lockedVertexBuffer = NULL;

                if (_rwD3D9SkinNeedsAManagedVertexBuffer(atomic, resEntryHeader))
                {
                    if (!resEntryHeader->vertexStream[0].managed)
                    {
                        _rpD3D9SkinAtomicCreateVertexBuffer(atomic, resEntryHeader, TRUE);

                        geometry->lockedSinceLastInst = rpGEOMETRYLOCKALL;
                    }

                    vertexBuffer = (LPDIRECT3DVERTEXBUFFER9)resEntryHeader->vertexStream[0].vertexBuffer;
                    stride = resEntryHeader->vertexStream[0].stride;

                    IDirect3DVertexBuffer9_Lock(vertexBuffer, resEntryHeader->vertexStream[0].offset,
                                                geometry->numVertices * stride, (void **)&lockedVertexBuffer,
                                                D3DLOCK_NOSYSLOCK);
                }
                else
                {
                    if (resEntryHeader->vertexStream[0].managed)
                    {
                        _rpD3D9SkinAtomicCreateVertexBuffer(atomic, resEntryHeader, TRUE);

                        geometry->lockedSinceLastInst = rpGEOMETRYLOCKALL;
                    }

                    vertexBuffer = (LPDIRECT3DVERTEXBUFFER9)resEntryHeader->vertexStream[0].vertexBuffer;
                    stride = resEntryHeader->vertexStream[0].stride;

                    /* A dynamic vertex buffer of its own is discarded, a shared one is appended to */
                    if (vertexBuffer && resEntryHeader->vertexStream[0].offset == 0 &&
                        !resEntryHeader->vertexStream[0].dynamicLock)
                    {
                        IDirect3DVertexBuffer9_Lock(vertexBuffer, 0, 0, (void **)&lockedVertexBuffer,
                                                    D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    }
                    else
                    {
                        RwUInt32 baseIndex;
                        RwUInt32 offset;

                        RwD3D9DynamicVertexBufferLock(stride, geometry->numVertices, (void **)&vertexBuffer,
                                                      (void **)&lockedVertexBuffer, &baseIndex);

                        offset = baseIndex * stride;

                        resEntryHeader->vertexStream[0].vertexBuffer = vertexBuffer;
                        resEntryHeader->vertexStream[0].offset = offset;

                        if (!resEntryHeader->useOffsets)
                        {
                            RxD3D9InstanceData *instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
                            RwUInt32 numMeshes = resEntryHeader->numMeshes;

                            do
                            {
                                instancedData->baseIndex = instancedData->minVert + (offset / stride);

                                instancedData++;
                            }
                            while (--numMeshes);
                        }
                    }

                    geometry->lockedSinceLastInst |= resEntryHeader->vertexStream[0].geometryFlags;
                }

                if (lockedVertexBuffer)
                {
                    RwUInt8 *vertices = lockedVertexBuffer;
                    RwUInt8 *normals;

                    if (originalNormals)
                    {
                        normals = vertices + sizeof(RwV3d);
                    }
                    else
                    {
                        normals = NULL;
                    }

                    if (_rwD3D9CPUSupportsSSE)
                    {
                        const RwMatrix *matrixArray = _rwD3D9SkinPrepareMatrix(atomic, skin, hierarchy);

                        if (skin->vertexMaps.maxWeights > 2)
                        {
                            _rpSkinIntelSSEMatrixBlend(geometry->numVertices, skin->vertexMaps.matrixWeights,
                                                       skin->vertexMaps.matrixIndices, matrixArray, vertices,
                                                       originalVertices, normals, originalNormals, stride);
                        }
                        else if (skin->vertexMaps.maxWeights > 1)
                        {
                            _rpSkinIntelSSEMatrixBlend2Weights(geometry->numVertices, skin->vertexMaps.matrixWeights,
                                                               skin->vertexMaps.matrixIndices, matrixArray, vertices,
                                                               originalVertices, normals, originalNormals, stride);
                        }
                        else if (skin->boneData.numUsedBones == 1)
                        {
                            _rpSkinIntelSSEMatrixBlend1Matrix(geometry->numVertices,
                                                              &matrixArray[skin->boneData.usedBoneList[0]], vertices,
                                                              originalVertices, normals, originalNormals, stride);
                        }
                        else
                        {
                            _rpSkinIntelSSEMatrixBlend1Weight(geometry->numVertices, skin->vertexMaps.matrixIndices,
                                                              matrixArray, vertices, originalVertices, normals,
                                                              originalNormals, stride);
                        }
                    }
                    else
                    {
                        const D3DMATRIX *matrixArray =
                            (const D3DMATRIX *)_rwD3D9SkinPrepareMatrixTransposed(atomic, skin, hierarchy);

                        if (skin->vertexMaps.maxWeights > 2)
                        {
                            _rpD3D9SkinGenericMatrixBlend(geometry->numVertices, skin->vertexMaps.matrixWeights,
                                                          skin->vertexMaps.matrixIndices, matrixArray, vertices,
                                                          originalVertices, normals, originalNormals, stride);
                        }
                        else if (skin->vertexMaps.maxWeights > 1)
                        {
                            _rpD3D9SkinGenericMatrixBlend2Weights(geometry->numVertices,
                                                                  skin->vertexMaps.matrixWeights,
                                                                  skin->vertexMaps.matrixIndices, matrixArray,
                                                                  vertices, originalVertices, normals,
                                                                  originalNormals, stride);
                        }
                        else if (skin->boneData.numUsedBones == 1)
                        {
                            _rpD3D9SkinGenericMatrixBlend1Matrix(geometry->numVertices,
                                                                 &matrixArray[skin->boneData.usedBoneList[0]],
                                                                 vertices, originalVertices, normals,
                                                                 originalNormals, stride);
                        }
                        else
                        {
                            _rpD3D9SkinGenericMatrixBlend1Weight(geometry->numVertices,
                                                                 skin->vertexMaps.matrixIndices, matrixArray,
                                                                 vertices, originalVertices, normals,
                                                                 originalNormals, stride);
                        }
                    }

                    IDirect3DVertexBuffer9_Unlock(vertexBuffer);
                }

                /* The vertices and normals are up to date */
                geometry->lockedSinceLastInst &= ~(rpGEOMETRYLOCKVERTICES | rpGEOMETRYLOCKNORMALS);
            }

            if (geometry->lockedSinceLastInst)
            {
                _rpD3D9SkinGeometryReinstance(atomic, (RxD3D9ResEntryHeader *)(resEntry + 1), hierarchy,
                                              geometry->lockedSinceLastInst);

                geometry->lockedSinceLastInst = 0;
            }

            /* The interpolator is up to date */
            atomic->interpolator.flags &= ~rpINTERPOLATORDIRTYINSTANCE;

            if (skin && skin->platformData.useVertexShader && hierarchy)
            {
                _rpD3D9SkinVertexShaderAtomicRender(&privateData->vertexShaderNode, atomic, geometry, skin, hierarchy);
            }
            else
            {
                _rpD3D9SkinFFPAtomicRender(privateData, resEntry, atomic, geomFlags);
            }
        }
    }

    return TRUE;
}

#ifdef NONMATCHING
/* Uploads the bone matrices a run of used bones at a time: to their own constants (byBone), or packed one after
   another */
#define D3D9SKINUPLOADUSEDBONES(_byBone)                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        RwUInt32 numUsedBones = skin->boneData.numUsedBones;                                                           \
        const RwUInt8 *usedBoneList = skin->boneData.usedBoneList;                                                     \
        RwUInt32 i = 0;                                                                                                \
                                                                                                                       \
        do                                                                                                             \
        {                                                                                                              \
            RwUInt32 start = i;                                                                                        \
                                                                                                                       \
            while (i < numUsedBones - 1 && (RwUInt32)(usedBoneList[i] + 1) == usedBoneList[i + 1])                     \
            {                                                                                                          \
                i++;                                                                                                   \
            }                                                                                                          \
            i++;                                                                                                       \
                                                                                                                       \
            IDirect3DDevice9_SetVertexShaderConstantF(                                                                 \
                _RwD3DDevice, lastOffsetBoneMatrices + ((_byBone) ? usedBoneList[start] : start) * 3,                  \
                (const float *)&matrixCache[usedBoneList[start] * 3], (i - start) * 3);                                \
        }                                                                                                              \
        while (i < numUsedBones);                                                                                      \
    }                                                                                                                  \
    while (0)

/* The constants the skinning vertex shader takes: the transform, the lights, then the bone matrices */
static RwV4d _rpD3D9SkinVertexShaderConstants[128];

/* (solo98, 2026-11-15) The offset's assignment between the two RLE reads (numRLE declared bare, or both assigned as
   statements, matrixCache first or after startRLE), with n before or after rle: 16 or 18 lines (meshRLECount in esi);
   both reads as `*meshRLECount++` moves the size (0x547) */
/* (rwsdk3, 2026-11-13) Two states only, by which of rle and n VC6 numbers first (first use, #2314): rle first (as
   here, or declared bare and assigned rle then n) gives these 15 lines (2 masked); n first (`RwUInt32 n = numRLE;`
   above rle, or assigned first, or rle as `meshRLE + startRLE * 2`) gives meshRLECount the SDK object's edx and the
   matrix cache eax, but turns numRLE and the offset's byte (eax/ecx) round and stores n ahead of the widened offset
   (10 lines, 9 masked). `meshRLECount != NULL` and the three block locals declared bare and assigned after change
   nothing */
/* (rwnum, 2026-11-13) 2 instructions off rpskin.lib's skind3d9.obj with registers masked, 15 unmasked (from 49 and 11).
   (a) is fixed by the sum written in one statement, `numConstants = _rpD3D9GetNumConstantsUsed(&desc) + bones * 3;`:
   in VC6's operand sort a call outranks the product (7 more registers), so the call's result comes first and the
   product is worked out on its own (lea ecx, [ecx+ecx*2]; add eax, ecx), where `numConstants += ...` puts the product
   first and folds it into lea [eax+ecx*2]. The byte initialisers in the order material colour, bone matrices, fog range
   give the original's order of their stores. (b): the original stores numRLE to the loop's counter only inside the if,
   a copy, so the loop counts a second variable (n). Left: meshRLECount's and the bone offset's scratch registers
   (eax/edx) are swapped at the test and up to the counter's store; without n (numRLE counted down itself) they are the
   original's but the store comes ahead of the test (10 lines off). Neither the RLE statements' order (startRLE,
   numRLE, the offset, the pointer step, matrixCache in any place) nor the bytes' declaration order fixes both. */
/* Draft, under VC6 (rw4, 2026-11-13): 59 instructions of 452 off, from 350, with the original's frame and blocks.
   Read off the original's code: the resource entry in a local with the header's offset added once after the two arms;
   the bone matrices' offset taken from lastOffsetBoneMatrices in the three uploads (the original widens it once ahead
   of each loop and keeps it in geometry's dead argument slot, which it can't do with dispatch's member, as the calls
   may change it); the hierarchy's test the other way round, `numNodes <= maxNumBones` first and unsigned (ja), with
   the packed upload in its else (it's the last block); numUsedBones read ahead of usedBoneList in the uploads (the
   original loads it ahead of the test's jump, for both arms); and `numRLE > 0` (jbe).
   Left: (a) the constants' sum: the original has `mov ecx, [bones]; lea ecx, [ecx+ecx*2]; add eax, ecx;
   mov ecx, [max]; cmp eax, ecx`, where VC6 gives `lea edx, [eax+ecx*2]; mov eax, [max]; add ecx, edx` with the count
   in a local as here, and moves the call's result to ecx first with the sum written in the test (either operand order,
   `3 *` first, the comparison turned round, a signed local, a local for the bones' constants: no change); the scratch
   registers are one turn off from there to the lights' callback (dl for cl in the bitfield decrements). (b) the mesh's
   run lengths: the original loads the bone matrices' offset (eax) between startRLE (ecx, then esi) and numRLE (ecx) and
   stores numRLE inside the if; with the offset's statement between the two reads VC6 keeps meshRLECount in esi and
   startRLE in ecx, and with it ahead of or behind both it loads it first or last. A `for` over numRLE moves the frame. */
/* (rwsweep, 2026-11-15) COLOURING, read with rothook: 15 lines off skind3d9.obj, 2 masked. The first difference is
   at the RLE loop's entry, meshRLECount in eax here and edx in the SDK object, then _rpSkinGlobals' matrix cache in
   edx here and eax there. The cache load is a round-robin pick (pick 37) that takes the register meshRLECount
   leaves, so rotation agrees once the colours do. Our colour log: meshRLECount's first range (prio -19) goes to
   memory and its split piece (id 91, prio 56) has only eax free; dispatch's byte range (id 52, prio 64, order 274)
   has only edx. Requirement: dispatch's range must find eax free (its eax neighbour coloured elsewhere) so
   meshRLECount's piece takes edx. The masked 2 are one store ([esp+58h]) scheduled after the count's store, which
   follows the registers */
void
_rpD3D9SkinVertexShaderAtomicRender(_rxD3D9SkinVertexShaderNodeData *vertexShaderNode, RpAtomic *atomic,
                                    RpGeometry *geometry, RpSkin *skin, RpHAnimHierarchy *hierarchy)
{
    _rpD3D9VertexShaderDescriptor desc;
    _rpD3D9VertexShaderDispatchDescriptor dispatch;
    RxD3D9ResEntryHeader *resEntryHeader;
    RwResEntry *repEntry;
    RxD3D9InstanceData *instancedData;
    const RwUInt8 *meshRLECount;
    const RwUInt8 *meshRLE;
    RwV4d *shaderConstantPtr;
    RwUInt32 numMeshes;
    RwUInt32 lastMaterialColor;
    RwReal lastAmbient = 1.0f;
    RwReal lastDiffuse = 1.0f;
    RwUInt8 lastOffsetMaterialColor = 0xff;
    RwUInt8 lastOffsetBoneMatrices = 0xff;
    RwUInt8 lastOffsetFogRange = 0xff;

    vertexShaderNode->beginCallback(atomic, rpATOMIC, &desc);

    desc.numWeights = skin->vertexMaps.maxWeights;

    RwD3D9SetRenderState(D3DRS_CLIPPING, TRUE);

    _rwD3D9VSSetActiveWorldMatrix(RwFrameGetLTM(RpAtomicGetFrame(atomic)));

    _rwD3D9VSGetComposedTransformMatrix(_rpD3D9SkinVertexShaderConstants);

    shaderConstantPtr = vertexShaderNode->lightingCallback(atomic, rpATOMIC, _rpD3D9SkinVertexShaderConstants + 4, &desc);

    IDirect3DDevice9_SetVertexShaderConstantF(_RwD3DDevice, 0, (const float *)_rpD3D9SkinVertexShaderConstants,
                                              ((RwUInt32)shaderConstantPtr - (RwUInt32)_rpD3D9SkinVertexShaderConstants) /
                                                  sizeof(RwV4d));

    _rpD3D9SkinVertexShaderMatrixUpdate((RwV4d *)_rpSkinGlobals.matrixCache.aligned, atomic, skin);

    if (RpGeometryGetNumMorphTargets(geometry) != 1)
    {
        repEntry = atomic->repEntry;
    }
    else
    {
        repEntry = geometry->repEntry;
    }

    resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);

    /* Set the index buffer */
    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9SetIndices(resEntryHeader->indexBuffer);
    }

    /* Set the streams */
    _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

    /* Vertex Declaration */
    RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

    meshRLECount = skin->skinSplitData.meshRLECount;
    meshRLE = skin->skinSplitData.meshRLE;

    /* Get the instanced data */
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    lastMaterialColor = *((const RwUInt32 *)&instancedData->material->color);

    /* Data shared between meshes */
    numMeshes = resEntryHeader->numMeshes;
    while (numMeshes--)
    {
        const RpMaterial *material = instancedData->material;
        const RwRGBA *color = &material->color;
        RwUInt32 numConstants;

        if (color->alpha != 0xff || instancedData->vertexAlpha)
        {
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        }
        else
        {
            _rwD3D9RenderStateVertexAlphaEnable(FALSE);
        }

        instancedData->vertexShader = vertexShaderNode->getMaterialShaderCallback(material, &desc, &dispatch);

        /* Too many constants for the bones: drop lights, then the fog, until they fit */
        numConstants = _rpD3D9GetNumConstantsUsed(&desc) + skin->platformData.numShaderBones * 3;
        if (numConstants > _rpSkinGlobals.platform.maxNumConstants)
        {
            do
            {
                if (desc.numSpotLights)
                {
                    desc.numSpotLights--;
                }
                else if (desc.numPointLights)
                {
                    desc.numPointLights--;
                }
                else if (desc.numDirectionalLights)
                {
                    desc.numDirectionalLights--;
                }
                else if (desc.fogMode)
                {
                    desc.fogMode = 0;
                }
                else
                {
                    break;
                }

                numConstants = _rpD3D9GetNumConstantsUsed(&desc) + skin->platformData.numShaderBones * 3;
            }
            while (numConstants > _rpSkinGlobals.platform.maxNumConstants);

            instancedData->vertexShader = vertexShaderNode->getMaterialShaderCallback(material, &desc, &dispatch);

            /* The lights' colors need setting again */
            lastAmbient = 1.0f - material->surfaceProps.ambient;
        }

        if (lastAmbient != material->surfaceProps.ambient || lastDiffuse != material->surfaceProps.diffuse)
        {
            _rpD3D9VertexShaderUpdateLightsColors(_rpD3D9SkinVertexShaderConstants + 4, &desc,
                                                  material->surfaceProps.ambient / lastAmbient,
                                                  material->surfaceProps.diffuse / lastDiffuse);

            lastAmbient = material->surfaceProps.ambient;
            lastDiffuse = material->surfaceProps.diffuse;
        }

        if (lastOffsetMaterialColor != dispatch.offsetMaterialColor ||
            lastMaterialColor != *((const RwUInt32 *)color))
        {
            lastOffsetMaterialColor = dispatch.offsetMaterialColor;
            lastMaterialColor = *((const RwUInt32 *)color);

            _rpD3D9VertexShaderUpdateMaterialColor(color, &dispatch);
        }

        if (lastOffsetFogRange != dispatch.offsetFogRange)
        {
            lastOffsetFogRange = dispatch.offsetFogRange;

            _rpD3D9VertexShaderUpdateFogData(&desc, &dispatch);
        }

        /* The bone matrices: the mesh's own when the skin is split */
        if (meshRLECount)
        {
            const RwV4d *matrixCache = (const RwV4d *)_rpSkinGlobals.matrixCache.aligned;
            RwUInt32 startRLE = meshRLECount[0];
            RwUInt32 numRLE = meshRLECount[1];

            lastOffsetBoneMatrices = dispatch.offsetBoneMatrices;
            meshRLECount += 2;

            if (numRLE > 0)
            {
                const RwUInt8 *rle = &meshRLE[startRLE * 2];
                RwUInt32 n = numRLE;

                do
                {
                    RwUInt32 bone = rle[0];
                    RwUInt32 numBones = rle[1];
                    const RwV4d *matrix = &matrixCache[bone * 3];

                    do
                    {
                        IDirect3DDevice9_SetVertexShaderConstantF(
                            _RwD3DDevice, lastOffsetBoneMatrices + skin->skinSplitData.matrixRemapIndices[bone] * 3,
                            (const float *)matrix, 3);

                        bone++;
                        matrix += 3;
                    }
                    while (--numBones);

                    rle += 2;
                }
                while (--n);
            }
        }
        else if (lastOffsetBoneMatrices != dispatch.offsetBoneMatrices)
        {
            const RwV4d *matrixCache = (const RwV4d *)_rpSkinGlobals.matrixCache.aligned;

            lastOffsetBoneMatrices = dispatch.offsetBoneMatrices;

            if ((RwUInt32)hierarchy->numNodes <= _rpSkinGlobals.platform.maxNumBones)
            {
                if (skin->boneData.numUsedBones < (RwUInt32)hierarchy->numNodes)
                {
                    D3D9SKINUPLOADUSEDBONES(TRUE);
                }
                else
                {
                    IDirect3DDevice9_SetVertexShaderConstantF(_RwD3DDevice, lastOffsetBoneMatrices,
                                                              (const float *)matrixCache, hierarchy->numNodes * 3);
                }
            }
            else
            {
                D3D9SKINUPLOADUSEDBONES(FALSE);
            }
        }

        vertexShaderNode->meshRenderCallback(resEntryHeader, instancedData, &desc, &dispatch);

        instancedData->vertexShader = NULL;

        instancedData++;
    }

    vertexShaderNode->endCallback(atomic, rpATOMIC, &desc);
}
#endif

void _rpD3D9SkinFFPAtomicRender(_rxD3D9SkinInstanceNodeData *privateData, RwResEntry *resEntry, RpAtomic *atomic,
                                 RwUInt32 flags)
{
    RwMatrix *matrix;
    RwUInt32 lighting;

    if (privateData->lightingCallback)
    {
        privateData->lightingCallback(atomic);
    }

    matrix = RwFrameGetLTM(RpAtomicGetFrame(atomic));

    RwD3D9SetTransformWorld(matrix);

    RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);

    /* Normals are normalized whenever there's hardware T&L, and otherwise only for a scaled matrix */
    if (lighting)
    {
        if (_rpSkinGlobals.platform.hardwareTL)
        {
            RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
        }
        else if (!rwMatrixTestFlags(matrix, (rwMATRIXTYPENORMAL | rwMATRIXINTERNALIDENTITY)))
        {
            const RwReal minScale = 0.9f;
            const RwReal maxScale = 1.1f;
            RwReal length;

            length = RwV3dDotProduct(&matrix->right, &matrix->right);
            if ((FLOATASINT(length) > FLOATASINT(maxScale)) || (FLOATASINT(length) < FLOATASINT(minScale)))
            {
                RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
            }
            else
            {
                length = RwV3dDotProduct(&matrix->up, &matrix->up);
                if ((FLOATASINT(length) > FLOATASINT(maxScale)) || (FLOATASINT(length) < FLOATASINT(minScale)))
                {
                    RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
                }
                else
                {
                    length = RwV3dDotProduct(&matrix->at, &matrix->at);
                    if ((FLOATASINT(length) > FLOATASINT(maxScale)) || (FLOATASINT(length) < FLOATASINT(minScale)))
                    {
                        RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
                    }
                    else
                    {
                        RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
                    }
                }
            }
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
        }
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
    }

    if (privateData->renderCallback)
    {
        privateData->renderCallback(resEntry, (void *)atomic, rpATOMIC, flags);
    }
}

RwBool _rpSkinPipelinesDestroy(void)
{
    RwInt32 i;

    for (i = 0; i < rpSKIND3D9PIPELINEMAX - 1; i++)
    {
        if (_rpSkinGlobals.platform.pipelines[i])
        {
            RxPipelineDestroy(_rpSkinGlobals.platform.pipelines[i]);
            _rpSkinGlobals.platform.pipelines[i] = NULL;
        }
    }

    return TRUE;
}

/* qsort's comparison of two used bone indices */
int BonesUsedSort(const void *a, const void *b)
{
    return *(const RwUInt8 *)a - *(const RwUInt8 *)b;
}

RpGeometry *_rpSkinInitialize(RpGeometry *geometry)
{
    RpSkin *skin;

    skin = *RPSKINGEOMETRYGETDATA(geometry);

    if (skin)
    {
        RwMatrixWeights *matrixWeights;
        RwUInt32 *matrixIndexMap;
        RwInt32 idx;

        matrixWeights = skin->vertexMaps.matrixWeights;
        matrixIndexMap = skin->vertexMaps.matrixIndices;

        for (idx = 0; idx < geometry->numVertices; idx++)
        {
            /* a first weight below 1.0f: sort the four weights, largest first, with their indices */
            if (WEIGHTBITS(matrixWeights->w0) < 0x3F800000)
            {
                RwBool bCheck;

                do
                {
                    bCheck = FALSE;

                    if (WEIGHTBITS(matrixWeights->w0) < WEIGHTBITS(matrixWeights->w1))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[0];
                        const RwReal tempf = matrixWeights->w0;

                        indices[0] = indices[1];
                        indices[1] = temp;
                        matrixWeights->w0 = matrixWeights->w1;
                        matrixWeights->w1 = tempf;
                        bCheck = TRUE;
                    }

                    if (WEIGHTBITS(matrixWeights->w1) < WEIGHTBITS(matrixWeights->w2))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[1];
                        const RwReal tempf = matrixWeights->w1;

                        indices[1] = indices[2];
                        indices[2] = temp;
                        matrixWeights->w1 = matrixWeights->w2;
                        matrixWeights->w2 = tempf;
                        bCheck = TRUE;
                    }

                    if (WEIGHTBITS(matrixWeights->w2) < WEIGHTBITS(matrixWeights->w3))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[2];
                        const RwReal tempf = matrixWeights->w2;

                        indices[2] = indices[3];
                        indices[3] = temp;
                        matrixWeights->w2 = matrixWeights->w3;
                        matrixWeights->w3 = tempf;
                        bCheck = TRUE;
                    }
                } while (bCheck);
            }

            matrixWeights++;
        }
    }

    /* the game reads usedBoneList whether there's a skin or not */
    if (skin->boneData.usedBoneList)
        qsort(skin->boneData.usedBoneList, skin->boneData.numUsedBones, sizeof(RwUInt8), BonesUsedSort);

    return geometry;
}

RpGeometry *_rpSkinDeinitialize(RpGeometry *geometry)
{
    return geometry;
}

RwInt32 _rpSkinGeometryNativeSize(const RpGeometry *geometry)
{
    return 0;
}

RwStream *_rpSkinGeometryNativeWrite(RwStream *stream, const RpGeometry *geometry)
{
    RwPlatformID id = rwID_PCD3D9;
    RwInt32 size;
    const RpSkin *skin;

    size = _rpSkinGeometryNativeSize(geometry) - rwCHUNKHEADERSIZE;

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
        return NULL;

    if (!RwStreamWriteInt32(stream, (RwInt32 *)&id, sizeof(RwPlatformID)))
        return NULL;

    skin = *RPSKINGEOMETRYGETCONSTDATA(geometry);

    if (!RwStreamWriteInt32(stream, (const RwInt32 *)&skin->boneData.numBones, sizeof(RwUInt32)))
        return NULL;

    return stream;
}

RwStream *_rpSkinGeometryNativeRead(RwStream *stream, RpGeometry *geometry)
{
    RwUInt32 version;
    RwUInt32 size;
    RwPlatformID id;
    RpSkin *skin;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
        return NULL;

    if (version < rwLIBRARYBASEVERSION || version > rwLIBRARYCURRENTVERSION)
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    if (!RwStreamReadInt32(stream, (RwInt32 *)&id, sizeof(RwPlatformID)))
        return NULL;

    if (id != rwID_PCD3D9)
        return NULL;

    skin = (RpSkin *)RwFreeListAlloc(_rpSkinGlobals.freeList, rwID_SKINPLUGIN | rwMEMHINTDUR_EVENT);
    memset(skin, 0, sizeof(RpSkin));

    if (!RwStreamReadInt32(stream, (RwInt32 *)&skin->boneData.numBones, sizeof(RwUInt32)))
        return NULL;

    RpSkinGeometrySetSkin(geometry, skin);

    return stream;
}
