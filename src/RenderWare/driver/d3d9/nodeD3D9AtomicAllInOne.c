/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9rendst.h"
#include <rpworld.h>

/* The D3D9 driver's atomic all-in-one pipeline node (the SDK's world/pipe/p2/d3d9/nodeD3D9AtomicAllInOne.c,
   rpworld.lib's nodeD3D9AtomicAllInOne.obj, which has the game's bytes). Android's driver is OpenGL, and its
   nodeOpenGLAtomicAllInOne.cpp has the same shape for the node and the lighting callback, so the names of functions and
   globals here are the SDK object's symbols, and the bodies come from the asm */

/* What the all-in-one nodes keep in their private data (as D3D9pipe.c has it) */
typedef struct _rxD3D9InstanceNodeData _rxD3D9InstanceNodeData;

struct _rxD3D9InstanceNodeData
{
    RxD3D9AllInOneInstanceCallBack instanceCallback;
    RxD3D9AllInOneReinstanceCallBack reinstanceCallback;
    RxD3D9AllInOneLightingCallBack lightingCallback;
    RxD3D9AllInOneRenderCallBack renderCallback;
};

/* A float's bits as an integer, which compare like the float for positive values */
#define FLOATASINT(f) (*((const RwInt32 *)&(f)))

/* The ambient light, summed from the world's ambient lights (D3D9lights.c's) */
extern RwRGBAReal AmbientSaturated;

RwResEntry *_rxD3D9Instance(void *object, void *owner, RwUInt8 type, RwResEntry **resEntryPoint,
                            RpMeshHeader *meshHeader, RxD3D9AllInOneInstanceCallBack instanceCallback,
                            RwBool allocateNative);
void _rxD3D9DefaultRenderCallback(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags);

/* Static in the SDK's object; still in asm, so declared here as an extern until it's written */
RwBool D3D9AtomicDefaultInstanceCallback(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance);

static RwBool D3D9AtomicDefaultReinstanceCallback(void *object, RwResEntry *resEntry,
                                                  RxD3D9AllInOneInstanceCallBack instanceCallback);

void
_rwD3D9AtomicDefaultLightingCallback(void *object)
{
    RpAtomic *atomic = (RpAtomic *)object;
    const RwUInt32 flags = RpGeometryGetFlags(RpAtomicGetGeometry(atomic));

    if ((flags & rxGEOMETRY_LIGHT) && (NULL != RWSRCGLOBAL(curWorld)))
    {
        RpWorld *world;
        RwLLLink *cur, *end;
        RwBool lighting;

        AmbientSaturated.red = 0.0f;
        AmbientSaturated.green = 0.0f;
        AmbientSaturated.blue = 0.0f;
        AmbientSaturated.alpha = 1.0f;

        world = (RpWorld *)RWSRCGLOBAL(curWorld);

        lighting = FALSE;

        /* Global lights */
        cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
        end = rwLinkListGetTerminator(&world->directionalLightList);
        while (cur != end)
        {
            RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

            /* NB light may actually be a dummyTie from a enclosing ForAll */
            if (light && (rwObjectTestFlags(light, rpLIGHTLIGHTATOMICS)))
            {
                if (RpLightGetType(light) == rpLIGHTDIRECTIONAL)
                {
                    if (flags & rxGEOMETRY_NORMALS)
                    {
                        _rwD3D9LightDirectionalEnable(light);

                        lighting = TRUE;
                    }
                }
                else
                {
                    AmbientSaturated.red += light->color.red;
                    AmbientSaturated.green += light->color.green;
                    AmbientSaturated.blue += light->color.blue;

                    lighting = TRUE;
                }
            }

            cur = rwLLLinkGetNext(cur);
        }

        if (lighting)
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT, 0);
        }

        /* Local lights */
        if (flags & rxGEOMETRY_NORMALS)
        {
            RwLLLink *curSector, *endSector;

            /* For all sectors that this atomic lies in, apply all lights within */
            RWSRCGLOBAL(lightFrame)++;

            curSector = rwLinkListGetFirstLLLink(&atomic->llWorldSectorsInAtomic);
            endSector = rwLinkListGetTerminator(&atomic->llWorldSectorsInAtomic);
            while (curSector != endSector)
            {
                RpTie *tie = rwLLLinkGetData(curSector, RpTie, lWorldSectorInAtomic);
                RwLLLink *curLight, *endLight;

                /* Lights in the sector */
                curLight = rwLinkListGetFirstLLLink(&tie->worldSector->lightsInWorldSector);
                endLight = rwLinkListGetTerminator(&tie->worldSector->lightsInWorldSector);
                while (curLight != endLight)
                {
                    RpLightTie *lightTie = rwLLLinkGetData(curLight, RpLightTie, lightInWorldSector);

                    /* NB lightTie may actually be a dummyTie from a enclosing ForAll */

                    /* Check to see if the light has already been applied and is set to light atomics */
                    if (lightTie->light && (lightTie->light->lightFrame != RWSRCGLOBAL(lightFrame)) &&
                        (rwObjectTestFlags(lightTie->light, rpLIGHTLIGHTATOMICS)))
                    {
                        const RwV3d *pos;
                        const RwSphere *sphere;
                        RwV3d distanceVector;
                        RwReal distanceSquare;
                        RwReal distance;

                        lightTie->light->lightFrame = RWSRCGLOBAL(lightFrame);

                        /* Does the light intersect the atomic's bounding sphere */
                        pos = RwMatrixGetPos(RwFrameGetLTM(RpLightGetFrame(lightTie->light)));
                        sphere = RpAtomicGetWorldBoundingSphere(atomic);

                        RwV3dSub(&distanceVector, &(sphere->center), pos);

                        distanceSquare = RwV3dDotProduct(&distanceVector, &distanceVector);

                        distance = lightTie->light->radius + sphere->radius;

                        if (distanceSquare < distance * distance)
                        {
                            lighting |= _rwD3D9LightLocalEnable(lightTie->light);
                        }
                    }

                    /* Next */
                    curLight = rwLLLinkGetNext(curLight);
                }

                /* Next one */
                curSector = rwLLLinkGetNext(curSector);
            }
        }

        _rwD3D9LightsEnable(lighting, rpATOMIC);
    }
    else
    {
        _rwD3D9LightsEnable(FALSE, rpATOMIC);
    }
}

/* Draft, kept compiled as the node definition refers to it: register allocation. The original keeps the geometry in
   edi and the resource entry in esi, where cl swaps them, and after freeing a stale entry it reloads the number of morph
   targets and the mesh header for _rxD3D9Instance's arguments; the rest is the same. Declaring the locals in another
   order changed nothing */
static RwBool
D3D9AtomicAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params)
{
    _rxD3D9InstanceNodeData *privateData;
    RpAtomic *atomic;
    RwResEntry *resEntry;
    RpGeometry *geometry;
    RpMeshHeader *meshHeader;
    RwUInt32 geomFlags;

    atomic = (RpAtomic *)RxPipelineNodeParamGetData(params);
    privateData = (_rxD3D9InstanceNodeData *)self->privateData;
    geometry = RpAtomicGetGeometry(atomic);

    /* If there aren't any vertices or meshes there's nothing to render */
    if (geometry->numVertices > 0)
    {
        meshHeader = geometry->mesh;
        if (meshHeader->numMeshes > 0)
        {
            geomFlags = RpGeometryGetFlags(geometry);

            if (!(geomFlags & rpGEOMETRYNATIVE))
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

                if (resEntry)
                {
                    /* We have a resEntry so use it */
                    if (geometry->lockedSinceLastInst || RpGeometryGetNumMorphTargets(geometry) != 1)
                    {
                        if (privateData->reinstanceCallback)
                        {
                            if (!privateData->reinstanceCallback(atomic, resEntry, privateData->instanceCallback))
                            {
                                RwResourcesFreeResEntry(resEntry);

                                return FALSE;
                            }
                        }

                        /* The geometry is up to date */
                        atomic->interpolator.flags &= ~rpINTERPOLATORDIRTYINSTANCE;
                        geometry->lockedSinceLastInst = 0;
                    }

                    RwResourcesUseResEntry(resEntry);
                }
                else
                {
                    void *owner;
                    RwResEntry **resEntryPointer;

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
                    resEntry = _rxD3D9Instance(atomic, owner, rpATOMIC, resEntryPointer, geometry->mesh,
                                               privateData->instanceCallback,
                                               (geomFlags & rpGEOMETRYNATIVEINSTANCE) != 0);
                    if (!resEntry)
                    {
                        return FALSE;
                    }

                    /* The geometry is up to date */
                    geometry->lockedSinceLastInst = 0;
                }
            }
            else
            {
                resEntry = geometry->repEntry;
            }

            /* Native instancing only instances: there's nothing to render */
            if (!(geomFlags & rpGEOMETRYNATIVEINSTANCE))
            {
                RwMatrix *matrix;
                RwUInt32 lighting;

                /* Do we need lighting? */
                if (privateData->lightingCallback)
                {
                    privateData->lightingCallback(atomic);
                }

                /* Set up world matrix */
                matrix = RwFrameGetLTM(RpAtomicGetFrame(atomic));

                RwD3D9SetTransformWorld(matrix);

                RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);

                /* A scaled matrix needs its normals normalized */
                if (lighting && !rwMatrixTestFlags(matrix, (rwMATRIXTYPENORMAL | rwMATRIXINTERNALIDENTITY)))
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
                        if ((FLOATASINT(length) > FLOATASINT(maxScale)) ||
                            (FLOATASINT(length) < FLOATASINT(minScale)))
                        {
                            RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
                        }
                        else
                        {
                            length = RwV3dDotProduct(&matrix->at, &matrix->at);
                            if ((FLOATASINT(length) > FLOATASINT(maxScale)) ||
                                (FLOATASINT(length) < FLOATASINT(minScale)))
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

                /* Render */
                if (privateData->renderCallback)
                {
                    privateData->renderCallback(resEntry, (void *)atomic, rpATOMIC, geomFlags);
                }
            }
        }
    }

    return TRUE;
}

static RwBool
D3D9AtomicAllInOnePipelineInit(RxPipelineNode *node)
{
    _rxD3D9InstanceNodeData *instanceData = (_rxD3D9InstanceNodeData *)node->privateData;

    /* Default instance callback */
    instanceData->instanceCallback = D3D9AtomicDefaultInstanceCallback;

    /* Default reinstance callback */
    instanceData->reinstanceCallback = D3D9AtomicDefaultReinstanceCallback;

    /* Default lighting callback */
    instanceData->lightingCallback = _rwD3D9AtomicDefaultLightingCallback;

    /* Default render callback */
    instanceData->renderCallback = _rxD3D9DefaultRenderCallback;

    return TRUE;
}

/* FAKEMATCH (#NODES): static in the SDK's object; external until D3D9AtomicDefaultInstanceCallback, its only user, is
   written, as cl doesn't emit a static nothing refers to */
int
D3D9VertexElementSortCB(const void *pA, const void *pB)
{
    const D3DVERTEXELEMENT9 *a = (const D3DVERTEXELEMENT9 *)pA;
    const D3DVERTEXELEMENT9 *b = (const D3DVERTEXELEMENT9 *)pB;
    int diff;

    diff = a->Stream - b->Stream;
    if (diff == 0)
    {
        diff = a->Offset - b->Offset;
    }

    return diff;
}

static RwBool
D3D9AtomicDefaultReinstanceCallback(void *object, RwResEntry *resEntry,
                                    RxD3D9AllInOneInstanceCallBack instanceCallback)
{
    RpAtomic *atomic = (RpAtomic *)object;
    RpGeometry *geometry = RpAtomicGetGeometry(atomic);

    if (RpGeometryGetNumMorphTargets(geometry) != 1)
    {
        /* Morphing: the positions and normals change whenever the interpolation does */
        if ((atomic->interpolator.flags & rpINTERPOLATORDIRTYINSTANCE) || geometry->lockedSinceLastInst)
        {
            const RwUInt32 lockedSinceLastInst = geometry->lockedSinceLastInst;

            geometry->lockedSinceLastInst |= (rpGEOMETRYLOCKVERTICES | rpGEOMETRYLOCKNORMALS);

            D3D9AtomicDefaultInstanceCallback(object, (RxD3D9ResEntryHeader *)(resEntry + 1), TRUE);

            geometry->lockedSinceLastInst = (RwUInt16)lockedSinceLastInst;
        }
    }
    else if (instanceCallback)
    {
        if (!instanceCallback(object, (RxD3D9ResEntryHeader *)(resEntry + 1), TRUE))
        {
            return FALSE;
        }
    }

    return TRUE;
}

RxNodeDefinition *
RxNodeDefinitionGetD3D9AtomicAllInOne(void)
{
    static RwChar _AtomicInstance_csl[] = "nodeD3D9AtomicAllInOne.csl";

    static RxNodeDefinition nodeD3D9AtomicAllInOneCSL = {
        _AtomicInstance_csl,             /* Name */
        {                                /* Nodemethods */
         D3D9AtomicAllInOneNode,         /* +-- nodebody */
         NULL,                           /* +-- nodeinit */
         NULL,                           /* +-- nodeterm */
         D3D9AtomicAllInOnePipelineInit, /* +-- pipelinenodeinit */
         NULL,                           /* +-- pipelineNodeTerm */
         NULL,                           /* +-- pipelineNodeConfig */
         NULL},                          /* +-- configMsgHandler */
        {                                /* Io */
         0,                              /* +-- NumClustersOfInterest */
         NULL,                           /* +-- ClustersOfInterest */
         NULL,                           /* +-- InputRequirements */
         0,                              /* +-- NumOutputs */
         NULL},                          /* +-- Outputs */
        sizeof(_rxD3D9InstanceNodeData), /* PipelineNodePrivateDataSize */
        rxNODEDEFCONST,                  /* editable */
        0                                /* inPipes */
    };

    return &nodeD3D9AtomicAllInOneCSL;
}
