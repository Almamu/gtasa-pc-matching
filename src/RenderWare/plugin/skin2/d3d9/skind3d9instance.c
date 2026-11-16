#include <string.h>

/* Direct3D 9 first, so that rwcore.h gives the driver's macros */
#include "../../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>

#include "../skin.h"
#include "skind3d9.h"

/* The skin plugin's D3D9 instancing (the SDK's plugin/skin2/d3d9/skind3d9instance.obj in rpskin.lib, which has the
   game's bytes). Android's driver is OpenGL, so only the names come from it and the SDK object, and the bodies come from
   the asm */

/* D3D9pipe.c's */
void _rwD3D9ResourceEntryInstanceDataDestroy(RwResEntry *repEntry);
void _rwD3D9MeshGetNumVerticesMinIndex(const RxVertexIndex *indices, RwUInt32 numIndices, RwUInt32 *numVertices,
                                       RwUInt32 *minVertex);
void _rwD3D9SortTriListIndices(RxVertexIndex *indices, RwUInt32 numIndices);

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

/* The header is worked out from resEntry again after the vertex stream loop and before the triangle list test, as
   the original reloads it there (its slot holds the index copy's count in between). numMeshes is a RwUInt16, as the
   mesh header's count: the original tests it as a word. FAKEMATCH (#1973): the original unlocks the index buffer through
   the address of the header's indexBuffer it worked out when clearing it, kept in a slot of its own through the mesh
   loop; reading it through a copy of the header from before the reassignments is one form that gives that, and reading
   it through resEntry + 1 is 4 bytes of frame and 2 instructions off, and through resEntryHeader 50 */
RwResEntry *
_rxD3D9SkinInstance(RpAtomic *atomic, void *owner, RwResEntry **resEntryPoint, RpMeshHeader *meshHeader)
{
    RpGeometry *geometry;
    RpHAnimHierarchy *hierarchy;
    RpSkin *skin;
    RxD3D9ResEntryHeader *resEntryHeader;
    RxD3D9ResEntryHeader *firstHeader;
    RxD3D9InstanceData *instancedData;
    RwResEntry *resEntry;
    const RpMesh *mesh;
    RxVertexIndex *indexBuffer;
    RwUInt16 numMeshes;
    RwUInt32 startIndex;
    RwUInt32 size;
    RwUInt32 lockFlags;
    RwInt32 i;

    /* Get the instance data size */
    size = sizeof(RxD3D9ResEntryHeader) + sizeof(RxD3D9InstanceData) * meshHeader->numMeshes;

    resEntry = RwResourcesAllocateResEntry(owner, resEntryPoint, size, _rwD3D9ResourceEntryInstanceDataDestroy);

    /* Blank the RxD3D9ResEntryHeader & RxD3D9InstanceData's to '0' */
    resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);
    memset(resEntryHeader, 0, size);
    firstHeader = resEntryHeader;

    /* Set the serial number */
    resEntryHeader->serialNumber = meshHeader->serialNum;

    /* Set the number of meshes */
    resEntryHeader->numMeshes = meshHeader->numMeshes;

    /* Create the index buffer */
    indexBuffer = NULL;
    resEntryHeader->indexBuffer = NULL;
    resEntryHeader->totalNumIndex = 0;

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
        if (RwD3D9IndexBufferCreate(resEntryHeader->totalNumIndex, &(resEntryHeader->indexBuffer)))
        {
            IDirect3DIndexBuffer9_Lock((LPDIRECT3DINDEXBUFFER9)resEntryHeader->indexBuffer, 0, 0, (void **)&indexBuffer,
                                       0);
        }
    }

    /* Primitive type */
    resEntryHeader->primType = _RwD3D9PrimConvTable[RpMeshHeaderGetPrimType(meshHeader)];

    /* Initialize the vertex buffers pointers */
    for (i = 0; i < RWD3D9_MAX_VERTEX_STREAMS; i++)
    {
        resEntryHeader->vertexStream[i].vertexBuffer = NULL;
        resEntryHeader->vertexStream[i].offset = 0;
        resEntryHeader->vertexStream[i].stride = 0;
        resEntryHeader->vertexStream[i].managed = FALSE;
        resEntryHeader->vertexStream[i].geometryFlags = 0;
    }

    /* Vertex Declaration */
    resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);
    resEntryHeader->vertexDeclaration = NULL;

    /* Get the first RxD3D9InstanceData pointer */
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    /* Fill instance data and indices */
    startIndex = 0;
    mesh = (const RpMesh *)(meshHeader + 1);
    numMeshes = meshHeader->numMeshes;
    while (numMeshes--)
    {
        RwUInt32 numIndices = mesh->numIndices;

        /* Number of vertices and Min vertex index */
        _rwD3D9MeshGetNumVerticesMinIndex(mesh->indices, numIndices, &instancedData->numVertices,
                                          &instancedData->minVert);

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
                instancedData->numPrimitives = numIndices - 2;
                break;

            case D3DPT_TRIANGLEFAN:
                instancedData->numPrimitives = numIndices - 2;
                break;

            default:
                instancedData->numPrimitives = 0;
                break;
        }

        /* Material */
        instancedData->material = mesh->material;

        /* Vertex shader */
        instancedData->vertexShader = NULL;

        /* The vertex buffer offset */
        instancedData->baseIndex = 0;

        /* Vertex alpha */
        instancedData->vertexAlpha = FALSE;

        /* Set the index buffer */
        if (indexBuffer)
        {
            instancedData->numIndex = numIndices;
            instancedData->startIndex = startIndex;

            /* Fill the index buffer */
            if (instancedData->minVert)
            {
                const RxVertexIndex *indexSrc = mesh->indices;
                RxVertexIndex *indexDst = indexBuffer;
                RwUInt32 n = numIndices;

                while (n--)
                {
                    *indexDst = (RxVertexIndex)(*indexSrc - (RxVertexIndex)instancedData->minVert);
                    indexSrc++;
                    indexDst++;
                }
            }
            else
            {
                memcpy(indexBuffer, mesh->indices, sizeof(RxVertexIndex) * numIndices);
            }

            resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);
            if (resEntryHeader->primType == D3DPT_TRIANGLELIST)
            {
                _rwD3D9SortTriListIndices(indexBuffer, numIndices);
            }

            indexBuffer += numIndices;
            startIndex += numIndices;
        }
        else
        {
            instancedData->numIndex = 0;
            instancedData->startIndex = 0;
        }

        instancedData++;
        mesh++;
    }

    if (indexBuffer)
    {
        IDirect3DIndexBuffer9_Unlock((LPDIRECT3DINDEXBUFFER9)firstHeader->indexBuffer);
    }

    geometry = RpAtomicGetGeometry(atomic);
    hierarchy = RPSKINATOMICGETDATA(atomic)->hierarchy;
    skin = *RPSKINGEOMETRYGETDATA(geometry);

    if (skin)
    {
        /* The vertex shader needs the bone matrices of a mesh at a time when the skin is split */
        if (skin->skinSplitData.meshRLECount)
        {
            skin->platformData.numShaderBones = skin->skinSplitData.boneLimit;
        }
        else
        {
            skin->platformData.numShaderBones = skin->boneData.numUsedBones;
        }

        if (hierarchy)
        {
            skin->platformData.useVertexShader = _rwD3D9SkinUseVertexShader(atomic);
        }
        else
        {
            skin->platformData.useVertexShader = FALSE;
        }
    }

    resEntryHeader->totalNumVertex = geometry->numVertices;

    _rpD3D9SkinAtomicCreateVertexBuffer(atomic, resEntryHeader, (hierarchy != NULL));

    /* What to instance: everything for the vertex shader, and otherwise what the CPU doesn't skin */
    if (!skin->platformData.useVertexShader)
    {
        RwUInt32 flags = RpGeometryGetFlags(geometry);

        lockFlags = rpGEOMETRYLOCKVERTICES;

        if ((flags & rpGEOMETRYNORMALS) == rpGEOMETRYNORMALS)
        {
            lockFlags = rpGEOMETRYLOCKVERTICES | rpGEOMETRYLOCKNORMALS;
        }

        if ((flags & rpGEOMETRYPRELIT) == rpGEOMETRYPRELIT)
        {
            lockFlags |= rpGEOMETRYLOCKPRELIGHT;
        }

        for (i = 0; i < geometry->numTexCoordSets; i++)
        {
            lockFlags |= (rpGEOMETRYLOCKTEXCOORDS1 << i);
        }

        resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);

        if (!resEntryHeader->vertexStream[0].managed)
        {
            lockFlags &= ~resEntryHeader->vertexStream[0].geometryFlags;
        }
    }
    else
    {
        lockFlags = rpGEOMETRYLOCKALL;
    }

    _rpD3D9SkinGeometryReinstance(atomic, resEntryHeader, hierarchy, lockFlags);

    return resEntry;
}

#ifdef NONMATCHING

/* The declaration element of a usage, which has to be there */
#define D3D9FINDELEMENT(_n, _usage, _usageIndex)                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        (_n) = 0;                                                                                                      \
        while (declaration[(_n)].Usage != (_usage) || declaration[(_n)].UsageIndex != (_usageIndex))                   \
        {                                                                                                              \
            (_n)++;                                                                                                    \
        }                                                                                                              \
    }                                                                                                                  \
    while (0)

/* CURRENT (stalecom, 2026-11-15): 1245 bytes, 151 masked instructions off (rank-drafts on 0233fa941); against the SDK
   object, 507 instructions to its 514 since solo93 (61 with registers masked). The flow and the calls are the SDK's.
   Rule: VC6's multi-pass colouring (#2648): each failed range is split and its pieces take the first free of esi,
   edi, ebx in later passes, and VC6's weight rule decides which ranges fail (#2677,
   docs/symptoms/2026-11-15-2027-vc6-a-range-gets-no-register-*). Requirement: geometry's range coloured in a pass ahead
   of resEntryHeader's and numStreams' pieces, so that the SDK's order comes out (geometry esi, numStreams edi,
   resEntryHeader ebx; here resEntryHeader's long piece takes esi in the 4th pass, numStreams' edi in the 5th and
   geometry ebx in the 6th); lockedSinceLastInst then reloaded from its slot through the lock loop, and the locals'
   slots, which should follow the colouring (#2641). Evidence: rpskin.lib's skind3d9instance.obj has the game's
   instructions exactly (514 of 514), so the gap is this source. No form found: #2648's textual-reference lever has no
   backed form here (rwcol3, #2652: VC6 folds local copies of parameters and addresses before counting references),
   and vc6spill (#2677) left it unchanged. Next lever: model the colouring's retry and split passes (ida/vc6r kit).
   History (the figures in the older notes are out of date): */
/* (sdk) Compiled with NONMATCHING and compared with the SDK object function by function, relocations named: 406
   instructions off it, 199 with registers masked (ours 492 instructions, the SDK object 514); the calls are the same.
   rpskinmatfx.lib's copy of skind3d9instance.obj is byte-identical. The first difference is the stream lock loop:
   the SDK object keeps n in a slot and works `&resEntryHeader->vertexStream[n]` out each pass (`lea eax, [ecx + 1];
   shl eax, 4; add eax, ebx`) and `&lockedVertexBuffer[n]` as `[esp + 4*ecx + 18h]`, where VC6 here walks two pointers;
   writing `resEntryHeader->vertexStream[n].` at each use instead of the vertexStream local compiles the same */
/* (free5, 2026-11-13) The SDK's own rpskin.lib skind3d9instance.obj (48 build 9044, the compiler the build uses) has the original's
   instructions exactly (514 of 514, relocations aside), so the game has the SDK's code as built and the gap is in this
   source (334 normalised instructions off). #2308's count of differences came from its script writing `[eax + 2*eax]`
   and `[eax + eax*2]` differently and stopping at the first jump table. Not worked further in that pass */
/* (rw4) Under VC6 the frame is now the original's (ebp frame aligned to 8, 0x1bc bytes), but 322 of 476 instructions
   still differ: the resource entry header is in esi in the original (edi here), atomic in ebx (esi here), and the
   locals' slots differ (a lea of [esp+0ch] against [esp+0c4h]) */
/* (solo93, 2026-11-15) The declaration's element count goes into n, which the stream loops then count with: the
   original's n is in the slot GetDeclaration was given (address taken, so VC6 keeps it in memory and works
   &resEntryHeader->vertexStream[n] and &lockedVertexBuffer[n] out from it each pass, where a numElements of its own
   left n in a register and walked two pointers). 259 lines off to 151 (61 with registers masked, 507 instructions
   against 514). Left: geometry in ebx where the original has esi, resEntryHeader in edi for ebx, numStreams in esi for
   edi, lockedSinceLastInst kept in ebx through the lock loop where the original reloads it from its slot, and the
   locals' slots (lockedVertexBuffer at 14h against 18h, skin at 2ch against 10h); hoisting the blocks' declarations to
   the top changes nothing */
/* (from before the VC6 build, compiled with cl; rw4 has VC6's frame the original's) The frame: the original has an
   ebp frame aligned to 8 bytes (push ebp / mov ebp, esp / and esp, -8, 0x1bc bytes of
   locals), where cl gives it a plain esp frame of 0x1b4 bytes, so every slot and register differs. The flow and the
   calls are the original's */
/* (rwsweep, 2026-11-15) COLOURING and FRAME LAYOUT from the first block (252 off, 85 masked): geometry in ebx here
   and esi in the SDK object (and resEntryHeader's pointer in edi here, ebx there), and the slots differ at once
   (0x2c->0x10 x3, 0x30->0x24, 0x20->0x30). Not rotation (both are callee-saved coloured ranges). Requirement:
   geometry's range ahead of the one that takes esi here, and the SDK's slot order; neither has a backed form yet */
/* (rwcol2, 2026-11-15) The three swapped callee-saved registers are one colouring ORDER: the SDK object colours
   geometry first (esi), then numStreams (edi), then resEntryHeader (ebx). Here VC6 runs about ten colouring passes,
   and each split piece takes the first free of esi/edi/ebx in turn: resEntryHeader's long piece (id 49, prio 12,
   weight 26) in the 4th pass, numStreams' (id 10, prio 15) in the 5th, and geometry's (id 69, prio 32, live from the
   entry through the stream loops) in the 6th, when only ebx is left. So the gap is which ranges fail and get split
   in the earlier passes, not their final priorities. It isn't an entry overlap: geometry's load is the first
   instruction after the pushes in both objects. Requirement: geometry's range coloured in a pass ahead of
   resEntryHeader's and numStreams' pieces */
void
_rpD3D9SkinGeometryReinstance(RpAtomic *atomic, RxD3D9ResEntryHeader *resEntryHeader, RpHAnimHierarchy *hierarchy,
                              RwUInt32 lockedSinceLastInst)
{
    RpGeometry *geometry;
    RpSkin *skin;
    RwUInt32 usageFlags;
    RwInt32 numTextureCoords;
    D3DVERTEXELEMENT9 declaration[18];
    RwUInt8 *lockedVertexBuffer[RWD3D9_MAX_VERTEX_STREAMS];
    RwUInt32 numStreams;
    RwUInt32 n;
    RwUInt32 declarationIndex;

    geometry = RpAtomicGetGeometry(atomic);

    usageFlags = RpD3D9GeometryGetUsageFlags(geometry);

    skin = *RPSKINGEOMETRYGETDATA(geometry);

    numTextureCoords = RpGeometryGetNumTexCoordSets(geometry);

    /* Get the vertex declaration */
    IDirect3DVertexDeclaration9_GetDeclaration((LPDIRECT3DVERTEXDECLARATION9)resEntryHeader->vertexDeclaration,
                                               declaration, &n);

    /* Count the streams */
    numStreams = 0;
    n = 0;
    while (declaration[n].Type != D3DDECLTYPE_UNUSED)
    {
        if (declaration[n].Stream >= numStreams)
        {
            numStreams = declaration[n].Stream + 1;
        }

        n++;
    }

    /* Lock the vertex buffers */
    lockedVertexBuffer[0] = NULL;
    lockedVertexBuffer[1] = NULL;

    for (n = 0; n < numStreams; n++)
    {
        RxD3D9VertexStream *vertexStream = &resEntryHeader->vertexStream[n];

        if (lockedSinceLastInst == rpGEOMETRYLOCKALL || (lockedSinceLastInst & vertexStream->geometryFlags))
        {
            const RwUInt32 lockSize = vertexStream->stride * resEntryHeader->totalNumVertex;

            if (!vertexStream->managed && !vertexStream->offset)
            {
                lockedSinceLastInst |= vertexStream->geometryFlags;

                IDirect3DVertexBuffer9_Lock((LPDIRECT3DVERTEXBUFFER9)vertexStream->vertexBuffer, 0, 0,
                                            (void **)&lockedVertexBuffer[n], D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            }
            else
            {
                IDirect3DVertexBuffer9_Lock((LPDIRECT3DVERTEXBUFFER9)vertexStream->vertexBuffer, vertexStream->offset,
                                            lockSize, (void **)&lockedVertexBuffer[n], D3DLOCK_NOSYSLOCK);
            }
        }
    }

    /* Positions */
    if (lockedSinceLastInst & rpGEOMETRYLOCKVERTICES)
    {
        D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_POSITION, 0);

        _rpD3D9VertexDeclarationInstV3d(declaration[declarationIndex].Type,
                                        lockedVertexBuffer[declaration[declarationIndex].Stream] +
                                            declaration[declarationIndex].Offset,
                                        geometry->morphTarget[0].verts, resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[declarationIndex].Stream].stride);
    }

    /* Weights and indices, for the vertex shader */
    if (skin && skin->platformData.useVertexShader && lockedSinceLastInst == rpGEOMETRYLOCKALL)
    {
        const RwUInt32 numUsedBones = skin->boneData.numUsedBones;
        RwUInt8 indexRemap[255];
        RwUInt32 stream;

        if (skin->vertexMaps.maxWeights > 1)
        {
            RwMatrixWeights *weights;

            D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_BLENDWEIGHT, 0);

            weights = skin->vertexMaps.matrixWeights;
            stream = declaration[declarationIndex].Stream;

            /* A weight over 1 is clamped */
            for (n = 0; n < resEntryHeader->totalNumVertex; n++)
            {
                if (weights[n].w0 > 1.0f)
                {
                    weights[n].w0 = 1.0f;
                    weights[n].w1 = 0.0f;
                    weights[n].w2 = 0.0f;
                    weights[n].w3 = 0.0f;
                }
            }

            _rpD3D9VertexDeclarationInstWeights(declaration[declarationIndex].Type,
                                                lockedVertexBuffer[stream] + declaration[declarationIndex].Offset,
                                                (const RwV4d *)weights, resEntryHeader->totalNumVertex,
                                                resEntryHeader->vertexStream[stream].stride);
        }

        D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_BLENDINDICES, 0);

        memset(indexRemap, 0, sizeof(indexRemap));

        stream = declaration[declarationIndex].Stream;

        /* Each bone's first constant, 3 a bone */
        if (skin->skinSplitData.meshRLECount)
        {
            RwUInt8 *matrixRemapIndices = skin->skinSplitData.matrixRemapIndices;
            RwUInt32 numNodes;

            if (matrixRemapIndices[0] >= hierarchy->numNodes)
            {
                matrixRemapIndices[0] = 0;
            }

            numNodes = hierarchy->numNodes;

            for (n = 0; n < numNodes; n++)
            {
                if (matrixRemapIndices[n] < 0xff)
                {
                    indexRemap[n] = (RwUInt8)(matrixRemapIndices[n] * 3);
                }
            }
        }
        else
        {
            const RwUInt32 numNodes = hierarchy->numNodes;

            if (numNodes <= _rpSkinGlobals.platform.maxNumBones)
            {
                for (n = 0; n < numNodes; n++)
                {
                    indexRemap[n] = (RwUInt8)(n * 3);
                }
            }
            else
            {
                const RwUInt8 *usedBoneList = skin->boneData.usedBoneList;

                indexRemap[0] = 0;

                for (n = 0; n < numUsedBones; n++)
                {
                    indexRemap[usedBoneList[n]] = (RwUInt8)(n * 3);
                }
            }
        }

        _rpD3D9VertexDeclarationInstIndicesRemap(declaration[declarationIndex].Type,
                                                 lockedVertexBuffer[stream] + declaration[declarationIndex].Offset,
                                                 skin->vertexMaps.matrixIndices, indexRemap,
                                                 resEntryHeader->totalNumVertex,
                                                 resEntryHeader->vertexStream[stream].stride);
    }

    /* Normals */
    if ((RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS) && (lockedSinceLastInst & rpGEOMETRYLOCKNORMALS))
    {
        D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_NORMAL, 0);

        _rpD3D9VertexDeclarationInstV3d(declaration[declarationIndex].Type,
                                        lockedVertexBuffer[declaration[declarationIndex].Stream] +
                                            declaration[declarationIndex].Offset,
                                        geometry->morphTarget[0].normals, resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[declarationIndex].Stream].stride);
    }

    /* Tangents */
    if ((usageFlags & rpD3D9GEOMETRYUSAGE_CREATETANGENTS) &&
        (lockedSinceLastInst & (rpGEOMETRYLOCKVERTICES | rpGEOMETRYLOCKNORMALS | rpGEOMETRYLOCKTEXCOORDSALL)))
    {
        D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_TANGENT, 0);

        _rpD3D9VertexDeclarationInstTangent(declaration[declarationIndex].Type,
                                            lockedVertexBuffer[declaration[declarationIndex].Stream] +
                                                declaration[declarationIndex].Offset,
                                            geometry->morphTarget[0].verts, geometry->texCoords[numTextureCoords - 1],
                                            resEntryHeader,
                                            resEntryHeader->vertexStream[declaration[declarationIndex].Stream].stride);
    }

    /* Texture coordinates */
    if (numTextureCoords && (lockedSinceLastInst & rpGEOMETRYLOCKTEXCOORDSALL))
    {
        for (n = 0; n < (RwUInt32)numTextureCoords; n++)
        {
            if (lockedSinceLastInst & (rpGEOMETRYLOCKTEXCOORDS1 << n))
            {
                D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_TEXCOORD, n);

                _rpD3D9VertexDeclarationInstV2d(
                    declaration[declarationIndex].Type,
                    lockedVertexBuffer[declaration[declarationIndex].Stream] + declaration[declarationIndex].Offset,
                    (const RwV2d *)geometry->texCoords[n], resEntryHeader->totalNumVertex,
                    resEntryHeader->vertexStream[declaration[declarationIndex].Stream].stride);
            }
        }
    }

    /* Prelight */
    if ((RpGeometryGetFlags(geometry) & rpGEOMETRYPRELIT) && (lockedSinceLastInst & rpGEOMETRYLOCKPRELIGHT))
    {
        RxD3D9InstanceData *instancedData;
        RwUInt8 **vertexBuffer;
        RwUInt32 offset;
        RwUInt32 stride;
        RwUInt32 numMeshes;

        D3D9FINDELEMENT(declarationIndex, D3DDECLUSAGE_COLOR, 0);

        vertexBuffer = &lockedVertexBuffer[declaration[declarationIndex].Stream];
        offset = declaration[declarationIndex].Offset;
        stride = resEntryHeader->vertexStream[declaration[declarationIndex].Stream].stride;

        numMeshes = resEntryHeader->numMeshes;
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

        do
        {
            instancedData->vertexAlpha = _rpD3D9VertexDeclarationInstColor(
                *vertexBuffer + offset + instancedData->minVert * stride, geometry->preLitLum + instancedData->minVert,
                instancedData->numVertices, stride);

            instancedData++;
        }
        while (--numMeshes);
    }

    /* Unlock the vertex buffers */
    for (n = 0; n < numStreams; n++)
    {
        if (lockedVertexBuffer[n])
        {
            IDirect3DVertexBuffer9_Unlock((LPDIRECT3DVERTEXBUFFER9)resEntryHeader->vertexStream[n].vertexBuffer);
        }
    }
}

/* (zcmp, 2026-11-14) The zero-compare hunks: here the destroy loop's zero (eax) lives on through the
   `skin == NULL || useVertexShader || !hasHierarchy` test (`cmp ecx, eax`, `cmp [ecx+20h], eax`, `cmp [esp+0c8h],
   eax`) and the second skin test makes another zero (`xor ecx, ecx; cmp eax, ecx`), where the SDK object loads each
   operand and tests it. hasHierarchy is a parameter and skin a variable in both, so it isn't the rule's admission: in
   the SDK the zero's range ends at the destroy loop (usageFlags takes eax), the constant 1 gets edx and numStreams
   stays in memory, the allocation the notes below describe */
/* (tri4, 2026-11-13, VC6 logs) Allocator: the log colours numStreams (id=9, prio -7, weight 38) into edi, while the
   original keeps it in memory, which VC6 does only for a range whose weight isn't positive; resEntryHeader and the
   flags are split into several ranges (edi, ebx, eax, memory). No source lever found in the time given.
   (rw27, VC6) The original's numStreams sits in memory through the declaration code (loaded into edx at each use)
   and in ebx after RwD3D9CreateVertexDeclaration. Counting the empty streams off in a second variable from there
   (numUsed = numStreams) puts numStreams in memory, but grows the code to 0x737 bytes and moves the other slots; not
   kept */
/* (rw25, VC6) The destroy loop as a for with the stream pointer set at the top of each pass gives the original's loop
   exactly (a pointer to the streams' stride, counted down from 2; the do/while, written for cl 13, or the streams
   indexed in a for give a pointer to the stream and the frame's slots one place off): 0x721 bytes against 0x720, 1547
   bytes differ (1613 before). Still off: numStreams is in edi here where the original keeps it in memory and loads it
   into edx where it's used, which leaves the original edi and ecx for the constants 4 and 12 (`add esi, edi`, `or
   word ptr [eax + 0ch], di`) where VC6 here writes them as immediates; and the slots of geometryFlags, usageFlags and
   numTextureCoords. RwInt32 for numStreams, stream or declarationIndex changes nothing */
/* (rw4) Under VC6: 154 of 569 instructions off (0x732 bytes against 0x720); not tried further */
/* Registers and slots: the original walks the old vertex streams with a pointer to their stride, keeps the resource
   entry header in edi and loads each stream's offset before testing managed; cl uses a pointer to the stream and ebp.
   The flow and the calls are the original's (0x727 bytes against 0x720) */
/* (rwsweep, 2026-11-15) FRAME LAYOUT first (246 off, 113 masked): registers agree through the first 15 instructions;
   the first difference is the slot of geometry->numVertices ([esp+18h] here, [esp+20h] there), then the usage flags
   (0x18->0x14) and the morph-target count (0x1c->0x20). Requirement: the SDK's slot order for those three, before
   anything else */
/* (vc6frame2, 2026-11-15, VC6 frame log hook) The frame (172 bytes) is sorted by references per byte, and the SDK's
   order (d3dCaps, usageFlags, numStreams, the geometryFlags slot, numTextureCoords, skin) is exactly what numStreams
   5 -> 7 or 8 references and n 3 -> 0 give (fsim.py). Both are memory references after register allocation: the
   original keeps numStreams in memory where VC6 here colours it into edi (the notes above), and its destroy loop
   walks the streams with a pointer, so n has no slot. The frame follows the colouring */
/* (rwcol2, 2026-11-15) After the stream-count if/else the SDK object keeps numStreams in edx, not a callee-saved
   register. In the one-stream arm the constant 1 is materialised once (`mov edx, 1`), stored to numStreams' slot and
   used as managed's byte (`mov [ebp+0eh], dl`). The two-stream arm stores 2 to the slot and reloads it into edx
   after the _rpD3D9AddDynamicGeometry call. Each `numStreams - 1` is then `lea eax, [edx-1]`. That frees edi for the
   constant 4 (`mov edi, 4`, `add esi, edi`, `or word ptr [eax+0ch], di`) and esi for declarationIndex's 1. Here
   numStreams' range takes edi and the 4s stay immediates. Requirement as vc6frame2's: numStreams' main range gets no
   register (split, with edx pieces at its uses), and the frame order follows */
/* (asm22, 2026-11-16) Read off the SDK object: numStreams has a slot ([esp+18h] at the arms) and both arms store to
   it. The one-stream arm's `mov edx, 1` also gives managed's byte, and the two-stream arm reloads the slot into edx
   right after _rpD3D9AddDynamicGeometry. So the main range is split around that call, with a caller-saved piece after
   it. A greedy search over volatile reads and stores (one occurrence at a time, as matched 7578c0) gets 375 -> 265
   disassembly lines at best (numStreams read volatile in the prelight's stream select); all of them volatile is 492;
   volatile stores in the arms, a default of 1 ahead of the if, or managed stored first are worse. */
/* (rwcol3, 2026-11-15) Neither RpAtomicGetGeometry(atomic) for _rpD3D9AddDynamicGeometry's argument (252) nor the
   one-stream arm's managed store through resEntryHeader (605) moves numStreams out of edi */
RwBool
_rpD3D9SkinAtomicCreateVertexBuffer(RpAtomic *atomic, RxD3D9ResEntryHeader *resEntryHeader, RwBool hasHierarchy)
{
    const D3DCAPS9 *d3dCaps;
    RpGeometry *geometry;
    RpSkin *skin;
    RwUInt32 geometryFlags;
    RwUInt32 usageFlags;
    RwInt32 numTextureCoords;
    RxD3D9VertexStream *vertexStream;
    D3DVERTEXELEMENT9 declaration[18];
    RwUInt32 declarationIndex;
    RwUInt32 numStreams;
    RwUInt32 stream;
    RwUInt32 n;

    d3dCaps = (const D3DCAPS9 *)RwD3D9GetCaps();

    geometry = RpAtomicGetGeometry(atomic);

    skin = *RPSKINGEOMETRYGETDATA(geometry);

    geometryFlags = RpGeometryGetFlags(geometry);

    usageFlags = RpD3D9GeometryGetUsageFlags(geometry);

    numTextureCoords = RpGeometryGetNumTexCoordSets(geometry);

    /* Destroy the old vertex buffers */
    for (n = 0; n < RWD3D9_MAX_VERTEX_STREAMS; n++)
    {
        vertexStream = &resEntryHeader->vertexStream[n];

        if (vertexStream->vertexBuffer != NULL)
        {
            if (vertexStream->managed)
            {
                RwD3D9DestroyVertexBuffer(vertexStream->stride, vertexStream->stride * resEntryHeader->totalNumVertex,
                                          vertexStream->vertexBuffer, vertexStream->offset);
            }
            else if (vertexStream->offset == 0 && !vertexStream->dynamicLock)
            {
                RwD3D9DynamicVertexBufferDestroy(vertexStream->vertexBuffer);
            }

            vertexStream->vertexBuffer = NULL;
        }

        vertexStream->offset = 0;
        vertexStream->stride = 0;
        vertexStream->geometryFlags = 0;
        vertexStream->managed = FALSE;
        vertexStream->dynamicLock = FALSE;
    }

    vertexStream = &resEntryHeader->vertexStream[0];

    /* What's skinned by the CPU goes in a dynamic stream of its own */
    if (!(usageFlags & rpD3D9GEOMETRYUSAGE_DYNAMICMASK) &&
        (skin == NULL || skin->platformData.useVertexShader || !hasHierarchy ||
         _rwD3D9SkinNeedsAManagedVertexBuffer(atomic, resEntryHeader)))
    {
        numStreams = 1;
        vertexStream[0].managed = TRUE;
    }
    else
    {
        numStreams = 2;
        vertexStream[0].managed = FALSE;
        vertexStream[1].managed = TRUE;

        _rpD3D9AddDynamicGeometry(geometry);
    }

    if (skin && skin->platformData.useVertexShader)
    {
        /* Positions */
        stream = (usageFlags & rpD3D9GEOMETRYUSAGE_DYNAMICPOSITIONS) ? 0 : numStreams - 1;

        declaration[0].Stream = (WORD)stream;
        declaration[0].Offset = (WORD)vertexStream[stream].stride;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;

        vertexStream[stream].stride = sizeof(RwV3d);
        vertexStream[stream].geometryFlags = rpGEOMETRYLOCKVERTICES;

        declarationIndex = 1;

        /* Normals */
        if (geometryFlags & rpGEOMETRYNORMALS)
        {
            stream = (usageFlags & rpD3D9GEOMETRYUSAGE_DYNAMICNORMALS) ? 0 : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;

            if (d3dCaps->DeclTypes & D3DDTCAPS_DEC3N)
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
                vertexStream[stream].stride += sizeof(RwUInt32);
            }
            else
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT3;
                vertexStream[stream].stride += sizeof(RwV3d);
            }

            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_NORMAL;
            declaration[declarationIndex].UsageIndex = 0;

            vertexStream[stream].geometryFlags |= rpGEOMETRYLOCKNORMALS;

            declarationIndex++;
        }

        /* Tangents */
        if (usageFlags & rpD3D9GEOMETRYUSAGE_CREATETANGENTS)
        {
            stream = (usageFlags & (rpD3D9GEOMETRYUSAGE_DYNAMICPOSITIONS | rpD3D9GEOMETRYUSAGE_DYNAMICNORMALS |
                                    rpD3D9GEOMETRYUSAGE_DYNAMICTEXCOORDSALL))
                         ? 0
                         : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;

            if (d3dCaps->DeclTypes & D3DDTCAPS_DEC3N)
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
                vertexStream[stream].stride += sizeof(RwUInt32);
            }
            else
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT3;
                vertexStream[stream].stride += sizeof(RwV3d);
            }

            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_TANGENT;
            declaration[declarationIndex].UsageIndex = 0;

            declarationIndex++;
        }

        /* Prelight */
        if (geometryFlags & rpGEOMETRYPRELIT)
        {
            stream = (usageFlags & rpD3D9GEOMETRYUSAGE_DYNAMICPRELIT) ? 0 : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;
            declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_COLOR;
            declaration[declarationIndex].UsageIndex = 0;
            declarationIndex++;

            vertexStream[stream].stride += sizeof(RwRGBA);
            vertexStream[stream].geometryFlags |= rpGEOMETRYLOCKPRELIGHT;
        }

        /* Texture coordinates */
        for (n = 0; n < (RwUInt32)numTextureCoords; n++)
        {
            const RwV2d *texCoord = (const RwV2d *)geometry->texCoords[n];

            stream = (usageFlags & (rpD3D9GEOMETRYUSAGE_DYNAMICTEXCOORDS1 << n)) ? 0 : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;
            declaration[declarationIndex].Type = _rpD3D9FindFormatV2d(texCoord, resEntryHeader->totalNumVertex);
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
            declaration[declarationIndex].UsageIndex = (BYTE)n;

            vertexStream[stream].stride += _rpD3D9VertexDeclarationGetSize(declaration[declarationIndex].Type);
            vertexStream[stream].geometryFlags |= (rpGEOMETRYLOCKTEXCOORDS1 << n);

            declarationIndex++;
        }

        /* The bones, in the last stream */
        stream = numStreams - 1;

        if (skin->vertexMaps.maxWeights > 1)
        {
            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;

            if (skin->vertexMaps.maxWeights >= 4)
            {
                if (d3dCaps->DeclTypes & D3DDTCAPS_USHORT4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_USHORT4N;
                    vertexStream[stream].stride += 8;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_SHORT4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_SHORT4N;
                    vertexStream[stream].stride += 8;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_UBYTE4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_UBYTE4N;
                    vertexStream[stream].stride += 4;
                }
                else
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
                    vertexStream[stream].stride += 4;
                }
            }
            else if (skin->vertexMaps.maxWeights >= 3)
            {
                if (d3dCaps->DeclTypes & D3DDTCAPS_DEC3N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
                    vertexStream[stream].stride += 4;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_USHORT4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_USHORT4N;
                    vertexStream[stream].stride += 8;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_SHORT4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_SHORT4N;
                    vertexStream[stream].stride += 8;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_UBYTE4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_UBYTE4N;
                    vertexStream[stream].stride += 4;
                }
                else
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
                    vertexStream[stream].stride += 4;
                }
            }
            else
            {
                if (d3dCaps->DeclTypes & D3DDTCAPS_USHORT2N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_USHORT2N;
                    vertexStream[stream].stride += 4;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_SHORT2N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_SHORT2N;
                    vertexStream[stream].stride += 4;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_DEC3N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
                    vertexStream[stream].stride += 4;
                }
                else if (d3dCaps->DeclTypes & D3DDTCAPS_UBYTE4N)
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_UBYTE4N;
                    vertexStream[stream].stride += 4;
                }
                else
                {
                    declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
                    vertexStream[stream].stride += 4;
                }
            }

            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_BLENDWEIGHT;
            declaration[declarationIndex].UsageIndex = 0;
            declarationIndex++;
        }

        declaration[declarationIndex].Stream = (WORD)stream;
        declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;

        if (skin->vertexMaps.maxWeights >= 3)
        {
            if (d3dCaps->DeclTypes & D3DDTCAPS_UBYTE4)
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_UBYTE4;
                vertexStream[stream].stride += 4;
            }
            else
            {
                declaration[declarationIndex].Type = D3DDECLTYPE_SHORT4;
                vertexStream[stream].stride += 8;
            }
        }
        else
        {
            declaration[declarationIndex].Type = D3DDECLTYPE_SHORT2;
            vertexStream[stream].stride += 4;
        }

        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_BLENDINDICES;
        declaration[declarationIndex].UsageIndex = 0;
        declarationIndex++;
    }
    else
    {
        /* Positions */
        declaration[0].Stream = 0;
        declaration[0].Offset = (WORD)vertexStream[0].stride;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;

        vertexStream[0].stride = sizeof(RwV3d);
        vertexStream[0].geometryFlags = rpGEOMETRYLOCKVERTICES;

        declarationIndex = 1;

        /* Normals */
        if (geometryFlags & rpGEOMETRYNORMALS)
        {
            declaration[1].Stream = 0;
            declaration[1].Offset = (WORD)vertexStream[0].stride;
            declaration[1].Type = D3DDECLTYPE_FLOAT3;
            declaration[1].Method = D3DDECLMETHOD_DEFAULT;
            declaration[1].Usage = D3DDECLUSAGE_NORMAL;
            declaration[1].UsageIndex = 0;

            vertexStream[0].stride += sizeof(RwV3d);
            vertexStream[0].geometryFlags |= rpGEOMETRYLOCKNORMALS;

            declarationIndex = 2;
        }

        /* Prelight */
        if (geometryFlags & rpGEOMETRYPRELIT)
        {
            stream = (usageFlags & rpD3D9GEOMETRYUSAGE_DYNAMICPRELIT) ? 0 : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;
            declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_COLOR;
            declaration[declarationIndex].UsageIndex = 0;
            declarationIndex++;

            vertexStream[stream].stride += sizeof(RwRGBA);
            vertexStream[stream].geometryFlags |= rpGEOMETRYLOCKPRELIGHT;
        }

        /* Texture coordinates */
        for (n = 0; n < (RwUInt32)numTextureCoords; n++)
        {
            stream = (usageFlags & (rpD3D9GEOMETRYUSAGE_DYNAMICTEXCOORDS1 << n)) ? 0 : numStreams - 1;

            declaration[declarationIndex].Stream = (WORD)stream;
            declaration[declarationIndex].Offset = (WORD)vertexStream[stream].stride;
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT2;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
            declaration[declarationIndex].UsageIndex = (BYTE)n;
            declarationIndex++;

            vertexStream[stream].stride += sizeof(RwV2d);
            vertexStream[stream].geometryFlags |= (rpGEOMETRYLOCKTEXCOORDS1 << n);
        }
    }

    /* The end */
    declaration[declarationIndex].Stream = 0xff;
    declaration[declarationIndex].Offset = 0;
    declaration[declarationIndex].Type = D3DDECLTYPE_UNUSED;
    declaration[declarationIndex].Method = 0;
    declaration[declarationIndex].Usage = 0;
    declaration[declarationIndex].UsageIndex = 0;

    RwD3D9CreateVertexDeclaration(declaration, &resEntryHeader->vertexDeclaration);

    /* Streams with nothing in them aren't used */
    while (numStreams > 1 && vertexStream[numStreams - 1].stride == 0)
    {
        numStreams--;
    }

    if (numStreams == 1 && vertexStream[0].managed)
    {
        if (!RwD3D9CreateVertexBuffer(vertexStream[0].stride, vertexStream[0].stride * resEntryHeader->totalNumVertex,
                                      &vertexStream[0].vertexBuffer, &vertexStream[0].offset))
        {
            return FALSE;
        }
    }
    else
    {
        for (n = 0; n < numStreams; n++)
        {
            const RwUInt32 size = vertexStream[n].stride * resEntryHeader->totalNumVertex;

            if (vertexStream[n].managed && (d3dCaps->DevCaps2 & D3DDEVCAPS2_STREAMOFFSET))
            {
                if (!RwD3D9CreateVertexBuffer(vertexStream[n].stride, size, &vertexStream[n].vertexBuffer,
                                              &vertexStream[n].offset))
                {
                    return FALSE;
                }
            }
            else
            {
                if (!skin->platformData.useVertexShader &&
                    ((d3dCaps->DevCaps2 & D3DDEVCAPS2_STREAMOFFSET) || numStreams == 1))
                {
                    vertexStream[n].dynamicLock = TRUE;
                }
                else if (!RwD3D9DynamicVertexBufferCreate(size, &vertexStream[n].vertexBuffer))
                {
                    return FALSE;
                }

                vertexStream[n].managed = FALSE;
                vertexStream[n].offset = 0;
            }
        }

        if (numStreams > 1)
        {
            RxD3D9InstanceData *instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

            if (d3dCaps->DevCaps2 & D3DDEVCAPS2_STREAMOFFSET)
            {
                resEntryHeader->useOffsets = TRUE;
            }

            n = resEntryHeader->numMeshes;
            do
            {
                instancedData->baseIndex = instancedData->minVert;
                instancedData++;
            }
            while (--n);

            return TRUE;
        }
    }

    /* The meshes' first vertex in the vertex buffer */
    {
        RxD3D9InstanceData *instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

        resEntryHeader->useOffsets = FALSE;

        n = resEntryHeader->numMeshes;
        do
        {
            instancedData->baseIndex = instancedData->minVert + vertexStream[0].offset / vertexStream[0].stride;
            instancedData++;
        }
        while (--n);
    }

    return TRUE;
}
#endif
