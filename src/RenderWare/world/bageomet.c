#include <string.h>

#include <rwcore.h>
#include <rpworld.h>

/* Reversed from this binary, with the RW36 SDK's headers for the types; names from the SDK's bageomet.obj */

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

/* Static in the SDK's object, and stays declared only: a C global defined here would have the same symbol as its asm label */
extern RwPluginRegistry geometryTKList;

static RwModuleInfo geometryModule;

void *_rpGeometryOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    geometryModule.globalsOffset = offset;
    geometryModule.numInstances++;

    return instance;
}

void *_rpGeometryClose(void *instance, RwInt32 offset, RwInt32 size)
{
    geometryModule.numInstances--;

    return instance;
}

RpGeometry *RpGeometryLock(RpGeometry *geometry, RwInt32 lockMode)
{
    geometry->lockedSinceLastInst |= lockMode;

    if (lockMode & rpGEOMETRYLOCKPOLYGONS)
    {
        if (geometry->mesh)
        {
            _rpMeshDestroy(geometry->mesh);
            geometry->mesh = NULL;
        }
    }

    return geometry;
}

RwPluginRegEntry *_rpGeometryGetTKListFirstRegEntry(void)
{
    return geometryTKList.firstRegEntry;
}

RwUInt32 GeometryStreamGetSizeActual(const RpGeometry *geometry);

/* FAKEMATCH (#756): static in the SDK's object, and the SDK's compiler inlines it into RpGeometryDestroy and still calls it
   with its argument on the stack. cl needs it external for the stack and __forceinline to inline it. */
__forceinline RwBool GeometryAnnihilate(RpGeometry *geometry)
{
    geometry->refCount++;
    RpGeometryLock(geometry, rpGEOMETRYLOCKALL);

    _rwPluginRegistryDeInitObject(&geometryTKList, geometry);

    if (geometry->morphTarget)
    {
        RwFree(geometry->morphTarget);
        geometry->morphTarget = NULL;
    }

    _rpMaterialListDeinitialize(&geometry->matList);
    geometry->refCount--;

    RwFree(geometry);

    return TRUE;
}

/* FAKEMATCH (#756): the SDK's compiler inlines this into RpGeometryTransform and RpGeometryCreateSpace by itself */
__forceinline RwBool RpGeometryDestroy(RpGeometry *geometry)
{
    if (geometry->refCount - 1 <= 0)
    {
        if (geometry->repEntry)
        {
            RwResourcesFreeResEntry(geometry->repEntry);
        }

        geometry->refCount--;

        return GeometryAnnihilate(geometry);
    }

    geometry->refCount--;

    return TRUE;
}

#ifdef NONMATCHING
/* One schedule: the original has `push ebp` before `mov [esp + 0x14], edi` (i's byte offset, kept in geometry's slot) and cl
   the other way round, which changes those 5 bytes only. A pointer for the morph target, other loop forms and an unused
   local changed nothing. */
RpGeometry *RpGeometryTransform(RpGeometry *geometry, const RwMatrix *matrix)
{
    RwInt32 i;

    geometry->lockedSinceLastInst |= rpGEOMETRYLOCKVERTICES | rpGEOMETRYLOCKNORMALS;

    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        RpMorphTarget *morphTarget = &geometry->morphTarget[i];
        RwV3d *verts = morphTarget->verts;
        RwV3d *normals = morphTarget->normals;

        RwV3dTransformPoints(verts, verts, geometry->numVertices, matrix);

        if (normals)
        {
            RwInt32 n;

            RwV3dTransformVectors(normals, normals, geometry->numVertices, matrix);

            for (n = geometry->numVertices; n; n--)
            {
                _rwV3dNormalize(normals, normals);
                normals++;
            }
        }

        RpMorphTargetCalcBoundingSphere(morphTarget, &morphTarget->boundingSphere);
    }

    if (!RpGeometryUnlock(geometry))
    {
        RpGeometryDestroy(geometry);

        return NULL;
    }

    return geometry;
}
#endif

RpGeometry *RpGeometryCreateSpace(RwReal radius)
{
    RpGeometry *geometry;

    geometry = RpGeometryCreate(0, 0, 0);

    if (geometry)
    {
        RpMorphTarget *morphTarget = geometry->morphTarget;

        morphTarget->boundingSphere.center.x = 0.0f;
        morphTarget->boundingSphere.center.y = 0.0f;
        morphTarget->boundingSphere.center.z = 0.0f;
        morphTarget->boundingSphere.radius = radius;
    }

    if (!RpGeometryUnlock(geometry))
    {
        RpGeometryDestroy(geometry);

        return NULL;
    }

    return geometry;
}

const RpMorphTarget *RpMorphTargetCalcBoundingSphere(const RpMorphTarget *morphTarget, RwSphere *boundingSphere)
{
    RwBBox bbox;
    RwSphere sphere;
    const RwV3d *verts;
    RwInt32 numVerts;
    RwReal maxRadSq = 0.0f;

    numVerts = morphTarget->parentGeom->numVertices;
    RwBBoxCalculate(&bbox, morphTarget->verts, numVerts);
    verts = morphTarget->verts;

    RwV3dAdd(&sphere.center, &bbox.inf, &bbox.sup);
    RwV3dScale(&sphere.center, &sphere.center, 0.5f);

    for (; numVerts; numVerts--)
    {
        RwV3d delta;
        RwReal radSq;

        RwV3dSub(&delta, verts, &sphere.center);
        radSq = RwV3dDotProduct(&delta, &delta);

        if (radSq > maxRadSq)
        {
            maxRadSq = radSq;
        }

        verts++;
    }

    if (maxRadSq > 0.0f)
    {
        rwSqrt(&maxRadSq, maxRadSq);
    }

    sphere.radius = maxRadSq * 1.001f;
    *boundingSphere = sphere;

    return morphTarget;
}

RwInt32 RpGeometryAddMorphTargets(RpGeometry *geometry, RwInt32 mtcount)
{
    RwInt32 i;
    RwUInt32 mtsize, bytes;
    RpMorphTarget *morphTarget;
    RwV3d *vertexData;

    if (RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE)
    {
        mtsize = sizeof(RpMorphTarget);
    }
    else
    {
        mtsize = sizeof(RpMorphTarget) + sizeof(RwV3d) * geometry->numVertices;
        if (RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS)
        {
            mtsize += sizeof(RwV3d) * geometry->numVertices;
        }
    }

    bytes = mtsize * (geometry->numMorphTargets + mtcount);

    if (geometry->morphTarget)
    {
        RwUInt8 *src, *dst;
        RwInt32 len;

        morphTarget = (RpMorphTarget *)RwRealloc(geometry->morphTarget, bytes, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
        if (!morphTarget)
        {
            RWERROR((E_RW_NOMEM, bytes));
            return -1;
        }

        src = (RwUInt8 *)morphTarget + (mtsize * geometry->numMorphTargets) - 1;
        dst = src + (sizeof(RpMorphTarget) * mtcount);
        len = (mtsize - sizeof(RpMorphTarget)) * geometry->numMorphTargets;

        while (len--)
        {
            *dst-- = *src--;
        }
    }
    else
    {
        morphTarget = (RpMorphTarget *)RwMalloc(bytes, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
        if (!morphTarget)
        {
            RWERROR((E_RW_NOMEM, bytes));
            return -1;
        }
    }

    geometry->numMorphTargets += mtcount;
    geometry->morphTarget = morphTarget;

    vertexData = (RwV3d *)((RwUInt8 *)morphTarget + (sizeof(RpMorphTarget) * geometry->numMorphTargets));

    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        RpMorphTarget *aMorph = &geometry->morphTarget[i];

        aMorph->verts = NULL;
        aMorph->normals = NULL;

        if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE) && geometry->numVertices)
        {
            aMorph->verts = vertexData;
            vertexData += geometry->numVertices;

            if (RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS)
            {
                aMorph->normals = vertexData;
                vertexData += geometry->numVertices;
            }
        }
    }

    for (i = geometry->numMorphTargets - mtcount; i < geometry->numMorphTargets; i++)
    {
        RpMorphTarget *aMorph = &geometry->morphTarget[i];

        aMorph->boundingSphere.center.x = (RwReal)(0);
        aMorph->boundingSphere.center.y = (RwReal)(0);
        aMorph->boundingSphere.center.z = (RwReal)(0);
        aMorph->boundingSphere.radius = (RwReal)(0);
        aMorph->parentGeom = geometry;
    }

    return geometry->numMorphTargets - mtcount;
}

RwInt32 RpGeometryAddMorphTarget(RpGeometry *geometry)
{
    return RpGeometryAddMorphTargets(geometry, 1);
}

#ifdef NONMATCHING
/* Only the RwFree of the old morph targets differs: the original loads them into ecx and RwEngineInstance into edx,
   cl into edx and eax (a byte shorter). Swapping the two stores after it or the declaration order changes nothing. */
RpGeometry *RpGeometryRemoveMorphTarget(RpGeometry *geometry, RwInt32 morphTargetIndex)
{
    RwInt32 i, numMorphs;
    RwUInt32 mtsize, bytes;
    RpMorphTarget *morphTarget;
    RwV3d *vertexData;
    RwUInt8 *srcData, *dstData;

    mtsize = sizeof(RpMorphTarget) + (sizeof(RwV3d) * geometry->numVertices);
    if (RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS)
    {
        mtsize += sizeof(RwV3d) * geometry->numVertices;
    }

    bytes = mtsize * (geometry->numMorphTargets - 1);

    morphTarget = (RpMorphTarget *)RwMalloc(bytes, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
    if (!morphTarget)
    {
        RWERROR((E_RW_NOMEM, bytes));
        return NULL;
    }

    numMorphs = 0;
    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        if (i != morphTargetIndex)
        {
            morphTarget[numMorphs] = geometry->morphTarget[i];
            numMorphs++;
        }
    }

    srcData = (RwUInt8 *)geometry->morphTarget + (sizeof(RpMorphTarget) * geometry->numMorphTargets);
    dstData = (RwUInt8 *)morphTarget + (sizeof(RpMorphTarget) * numMorphs);
    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        if (i != morphTargetIndex)
        {
            memcpy(dstData, srcData, mtsize - sizeof(RpMorphTarget));
            dstData += mtsize - sizeof(RpMorphTarget);
        }
        srcData += mtsize - sizeof(RpMorphTarget);
    }

    RwFree(geometry->morphTarget);
    geometry->morphTarget = morphTarget;
    geometry->numMorphTargets--;

    vertexData = (RwV3d *)((RwUInt8 *)morphTarget + (sizeof(RpMorphTarget) * geometry->numMorphTargets));

    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        RpMorphTarget *aMorph = &geometry->morphTarget[i];

        aMorph->verts = NULL;
        aMorph->normals = NULL;

        if (geometry->numVertices)
        {
            aMorph->verts = vertexData;
            vertexData += geometry->numVertices;

            if (RpGeometryGetFlags(geometry) & rpGEOMETRYNORMALS)
            {
                aMorph->normals = vertexData;
                vertexData += geometry->numVertices;
            }
        }
    }

    return geometry;
}
#endif

#ifdef NONMATCHING
/* Not Android's: PC's _rpBuildMeshAddTriangle also takes each triangle's index among the geometry's distinct textures,
 * rasters and pipelines, which this counts in three lists as big as its material list, as RpWorldUnlock does.
 * Draft: the same code but for registers and the frame. The original keeps geometry in ebx, the build mesh in ebp
 * until the loop, then the texture index in edi and the raster in ebp, with all three counts in stack slots (a 0x24
 * frame); cl keeps geometry in ebp, the build mesh in ebx and the texture count in edi, and spills the raster (0x28).
 * The order of the declarations, and a static helper for the loop as RpWorldUnlock's draft has, change nothing useful. */
RpGeometry *RpGeometryUnlock(RpGeometry *geometry)
{
    RwUInt16 numTextures = 0;
    RwUInt16 numRasters = 0;
    RwUInt16 numPipelines = 0;

    if (!geometry->mesh)
    {
        RpBuildMesh *buildMesh;
        RpMeshHeader *newMesh;

        buildMesh = _rpBuildMeshCreate(geometry->numTriangles);
        if (!buildMesh)
        {
            return NULL;
        }

        if (geometry->matList.numMaterials > 0)
        {
            RwInt32 size = geometry->matList.numMaterials * sizeof(void *);
            RwTexture **textures = (RwTexture **)RwMalloc(size, rwMEMHINTDUR_FUNCTION | rwID_TEXTURE);
            RwRaster **rasters = (RwRaster **)RwMalloc(size, rwMEMHINTDUR_FUNCTION | rwID_GEOMETRYMODULE);
            RxPipeline **pipelines = (RxPipeline **)RwMalloc(size, rwMEMHINTDUR_FUNCTION | rwID_GEOMETRYMODULE);
            RwInt32 i;

            for (i = 0; i < geometry->numTriangles; i++)
            {
                RpTriangle *triangle = &geometry->triangles[i];
                RpMaterial *material = _rpMaterialListGetMaterial(&geometry->matList, triangle->matIndex);
                RwTexture *texture = material->texture;
                RwRaster *raster = NULL;
                RxPipeline *pipeline;
                RwUInt16 textureIndex, rasterIndex, pipelineIndex;

                for (textureIndex = 0; textureIndex < numTextures; textureIndex++)
                {
                    if (textures[textureIndex] == texture)
                    {
                        break;
                    }
                }
                if (textureIndex == numTextures)
                {
                    textures[numTextures++] = texture;
                }

                if (texture)
                {
                    raster = texture->raster;
                }

                for (rasterIndex = 0; rasterIndex < numRasters; rasterIndex++)
                {
                    if (rasters[rasterIndex] == raster)
                    {
                        break;
                    }
                }
                if (rasterIndex == numRasters)
                {
                    rasters[numRasters++] = raster;
                }

                pipeline = material->pipeline;

                for (pipelineIndex = 0; pipelineIndex < numPipelines; pipelineIndex++)
                {
                    if (pipelines[pipelineIndex] == pipeline)
                    {
                        break;
                    }
                }
                if (pipelineIndex == numPipelines)
                {
                    pipelines[numPipelines++] = pipeline;
                }

                _rpBuildMeshAddTriangle(buildMesh, material, triangle->vertIndex[0], triangle->vertIndex[1],
                                        triangle->vertIndex[2], triangle->matIndex, textureIndex, rasterIndex,
                                        pipelineIndex);
            }

            RwFree(textures);
            RwFree(rasters);
            RwFree(pipelines);
        }

        /* a call in each arm: the original branches to one of two pushes of the flag (push 1 / jmp / push edi), which a
           ?: makes branchless (2026-11-11-1720) */
        if (RpGeometryGetFlags(geometry) & rpGEOMETRYTRISTRIP)
        {
            newMesh = _rpMeshOptimise(buildMesh, rpMESHHEADERTRISTRIP);
        }
        else
        {
            newMesh = _rpMeshOptimise(buildMesh, 0);
        }
        if (!newMesh)
        {
            _rpBuildMeshDestroy(buildMesh);
            return NULL;
        }

        geometry->mesh = newMesh;
    }

    return geometry;
}
#endif

#ifdef NONMATCHING
/* Draft: the same code and frame but for numVerts and its first test. The original reads numVerts into eax for its two
 * first tests only and from its slot afterwards, and tests it with cmp eax, 10000h / jge, jumping straight to the
 * RWERROR; cl keeps it in edx up to the size computation (so the constant 1 goes to ecx), and either tests it with
 * cmp edx, 0FFFFh / jg (numVerts > 65535, which jumps straight to the RWERROR as the original does) or, written
 * numVerts >= 65536, with the original's cmp but testing it again before the RWERROR. Three separate ifs, else ifs and
 * return (NULL) didn't help. format is copied as in RpLightStreamRead (FAKEMATCH #563), which puts flags in its argument
 * slot as the original does. */
RpGeometry *RpGeometryCreate(RwInt32 numVerts, RwInt32 numTriangles, RwUInt32 formatArg)
{
    RwUInt32 format = formatArg;
    RpGeometry *geometry;
    RwUInt8 *goffset;
    RwUInt32 gsize;
    RwUInt32 numTexCoordSets;
    RwInt32 flags;

    /* triangles index their vertices with 16 bits */
    if ((numVerts < 0) || (numVerts > 65535) || (numTriangles < 0))
    {
        if (numVerts > 65535)
        {
            RWERROR((E_RP_WORLD_TOOMANYVERTICES));
        }
        return NULL;
    }

    gsize = geometryTKList.sizeOfStruct;
    flags = format & rpGEOMETRYFLAGSMASK;

    /* the number of sets from the format's bits 16 to 23, or from the flags of older streams */
    numTexCoordSets = (format & 0xff0000) ? ((format & 0xff0000) >> 16)
                                          : ((format & rpGEOMETRYTEXTURED2) ? 2 : ((format & rpGEOMETRYTEXTURED) ? 1 : 0));

    flags = (flags & ~(rpGEOMETRYTEXTURED | rpGEOMETRYTEXTURED2)) |
            ((numTexCoordSets == 1) ? rpGEOMETRYTEXTURED : ((numTexCoordSets > 1) ? rpGEOMETRYTEXTURED2 : 0));

    if (!(format & rpGEOMETRYNATIVE))
    {
        if (flags & rpGEOMETRYPRELIT)
        {
            gsize += numVerts * sizeof(RwRGBA);
        }

        if (numTexCoordSets > 0)
        {
            gsize += numVerts * numTexCoordSets * sizeof(RwTexCoords);
        }

        gsize += numTriangles * sizeof(RpTriangle);
    }

    geometry = (RpGeometry *)RwMalloc(gsize, rwMEMHINTDUR_EVENT | rwID_GEOMETRY);
    if (!geometry)
    {
        return NULL;
    }

    if (!_rpMaterialListInitialize(&geometry->matList))
    {
        return NULL;
    }

    geometry->morphTarget = NULL;
    geometry->numMorphTargets = 0;

    rwObjectInitialize(geometry, rpGEOMETRY, 0);
    geometry->repEntry = NULL;
    geometry->lockedSinceLastInst = 0;
    geometry->refCount = 1;

    geometry->mesh = NULL;
    geometry->numTexCoordSets = numTexCoordSets;
    memset(geometry->texCoords, 0, sizeof(geometry->texCoords));
    geometry->preLitLum = NULL;
    geometry->triangles = NULL;
    geometry->numTriangles = numTriangles;
    RpGeometrySetFlags(geometry, flags | (format & rpGEOMETRYNATIVEFLAGSMASK));
    geometry->numVertices = numVerts;

    if (!(format & rpGEOMETRYNATIVE))
    {
        goffset = (RwUInt8 *)geometry + geometryTKList.sizeOfStruct;

        if ((flags & rpGEOMETRYPRELIT) && numVerts)
        {
            geometry->preLitLum = (RwRGBA *)goffset;
            goffset += numVerts * sizeof(RwRGBA);
        }

        if ((numTexCoordSets > 0) && numVerts)
        {
            RwUInt32 i;

            for (i = 0; i < numTexCoordSets; i++)
            {
                geometry->texCoords[i] = (RwTexCoords *)goffset;
                goffset += numVerts * sizeof(RwTexCoords);
            }
        }

        if (numTriangles)
        {
            RwInt32 i;

            geometry->triangles = (RpTriangle *)goffset;

            for (i = 0; i < numTriangles; i++)
            {
                geometry->triangles[i].matIndex = 0xFFFF;
            }
        }
    }

    if (RpGeometryAddMorphTarget(geometry) < 0)
    {
        _rpMaterialListDeinitialize(&geometry->matList);
        RwFree(geometry);
        return NULL;
    }

    _rwPluginRegistryInitObject(&geometryTKList, geometry);

    return geometry;
}
#endif

const RpGeometry *RpGeometryTriangleSetVertexIndices(const RpGeometry *geometry, RpTriangle *triangle, RwUInt16 vert1,
                                                     RwUInt16 vert2, RwUInt16 vert3)
{
    triangle->vertIndex[0] = vert1;
    triangle->vertIndex[1] = vert2;
    triangle->vertIndex[2] = vert3;

    return geometry;
}

RpGeometry *RpGeometryTriangleSetMaterial(RpGeometry *geometry, RpTriangle *triangle, RpMaterial *material)
{
    if (material)
    {
        RwInt32 index;

        index = _rpMaterialListFindMaterialIndex(&geometry->matList, material);
        if (index < 0)
        {
            index = _rpMaterialListAppendMaterial(&geometry->matList, material);
            if (index < 0)
            {
                return NULL;
            }
        }

        triangle->matIndex = (RwUInt16)index;
    }
    else
    {
        triangle->matIndex = 0xFFFF;
    }

    return geometry;
}

const RpGeometry *RpGeometryTriangleGetVertexIndices(const RpGeometry *geometry, const RpTriangle *triangle, RwUInt16 *vert1,
                                                     RwUInt16 *vert2, RwUInt16 *vert3)
{
    if (vert1)
    {
        *vert1 = triangle->vertIndex[0];
    }

    if (vert2)
    {
        *vert2 = triangle->vertIndex[1];
    }

    if (vert3)
    {
        *vert3 = triangle->vertIndex[2];
    }

    return geometry;
}

RpMaterial *RpGeometryTriangleGetMaterial(const RpGeometry *geometry, const RpTriangle *triangle)
{
    if (triangle->matIndex == 0xFFFF)
    {
        return NULL;
    }

    return geometry->matList.materials[triangle->matIndex];
}

RpGeometry *RpGeometryForAllMaterials(RpGeometry *geometry, RpMaterialCallBack fpCallBack, void *pData)
{
    RwInt32 numMaterials;
    RwInt32 i;

    numMaterials = geometry->matList.numMaterials;

    for (i = 0; i < numMaterials; i++)
    {
        RpMaterial *material = geometry->matList.materials[i];

        if (!fpCallBack(material, pData))
        {
            break;
        }
    }

    return geometry;
}

const RpGeometry *RpGeometryForAllMeshes(const RpGeometry *geometry, RpMeshCallBack fpCallBack, void *pData)
{
    if (geometry->mesh)
    {
        if (_rpMeshHeaderForAllMeshes(geometry->mesh, fpCallBack, pData))
        {
            return geometry;
        }
    }

    return NULL;
}

RpGeometry *_rpGeometryAddRef(RpGeometry *geometry)
{
    geometry->refCount++;

    return geometry;
}

RwInt32 RpGeometryRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                                 RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&geometryTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RpGeometryRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                       RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    return _rwPluginRegistryAddPluginStream(&geometryTKList, pluginID, readCB, writeCB, getSizeCB);
}

RwInt32 RpGeometrySetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    return _rwPluginRegistryAddPlgnStrmlwysCB(&geometryTKList, pluginID, alwaysCB);
}

RwInt32 RpGeometryGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&geometryTKList, pluginID);
}

RwBool RpGeometryValidatePlugins(const RpGeometry *geometry)
{
    return TRUE;
}

#ifdef NONMATCHING
/* The original saves esi and edi on entry, before the test of rpGEOMETRYNATIVE, where cl saves them in the branch that
   uses them, as in docs/symptoms/2026-11-06-1549-renderwares-compiler-saves-registers-and-returns-differently.md. Static in
   the SDK's object, but on the stack, so it's left external. */
RwUInt32 GeometryStreamGetSizeActual(const RpGeometry *geometry)
{
    RwUInt32 size = sizeof(_rpGeometry);
    RwUInt32 flags = geometry->flags;

    if (!(flags & rpGEOMETRYNATIVE))
    {
        RwInt32 numVertices = geometry->numVertices;
        RwInt32 i;

        if (numVertices)
        {
            if (flags & rpGEOMETRYPRELIT)
            {
                size += numVertices * sizeof(RwRGBA);
            }

            size += (geometry->numTexCoordSets * numVertices + geometry->numTriangles) * sizeof(RpTriangle);
        }

        for (i = 0; i < geometry->numMorphTargets; i++)
        {
            const RpMorphTarget *morphTarget = &geometry->morphTarget[i];

            size += sizeof(RwSphere) + sizeof(RwBool) * 2;

            if (morphTarget->verts)
            {
                size += numVertices * sizeof(RwV3d);
            }

            if (morphTarget->normals)
            {
                size += numVertices * sizeof(RwV3d);
            }
        }
    }
    else
    {
        size += sizeof(RwSphere) + sizeof(RwBool) * 2;
    }

    return size;
}
#endif

RwUInt32 RpGeometryStreamGetSize(const RpGeometry *geometry)
{
    RwUInt32 size;

    size = GeometryStreamGetSizeActual(geometry) + rwCHUNKHEADERSIZE;
    size += _rpMaterialListStreamGetSize(&geometry->matList) + rwCHUNKHEADERSIZE;
    size += _rwPluginRegistryGetSize(&geometryTKList, geometry) + rwCHUNKHEADERSIZE;

    return size;
}

#ifdef NONMATCHING
/* The original keeps size in stream's argument slot, for a smaller frame, as in
   docs/symptoms/2026-11-06-1628-renderwares-compiler-keeps-locals-in-argument-slots.md */
RpGeometryChunkInfo *_rpGeometryChunkInfoRead(RwStream *stream, RpGeometryChunkInfo *geometryChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    memset(geometryChunkInfo, 0, sizeof(_rpGeometry));

    if (RwStreamRead(stream, geometryChunkInfo, sizeof(_rpGeometry)) != sizeof(_rpGeometry))
    {
        return NULL;
    }

    RwStreamSkip(stream, size - sizeof(_rpGeometry));
    *bytesRead = size + rwCHUNKHEADERSIZE;

    return geometryChunkInfo;
}
#endif

#ifdef NONMATCHING
/* Static in the SDK's object: how a triangle and a morph target are streamed */
typedef struct _rpTriangle _rpTriangle;
struct _rpTriangle
{
    RwUInt32 vertex01;
    RwUInt32 vertex2Mat;
};

typedef struct _rpMorphTarget _rpMorphTarget;
struct _rpMorphTarget
{
    RwSphere boundingSphere;
    RwBool pointsPresent;
    RwBool normalsPresent;
};

/* Draft: the original gives each failure after the first its own pops-and-ret, returning the 0 left in eax, where cl
   sends them to the first one's xor eax, eax (docs/decompiling.md, RwTextureStreamWrite) */
const RpGeometry *RpGeometryStreamWrite(const RpGeometry *geometry, RwStream *stream)
{
    _rpGeometry geom;
    RwInt32 i;
    RwInt32 flags;

    if (!RwStreamWriteChunkHeader(stream, rwID_GEOMETRY, RpGeometryStreamGetSize(geometry)))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, GeometryStreamGetSizeActual(geometry)))
    {
        return NULL;
    }

    flags = RpGeometryGetFlags(geometry);
    geom.format = flags | rpGEOMETRYTEXCOORDSETS(geometry->numTexCoordSets);
    geom.numTriangles = geometry->numTriangles;
    geom.numVertices = geometry->numVertices;
    geom.numMorphTargets = geometry->numMorphTargets;

    RwMemLittleEndian32(&geom, sizeof(geom));
    if (!RwStreamWrite(stream, &geom, sizeof(geom)))
    {
        return NULL;
    }

    if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
    {
        if (geometry->numVertices)
        {
            if (RpGeometryGetFlags(geometry) & rpGEOMETRYPRELIT)
            {
                if (!RwStreamWrite(stream, geometry->preLitLum, sizeof(RwRGBA) * geometry->numVertices))
                {
                    return NULL;
                }
            }

            if (geometry->numTexCoordSets > 0)
            {
                const RwUInt32 sizeTC = sizeof(RwTexCoords) * geometry->numVertices;

                for (i = 0; i < geometry->numTexCoordSets; i++)
                {
                    if (!RwStreamWriteReal(stream, (const RwReal *)geometry->texCoords[i], sizeTC))
                    {
                        return NULL;
                    }
                }
            }

            if (geometry->numTriangles)
            {
                _rpTriangle tri;
                RwInt32 numTris = geometry->numTriangles;
                RpTriangle *srceTri = geometry->triangles;

                /* streamed as two 32-bit words, vertices 0 and 1, then vertex 2 and the material */
                while (numTris--)
                {
                    tri.vertex01 = ((RwUInt32)srceTri->vertIndex[0] << 16) | (RwUInt32)srceTri->vertIndex[1];
                    tri.vertex2Mat = ((RwUInt32)srceTri->vertIndex[2] << 16) | (RwUInt16)srceTri->matIndex;
                    srceTri++;

                    RwMemLittleEndian32(&tri, sizeof(tri));
                    if (!RwStreamWrite(stream, &tri, sizeof(tri)))
                    {
                        return NULL;
                    }
                }
            }
        }
    }

    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        _rpMorphTarget kf;

        kf.boundingSphere = geometry->morphTarget[i].boundingSphere;

        if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
        {
            kf.pointsPresent = geometry->morphTarget[i].verts ? TRUE : FALSE;
            kf.normalsPresent = geometry->morphTarget[i].normals ? TRUE : FALSE;
        }
        else
        {
            kf.pointsPresent = FALSE;
            kf.normalsPresent = FALSE;
        }

        RwMemRealToFloat32(&kf.boundingSphere, sizeof(kf.boundingSphere));
        RwMemLittleEndian32(&kf, sizeof(kf));
        if (!RwStreamWrite(stream, &kf, sizeof(kf)))
        {
            return NULL;
        }

        if (kf.pointsPresent)
        {
            if (!RwStreamWriteReal(stream, (const RwReal *)geometry->morphTarget[i].verts,
                                   sizeof(RwV3d) * geometry->numVertices))
            {
                return NULL;
            }
        }

        if (kf.normalsPresent)
        {
            if (!RwStreamWriteReal(stream, (const RwReal *)geometry->morphTarget[i].normals,
                                   sizeof(RwV3d) * geometry->numVertices))
            {
                return NULL;
            }
        }
    }

    if (!_rpMaterialListStreamWrite(&geometry->matList, stream))
    {
        return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&geometryTKList, stream, geometry))
    {
        return NULL;
    }

    return geometry;
}
#endif

#ifdef NONMATCHING
/* bamateri.c's */
void _rpMaterialSetDefaultSurfaceProperties(const RwSurfaceProperties *surfaceProps);

/* Draft: the SDK's compiler (48 build 9044) inlined RpGeometryDestroy at every failure, but GeometryAnnihilate at only
   three of them, each calling RpGeometryLock rather than inlining it, and calls GeometryAnnihilate from the fourth (the
   _rpMaterialListStreamRead, plugin and RpGeometryUnlock failures). It also keeps four copies of the destroy where cl
   merges every identical one: the AddMorphTargets, prelight and morph target failures share one, the texture coordinate
   and triangle failures another, the bad material list version a third. cl with RpGeometryDestroy and
   GeometryAnnihilate __forceinline inlines all of it (0x6c2 bytes against 0x540); without __forceinline at /d2inlS100 it
   inlines RpGeometryDestroy and calls GeometryAnnihilate everywhere (0x3e1 bytes), and at /d2inlS200 it's 0x6c2 again.
   #pragma inline_depth doesn't stop a __forceinline. With the destroys replaced by calls the main path is the
   original's but for geometry in edi rather than esi. stream is copied as in RwCameraStreamRead (#563), as the
   original keeps version in stream's argument slot. */
RpGeometry *RpGeometryStreamRead(RwStream *streamArg)
{
    RwStream *stream = streamArg;
    RpGeometry *geometry;
    _rpGeometry geom;
    RwSurfaceProperties surfProps;
    RwUInt32 version;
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

    /* streams before 3.4.0.1 keep the surface properties in the geometry, for its materials' defaults */
    if (version < 0x34001)
    {
        if (RwStreamRead(stream, &geom, sizeof(geom)) != sizeof(geom))
        {
            return NULL;
        }

        if (RwStreamRead(stream, &surfProps, sizeof(surfProps)) != sizeof(surfProps))
        {
            return NULL;
        }
    }
    else
    {
        if (RwStreamRead(stream, &geom, sizeof(geom)) != sizeof(geom))
        {
            return NULL;
        }
    }

    geometry = RpGeometryCreate(geom.numVertices, geom.numTriangles, geom.format);
    if (!geometry)
    {
        return NULL;
    }

    if (geom.numMorphTargets > 1)
    {
        if (RpGeometryAddMorphTargets(geometry, geom.numMorphTargets - 1) < 0)
        {
            RpGeometryDestroy(geometry);
            return NULL;
        }
    }

    if (!(RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE))
    {
        if (geometry->numVertices)
        {
            if (geom.format & rpGEOMETRYPRELIT)
            {
                RwUInt32 sizeLum = sizeof(RwRGBA) * geometry->numVertices;

                if (RwStreamRead(stream, geometry->preLitLum, sizeLum) != sizeLum)
                {
                    RpGeometryDestroy(geometry);
                    return NULL;
                }
            }

            if (geometry->numTexCoordSets > 0)
            {
                const RwUInt32 sizeTC = sizeof(RwTexCoords) * geometry->numVertices;

                for (i = 0; i < geometry->numTexCoordSets; i++)
                {
                    if (!RwStreamReadReal(stream, (RwReal *)geometry->texCoords[i], sizeTC))
                    {
                        RpGeometryDestroy(geometry);
                        return NULL;
                    }
                }
            }

            if (geometry->numTriangles)
            {
                RpTriangle *destTri = geometry->triangles;
                RwInt32 numTris = geometry->numTriangles;
                RwUInt32 size = sizeof(_rpTriangle) * numTris;

                if (RwStreamRead(stream, destTri, size) != size)
                {
                    RpGeometryDestroy(geometry);
                    return NULL;
                }

                while (numTris--)
                {
                    RwUInt16 hi, lo;
                    _rpTriangle *srceTri = (_rpTriangle *)destTri;

                    hi = (RwUInt16)(srceTri->vertex01 >> 16);
                    lo = (RwUInt16)(srceTri->vertex01 & 0xffff);
                    destTri->vertIndex[0] = hi;
                    destTri->vertIndex[1] = lo;

                    hi = (RwUInt16)(srceTri->vertex2Mat >> 16);
                    lo = (RwUInt16)(srceTri->vertex2Mat & 0xffff);
                    destTri->vertIndex[2] = hi;
                    destTri->matIndex = lo;

                    destTri++;
                }
            }
        }
    }

    for (i = 0; i < geometry->numMorphTargets; i++)
    {
        _rpMorphTarget kf;
        RpMorphTarget *morphTarget = &geometry->morphTarget[i];

        if (RwStreamRead(stream, &kf, sizeof(kf)) != sizeof(kf))
        {
            RpGeometryDestroy(geometry);
            return NULL;
        }

        RpMorphTargetSetBoundingSphere(morphTarget, &kf.boundingSphere);

        if (kf.pointsPresent && kf.normalsPresent)
        {
            if (!RwStreamReadReal(stream, (RwReal *)morphTarget->verts, sizeof(RwV3d) * geometry->numVertices * 2))
            {
                RpGeometryDestroy(geometry);
                return NULL;
            }
        }
        else
        {
            if (kf.pointsPresent)
            {
                if (!RwStreamReadReal(stream, (RwReal *)morphTarget->verts, sizeof(RwV3d) * geometry->numVertices))
                {
                    RpGeometryDestroy(geometry);
                    return NULL;
                }
            }

            if (kf.normalsPresent)
            {
                if (!RwStreamReadReal(stream, (RwReal *)morphTarget->normals, sizeof(RwV3d) * geometry->numVertices))
                {
                    RpGeometryDestroy(geometry);
                    return NULL;
                }
            }
        }
    }

    if (!RwStreamFindChunk(stream, rwID_MATLIST, NULL, &version))
    {
        return NULL;
    }

    if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
    {
        RpGeometryDestroy(geometry);
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    if (version < 0x34001)
    {
        _rpMaterialSetDefaultSurfaceProperties(&surfProps);
    }

    if (!_rpMaterialListStreamRead(stream, &geometry->matList))
    {
        RpGeometryDestroy(geometry);
        return NULL;
    }

    if (version < 0x34001)
    {
        _rpMaterialSetDefaultSurfaceProperties(NULL);
    }

    if (!_rwPluginRegistryReadDataChunks(&geometryTKList, stream, geometry))
    {
        RpGeometryDestroy(geometry);
        return NULL;
    }

    if (!RpGeometryUnlock(geometry))
    {
        RpGeometryDestroy(geometry);
        return NULL;
    }

    return geometry;
}
#endif
