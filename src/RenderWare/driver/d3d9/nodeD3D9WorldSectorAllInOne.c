/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9rendst.h"
#include <rpworld.h>

/* The D3D9 driver's world sector all-in-one pipeline node (the SDK's world/pipe/p2/d3d9/nodeD3D9WorldSectorAllInOne.c,
   rpworld.lib's nodeD3D9WorldSectorAllInOne.obj, which has the game's bytes). Android's driver is OpenGL, and its
   nodeOpenGLWorldSectorAllInOne.cpp has the same shape, so the names of functions and globals here are the SDK
   object's symbols, and the bodies come from the asm */

/* What the all-in-one nodes keep in their private data (as D3D9pipe.c has it) */
typedef struct _rxD3D9InstanceNodeData _rxD3D9InstanceNodeData;

struct _rxD3D9InstanceNodeData
{
    RxD3D9AllInOneInstanceCallBack instanceCallback;
    RxD3D9AllInOneReinstanceCallBack reinstanceCallback;
    RxD3D9AllInOneLightingCallBack lightingCallback;
    RxD3D9AllInOneRenderCallBack renderCallback;
};

/* A world sector's object type, as the pipelines pass it */
#define D3D9WORLDSECTORTYPE ((RwUInt8)-1)

RwResEntry *_rxD3D9Instance(void *object, void *owner, RwUInt8 type, RwResEntry **resEntryPoint,
                            RpMeshHeader *meshHeader, RxD3D9AllInOneInstanceCallBack instanceCallback,
                            RwBool allocateNative);
void _rxD3D9DefaultRenderCallback(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags);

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
