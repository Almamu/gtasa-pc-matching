#include <rwcore.h>
#include <rpworld.h>

#include "balight.h"
#include "pipe/p2/mbr/wrldpipe.h"

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the world plugin's ID,
 * as in bamatlst.c */
#define rwPLUGIN_ID rwID_WORLDPLUGIN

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

/* Android's (bamateri.h, baclump.h, baworld.h): not in the SDK's headers */
typedef struct rpMaterialGlobals rpMaterialGlobals;

struct rpMaterialGlobals
{
    RwFreeList *matFreeList;
};

typedef struct rpClumpGlobals rpClumpGlobals;

struct rpClumpGlobals
{
    RwFreeList *atomicFreeList;
    RwFreeList *clumpFreeList;
};

typedef struct RpListedWorld RpListedWorld;

struct RpListedWorld
{
    RpWorld *world;
    RwUInt32 memorySize;
    RwLLLink nextEl;
};

typedef struct rpWorldGlobals rpWorldGlobals;

struct rpWorldGlobals
{
    RwFreeList *worldListFreeList;
    RwLinkList worldListHead;
};

/* Android's module functions (bamateri.h, bageomet.h, baclump.h, basector.h, babinwor.h, baworobj.h, bapipew.h): not in
 * the SDK's headers */
void *_rpMaterialOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rpMaterialClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rpGeometryOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rpGeometryClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rpClumpOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rpClumpClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rpSectorOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rpSectorClose(void *instance, RwInt32 offset, RwInt32 size);
void *_rpBinaryWorldOpen(void *instance, RwInt32 offset, RwInt32 size);
void *_rpBinaryWorldClose(void *instance, RwInt32 offset, RwInt32 size);
RwBool _rpClumpRegisterExtensions(void);
RwBool _rpWorldObjRegisterExtensions(void);
RwBool _rpWorldPipelineOpen(void);
void _rpWorldPipelineClose(void);

/* RenderWare's (not in the DWARF) */
#define RWWORLDGLOBAL(var) (RWPLUGINOFFSET(rpWorldGlobals, RwEngineInstance, worldModule.globalsOffset)->var)

/* FAKEMATCH (#404): worldModule, _rpWorldListFreeList, WorldClose and WorldOpen are static in Android; the tools can't
 * handle static here yet */
RwModuleInfo worldModule;
RwFreeList _rpWorldListFreeList;

/* worldTKList stays declared only (rpworld.h), as a C definition has the asm label's own name and the build would have
 * two of it. Android has {sizeof(RpWorld), sizeof(RpWorld), 0, 0, NULL, NULL}, and the asm {0x70, 0x70, 0, 0, NULL,
 * NULL}. */

/* FAKEMATCH (#442): the SDK's compiler inlines this into RpWorldCreate, and cl 13 only does when it's __forceinline */
__forceinline void _rpWorldRegisterWorld(RpWorld *world, RwUInt32 memorySize)
{
    RpListedWorld *listedWorld;

    listedWorld = (RpListedWorld *)RwFreeListAlloc(RWWORLDGLOBAL(worldListFreeList),
                                                   rwMEMHINTDUR_GLOBAL | rwID_WORLDMODULE);
    if (listedWorld)
    {
        listedWorld->world = world;
        listedWorld->memorySize = memorySize;
        rwLinkListAddLLLink(&RWWORLDGLOBAL(worldListHead), &listedWorld->nextEl);
    }
}

/* FAKEMATCH (#442): the SDK's compiler inlines this into RpWorldDestroy, and cl 13 only does when it's __forceinline.
 * FAKEMATCH (#443): it's static in the matching build, as its own copy doesn't match and the asm's has to stay the one
 * that's linked: the SDK's object (baworld.obj, 48 build 9044) has the game's bytes, which save esi and edi on entry,
 * where cl saves them after the empty list's test. */
#ifndef NONMATCHING
static
#endif
__forceinline void _rpWorldUnregisterWorld(RpWorld *world)
{
    RwLLLink *cur, *end;

    end = rwLinkListGetTerminator(&RWWORLDGLOBAL(worldListHead));
    cur = end;
    while ((cur = rwLLLinkGetNext(cur)) != end)
    {
        RpListedWorld *listedWorld = rwLLLinkGetData(cur, RpListedWorld, nextEl);

        if (listedWorld->world == world)
        {
            rwLinkListRemoveLLLink(&listedWorld->nextEl);
            RwFreeListFree(RWWORLDGLOBAL(worldListFreeList), listedWorld);
            return;
        }
    }
}

/* FAKEMATCH (#442): the SDK's compiler inlines this into RpWorldDestroy, and cl 13 only does when it's __forceinline */
__forceinline RpWorld *RpWorldLock(RpWorld *world)
{
    RpSector *sector;
    RpSector *sectorStack[rpWORLDMAXBSPDEPTH];
    RwInt32 stack;

    sector = world->rootSector;
    stack = 0;

    /* not in Android: the game tests for a world without sectors */
    if (!sector)
    {
        return NULL;
    }

    while (stack >= 0)
    {
        if (sector->type < 0)
        {
            RpWorldSector *worldSector = (RpWorldSector *)sector;

            if (worldSector->mesh)
            {
                _rpMeshDestroy(worldSector->mesh);
                worldSector->mesh = NULL;
            }

            sector = sectorStack[stack--];
        }
        else
        {
            RpPlaneSector *planeSector = (RpPlaneSector *)sector;

            sector = planeSector->leftSubTree;
            sectorStack[++stack] = planeSector->rightSubTree;
        }
    }

    return world;
}

/* FAKEMATCH (#442): the SDK's compiler inlines this into RpWorldCreate, and cl 13 only does when it's __forceinline */
__forceinline RwBool RpWorldDestroy(RpWorld *world)
{
    _rpWorldUnregisterWorld(world);

    RpWorldLock(world);

    _rpMaterialListDeinitialize(&world->matList);

    if (rwObjectTestPrivateFlags(world, rpWORLDSINGLEMALLOC))
    {
        /* not in Android: the game tests for a world without sectors, here and below */
        if (world->rootSector)
        {
            _rpWorldSectorDeinstanceAll(world->rootSector);
        }
        _rwPluginRegistryDeInitObject(&worldTKList, world);
        RwFree(world);
    }
    else
    {
        if (world->rootSector)
        {
            _rpWorldSectorDestroyRecurse(world->rootSector);
        }
        _rwPluginRegistryDeInitObject(&worldTKList, world);
        RwFree(world);
    }

    return TRUE;
}

RpWorld *RpWorldSetSectorRenderCallBack(RpWorld *world, RpWorldSectorCallBackRender fpCallBack)
{
    if (fpCallBack == NULL)
    {
        fpCallBack = _rpSectorDefaultRenderCallBack;
    }

    world->renderCallBack = fpCallBack;

    return world;
}

RpWorldSectorCallBackRender RpWorldGetSectorRenderCallBack(const RpWorld *world)
{
    return world->renderCallBack;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (baworld.obj, 48 build 9044), and it differs from them only
 * in what's that compiler's: it saves ebx, ebp, esi and edi on entry, where cl saves ebx and esi on entry and ebp and edi
 * after the first return, which also changes the order of the pops and puts the rep stosd's count ahead of the store to
 * the sector's collAtomicsInWorldSector.prev, where cl has it after. The inlined _rpWorldRegisterWorld and RpWorldDestroy (with its _rpWorldUnregisterWorld
 * and RpWorldLock) are the same. */
RpWorld *RpWorldCreate(RwBBox *boundingBox)
{
    RpWorld *world;
    RpWorldSector *worldSector;
    RwInt32 i;

    world = (RpWorld *)RwMalloc(worldTKList.sizeOfStruct, rwMEMHINTDUR_EVENT | rwID_WORLD);
    if (!world)
    {
        RWERROR((E_RW_NOMEM, worldTKList.sizeOfStruct));
        return NULL;
    }

    rwObjectInitialize(world, rpWORLD, 0);

    _rpMaterialListInitialize(&world->matList);

    world->renderOrder = rpWORLDRENDERBACK2FRONT;
    world->flags = 0;

    worldSector = (RpWorldSector *)RwMalloc(sectorTKList.sizeOfStruct, rwMEMHINTDUR_EVENT | rwID_WORLD);
    if (!worldSector)
    {
        RWERROR((E_RW_NOMEM, sizeof(RwInt32)));
        RwFree(world);
        return NULL;
    }

    worldSector->type = -1;
    worldSector->repEntry = NULL;
    worldSector->mesh = NULL;
    rwLinkListInitialize(&worldSector->collAtomicsInWorldSector);
    rwLinkListInitialize(&worldSector->lightsInWorldSector);
    worldSector->numVertices = 0;
    worldSector->numTriangles = 0;
    worldSector->vertices = NULL;
    worldSector->triangles = NULL;
    worldSector->normals = NULL;
    for (i = 0; i < rwMAXTEXTURECOORDS; i++)
    {
        worldSector->texCoords[i] = NULL;
    }
    worldSector->preLitLum = NULL;
    worldSector->boundingBox.inf = boundingBox->inf;
    worldSector->boundingBox.sup = boundingBox->sup;
    worldSector->tightBoundingBox.inf = boundingBox->inf;
    worldSector->tightBoundingBox.sup = boundingBox->sup;
    worldSector->pipeline = NULL;

    world->rootSector = (RpSector *)worldSector;
    world->numTexCoordSets = 0;
    world->worldOrigin.x = world->worldOrigin.y = world->worldOrigin.z = 0.0f;
    world->boundingBox.inf = boundingBox->inf;
    world->boundingBox.sup = boundingBox->sup;
    rwLinkListInitialize(&world->clumpList);
    world->numClumpsInWorld = 0;
    world->currentClumpLink = &world->clumpList.link;
    rwLinkListInitialize(&world->lightList);
    rwLinkListInitialize(&world->directionalLightList);
    RpWorldSetSectorRenderCallBack(world, NULL);
    world->pipeline = NULL;

    _rpWorldRegisterWorld(world, worldTKList.sizeOfStruct);

    _rwPluginRegistryInitObject(&worldTKList, world);
    _rwPluginRegistryInitObject(&sectorTKList, worldSector);

    if (!RpWorldUnlock(world))
    {
        RpWorldDestroy(world);
        return NULL;
    }

    return world;
}
#endif

static RpWorldSector *WorldSectorInstance(RpWorldSector *sector, void *data)
{
    if (sector->repEntry)
    {
        RwResourcesFreeResEntry(sector->repEntry);
    }

    RpWorldSectorRender(sector);

    return sector;
}

/* sub_74FB00 in the asm: Android has RpWorldInstance here, between RpWorldCreate and RpWorldForAllClumps, and the SDK's
 * baworld.obj has the game's bytes under that name */
RwBool RpWorldInstance(RpWorld *world)
{
    if (!(world->flags & rpWORLDNATIVE))
    {
        world->flags |= rpWORLDNATIVEINSTANCE;
        RpWorldForAllWorldSectors(world, WorldSectorInstance, NULL);
        world->flags = (world->flags & ~rpWORLDNATIVEINSTANCE) | rpWORLDNATIVE;
    }

    return TRUE;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (baworld.obj, 48 build 9044). That compiler keeps world in
 * eax and returns it from one epilogue, reloading it from its argument; cl keeps it in ecx and gives the empty list an
 * epilogue of its own. Android's simpler while loop compiles the same here. */
RpWorld *RpWorldForAllClumps(RpWorld *world, RpClumpCallBack fpCallBack, void *pData)
{
    if (rwLinkListGetFirstLLLink(&world->clumpList) != rwLinkListGetTerminator(&world->clumpList))
    {
        RwLLLink *cur, *next, *term;

        cur = rwLinkListGetFirstLLLink(&world->clumpList);
        term = rwLinkListGetTerminator(&world->clumpList);
        while (term != cur)
        {
            RpClump *clump = rwLLLinkGetData(cur, RpClump, inWorldLink);

            next = rwLLLinkGetNext(cur);
            if (!fpCallBack(clump, pData))
            {
                break;
            }
            cur = next;
        }
    }

    return world;
}
#endif

RpWorld *RpWorldForAllMaterials(RpWorld *world, RpMaterialCallBack fpCallBack, void *pData)
{
    RwInt32 numMaterials = world->matList.numMaterials;
    RwInt32 i;

    for (i = 0; i < numMaterials; i++)
    {
        RpMaterial *material = world->matList.materials[i];

        if (!fpCallBack(material, pData))
        {
            break;
        }
    }

    return world;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (baworld.obj, 48 build 9044). That compiler loads world
 * into eax (ecx for the second list) and takes each list's address with a lea, loading the callback and its data before
 * saving edi; cl loads world into edi and adds the list's offset to it. The rest is the same. */
RpWorld *RpWorldForAllLights(RpWorld *world, RpLightCallBack fpCallBack, void *pData)
{
    RwLLLink *cur, *next, *term;

    if (rwLinkListGetFirstLLLink(&world->directionalLightList) != rwLinkListGetTerminator(&world->directionalLightList))
    {
        cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
        term = rwLinkListGetTerminator(&world->directionalLightList);
        while (term != cur)
        {
            RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

            next = rwLLLinkGetNext(cur);
            if (!fpCallBack(light, pData))
            {
                return world;
            }
            cur = next;
        }
    }

    if (rwLinkListGetFirstLLLink(&world->lightList) != rwLinkListGetTerminator(&world->lightList))
    {
        cur = rwLinkListGetFirstLLLink(&world->lightList);
        term = rwLinkListGetTerminator(&world->lightList);
        while (term != cur)
        {
            RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

            next = rwLLLinkGetNext(cur);
            if (!fpCallBack(light, pData))
            {
                return world;
            }
            cur = next;
        }
    }

    return world;
}
#endif

/* FAKEMATCH (#442): the SDK's compiler inlines this into RpWorldInstance, and cl 13 only does when it's __forceinline */
__forceinline RpWorld *RpWorldForAllWorldSectors(RpWorld *world, RpWorldSectorCallBack fpCallBack, void *pData)
{
    RpSector *spSect;
    RpSector *spaStack[rpWORLDMAXBSPDEPTH];
    RwInt32 nStack;

    spSect = world->rootSector;
    nStack = 0;

    while (nStack >= 0)
    {
        if (spSect->type < 0)
        {
            if (!fpCallBack((RpWorldSector *)spSect, pData))
            {
                return world;
            }

            spSect = spaStack[nStack--];
        }
        else
        {
            RpPlaneSector *pspPlane = (RpPlaneSector *)spSect;

            spSect = pspPlane->leftSubTree;
            spaStack[++nStack] = pspPlane->rightSubTree;
        }
    }

    return world;
}

RwInt32 RpWorldRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                              RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlugin(&worldTKList, size, pluginID, constructCB, destructCB, copyCB);

    return plug;
}

RwInt32 RpWorldRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                    RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPluginStream(&worldTKList, pluginID, readCB, writeCB, getSizeCB);

    return plug;
}

RwInt32 RpWorldSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlgnStrmlwysCB(&worldTKList, pluginID, alwaysCB);

    return plug;
}

RwInt32 RpWorldSetStreamRightsCallBack(RwUInt32 pluginID, RwPluginDataChunkRightsCallBack rightsCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlgnStrmRightsCB(&worldTKList, pluginID, rightsCB);

    return plug;
}

RwInt32 RpWorldGetPluginOffset(RwUInt32 pluginID)
{
    RwInt32 offset;

    offset = _rwPluginRegistryGetPluginOffset(&worldTKList, pluginID);

    return offset;
}

RwBool RpWorldValidatePlugins(RpWorld *world)
{
    RwBool valid = TRUE;

    return valid;
}

void *WorldClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWWORLDGLOBAL(worldListFreeList))
    {
        RwFreeListDestroy(RWWORLDGLOBAL(worldListFreeList));
        RWWORLDGLOBAL(worldListFreeList) = NULL;
    }

    _rpWorldPipelineClose();

    worldModule.numInstances--;

    return instance;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (baworld.obj, 48 build 9044). All that differs is the
 * first return NULL: that compiler returns right after the test, with the failed call's 0 left in eax, where cl jumps
 * to the second one's xor eax, eax. */
void *WorldOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    worldModule.globalsOffset = offset;

    if (!_rpWorldPipelineOpen())
    {
        return NULL;
    }

    RWWORLDGLOBAL(worldListFreeList) = RwFreeListCreateAndPreallocateSpace(
        sizeof(RpListedWorld), 8, 4, 1, &_rpWorldListFreeList, rwMEMHINTDUR_GLOBAL | rwID_WORLD);
    if (!RWWORLDGLOBAL(worldListFreeList))
    {
        return NULL;
    }

    rwLinkListInitialize(&RWWORLDGLOBAL(worldListHead));

    worldModule.numInstances++;

    return instance;
}
#endif

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (baworld.obj, 48 build 9044). All that differs is the
 * returns after _rpWorldObjRegisterExtensions and _rpClumpRegisterExtensions: that compiler returns right after each
 * test, with the failed call's 0 left in eax, where cl jumps to the first one's xor eax, eax. */
RwBool RpWorldPluginAttach(void)
{
    RwInt32 state;

    state = RwEngineRegisterPlugin(sizeof(rpMaterialGlobals), rwID_MATERIALMODULE, _rpMaterialOpen, _rpMaterialClose);
    state |= RwEngineRegisterPlugin(sizeof(rpMeshGlobals), rwID_MESHMODULE, _rpMeshOpen, _rpMeshClose);
    state |= RwEngineRegisterPlugin(sizeof(RwFreeList *), rwID_GEOMETRYMODULE, _rpGeometryOpen, _rpGeometryClose);
    state |= RwEngineRegisterPlugin(sizeof(rpClumpGlobals), rwID_CLUMPMODULE, _rpClumpOpen, _rpClumpClose);
    state |= RwEngineRegisterPlugin(sizeof(rpLightGlobals), rwID_LIGHTMODULE, _rpLightOpen, _rpLightClose);
    state |= RwEngineRegisterPlugin(0, rwID_SECTORMODULE, _rpSectorOpen, _rpSectorClose);
    state |= RwEngineRegisterPlugin(sizeof(rpWorldGlobals), rwID_WORLDMODULE, WorldOpen, WorldClose);
    state |= RwEngineRegisterPlugin(0, rwID_BINWORLDMODULE, _rpBinaryWorldOpen, _rpBinaryWorldClose);

    if (state < 0)
    {
        return FALSE;
    }

    if (!_rpWorldObjRegisterExtensions())
    {
        return FALSE;
    }

    if (!_rpClumpRegisterExtensions())
    {
        return FALSE;
    }

    if (!_rxWorldDevicePluginAttach())
    {
        return FALSE;
    }

    return TRUE;
}
#endif
