#include "D3D9pipe.h"

/* The D3D9 driver's world sector all-in-one pipeline node (the SDK's world/pipe/p2/d3d9/nodeD3D9WorldSectorAllInOne.c,
   rpworld.lib's nodeD3D9WorldSectorAllInOne.obj, which has the game's bytes). Android's driver is OpenGL, and its
   nodeOpenGLWorldSectorAllInOne.cpp has the same shape, so the names of functions and globals here are the SDK
   object's symbols, and the bodies come from the asm */

/* A world sector's object type, as the pipelines pass it */
#define D3D9WORLDSECTORTYPE ((RwUInt8)-1)

#ifdef NONMATCHING
/* Only the vertex shader node's draft uses these */
/* What the vertex shader all-in-one node keeps in its private data. The SDK's headers don't have it, so its name is
   ours */
typedef struct _rxD3D9VertexShaderInstanceNodeData _rxD3D9VertexShaderInstanceNodeData;

struct _rxD3D9VertexShaderInstanceNodeData
{
    RxD3D9AllInOneInstanceCallBack instanceCallback;
    _rxD3D9VertexShaderBeginCallBack beginCallback;
    _rxD3D9VertexShaderLightingCallBack lightingCallback;
    _rxD3D9VertexShaderGetMaterialShaderCallBack getMaterialShaderCallback;
    _rxD3D9VertexShaderMeshRenderCallBack meshRenderCallback;
    _rxD3D9VertexShaderEndCallBack endCallback;
};

/* d3d9vertexshader.c's */
extern RwV4d _rxD3D9VertexShaderConstants[128];
extern RwUInt32 _rwD3D9VertexShaderMaxConstants;
#endif


/* Static in the SDK's object; still in asm, so declared here as an extern until it's written */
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

/* Draft, kept compiled as the pipeline init refers to it: the original reloads object into edx after the call to
   _rwD3D9LightsGlobalEnable and takes the light list with lea edi, [edx + 40h], where cl loads it into edi and adds;
   the rest is the same. Taking the list's terminator before the lightFrame increment changed nothing */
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

#ifdef NONMATCHING
/* The 9044 compiler's bitfield arithmetic: it decrements numPointLights with and/not/dec/xor on the whole byte, where
   cl shifts the nibble down and back (as in _rpD3D9SkinVertexShaderAtomicRender); and the original keeps privateData in
   ebx and &sector->repEntry in edi, which cl swaps, whatever the declaration order. The original compares the
   surface properties as integers, so they're compared through their bits here */
RwBool
_rxD3D9VertexShaderWorldSectorAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params)
{
    _rxD3D9VertexShaderInstanceNodeData *privateData;
    RpWorldSector *sector;
    RpMeshHeader *meshHeader;
    RwResEntry *resEntry;
    RwUInt32 flags;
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
                _rpD3D9VertexShaderDescriptor desc;
                _rpD3D9VertexShaderDispatchDescriptor dispatch;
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
#endif
