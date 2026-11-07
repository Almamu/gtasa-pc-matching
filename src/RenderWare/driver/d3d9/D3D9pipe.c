/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros (RwD3D9SetIndices and the rest) */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9rendst.h"
#include <rpworld.h>

#include <stdlib.h>
#include <string.h>

/* The D3D9 driver's instancing and default rendering of world pipelines (the SDK's world/pipe/p2/d3d9/D3D9pipe.c,
   rpworld.lib's D3D9pipe.obj, which has the game's bytes but for _rwD3D9ResourceEntryInstanceDataDestroy, whose game
   version is at 4c9990). Android's driver is OpenGL, so only RenderWare's names carry over: the names of functions and
   globals here are the SDK object's symbols, and the bodies come from the asm. The SDK's headers don't have the
   all-in-one node's private data, so its name is ours */

/* What the all-in-one nodes keep in their private data */
typedef struct _rxD3D9InstanceNodeData _rxD3D9InstanceNodeData;

struct _rxD3D9InstanceNodeData
{
    RxD3D9AllInOneInstanceCallBack instanceCallback;
    RxD3D9AllInOneReinstanceCallBack reinstanceCallback;
    RxD3D9AllInOneLightingCallBack lightingCallback;
    RxD3D9AllInOneRenderCallBack renderCallback;
};

/* RenderWare's primitive types (RwPrimitiveType) as D3D's */
static const D3DPRIMITIVETYPE _RwD3D9PrimConvTable[] = {
    (D3DPRIMITIVETYPE)0, /* rwPRIMTYPENAPRIMTYPE */
    D3DPT_LINELIST,
    D3DPT_LINESTRIP,
    D3DPT_TRIANGLELIST,
    D3DPT_TRIANGLESTRIP,
    D3DPT_TRIANGLEFAN,
    D3DPT_POINTLIST,
};

/* The game's own version, in game code at 4c9990 */
void _rwD3D9ResourceEntryInstanceDataDestroy(RwResEntry *repEntry);

void _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);
RwBool _rwD3D9RenderStateIsVertexAlphaEnable(void);
RwBool _rwD3D9TextureHasAlpha(const RwTexture *texture);

#ifdef NONMATCHING
/* The original zero-extends each index with mov ax / and eax, 0FFFFh inside the loop, where cl hoists an xor eax, eax
   out of it, and it keeps the minimum in ecx and the maximum in edx, which cl swaps; the comparisons and the rest are
   the same. Tried: index <= minVert / index >= maxVert, and the locals declared and set apart */
void
_rwD3D9MeshGetNumVerticesMinIndex(const RxVertexIndex *indices, RwUInt32 numIndices, RwUInt32 *numVertices,
                                  RwUInt32 *minVertex)
{
    if (numIndices)
    {
        RwUInt32 minVert, maxVert;

        minVert = 0xffffffff;
        maxVert = 0;

        do
        {
            RwUInt32 index;

            index = *indices;

            if (minVert >= index)
            {
                minVert = index;
            }

            if (maxVert <= index)
            {
                maxVert = index;
            }

            indices++;
        } while (--numIndices);

        *numVertices = (maxVert - minVert) + 1;
        *minVertex = minVert;
    }
    else
    {
        *numVertices = 0;
        *minVertex = 0;
    }
}
#endif

static int
SortTriangles(const void *pA, const void *pB)
{
    const RxVertexIndex *a = (const RxVertexIndex *)pA;
    const RxVertexIndex *b = (const RxVertexIndex *)pB;
    RwUInt32 a0, a1, a2;
    RwUInt32 b0, b1, b2;
    RwUInt32 tmp;

    a0 = a[0];
    a1 = a[1];
    a2 = a[2];

    if (a0 > a1)
    {
        tmp = a0;
        a0 = a1;
        a1 = tmp;
    }

    if (a1 > a2)
    {
        tmp = a1;
        a1 = a2;
        a2 = tmp;

        if (a0 > a1)
        {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
    }

    b0 = b[0];
    b1 = b[1];
    b2 = b[2];

    if (b0 > b1)
    {
        tmp = b0;
        b0 = b1;
        b1 = tmp;
    }

    if (b1 > b2)
    {
        tmp = b1;
        b1 = b2;
        b2 = tmp;

        if (b0 > b1)
        {
            tmp = b0;
            b0 = b1;
            b1 = tmp;
        }
    }

    if (a0 == b0)
    {
        if (a1 == b1)
        {
            return a2 - b2;
        }

        return a1 - b1;
    }

    return a0 - b0;
}

void
_rwD3D9SortTriListIndices(RxVertexIndex *indices, RwUInt32 numIndices)
{
    qsort(indices, numIndices / 3, 3 * sizeof(RxVertexIndex), SortTriangles);
}

#ifdef NONMATCHING
/* Scheduling: the original loads numIndices into eax and takes numTriangles with lea ecx, [eax - 2], where cl loads it
   into ecx and subtracts; the rest is the same. Setting the locals apart only moved the stores of them */
RwUInt32
_rwD3D9ConvertToTriList(RxVertexIndex *indexDst, const RxVertexIndex *indexSrc, RwUInt32 numIndices,
                        RwUInt32 minVert)
{
    const RwUInt32 numTriangles = numIndices - 2;
    RwUInt32 numNewIndices = 0;
    RwUInt32 n;

    if (minVert)
    {
        for (n = 0; n < numTriangles; n++)
        {
            /* Skip the degenerated triangles */
            if (indexSrc[0] != indexSrc[1] && indexSrc[0] != indexSrc[2] && indexSrc[1] != indexSrc[2])
            {
                if (n & 1)
                {
                    indexDst[2] = (RxVertexIndex)(indexSrc[0] - minVert);
                    indexDst[1] = (RxVertexIndex)(indexSrc[1] - minVert);
                    indexDst[0] = (RxVertexIndex)(indexSrc[2] - minVert);
                }
                else
                {
                    indexDst[0] = (RxVertexIndex)(indexSrc[0] - minVert);
                    indexDst[1] = (RxVertexIndex)(indexSrc[1] - minVert);
                    indexDst[2] = (RxVertexIndex)(indexSrc[2] - minVert);
                }

                indexDst += 3;
                numNewIndices += 3;
            }

            indexSrc++;
        }
    }
    else
    {
        for (n = 0; n < numTriangles; n++)
        {
            /* Skip the degenerated triangles */
            if (indexSrc[0] != indexSrc[1] && indexSrc[0] != indexSrc[2] && indexSrc[1] != indexSrc[2])
            {
                if (n & 1)
                {
                    indexDst[2] = indexSrc[0];
                    indexDst[1] = indexSrc[1];
                    indexDst[0] = indexSrc[2];
                }
                else
                {
                    indexDst[0] = indexSrc[0];
                    indexDst[1] = indexSrc[1];
                    indexDst[2] = indexSrc[2];
                }

                indexDst += 3;
                numNewIndices += 3;
            }

            indexSrc++;
        }
    }

    return numNewIndices;
}
#endif

#ifdef NONMATCHING
/* It inlines _rwD3D9MeshGetNumVerticesMinIndex, with that draft's zero extension in its loop; otherwise the frame: the
   original keeps the index buffer pointer, the start index and the current instance data in the slots of the dead
   owner, resEntryPoint and type arguments (0x1c bytes of locals against cl's 0x28), and the stores of an instance's
   material, vertexAlpha and vertexShader are in another order */
RwResEntry *
_rxD3D9Instance(void *object, void *owner, RwUInt8 type, RwResEntry **resEntryPoint, RpMeshHeader *meshHeader,
                RxD3D9AllInOneInstanceCallBack instanceCallback, RwBool allocateNative)
{
    RxD3D9ResEntryHeader *resEntryHeader;
    RxD3D9InstanceData *instancedData;
    RwResEntry *resEntry;
    const RpMesh *mesh;
    RxVertexIndex *indexBuffer;
    RwUInt32 numMeshes;
    RwUInt32 startIndex;
    RwUInt32 vertexStart;
    RwUInt32 size;
    RwBool convertToTriList = FALSE;
    RwUInt32 i;

    /* Get the instance data size */
    size = sizeof(RxD3D9ResEntryHeader) + sizeof(RxD3D9InstanceData) * meshHeader->numMeshes;

    if (allocateNative)
    {
        resEntry = (RwResEntry *)RwMalloc(sizeof(RwResEntry) + size, rwMEMHINTDUR_EVENT | rwID_WORLDPIPEMODULE);
        *resEntryPoint = resEntry;
        resEntry->link.next = NULL;
        resEntry->link.prev = NULL;
        resEntry->size = size;
        resEntry->owner = NULL;
        resEntry->ownerRef = NULL;
        resEntry->destroyNotify = _rwD3D9ResourceEntryInstanceDataDestroy;
    }
    else
    {
        resEntry = RwResourcesAllocateResEntry(owner, resEntryPoint, size, _rwD3D9ResourceEntryInstanceDataDestroy);
    }

    /* Blank the RxD3D9ResEntryHeader & RxD3D9InstanceData's to '0' */
    resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);
    memset(resEntryHeader, 0, size);

    /* Set the serial number */
    resEntryHeader->serialNumber = meshHeader->serialNum;

    /* Set the number of meshes */
    resEntryHeader->numMeshes = meshHeader->numMeshes;

    /* Create the index buffer if needed */
    indexBuffer = NULL;
    resEntryHeader->indexBuffer = NULL;
    resEntryHeader->totalNumIndex = 0;

    if (!(meshHeader->flags & rpMESHHEADERUNINDEXED))
    {
        /* Calculate total num indices */
        mesh = (const RpMesh *)(meshHeader + 1);
        numMeshes = meshHeader->numMeshes;
        while (numMeshes--)
        {
            resEntryHeader->totalNumIndex += mesh->numIndices;
            mesh++;
        }

        if (resEntryHeader->totalNumIndex)
        {
            /* A strip with more indices than a list of its triangles would have is converted to a list */
            if (RpMeshHeaderGetPrimType(meshHeader) == rwPRIMTYPETRISTRIP)
            {
                RwUInt32 numTriangles = 0xffffffff / 3;

                if (type == (RwUInt8)-1)
                {
                    numTriangles = ((const RpWorldSector *)object)->numTriangles;
                }
                else if (type == rpATOMIC)
                {
                    numTriangles = ((const RpAtomic *)object)->geometry->numTriangles;
                }

                if (resEntryHeader->totalNumIndex > numTriangles * 3)
                {
                    convertToTriList = TRUE;
                    resEntryHeader->totalNumIndex = numTriangles * 3;
                }
            }

            if (RwD3D9IndexBufferCreate(resEntryHeader->totalNumIndex, &(resEntryHeader->indexBuffer)))
            {
                IDirect3DIndexBuffer9_Lock((LPDIRECT3DINDEXBUFFER9)resEntryHeader->indexBuffer, 0, 0,
                                           (void **)&indexBuffer, 0);
            }
        }
    }

    /* Primitive type */
    if (convertToTriList)
    {
        resEntryHeader->primType = D3DPT_TRIANGLELIST;
    }
    else
    {
        resEntryHeader->primType = _RwD3D9PrimConvTable[RpMeshHeaderGetPrimType(meshHeader)];
    }

    /* Initialize the vertex buffers pointers */
    for (i = 0; i < RWD3D9_MAX_VERTEX_STREAMS; i++)
    {
        resEntryHeader->vertexStream[i].vertexBuffer = NULL;
        resEntryHeader->vertexStream[i].offset = 0;
        resEntryHeader->vertexStream[i].stride = 0;
        resEntryHeader->vertexStream[i].geometryFlags = 0;
        resEntryHeader->vertexStream[i].managed = FALSE;
        resEntryHeader->vertexStream[i].dynamicLock = FALSE;
    }

    /* Vertex Declaration */
    resEntryHeader->vertexDeclaration = NULL;

    /* Get the first RxD3D9InstanceData pointer */
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    /* Fill instance data and indices */
    vertexStart = 0;
    startIndex = 0;
    mesh = (const RpMesh *)(meshHeader + 1);
    numMeshes = meshHeader->numMeshes;
    while (numMeshes--)
    {
        RwUInt32 numIndices = mesh->numIndices;

        /* Number of vertices and Min vertex index */
        if (meshHeader->flags & rpMESHHEADERUNINDEXED)
        {
            instancedData->numVertices = numIndices;
            instancedData->minVert = vertexStart;

            vertexStart += numIndices;
        }
        else
        {
            _rwD3D9MeshGetNumVerticesMinIndex(mesh->indices, numIndices, &instancedData->numVertices,
                                              &instancedData->minVert);
        }

        /* Material */
        instancedData->material = mesh->material;

        /* Vertex alpha */
        instancedData->vertexAlpha = FALSE;

        /* Vertex shader */
        instancedData->vertexShader = NULL;

        /* Set the index buffer */
        if (indexBuffer)
        {
            instancedData->startIndex = startIndex;

            if (convertToTriList)
            {
                numIndices = _rwD3D9ConvertToTriList(indexBuffer, mesh->indices, numIndices, instancedData->minVert);
            }
            else if (instancedData->minVert)
            {
                const RxVertexIndex *indexSrc = mesh->indices;
                RxVertexIndex *indexDst = indexBuffer;
                RwUInt32 n = numIndices;

                while (n--)
                {
                    *indexDst++ = (RxVertexIndex)(*indexSrc++ - instancedData->minVert);
                }
            }
            else
            {
                memcpy(indexBuffer, mesh->indices, sizeof(RxVertexIndex) * numIndices);
            }

            instancedData->numIndex = numIndices;

            if (resEntryHeader->primType == D3DPT_TRIANGLELIST)
            {
                _rwD3D9SortTriListIndices(indexBuffer, numIndices);
            }

            indexBuffer += numIndices;
            startIndex += numIndices;
        }
        else
        {
            instancedData->startIndex = 0;
            instancedData->numIndex = 0;
        }

        /* Primitives */
        switch (resEntryHeader->primType)
        {
        case D3DPT_LINELIST:
            instancedData->numPrimitives = numIndices / 2;
            break;

        case D3DPT_LINESTRIP:
            instancedData->numPrimitives = numIndices - 1;
            break;

        case D3DPT_TRIANGLELIST:
            instancedData->numPrimitives = numIndices / 3;
            break;

        case D3DPT_TRIANGLESTRIP:
        case D3DPT_TRIANGLEFAN:
            instancedData->numPrimitives = numIndices - 2;
            break;

        default:
            instancedData->numPrimitives = 0;
            break;
        }

        /* Base index */
        instancedData->baseIndex = 0;

        instancedData++;
        mesh++;
    }

    if (indexBuffer)
    {
        IDirect3DIndexBuffer9_Unlock((LPDIRECT3DINDEXBUFFER9)resEntryHeader->indexBuffer);
    }

    /* Call the instance callback */
    if (instanceCallback)
    {
        if (!instanceCallback(object, resEntryHeader, FALSE))
        {
            if (allocateNative)
            {
                RwFree(resEntry);
            }
            else
            {
                RwResourcesFreeResEntry(resEntry);
            }

            return NULL;
        }
    }

    return resEntry;
}
#endif

void
_rwD3D9EnableClippingIfNeeded(void *object, RwUInt32 type)
{
    const RwCamera *camera = (const RwCamera *)RWSRCGLOBAL(curCamera);
    RwBool inside;

    if (type == rpATOMIC)
    {
        inside = RwD3D9CameraIsSphereFullyInsideFrustum(camera, RpAtomicGetWorldBoundingSphere((RpAtomic *)object));
    }
    else
    {
        inside = RwD3D9CameraIsBBoxFullyInsideFrustum(camera, RpWorldSectorGetTightBBox((RpWorldSector *)object));
    }

    RwD3D9SetRenderState(D3DRS_CLIPPING, (inside == FALSE));
}

#ifdef NONMATCHING
/* Frame and registers: the original keeps 0 in edi from the pixel shader test on (for the pushes of 0, and as the unlit
   path's alpha flag), and keeps the dither and shade mode in the slots of the flags and object arguments (8 bytes of
   locals against cl's 0xc); the code is otherwise the same */
void
_rxD3D9DefaultRenderCallback(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags)
{
    RxD3D9ResEntryHeader *resEntryHeader;
    RxD3D9InstanceData *instancedData;
    RwInt32 numMeshes;
    RwBool lighting;
    RwBool vertexAlphaBlend;
    RwUInt32 lastRenderFlags;

    /* Set clipping */
    RwD3D9SetPixelShader(NULL);
    _rwD3D9EnableClippingIfNeeded(object, type);

    /* Get header */
    resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);

    /* Set Indices */
    if (resEntryHeader->indexBuffer != NULL)
    {
        RwD3D9SetIndices(resEntryHeader->indexBuffer);
    }

    /* Set the stream sources */
    _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

    /* Vertex Declaration */
    RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

    /* Get lighting state */
    RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);

    if (!lighting && !(flags & rxGEOMETRY_PRELIT))
    {
        /* Nothing to light it with: draw it black, with the textures' alpha */
        RwUInt32 ditherEnable;
        RwUInt32 shadeMode;
        RwBool alphaBlend = FALSE;

        RwD3D9GetRenderState(D3DRS_DITHERENABLE, &ditherEnable);
        RwD3D9GetRenderState(D3DRS_SHADEMODE, &shadeMode);

        _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, 0xff000000);
        RwD3D9SetRenderState(D3DRS_DITHERENABLE, FALSE);
        RwD3D9SetRenderState(D3DRS_SHADEMODE, D3DSHADE_FLAT);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);

        RwD3D9SetTexture(NULL, 0);

        /* Get the instanced data */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            if ((flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2)) && instancedData->material->texture &&
                _rwD3D9TextureHasAlpha(instancedData->material->texture))
            {
                RwD3D9SetTexture(instancedData->material->texture, 0);

                if (!alphaBlend)
                {
                    alphaBlend = TRUE;

                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                }
            }
            else
            {
                if (alphaBlend)
                {
                    alphaBlend = FALSE;

                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);

                    RwD3D9SetTexture(NULL, 0);
                }
            }

            /* Vertex shader */
            RwD3D9SetVertexShader(instancedData->vertexShader);

            /* Draw the indexed primitive */
            if (resEntryHeader->indexBuffer != NULL)
            {
                RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                           instancedData->numVertices, instancedData->startIndex,
                                           instancedData->numPrimitives);
            }
            else
            {
                RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex,
                                    instancedData->numPrimitives);
            }

            /* Move onto the next instancedData */
            instancedData++;
        }

        RwD3D9SetRenderState(D3DRS_DITHERENABLE, ditherEnable);
        RwD3D9SetRenderState(D3DRS_SHADEMODE, shadeMode);

        return;
    }

    vertexAlphaBlend = _rwD3D9RenderStateIsVertexAlphaEnable();

    lastRenderFlags = 0x80000000;

    /* Get the instanced data */
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    numMeshes = resEntryHeader->numMeshes;
    while (numMeshes--)
    {
        const RpMaterial *material = instancedData->material;
        const RwRGBA *matcolor = &(material->color);
        RwUInt32 renderFlags = 0;

        if ((0xFF != matcolor->alpha) || instancedData->vertexAlpha)
        {
            if (!vertexAlphaBlend)
            {
                vertexAlphaBlend = TRUE;

                _rwD3D9RenderStateVertexAlphaEnable(TRUE);
            }
        }
        else
        {
            if (vertexAlphaBlend)
            {
                vertexAlphaBlend = FALSE;

                _rwD3D9RenderStateVertexAlphaEnable(FALSE);
            }
        }

        if (lighting)
        {
            RwD3D9SetSurfaceProperties(&(material->surfaceProps), matcolor, flags);
        }
        else if ((flags & rxGEOMETRY_MODULATE) && *((const RwUInt32 *)matcolor) != 0xffffffff)
        {
            RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, ((((RwUInt32)matcolor->alpha) << 24) |
                                                       (((RwUInt32)matcolor->red) << 16) |
                                                       (((RwUInt32)matcolor->green) << 8) |
                                                       ((RwUInt32)matcolor->blue)));

            renderFlags = 2;
        }

        if (material->texture && (flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2)))
        {
            RwD3D9SetTexture(material->texture, 0);

            renderFlags |= 1;
        }
        else
        {
            RwD3D9SetTexture(NULL, 0);
        }

        if (renderFlags != lastRenderFlags)
        {
            if (renderFlags & 1)
            {
                if (!(lastRenderFlags & 1))
                {
                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                }

                if (renderFlags & 2)
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
                }
                else if (lastRenderFlags == 3)
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
                }
            }
            else
            {
                if (renderFlags & 2)
                {
                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
                }
                else
                {
                    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
                    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
                }

                if (lastRenderFlags == 3)
                {
                    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
                    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
                }
            }

            lastRenderFlags = renderFlags;
        }

        /* Vertex shader */
        RwD3D9SetVertexShader(instancedData->vertexShader);

        /* Draw the indexed primitive */
        if (resEntryHeader->indexBuffer != NULL)
        {
            RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0,
                                       instancedData->numVertices, instancedData->startIndex,
                                       instancedData->numPrimitives);
        }
        else
        {
            RwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
        }

        /* Move onto the next instancedData */
        instancedData++;
    }

    if (lastRenderFlags == 3)
    {
        RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    }
}
#endif

void
RxD3D9AllInOneSetInstanceCallBack(RxPipelineNode *node, RxD3D9AllInOneInstanceCallBack callback)
{
    ((_rxD3D9InstanceNodeData *)node->privateData)->instanceCallback = callback;
}

RxD3D9AllInOneInstanceCallBack
RxD3D9AllInOneGetInstanceCallBack(RxPipelineNode *node)
{
    return ((_rxD3D9InstanceNodeData *)node->privateData)->instanceCallback;
}

void
RxD3D9AllInOneSetReinstanceCallBack(RxPipelineNode *node, RxD3D9AllInOneReinstanceCallBack callback)
{
    ((_rxD3D9InstanceNodeData *)node->privateData)->reinstanceCallback = callback;
}

RxD3D9AllInOneReinstanceCallBack
RxD3D9AllInOneGetReinstanceCallBack(RxPipelineNode *node)
{
    return ((_rxD3D9InstanceNodeData *)node->privateData)->reinstanceCallback;
}

void
RxD3D9AllInOneSetLightingCallBack(RxPipelineNode *node, RxD3D9AllInOneLightingCallBack callback)
{
    ((_rxD3D9InstanceNodeData *)node->privateData)->lightingCallback = callback;
}

RxD3D9AllInOneLightingCallBack
RxD3D9AllInOneGetLightingCallBack(RxPipelineNode *node)
{
    return ((_rxD3D9InstanceNodeData *)node->privateData)->lightingCallback;
}

void
RxD3D9AllInOneSetRenderCallBack(RxPipelineNode *node, RxD3D9AllInOneRenderCallBack callback)
{
    ((_rxD3D9InstanceNodeData *)node->privateData)->renderCallback = callback;
}

RxD3D9AllInOneRenderCallBack
RxD3D9AllInOneGetRenderCallBack(RxPipelineNode *node)
{
    return ((_rxD3D9InstanceNodeData *)node->privateData)->renderCallback;
}
