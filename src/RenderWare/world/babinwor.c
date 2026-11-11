#include <rwcore.h>
#include <rpworld.h>

#include <string.h>

/* Reversed from this binary, with the RW36 SDK's headers for the types; names from the SDK's babinwor.obj */

/* RenderWare's release RWERROR, with the world plugin's ID, as in bamatlst.c */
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

/* What the world keeps outside the SDK's headers: baworld.c, basector.c */
void _rpWorldUnregisterWorld(RpWorld *world);

static RwUInt32 lastSeenSectExtraData;
static RwUInt32 lastSeenWorldExtraData;
static RwUInt32 lastSeenWorldRightsPluginId;
static RwUInt32 lastSeenSectRightsPluginId;
static RwModuleInfo binWorldModule;

#ifdef NONMATCHING
/* The SDK's babinwor.obj has the game's bytes. Its compiler (48 build 9044) gives the first `return NULL` its own `pop esi / ret`
   after a `jne`, where cl 13 merges it into one block at the end, as with _rpReadAtomicRights in baclump.c, whose comment
   says why the second is `s = NULL` (2 bytes left) */
RwStream *_rpReadWorldRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size)
{
    if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenWorldRightsPluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (len == sizeof(RwInt32) * 2)
    {
        if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenWorldExtraData, sizeof(RwInt32)))
        {
            s = NULL;
        }
    }

    return s;
}
#endif

RwStream *_rpWriteWorldRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size)
{
    const RpWorld *world = (const RpWorld *)obj;

    if (!RwStreamWriteInt32(s, (RwInt32 *)&world->pipeline->pluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (!RwStreamWriteInt32(s, (RwInt32 *)&world->pipeline->pluginData, sizeof(RwInt32)))
    {
        return NULL;
    }

    return s;
}

RwInt32 _rpSizeWorldRights(const void *obj, RwInt32 off, RwInt32 size)
{
    const RpWorld *world = (const RpWorld *)obj;

    if (world->pipeline && world->pipeline->pluginId)
    {
        return sizeof(RwInt32) * 2;
    }

    return 0;
}

#ifdef NONMATCHING
/* As _rpReadWorldRights */
RwStream *_rpReadSectRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size)
{
    if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenSectRightsPluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (len == sizeof(RwInt32) * 2)
    {
        if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenSectExtraData, sizeof(RwInt32)))
        {
            s = NULL;
        }
    }

    return s;
}
#endif

RwStream *_rpWriteSectRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size)
{
    const RpWorldSector *sector = (const RpWorldSector *)obj;

    if (!RwStreamWriteInt32(s, (RwInt32 *)&sector->pipeline->pluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (!RwStreamWriteInt32(s, (RwInt32 *)&sector->pipeline->pluginData, sizeof(RwInt32)))
    {
        return NULL;
    }

    return s;
}

RwInt32 _rpSizeSectRights(const void *obj, RwInt32 off, RwInt32 size)
{
    const RpWorldSector *sector = (const RpWorldSector *)obj;

    if (sector->pipeline && sector->pipeline->pluginId)
    {
        return sizeof(RwInt32) * 2;
    }

    return 0;
}

#ifdef NONMATCHING
/* Everything from here to _rpBinaryWorldClose is a draft, as the SDK's compiler (48 build 9044) writes these differently:

   - WorldSectorStreamGetSizeActual is static in the SDK and takes its arguments on the stack, but cl gives it registers, and
     the SDK's compiler inlines it into all but the second level of RpWorldStreamWrite.
   - PlaneSectorStreamGetSize differs in one register: `lea edx, [eax + eax*2]` / `lea esi, [edx*4 + 0x2c]`, where cl keeps
     esi for both. Splitting the size's sum and other types for it changed nothing.
   - RpWorldStreamGetSize has PlaneSectorStreamGetSize inlined one level, and RpWorldStreamWrite has RpWorldStreamGetSize
     inlined with one level of that, which cl doesn't do with a recursive function.
   - WorldSectorStreamWrite, PlaneSectorStreamWrite and the three Read functions give each `return NULL` its own epilogue.
   - WorldSectorStreamRead, PlaneSectorStreamRead, _rpWorldSectorChunkInfoRead, _rpPlaneSectorChunkInfoRead and
     _rpWorldChunkInfoRead keep `size` or `version` in an argument's slot, for a smaller frame. */
static RwInt32 WorldSectorStreamGetSizeActual(const RpWorldSector *worldSector, const RpWorld *world, RwUInt32 flags)
{
    RwInt32 size = sizeof(_rpWorldSector);

    if (!(world->flags & rpWORLDNATIVE))
    {
        size += worldSector->numVertices * sizeof(RwV3d);

        if (flags & rpWORLDNORMALS)
        {
            size += worldSector->numVertices * sizeof(RpVertexNormal);
        }

        if (flags & rpWORLDPRELIT)
        {
            size += worldSector->numVertices * sizeof(RwRGBA);
        }

        size += (world->numTexCoordSets * worldSector->numVertices + worldSector->numTriangles) * sizeof(RpTriangle);
    }

    return size;
}

static RwInt32 PlaneSectorStreamGetSize(const RpPlaneSector *planeSector, const RpWorld *world, RwUInt32 flags);

#define WorldSectorStreamGetSize(_sector, _world, _flags)                                           \
    (WorldSectorStreamGetSizeActual((const RpWorldSector *)(_sector), _world, _flags) +              \
     _rwPluginRegistryGetSize(&sectorTKList, _sector) + rwCHUNKHEADERSIZE * 3)

static RwInt32 PlaneSectorStreamGetSize(const RpPlaneSector *planeSector, const RpWorld *world, RwUInt32 flags)
{
    RwInt32 size;
    const RpSector *sector;

    size = sizeof(_rpPlaneSector) + rwCHUNKHEADERSIZE;

    sector = planeSector->leftSubTree;
    if (sector->type < 0)
    {
        size += WorldSectorStreamGetSize(sector, world, flags);
    }
    else
    {
        size += PlaneSectorStreamGetSize((const RpPlaneSector *)sector, world, flags) + rwCHUNKHEADERSIZE;
    }

    sector = planeSector->rightSubTree;
    if (sector->type < 0)
    {
        size += WorldSectorStreamGetSize(sector, world, flags);
    }
    else
    {
        size += PlaneSectorStreamGetSize((const RpPlaneSector *)sector, world, flags) + rwCHUNKHEADERSIZE;
    }

    return size;
}

RwUInt32 RpWorldStreamGetSize(const RpWorld *world)
{
    RwUInt32 flags;
    RwInt32 size;
    const RpSector *sector;

    flags = world->flags;
    size = _rpMaterialListStreamGetSize(&world->matList) + sizeof(_rpWorld) + rwCHUNKHEADERSIZE;

    sector = world->rootSector;
    if (sector->type < 0)
    {
        size += WorldSectorStreamGetSize(sector, world, flags);
    }
    else
    {
        size += PlaneSectorStreamGetSize((const RpPlaneSector *)sector, world, flags) + rwCHUNKHEADERSIZE;
    }

    return size + _rwPluginRegistryGetSize(&worldTKList, world) + rwCHUNKHEADERSIZE;
}

static const RpWorldSector *WorldSectorStreamWrite(const RpWorldSector *worldSector, RwStream *stream, const RpWorld *world,
                                                   RwUInt32 flags);
static const RpPlaneSector *PlaneSectorStreamWrite(const RpPlaneSector *planeSector, RwStream *stream, const RpWorld *world,
                                                   RwUInt32 flags);

const RpWorld *RpWorldStreamWrite(const RpWorld *world, RwStream *stream)
{
    _rpWorld w;
    RwInt32 size;
    RwUInt32 flags;
    const RpSector *sector;
    RpSector *stack[rpWORLDMAXBSPDEPTH];
    RwInt32 nStack;
    RwInt32 numPlaneSectors;
    RwInt32 numWorldSectors;
    RwInt32 numTriangles;
    RwInt32 numVertices;

    flags = world->flags;
    size = RpWorldStreamGetSize(world);

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_WORLD, size, rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_STRUCT, sizeof(w), rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    sector = world->rootSector;
    numWorldSectors = 0;
    nStack = 0;
    numTriangles = 0;
    numVertices = 0;
    numPlaneSectors = 0;

    do
    {
        if (sector->type < 0)
        {
            const RpWorldSector *worldSector = (const RpWorldSector *)sector;

            numWorldSectors++;
            numTriangles += worldSector->numTriangles;
            numVertices += worldSector->numVertices;
            sector = stack[nStack--];
        }
        else
        {
            const RpPlaneSector *planeSector = (const RpPlaneSector *)sector;

            numPlaneSectors++;
            sector = planeSector->leftSubTree;
            stack[++nStack] = planeSector->rightSubTree;
        }
    } while (nStack >= 0);

    w.rootIsWorldSector = (world->rootSector->type < 0);
    RwV3dScale(&w.invWorldOrigin, &world->worldOrigin, -1.0f);
    w.numTriangles = numTriangles;
    w.numVertices = numVertices;
    w.numPlaneSectors = numPlaneSectors;
    w.numWorldSectors = numWorldSectors;
    w.colSectorSize = 0;
    w.format = flags | rpWORLDSECTORSOVERLAP | ((world->numTexCoordSets & 0xff) << 16);
    w.boundingBox = world->boundingBox;

    if (!RwStreamWrite(stream, &w, sizeof(w)))
    {
        return NULL;
    }

    if (!_rpMaterialListStreamWrite(&world->matList, stream))
    {
        return NULL;
    }

    if (world->rootSector->type < 0)
    {
        if (!WorldSectorStreamWrite((const RpWorldSector *)world->rootSector, stream, world, flags))
        {
            return NULL;
        }
    }
    else
    {
        if (!PlaneSectorStreamWrite((const RpPlaneSector *)world->rootSector, stream, world, flags))
        {
            return NULL;
        }
    }

    if (!_rwPluginRegistryWriteDataChunks(&worldTKList, stream, world))
    {
        return NULL;
    }

    return world;
}

static const RpWorldSector *WorldSectorStreamWrite(const RpWorldSector *worldSector, RwStream *stream,
                                                   const RpWorld *world, RwUInt32 flags)
{
    _rpWorldSector ws;
    RwInt32 size;

    size = WorldSectorStreamGetSizeActual(worldSector, world, flags) + _rwPluginRegistryGetSize(&sectorTKList, worldSector) +
           rwCHUNKHEADERSIZE * 2;

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_ATOMICSECT, size, rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_STRUCT, WorldSectorStreamGetSizeActual(worldSector, world, flags),
                                           rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    ws.matListWindowBase = worldSector->matListWindowBase;
    ws.numTriangles = worldSector->numTriangles;
    ws.numVertices = worldSector->numVertices;
    ws.inf = worldSector->tightBoundingBox.inf;
    ws.sup = worldSector->tightBoundingBox.sup;
    ws.unused = 0;

    if (!RwStreamWrite(stream, &ws, sizeof(ws)))
    {
        return NULL;
    }

    if (!(world->flags & rpWORLDNATIVE))
    {
        if (worldSector->numVertices)
        {
            if (!RwStreamWriteReal(stream, (RwReal *)worldSector->vertices, worldSector->numVertices * sizeof(RwV3d)))
            {
                return NULL;
            }

            if (flags & rpWORLDNORMALS)
            {
                if (!RwStreamWrite(stream, worldSector->normals, worldSector->numVertices * sizeof(RpVertexNormal)))
                {
                    return NULL;
                }
            }

            if (flags & rpWORLDPRELIT)
            {
                if (!RwStreamWrite(stream, worldSector->preLitLum, worldSector->numVertices * sizeof(RwRGBA)))
                {
                    return NULL;
                }
            }

            if (world->numTexCoordSets > 0)
            {
                RwInt32 i;
                RwInt32 texCoordsSize = worldSector->numVertices * sizeof(RwTexCoords);

                for (i = 0; i < world->numTexCoordSets; i++)
                {
                    if (!RwStreamWriteReal(stream, (RwReal *)worldSector->texCoords[i], texCoordsSize))
                    {
                        return NULL;
                    }
                }
            }
        }

        if (worldSector->numTriangles)
        {
            if (!RwStreamWriteInt16(stream, (RwInt16 *)worldSector->triangles, worldSector->numTriangles * sizeof(RpTriangle)))
            {
                return NULL;
            }
        }
    }

    if (!_rwPluginRegistryWriteDataChunks(&sectorTKList, stream, worldSector))
    {
        return NULL;
    }

    return worldSector;
}

static const RpPlaneSector *PlaneSectorStreamWrite(const RpPlaneSector *planeSector, RwStream *stream, const RpWorld *world,
                                                   RwUInt32 flags)
{
    _rpPlaneSector ps;
    RwInt32 size;
    const RpSector *sector;

    size = sizeof(_rpPlaneSector) + rwCHUNKHEADERSIZE;

    sector = planeSector->leftSubTree;
    if (sector->type < 0)
    {
        size += WorldSectorStreamGetSize(sector, world, flags);
    }
    else
    {
        size += PlaneSectorStreamGetSize((const RpPlaneSector *)sector, world, flags) + rwCHUNKHEADERSIZE;
    }

    sector = planeSector->rightSubTree;
    if (sector->type < 0)
    {
        size += WorldSectorStreamGetSize(sector, world, flags);
    }
    else
    {
        size += PlaneSectorStreamGetSize((const RpPlaneSector *)sector, world, flags) + rwCHUNKHEADERSIZE;
    }

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_PLANESECT, size, rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    if (!_rwStreamWriteVersionedChunkHeader(stream, rwID_STRUCT, sizeof(ps), rwLIBRARYCURRENTVERSION, RWBUILDNUMBER))
    {
        return NULL;
    }

    ps.type = planeSector->type;
    ps.value = planeSector->value;
    ps.leftIsWorldSector = (planeSector->leftSubTree->type < 0);
    ps.rightIsWorldSector = (planeSector->rightSubTree->type < 0);
    ps.leftValue = planeSector->leftValue;
    ps.rightValue = planeSector->rightValue;

    if (!RwStreamWrite(stream, &ps, sizeof(ps)))
    {
        return NULL;
    }

    sector = planeSector->leftSubTree;
    if (sector->type < 0)
    {
        if (!WorldSectorStreamWrite((const RpWorldSector *)sector, stream, world, flags))
        {
            return NULL;
        }
    }
    else
    {
        if (!PlaneSectorStreamWrite((const RpPlaneSector *)sector, stream, world, flags))
        {
            return NULL;
        }
    }

    sector = planeSector->rightSubTree;
    if (sector->type < 0)
    {
        if (!WorldSectorStreamWrite((const RpWorldSector *)sector, stream, world, flags))
        {
            return NULL;
        }
    }
    else
    {
        if (!PlaneSectorStreamWrite((const RpPlaneSector *)sector, stream, world, flags))
        {
            return NULL;
        }
    }

    return planeSector;
}

#define RWMEMORYBLOCK(_ptr, _block, _size)                                                                              \
    do                                                                                                                  \
    {                                                                                                                   \
        (_ptr) = *(_block);                                                                                             \
        *(_block) = (_ptr) + (_size);                                                                                   \
    } while (0)

static RpWorldSector *WorldSectorStreamRead(RwStream *stream, RwUInt8 **memory, RpWorld *world, RwUInt32 flags)
{
    RwUInt32 version;
    _rpWorldSector ws;
    RpWorldSector *worldSector;
    RwUInt8 *block;
    RwInt32 i;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, NULL, &version))
    {
        return NULL;
    }

    if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    if (RwStreamRead(stream, &ws, sizeof(ws)) != sizeof(ws))
    {
        return NULL;
    }

    RWMEMORYBLOCK(block, memory, sectorTKList.sizeOfStruct);
    worldSector = (RpWorldSector *)block;
    if (!worldSector)
    {
        RWERROR((E_RW_NOMEM, sectorTKList.sizeOfStruct));
        return NULL;
    }

    worldSector->type = rwSECTORATOMIC;
    worldSector->tightBoundingBox.inf = ws.inf;
    worldSector->tightBoundingBox.sup = ws.sup;
    worldSector->matListWindowBase = (RwUInt16)ws.matListWindowBase;
    worldSector->numTriangles = (RwUInt16)ws.numTriangles;
    worldSector->numVertices = (RwUInt16)ws.numVertices;
    worldSector->triangles = NULL;
    worldSector->vertices = NULL;
    worldSector->preLitLum = NULL;
    worldSector->normals = NULL;
    memset(worldSector->texCoords, 0, sizeof(worldSector->texCoords));
    worldSector->pipeline = NULL;
    rwLinkListInitialize(&worldSector->collAtomicsInWorldSector);
    worldSector->repEntry = NULL;
    worldSector->mesh = NULL;
    rwLinkListInitialize(&worldSector->lightsInWorldSector);

    if (!(world->flags & rpWORLDNATIVE))
    {
        if (ws.numVertices)
        {
            RWMEMORYBLOCK(block, memory, ws.numVertices * sizeof(RwV3d));
            worldSector->vertices = (RwV3d *)block;
            if (!block)
            {
                RWERROR((E_RW_NOMEM, ws.numVertices * sizeof(RwV3d)));
                goto fail;
            }

            if (!RwStreamReadReal(stream, (RwReal *)worldSector->vertices, ws.numVertices * sizeof(RwV3d)))
            {
                goto fail;
            }

            if (flags & rpWORLDNORMALS)
            {
                RWMEMORYBLOCK(block, memory, ws.numVertices * sizeof(RpVertexNormal));
                worldSector->normals = (RpVertexNormal *)block;
                if (!block)
                {
                    RWERROR((E_RW_NOMEM, ws.numVertices * sizeof(RpVertexNormal)));
                    goto fail;
                }

                if (RwStreamRead(stream, worldSector->normals, ws.numVertices * sizeof(RpVertexNormal)) !=
                    ws.numVertices * sizeof(RpVertexNormal))
                {
                    goto fail;
                }
            }

            if (flags & rpWORLDPRELIT)
            {
                RWMEMORYBLOCK(block, memory, ws.numVertices * sizeof(RwRGBA));
                worldSector->preLitLum = (RwRGBA *)block;
                if (!block)
                {
                    RWERROR((E_RW_NOMEM, ws.numVertices * sizeof(RwRGBA)));
                    goto fail;
                }

                if (!RwStreamRead(stream, worldSector->preLitLum, ws.numVertices * sizeof(RwRGBA)))
                {
                    goto fail;
                }
            }

            if (world->numTexCoordSets > 0)
            {
                RwInt32 texCoordsSize = worldSector->numVertices * sizeof(RwTexCoords);

                for (i = 0; i < world->numTexCoordSets; i++)
                {
                    RWMEMORYBLOCK(block, memory, texCoordsSize);
                    worldSector->texCoords[i] = (RwTexCoords *)block;
                    if (!block)
                    {
                        RWERROR((E_RW_NOMEM, texCoordsSize));
                        goto fail;
                    }

                    if (!RwStreamReadReal(stream, (RwReal *)worldSector->texCoords[i], texCoordsSize))
                    {
                        goto fail;
                    }
                }
            }
        }

        if (ws.numTriangles)
        {
            RWMEMORYBLOCK(block, memory, ws.numTriangles * sizeof(RpTriangle));
            worldSector->triangles = (RpTriangle *)block;
            if (!block)
            {
                RWERROR((E_RW_NOMEM, ws.numTriangles * sizeof(RpTriangle)));
                goto fail;
            }

            if (!RwStreamReadInt16(stream, (RwInt16 *)worldSector->triangles, ws.numTriangles * sizeof(RpTriangle)))
            {
                goto fail;
            }

            /* Before 3.6.0.2 the material came first */
            if (version < 0x36002)
            {
                for (i = 0; i < ws.numTriangles; i++)
                {
                    RpTriangle tri = worldSector->triangles[i];

                    worldSector->triangles[i].vertIndex[0] = tri.vertIndex[1];
                    worldSector->triangles[i].vertIndex[1] = tri.vertIndex[2];
                    worldSector->triangles[i].vertIndex[2] = tri.matIndex;
                    worldSector->triangles[i].matIndex = tri.vertIndex[0];
                }
            }
        }
    }

    _rwPluginRegistryInitObject(&sectorTKList, worldSector);
    lastSeenSectRightsPluginId = 0;
    lastSeenSectExtraData = 0;

    if (_rwPluginRegistryReadDataChunks(&sectorTKList, stream, worldSector))
    {
        if (lastSeenSectRightsPluginId)
        {
            _rwPluginRegistryInvokeRights(&sectorTKList, lastSeenSectRightsPluginId, worldSector, lastSeenSectExtraData);
        }

        return worldSector;
    }

fail:
    if (rwObjectTestPrivateFlags(world, rpWORLDSINGLEMALLOC))
    {
        _rpWorldSectorDeinstanceAll((RpSector *)worldSector);
    }
    else
    {
        _rpWorldSectorDestroyRecurse((RpSector *)worldSector);
    }

    return NULL;
}

static RpPlaneSector *PlaneSectorStreamRead(RwStream *stream, RwUInt8 **memory, RpWorld *world, RwUInt32 flags)
{
    RwUInt32 size;
    RwUInt32 version;
    _rpPlaneSector ps;
    RpPlaneSector *planeSector;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    memset(&ps, 0, sizeof(ps));

    if (RwStreamRead(stream, &ps, size) != size)
    {
        return NULL;
    }

    planeSector = (RpPlaneSector *)*memory;
    *memory = (RwUInt8 *)planeSector + sizeof(RpPlaneSector);
    if (!planeSector)
    {
        RWERROR((E_RW_NOMEM, sizeof(RpPlaneSector)));
        return NULL;
    }

    planeSector->type = ps.type;
    planeSector->value = ps.value;

    if (flags & rpWORLDSECTORSOVERLAP)
    {
        planeSector->leftValue = ps.leftValue;
        planeSector->rightValue = ps.rightValue;
    }
    else
    {
        planeSector->leftValue = ps.value;
        planeSector->rightValue = ps.value;
    }

    if (ps.leftIsWorldSector)
    {
        if (!RwStreamFindChunk(stream, rwID_ATOMICSECT, NULL, &version))
        {
            goto fail;
        }

        if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
        {
            goto badversion;
        }

        planeSector->leftSubTree = (RpSector *)WorldSectorStreamRead(stream, memory, world, flags);
    }
    else
    {
        if (!RwStreamFindChunk(stream, rwID_PLANESECT, NULL, &version))
        {
            return NULL;
        }

        if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
        {
            goto badversion;
        }

        planeSector->leftSubTree = (RpSector *)PlaneSectorStreamRead(stream, memory, world, flags);
    }

    if (!planeSector->leftSubTree)
    {
        goto fail;
    }

    if (ps.rightIsWorldSector)
    {
        if (!RwStreamFindChunk(stream, rwID_ATOMICSECT, NULL, &version))
        {
            goto fail;
        }

        if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
        {
            goto badversion;
        }

        planeSector->rightSubTree = (RpSector *)WorldSectorStreamRead(stream, memory, world, flags);
    }
    else
    {
        if (!RwStreamFindChunk(stream, rwID_PLANESECT, NULL, &version))
        {
            goto fail;
        }

        if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
        {
            goto badversion;
        }

        planeSector->rightSubTree = (RpSector *)PlaneSectorStreamRead(stream, memory, world, flags);
    }

    if (planeSector->rightSubTree)
    {
        return planeSector;
    }

    goto fail;

badversion:
    RWERROR((E_RW_BADVERSION));

fail:
    if (planeSector->leftSubTree)
    {
        if (rwObjectTestPrivateFlags(world, rpWORLDSINGLEMALLOC))
        {
            _rpWorldSectorDeinstanceAll(planeSector->leftSubTree);
        }
        else
        {
            _rpWorldSectorDestroyRecurse(planeSector->leftSubTree);
        }

        planeSector->leftSubTree = NULL;
    }

    return NULL;
}

RpWorld *RpWorldStreamRead(RwStream *stream)
{
    RwUInt32 size;
    RwUInt32 version;
    RwUInt32 chunkVersion;
    _rpWorld w;
    RwUInt32 format;
    RwUInt32 memSize;
    RwUInt32 numTexCoordSets;
    RwUInt8 *memory;
    RpWorld *world;
    RwInt32 i;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    memset(&w, 0, sizeof(w));

    if (version < 0x34001)
    {
        rpWorldChunkInfo34000 old;

        memset(&old, 0, sizeof(old));

        if (RwStreamRead(stream, &old, size) != size)
        {
            return NULL;
        }

        w.rootIsWorldSector = old.rootIsWorldSector;
        w.invWorldOrigin = old.invWorldOrigin;
        w.numTriangles = old.numTriangles;
        w.numVertices = old.numVertices;
        w.numPlaneSectors = old.numPlaneSectors;
        w.numWorldSectors = old.numWorldSectors;
        w.colSectorSize = old.colSectorSize;
        w.format = old.format;
    }
    else
    {
        if (RwStreamRead(stream, &w, size) != size)
        {
            return NULL;
        }
    }

    if (w.colSectorSize > 0)
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    memSize = worldTKList.sizeOfStruct + sectorTKList.sizeOfStruct * w.numWorldSectors +
              w.numPlaneSectors * sizeof(RpPlaneSector);
    format = w.format;

    if (format & 0x00ff0000)
    {
        numTexCoordSets = (format >> 16) & 0xff;
    }
    else if (format & rpWORLDTEXTURED2)
    {
        numTexCoordSets = 2;
    }
    else
    {
        numTexCoordSets = (format & rpWORLDTEXTURED) ? 1 : 0;
    }

    if (!(format & rpWORLDNATIVE))
    {
        memSize += w.numVertices * sizeof(RwV3d);

        if (format & rpWORLDNORMALS)
        {
            memSize += w.numVertices * sizeof(RpVertexNormal);
        }

        if (format & rpWORLDPRELIT)
        {
            memSize += w.numVertices * sizeof(RwRGBA);
        }

        if (numTexCoordSets > 0)
        {
            memSize += numTexCoordSets * w.numVertices * sizeof(RwTexCoords);
        }

        memSize += w.numTriangles * sizeof(RpTriangle);
    }

    world = (RpWorld *)RwMalloc(memSize, rwMEMHINTDUR_EVENT | rwID_WORLD);
    if (!world)
    {
        RWERROR((E_RW_NOMEM, memSize));
        return NULL;
    }

    memset(world, 0, memSize);
    memory = (RwUInt8 *)world + worldTKList.sizeOfStruct;

    rwObjectInitialize(world, rpWORLD, 0);
    rwObjectSetPrivateFlags(world, rpWORLDSINGLEMALLOC);

    _rpWorldRegisterWorld(world, memSize);

    world->renderOrder = rpWORLDRENDERBACK2FRONT;
    world->flags = format;

    RwV3dScale(&world->worldOrigin, &w.invWorldOrigin, -1.0f);

    world->numTexCoordSets = numTexCoordSets;
    world->rootSector = NULL;
    world->pipeline = NULL;
    rwLinkListInitialize(&world->clumpList);
    rwLinkListInitialize(&world->lightList);
    rwLinkListInitialize(&world->directionalLightList);

    if (!RwStreamFindChunk(stream, rwID_MATLIST, NULL, &chunkVersion))
    {
        RpWorldDestroy(world);
        return NULL;
    }

    if ((chunkVersion < rwLIBRARYBASEVERSION) || (chunkVersion > rwLIBRARYCURRENTVERSION))
    {
        RWERROR((E_RW_BADVERSION));
        RpWorldDestroy(world);
        return NULL;
    }

    if (!_rpMaterialListStreamRead(stream, &world->matList))
    {
        RpWorldDestroy(world);
        return NULL;
    }

    if (w.rootIsWorldSector)
    {
        if (!RwStreamFindChunk(stream, rwID_ATOMICSECT, NULL, &chunkVersion))
        {
            RpWorldDestroy(world);
            return NULL;
        }

        if ((chunkVersion < rwLIBRARYBASEVERSION) || (chunkVersion > rwLIBRARYCURRENTVERSION))
        {
            RWERROR((E_RW_BADVERSION));
            RpWorldDestroy(world);
            return NULL;
        }

        world->rootSector = (RpSector *)WorldSectorStreamRead(stream, &memory, world, format);
    }
    else
    {
        if (!RwStreamFindChunk(stream, rwID_PLANESECT, NULL, &chunkVersion))
        {
            RpWorldDestroy(world);
            return NULL;
        }

        if ((chunkVersion < rwLIBRARYBASEVERSION) || (chunkVersion > rwLIBRARYCURRENTVERSION))
        {
            RWERROR((E_RW_BADVERSION));
            RpWorldDestroy(world);
            return NULL;
        }

        world->rootSector = (RpSector *)PlaneSectorStreamRead(stream, &memory, world, format);
    }

    if (!world->rootSector)
    {
        RpWorldDestroy(world);
        return NULL;
    }

    world->numClumpsInWorld = 0;
    world->currentClumpLink = rwLinkListGetTerminator(&world->clumpList);

    if (version < 0x34003)
    {
        _rpWorldFindBBox(world, &world->boundingBox);
    }
    else
    {
        world->boundingBox = w.boundingBox;
    }

    _rpWorldSetupSectorBoundingBoxes(world);
    RpWorldSetSectorRenderCallBack(world, NULL);

    for (i = 0; i < world->matList.numMaterials; i++)
    {
        RpMaterial *material = world->matList.materials[i];

        if (material->texture)
        {
            RpMaterialSetTexture(material, material->texture);
        }
    }

    _rwPluginRegistryInitObject(&worldTKList, world);
    lastSeenWorldRightsPluginId = 0;
    lastSeenWorldExtraData = 0;

    if (!_rwPluginRegistryReadDataChunks(&worldTKList, stream, world))
    {
        _rpWorldUnregisterWorld(world);
        RwFree(world);
        return NULL;
    }

    if (lastSeenWorldRightsPluginId)
    {
        _rwPluginRegistryInvokeRights(&worldTKList, lastSeenWorldRightsPluginId, world, lastSeenWorldExtraData);
    }

    if (!RpWorldUnlock(world))
    {
        RpWorldDestroy(world);
        return NULL;
    }

    return world;
}

_rpWorldSector *_rpWorldSectorChunkInfoRead(RwStream *stream, _rpWorldSector *worldSectorChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, NULL))
    {
        return NULL;
    }

    memset(worldSectorChunkInfo, 0, sizeof(_rpWorldSector));

    if (RwStreamRead(stream, worldSectorChunkInfo, sizeof(_rpWorldSector)) != sizeof(_rpWorldSector))
    {
        return NULL;
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;
    RwStreamSkip(stream, size - sizeof(_rpWorldSector));

    return worldSectorChunkInfo;
}

_rpPlaneSector *_rpPlaneSectorChunkInfoRead(RwStream *stream, _rpPlaneSector *planeSectorChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, NULL))
    {
        return NULL;
    }

    memset(planeSectorChunkInfo, 0, sizeof(_rpPlaneSector));

    if (RwStreamRead(stream, planeSectorChunkInfo, sizeof(_rpPlaneSector)) != sizeof(_rpPlaneSector))
    {
        return NULL;
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;
    RwStreamSkip(stream, size - sizeof(_rpPlaneSector));

    return planeSectorChunkInfo;
}

_rpWorld *_rpWorldChunkInfoRead(RwStream *stream, _rpWorld *worldChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    memset(worldChunkInfo, 0, sizeof(_rpWorld));

    if (version < 0x34001)
    {
        rpWorldChunkInfo34000 old;

        memset(&old, 0, sizeof(old));

        if (RwStreamRead(stream, &old, size) != size)
        {
            return NULL;
        }

        worldChunkInfo->rootIsWorldSector = old.rootIsWorldSector;
        worldChunkInfo->invWorldOrigin = old.invWorldOrigin;
        worldChunkInfo->numTriangles = old.numTriangles;
        worldChunkInfo->numVertices = old.numVertices;
        worldChunkInfo->numPlaneSectors = old.numPlaneSectors;
        worldChunkInfo->numWorldSectors = old.numWorldSectors;
        worldChunkInfo->colSectorSize = old.colSectorSize;
        worldChunkInfo->format = old.format;
    }
    else
    {
        if (RwStreamRead(stream, worldChunkInfo, size) != size)
        {
            return NULL;
        }
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;

    return worldChunkInfo;
}

#endif

void *_rpBinaryWorldClose(void *instance, RwInt32 offset, RwInt32 size)
{
    binWorldModule.numInstances--;

    return instance;
}

/* PC's doesn't store globalsOffset, as Android's does (the SDK's babinwor.obj has the game's bytes) */
void *_rpBinaryWorldOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    binWorldModule.numInstances++;

    return instance;
}
