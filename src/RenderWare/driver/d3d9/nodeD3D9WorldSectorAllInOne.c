#include "D3D9pipe.h"
#include "d3d9device.h"

/* The D3D9 driver's world sector all-in-one pipeline node (the SDK's world/pipe/p2/d3d9/nodeD3D9WorldSectorAllInOne.c,
   rpworld.lib's nodeD3D9WorldSectorAllInOne.obj, which has the game's bytes). Android's driver is OpenGL, and its
   nodeOpenGLWorldSectorAllInOne.cpp has the same shape, so the names of functions and globals here are the SDK
   object's symbols, and the bodies come from the asm */

/* A world sector's object type, as the pipelines pass it */
#define D3D9WORLDSECTORTYPE ((RwUInt8)-1)

/* Static in the SDK's object; a draft below, so the asm's is linked and it's declared here as an extern */
RwBool D3D9WorldSectorDefaultInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance);

static void D3D9WorldSectorDefaultLightingCallback(void *object);

static RwBool
D3D9WorldSectorAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params)
{
    _rxD3D9InstanceNodeData *privateData;
    RpWorldSector *sector;
    RpMeshHeader *meshHeader;
    RwResEntry *resEntry;
    RwUInt32 flags;

    sector = (RpWorldSector *)RxPipelineNodeParamGetData(params);
    privateData = (_rxD3D9InstanceNodeData *)self->privateData;

    /* If there aren't any vertices or meshes there's nothing to render */
    if (sector->numVertices > 0)
    {
        meshHeader = sector->mesh;
        if (meshHeader->numMeshes > 0)
        {
            resEntry = sector->repEntry;

            flags = RpWorldGetFlags((const RpWorld *)RWSRCGLOBAL(curWorld));

            if (!(flags & rpWORLDNATIVE))
            {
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

                if (resEntry)
                {
                    /* We have a resEntry so use it */
                    RwResourcesUseResEntry(resEntry);
                }
                else
                {
                    /* Create vertex buffers and instance */
                    resEntry = _rxD3D9Instance(sector, sector, D3D9WORLDSECTORTYPE, &sector->repEntry, meshHeader,
                                               privateData->instanceCallback, (flags & rpWORLDNATIVEINSTANCE) != 0);
                    if (!resEntry)
                    {
                        return FALSE;
                    }
                }
            }

            /* Native instancing only instances: there's nothing to render */
            if (!(flags & rpWORLDNATIVEINSTANCE))
            {
                /* Do we need lighting? */
                if (privateData->lightingCallback)
                {
                    privateData->lightingCallback(sector);
                }

                /* Set up world matrix */
                RwD3D9SetTransformWorld(NULL);

                RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);

                /* Render */
                if (privateData->renderCallback)
                {
                    privateData->renderCallback(resEntry, (void *)sector, D3D9WORLDSECTORTYPE, flags);
                }
            }
        }
    }

    return TRUE;
}

static RwBool
D3D9WorldSectorAllInOnePipelineInit(RxPipelineNode *node)
{
    _rxD3D9InstanceNodeData *instanceData = (_rxD3D9InstanceNodeData *)node->privateData;

    /* Default instance callback */
    instanceData->instanceCallback = D3D9WorldSectorDefaultInstanceCallback;

    /* Default reinstance callback */
    instanceData->reinstanceCallback = NULL;

    /* Default lighting callback */
    instanceData->lightingCallback = D3D9WorldSectorDefaultLightingCallback;

    /* Default render callback */
    instanceData->renderCallback = _rxD3D9DefaultRenderCallback;

    return TRUE;
}

static void
D3D9WorldSectorDefaultLightingCallback(void *object)
{
    const RpWorldSector *sector = (const RpWorldSector *)object;

    if (RpWorldGetFlags((const RpWorld *)RWSRCGLOBAL(curWorld)) & rpWORLDLIGHT)
    {
        RwBool lighting;
        const RwLLLink *cur, *end;

        lighting = _rwD3D9LightsGlobalEnable(rpLIGHTLIGHTWORLD);

        /* For all lights in the sector */
        RWSRCGLOBAL(lightFrame)++;

        cur = rwLinkListGetFirstLLLink(&sector->lightsInWorldSector);
        end = rwLinkListGetTerminator(&sector->lightsInWorldSector);
        while (cur != end)
        {
            RpLightTie *lightTie = rwLLLinkGetData(cur, RpLightTie, lightInWorldSector);

            /* NB lightTie may actually be a dummyTie from a enclosing ForAll */
            if (lightTie->light && (rwObjectTestFlags(lightTie->light, rpLIGHTLIGHTWORLD)))
            {
                lighting |= _rwD3D9LightLocalEnable(lightTie->light);
            }

            /* Next */
            cur = rwLLLinkGetNext(cur);
        }

        _rwD3D9LightsEnable(lighting, (RwUInt32)-1);
    }
    else
    {
        _rwD3D9LightsEnable(FALSE, (RwUInt32)-1);
    }
}

#ifdef NONMATCHING
/* (rwtag, 2026-11-15) Invented forms (tagged-accept policy): a ?: with identical arms in vbSize, the
   CreateVertexDeclaration argument or the managed store, meant to split the creation block, adds code here (126 to
   194 lines); an empty `if` after the declaration call changes nothing (79). */
/* (rwcol, 2026-11-14) Per block (prio.py): vbSize 81 = +72 in the creation block (n=9, 8 refs: load, imul, push) +24
   in the Lock's block (n=12) -15 live through the base index loop; &vertexStream->offset (tv730) 75 = +36 in the
   creation block (4 refs: lea, push) +20 in the loop (n=5) +24 in the Lock's block -5. vbSize's order (137) beats the
   offset's (135) at a tie, so the offset needs 7 more than vbSize. Each range fewer in the creation block gives the
   offset +4 against vbSize (it has half vbSize's refs there), each range more in the loop body +6: two fewer in the
   creation block (e.g. the terminator stores and CreateVertexDeclaration in a block of their own) or two more in the
   loop would do it. Unchanged: the quotient or minVert in a local of its own (folded), the quotient's operands turned
   round, the count's step as a statement, the Lock and the loop reading through resEntryHeader->vertexStream[0] (the
   loop's form takes the offset out of the loop: 160 off), useOffsets after the mesh count, the address parameters
   bracketed */
/* (rwsdk3, 2026-11-13) rpworld.lib's object is the exe's code; against it 79 lines off, 25 with registers masked (the
   ebx/ebp pair only, plus the pushes' order it brings). Taking a reference off vbSize (the size written out in the Lock,
   as the atomic callback writes it, 165; or in the create, 136), the base index loop through
   resEntryHeader->vertexStream[0] (161), managed set before vbSize (80) and the size's operands turned round (79) don't
   swap the pair */
/* VC6 log (rwl2): allocator (nothing to inline: size 1365, no same-file callees). vbSize (prio 81, weight 10) is
   coloured just before the vertex stream's offset address (tv730, prio 75) and takes ebx, as ebp costs it 4600 in the
   pick; the address temporary is then left only ebp. The original has them the other way round, so it needs the
   address coloured first (or ebp cheaper for vbSize); the later swap (offset ebx, sector ebp) follows from it. */
/* (rw27, VC6) vbSize written out in both calls (no local) changes the registers from the function's start (911 bytes
   off) */
/* Registers: from the vertex buffer's creation on, the original keeps the buffer's size in ebp and
   &vertexStream->offset in ebx, then the sector in ebx and the instancing offset in ebp, where cl swaps both pairs;
   the vertex declaration and everything else is the same. Declaration orders, the size's operand order, a separate
   offset for the instancing and setting managed first didn't change it. Under VC6 the same pairs are swapped, and
   declaration orders, sector read through object, a while loop, the instancing data set before the count, and
   managed or vbSize set in the other order don't change them either */
/* (rwsweep, 2026-11-15) COLOURING PRIORITY (confirmed, 79 off, 25 masked): the first difference is the ebx/ebp pair
   at the vertex buffer's creation (vbSize ebx here, ebp in the SDK object; &vertexStream->offset the other way) and
   the pushes' order that follows. Not rotation (both are coloured ranges) and not scheduling. Requirement as rwcol's
   note below: tv730 (the offset's address) must outrank vbSize by 7 (two ranges fewer in the creation block or two
   more in the loop) */
/* (rwcol2, 2026-11-15) In the model, with the creation block's n ranges, tv730 = 4n + 39 and vbSize = 8n + 9, so the
   offset is coloured first for n <= 7 (n = 9 now: tv669, declarationIndex, tv730, vbSize, resEntryHeader,
   vertexStream and three constants). A block boundary between the terminator stores and the size would do it, but
   the SDK object has no code there. Unchanged or worse: vertexStream set again ahead of the size (79), the base index
   loop as a `for` over an index (133), as `while (numMeshes--)` (129), or reading a stream pointer of its own in the
   loop (160) */
/* (rwcol3, 2026-11-15) The Lock's buffer or the create's &vertexBuffer read through resEntryHeader->vertexStream[0]
   give the same bytes (vertexStream is a folded copy, so the macro's second naming adds nothing); the stride read
   that way in the create or in vbSize is worse (83). tv730 needs +7 on vbSize and no textual form found gives it */
RwBool
D3D9WorldSectorDefaultInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance)
{
    const RpWorld *world = (const RpWorld *)RWSRCGLOBAL(curWorld);
    const RpWorldSector *sector = (const RpWorldSector *)object;
    const RwUInt32 flags = RpWorldGetFlags(world);
    const RwUInt32 usageFlags = RpD3D9WorldSectorGetUsageFlags(sector);
    RxD3D9VertexStream *vertexStream;
    RxD3D9InstanceData *instancedData;
    D3DVERTEXELEMENT9 declaration[20];
    RwUInt32 declarationIndex, numMeshes, vbSize, offset;
    RwUInt8 *lockedVertexBuffer;
    RwBool hasNormals, hasPrelit, hasTextures, hasTextures2, hasTangents;

    resEntryHeader->totalNumVertex = sector->numVertices;

    vertexStream = &(resEntryHeader->vertexStream[0]);

    /* Positions */
    declaration[0].Stream = 0;
    declaration[0].Offset = 0;
    declaration[0].Type = D3DDECLTYPE_FLOAT3;
    declaration[0].Method = D3DDECLMETHOD_DEFAULT;
    declaration[0].Usage = D3DDECLUSAGE_POSITION;
    declaration[0].UsageIndex = 0;
    declarationIndex = 1;
    offset = sizeof(RwV3d);
    vertexStream->stride = sizeof(RwV3d);
    vertexStream->geometryFlags = rpGEOMETRYLOCKVERTICES;

    /* Normals */
    hasNormals = (flags & rpWORLDNORMALS);
    if (hasNormals)
    {
        declaration[declarationIndex].Stream = 0;
        declaration[declarationIndex].Offset = offset;
        if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N)
        {
            declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
            offset += sizeof(RwUInt32);
            vertexStream->stride += sizeof(RwUInt32);
        }
        else
        {
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT3;
            offset += sizeof(RwV3d);
            vertexStream->stride += sizeof(RwV3d);
        }
        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_NORMAL;
        declaration[declarationIndex].UsageIndex = 0;
        declarationIndex++;
        vertexStream->geometryFlags |= rpGEOMETRYLOCKNORMALS;
    }

    /* Pre-lighting */
    hasPrelit = (flags & rpWORLDPRELIT);
    if (hasPrelit)
    {
        declaration[declarationIndex].Stream = 0;
        declaration[declarationIndex].Offset = offset;
        declaration[declarationIndex].Type = D3DDECLTYPE_D3DCOLOR;
        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_COLOR;
        declaration[declarationIndex].UsageIndex = 0;
        declarationIndex++;
        offset += sizeof(RwRGBA);
        vertexStream->stride += sizeof(RwRGBA);
        vertexStream->geometryFlags |= rpGEOMETRYLOCKPRELIGHT;
    }

    /* Texture coordinates */
    hasTextures = (flags & (rpWORLDTEXTURED | rpWORLDTEXTURED2));
    if (hasTextures)
    {
        declaration[declarationIndex].Stream = 0;
        declaration[declarationIndex].Offset = offset;
        declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT2;
        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
        declaration[declarationIndex].UsageIndex = 0;
        declarationIndex++;
        offset += sizeof(RwTexCoords);
        vertexStream->stride += sizeof(RwTexCoords);
        vertexStream->geometryFlags |= rpGEOMETRYLOCKTEXCOORDS1;
    }

    hasTextures2 = (flags & rpWORLDTEXTURED2);
    if (hasTextures2)
    {
        declaration[declarationIndex].Stream = 0;
        declaration[declarationIndex].Offset = offset;
        declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT2;
        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
        declaration[declarationIndex].UsageIndex = 1;
        declarationIndex++;
        offset += sizeof(RwTexCoords);
        vertexStream->stride += sizeof(RwTexCoords);
        vertexStream->geometryFlags |= rpGEOMETRYLOCKTEXCOORDS2;
    }

    /* Tangents */
    hasTangents = (usageFlags & rpD3D9WORLDSECTORUSAGE_CREATETANGENTS);
    if (hasTangents)
    {
        declaration[declarationIndex].Stream = 0;
        declaration[declarationIndex].Offset = offset;
        if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N)
        {
            declaration[declarationIndex].Type = D3DDECLTYPE_DEC3N;
            offset += sizeof(RwUInt32);
            vertexStream->stride += sizeof(RwUInt32);
        }
        else
        {
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT3;
            offset += sizeof(RwV3d);
            vertexStream->stride += sizeof(RwV3d);
        }
        declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
        declaration[declarationIndex].Usage = D3DDECLUSAGE_TANGENT;
        declaration[declarationIndex].UsageIndex = 0;
        declarationIndex++;
    }

    declaration[declarationIndex].Stream = 0xff;
    declaration[declarationIndex].Offset = 0;
    declaration[declarationIndex].Type = D3DDECLTYPE_UNUSED;
    declaration[declarationIndex].Method = 0;
    declaration[declarationIndex].Usage = 0;
    declaration[declarationIndex].UsageIndex = 0;

    RwD3D9CreateVertexDeclaration(declaration, &(resEntryHeader->vertexDeclaration));

    /* Create the vertex buffer */
    vbSize = vertexStream->stride * resEntryHeader->totalNumVertex;

    vertexStream->managed = TRUE;

    if (!RwD3D9CreateVertexBuffer(vertexStream->stride, vbSize, &vertexStream->vertexBuffer, &vertexStream->offset))
    {
        return FALSE;
    }

    /* Fix the base index */
    resEntryHeader->useOffsets = FALSE;

    numMeshes = resEntryHeader->numMeshes;
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
    do
    {
        instancedData->baseIndex = instancedData->minVert + (vertexStream->offset / vertexStream->stride);

        instancedData++;
    }
    while (--numMeshes);

    IDirect3DVertexBuffer9_Lock((LPDIRECT3DVERTEXBUFFER9)vertexStream->vertexBuffer, vertexStream->offset, vbSize,
                                (void **)&lockedVertexBuffer, 0);

    /* Positions */
    offset = _rpD3D9VertexDeclarationInstV3d(declaration[0].Type, lockedVertexBuffer, sector->vertices,
                                             resEntryHeader->totalNumVertex, vertexStream->stride);
    declarationIndex = 1;

    /* Normals */
    if (hasNormals)
    {
        offset += _rpD3D9VertexDeclarationInstV3dComp(declaration[1].Type, lockedVertexBuffer + offset,
                                                      sector->normals, resEntryHeader->totalNumVertex,
                                                      vertexStream->stride);
        declarationIndex = 2;
    }

    /* Pre-lighting */
    if (hasPrelit)
    {
        const RwRGBA *color = sector->preLitLum;
        const RwUInt32 stride = vertexStream->stride;

        numMeshes = resEntryHeader->numMeshes;
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        do
        {
            instancedData->vertexAlpha =
                _rpD3D9VertexDeclarationInstColor(lockedVertexBuffer + offset + instancedData->minVert * stride,
                                                  color + instancedData->minVert, instancedData->numVertices,
                                                  stride);

            instancedData++;
        }
        while (--numMeshes);

        declarationIndex++;
        offset += sizeof(RwRGBA);
    }
    else
    {
        numMeshes = resEntryHeader->numMeshes;
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        do
        {
            instancedData->vertexAlpha = FALSE;

            instancedData++;
        }
        while (--numMeshes);
    }

    /* Texture coordinates */
    if (hasTextures)
    {
        offset += _rpD3D9VertexDeclarationInstV2d(declaration[declarationIndex].Type, lockedVertexBuffer + offset,
                                                  (const RwV2d *)sector->texCoords[0],
                                                  resEntryHeader->totalNumVertex, vertexStream->stride);
        declarationIndex++;
    }

    if (hasTextures2)
    {
        offset += _rpD3D9VertexDeclarationInstV2d(declaration[declarationIndex].Type, lockedVertexBuffer + offset,
                                                  (const RwV2d *)sector->texCoords[1],
                                                  resEntryHeader->totalNumVertex, vertexStream->stride);
        declarationIndex++;
    }

    /* Tangents */
    if (hasTangents)
    {
        _rpD3D9VertexDeclarationInstTangent(declaration[declarationIndex].Type, lockedVertexBuffer + offset,
                                            sector->vertices,
                                            hasTextures2 ? sector->texCoords[1] : sector->texCoords[0],
                                            resEntryHeader, vertexStream->stride);
    }

    IDirect3DVertexBuffer9_Unlock((LPDIRECT3DVERTEXBUFFER9)vertexStream->vertexBuffer);

    return TRUE;
}
#endif

RxNodeDefinition *
RxNodeDefinitionGetD3D9WorldSectorAllInOne(void)
{
    static RwChar _D3D9ObjWorldSectorAllInOne_csl[] = "nodeD3D9WorldSectorAllInOne.csl";

    static RxNodeDefinition nodeD3D9WorldSectorAllInOneCSL = {
        _D3D9ObjWorldSectorAllInOne_csl,      /* Name */
        {                                     /* Nodemethods */
         D3D9WorldSectorAllInOneNode,         /* +-- nodebody */
         NULL,                                /* +-- nodeinit */
         NULL,                                /* +-- nodeterm */
         D3D9WorldSectorAllInOnePipelineInit, /* +-- pipelinenodeinit */
         NULL,                                /* +-- pipelineNodeTerm */
         NULL,                                /* +-- pipelineNodeConfig */
         NULL},                               /* +-- configMsgHandler */
        {                                     /* Io */
         0,                                   /* +-- NumClustersOfInterest */
         NULL,                                /* +-- ClustersOfInterest */
         NULL,                                /* +-- InputRequirements */
         0,                                   /* +-- NumOutputs */
         NULL},                               /* +-- Outputs */
        sizeof(_rxD3D9InstanceNodeData),      /* PipelineNodePrivateDataSize */
        rxNODEDEFCONST,                       /* editable */
        0                                     /* inPipes */
    };

    return &nodeD3D9WorldSectorAllInOneCSL;
}

/* The original compares the surface properties as integers, so they're compared through their bits here */
RwBool
_rxD3D9VertexShaderWorldSectorAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params)
{
    _rxD3D9VertexShaderInstanceNodeData *privateData;
    RpWorldSector *sector;
    RpMeshHeader *meshHeader;
    RwResEntry *resEntry;
    RwUInt32 flags;
    _rpD3D9VertexShaderDescriptor desc;
    _rpD3D9VertexShaderDispatchDescriptor dispatch;
    RwReal lastAmbient = 1.0f;
    RwReal lastDiffuse = 1.0f;
    RwUInt8 lastOffsetMaterialColor = 0xff;
    RwUInt8 lastOffsetFogRange = 0xff;

    privateData = (_rxD3D9VertexShaderInstanceNodeData *)self->privateData;
    sector = (RpWorldSector *)RxPipelineNodeParamGetData(params);

    /* If there aren't any vertices or meshes there's nothing to render */
    if (sector->numVertices > 0)
    {
        meshHeader = sector->mesh;
        if (meshHeader->numMeshes > 0)
        {
            resEntry = sector->repEntry;

            flags = RpWorldGetFlags((const RpWorld *)RWSRCGLOBAL(curWorld));

            if (!(flags & rpWORLDNATIVE))
            {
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

                if (resEntry)
                {
                    /* We have a resEntry so use it */
                    RwResourcesUseResEntry(resEntry);
                }
                else
                {
                    /* Create vertex buffers and instance */
                    resEntry = _rxD3D9Instance(sector, sector, D3D9WORLDSECTORTYPE, &sector->repEntry, meshHeader,
                                               privateData->instanceCallback, (flags & rpWORLDNATIVEINSTANCE) != 0);
                    if (!resEntry)
                    {
                        return FALSE;
                    }
                }
            }

            /* Native instancing only instances: there's nothing to render */
            if (!(flags & rpWORLDNATIVEINSTANCE))
            {
                RxD3D9ResEntryHeader *resEntryHeader;
                RxD3D9InstanceData *instancedData;
                RwV4d *shaderConstantPtr;
                RwUInt32 numMeshes;
                RwUInt32 lastMaterialColor;

                privateData->beginCallback(sector, D3D9WORLDSECTORTYPE, &desc);

                RwD3D9SetRenderState(D3DRS_CLIPPING, TRUE);

                _rwD3D9VSSetActiveWorldMatrix(NULL);

                _rwD3D9VSGetComposedTransformMatrix(_rxD3D9VertexShaderConstants);

                shaderConstantPtr = privateData->lightingCallback(sector, D3D9WORLDSECTORTYPE,
                                                                  _rxD3D9VertexShaderConstants + 4, &desc);

                /* Too many constants: drop lights, then the fog, until they fit */
                while (_rpD3D9GetNumConstantsUsed(&desc) > _rwD3D9VertexShaderMaxConstants - 10)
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
                }

                IDirect3DDevice9_SetVertexShaderConstantF(_RwD3DDevice, 0, (const float *)_rxD3D9VertexShaderConstants,
                                                          shaderConstantPtr - _rxD3D9VertexShaderConstants);

                resEntryHeader = (RxD3D9ResEntryHeader *)(resEntry + 1);

                /* Set the index buffer */
                if (resEntryHeader->indexBuffer != NULL)
                {
                    RwD3D9SetIndices(resEntryHeader->indexBuffer);
                }

                /* Set the streams */
                _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

                /* Vertex Declaration */
                RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

                /* Get the instanced data */
                instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

                lastMaterialColor = *((const RwUInt32 *)&instancedData->material->color);

                numMeshes = resEntryHeader->numMeshes;
                while (numMeshes--)
                {
                    const RpMaterial *material = instancedData->material;
                    const RwRGBA *color = &material->color;

                    if (color->alpha != 0xff || instancedData->vertexAlpha)
                    {
                        _rwD3D9RenderStateVertexAlphaEnable(TRUE);
                    }
                    else
                    {
                        _rwD3D9RenderStateVertexAlphaEnable(FALSE);
                    }

                    instancedData->vertexShader =
                        privateData->getMaterialShaderCallback(material, &desc, &dispatch);

                    if (*(const RwUInt32 *)&lastAmbient != *(const RwUInt32 *)&material->surfaceProps.ambient ||
                        *(const RwUInt32 *)&lastDiffuse != *(const RwUInt32 *)&material->surfaceProps.diffuse)
                    {
                        _rpD3D9VertexShaderUpdateLightsColors(_rxD3D9VertexShaderConstants + 4, &desc,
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

                    privateData->meshRenderCallback(resEntryHeader, instancedData, &desc, &dispatch);

                    instancedData->vertexShader = NULL;

                    instancedData++;
                }

                privateData->endCallback(sector, D3D9WORLDSECTORTYPE, &desc);
            }
        }
    }

    return TRUE;
}
