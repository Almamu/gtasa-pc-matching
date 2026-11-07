#include <string.h>

#include <rwcore.h>
#include <rpworld.h>

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the world plugin's ID */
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

/* Android's (bamateri.h): not in the SDK's headers */
typedef struct rpMaterialGlobals rpMaterialGlobals;

struct rpMaterialGlobals
{
    RwFreeList *matFreeList;
};

/* RenderWare's (not in the DWARF) */
#define RWMATERIALGLOBAL(var) \
    (((rpMaterialGlobals *)(((RwUInt8 *)RwEngineInstance) + materialModule.globalsOffset))->var)

/* These are static in Android, and stay declared only: a C global defined here would have the same symbol as its asm label,
 * and static ones run into #404. Android's initial values are materialTKList = {sizeof(RpMaterial), sizeof(RpMaterial), 0, 0, NULL,
 * NULL}, defaultSurfaceProperties = {1.0f, 1.0f, 1.0f}, _rpMaterialFreeListBlockSize = 256 and
 * _rpMaterialFreeListPreallocBlocks = 1, which is what the asm's data holds. */
extern RwPluginRegistry materialTKList;
extern RwSurfaceProperties defaultSurfaceProperties;
extern RwInt32 _rpMaterialFreeListBlockSize;
extern RwInt32 _rpMaterialFreeListPreallocBlocks;
extern RwFreeList _rpMaterialFreeList;
extern RwModuleInfo materialModule;

/* The plugin ID and extra data _rpReadMaterialRights reads (names from the asm's labels; Android has no material rights) */
extern RwUInt32 materialRightsPlugin;
extern RwUInt32 materialRightsValue;

void *_rpMaterialOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    materialModule.globalsOffset = offset;

    RWMATERIALGLOBAL(matFreeList) =
        RwFreeListCreateAndPreallocateSpace(materialTKList.sizeOfStruct, _rpMaterialFreeListBlockSize, sizeof(RwUInt32),
                                            _rpMaterialFreeListPreallocBlocks, &_rpMaterialFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_MATERIAL);
    if (!RWMATERIALGLOBAL(matFreeList))
        instance = NULL;
    else
        materialModule.numInstances++;

    return instance;
}

void *_rpMaterialClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWMATERIALGLOBAL(matFreeList))
    {
        RwFreeListDestroy(RWMATERIALGLOBAL(matFreeList));
        RWMATERIALGLOBAL(matFreeList) = NULL;
    }

    materialModule.numInstances--;

    return instance;
}

RpMaterial *RpMaterialCreate(void)
{
    RpMaterial *material;
    RwRGBA color;

    material = (RpMaterial *)RwFreeListAlloc(RWMATERIALGLOBAL(matFreeList), rwMEMHINTDUR_EVENT | rwID_MATERIAL);
    if (!material)
        return NULL;

    material->refCount = 1;

    color.red = 255;
    color.green = 255;
    color.blue = 255;
    color.alpha = 255;
    material->color = color;
    material->texture = NULL;

    material->pipeline = NULL;

    material->surfaceProps = defaultSurfaceProperties;

    _rwPluginRegistryInitObject(&materialTKList, material);

    return material;
}

RwBool RpMaterialDestroy(RpMaterial *material)
{
    if (material->refCount == 1)
    {
        _rwPluginRegistryDeInitObject(&materialTKList, material);

        RpMaterialSetTexture(material, NULL);

        RwFreeListFree(RWMATERIALGLOBAL(matFreeList), material);
    }
    else
        material->refCount--;

    return TRUE;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (bamateri.obj, 48 build 9044), and two things are left
 * that are that compiler's. It inlines RpMaterialCreate and RpMaterialDestroy here: cl inlines RpMaterialDestroy by itself at
 * /d2inlS100, and RpMaterialCreate only when it's __forceinline (early=130 against a limit of 105; it matches either way on
 * its own). With that, it still saves ebx, esi and edi on entry and ebp only
 * around the texture's block, where cl saves esi on entry and the other three after the first return; and it puts the
 * failed surface properties' test out of line, where cl puts the copy out of line. */
RpMaterial *RpMaterialClone(RpMaterial *material)
{
    RpMaterial *newMaterial;
    RwTexture *texture;
    RxPipeline *pipeline;
    const RwSurfaceProperties *surfaceProperties;

    newMaterial = RpMaterialCreate();
    if (!newMaterial)
        return NULL;

    texture = material->texture;
    if (texture)
        RpMaterialSetTexture(newMaterial, texture);

    newMaterial->color = material->color;

    pipeline = material->pipeline;
    newMaterial->pipeline = pipeline;

    /* not in Android: the game tests the surface properties' pointer */
    surfaceProperties = &material->surfaceProps;
    if (!surfaceProperties)
    {
        RpMaterialDestroy(newMaterial);
        return NULL;
    }

    newMaterial->surfaceProps = *surfaceProperties;

    _rwPluginRegistryCopyObject(&materialTKList, newMaterial, material);

    return newMaterial;
}
#endif

RpMaterial *RpMaterialSetTexture(RpMaterial *material, RwTexture *texture)
{
    /* Android first tests material->texture != texture, which the game doesn't */
    if (texture)
        texture->refCount++;

    if (material->texture)
        RwTextureDestroy(material->texture);

    material->texture = texture;

    return material;
}

RwInt32 RpMaterialRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                                 RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&materialTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RpMaterialRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                       RwPluginDataChunkWriteCallBack writeCB,
                                       RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    return _rwPluginRegistryAddPluginStream(&materialTKList, pluginID, readCB, writeCB, getSizeCB);
}

RwInt32 RpMaterialSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    return _rwPluginRegistryAddPlgnStrmlwysCB(&materialTKList, pluginID, alwaysCB);
}

RwInt32 RpMaterialSetStreamRightsCallBack(RwUInt32 pluginID, RwPluginDataChunkRightsCallBack rightsCB)
{
    return _rwPluginRegistryAddPlgnStrmRightsCB(&materialTKList, pluginID, rightsCB);
}

RwInt32 RpMaterialGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&materialTKList, pluginID);
}

RwBool RpMaterialValidatePlugins(const RpMaterial *material)
{
    return TRUE;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (bamateri.obj, 48 build 9044). That compiler keeps size
 * in stream's argument slot, as stream is in ebx, saves ebx and esi on entry and edi only around the memset and read; cl
 * gives size a slot of its own (push ecx), saves ebx on entry and esi and edi after the first return, and pops edi after
 * the size test rather than before it. It also stores the default surface properties as
 * ambient, diffuse, specular (+0x10, +0x18, +0x14), as its _rpMaterialSetDefaultSurfaceProperties does for the same
 * source, where cl keeps the source's order. Android's color save around RwMemNative32 compiles to nothing here.
 * Copying stream into a local, as RpLightStreamRead does, frees its slot for size and gets the frame, but esi still goes on after the first return. */
RpMaterialChunkInfo *_rpMaterialChunkInfoRead(RwStream *stream, RpMaterialChunkInfo *materialChunkInfo,
                                              RwInt32 *bytesRead)
{
    RwUInt32 size, readSize;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, NULL))
        return NULL;

    memset(materialChunkInfo, 0, sizeof(RpMaterialChunkInfo));
    readSize = RwStreamRead(stream, materialChunkInfo, size);
    if (readSize != size)
        return NULL;

    *bytesRead = size + rwCHUNKHEADERSIZE;

    {
        RwRGBA color = materialChunkInfo->color;
        RwMemNative32(materialChunkInfo, size);
        materialChunkInfo->color = color;
    }

    if (size <= offsetof(RpMaterialChunkInfo, surfaceProps))
    {
        materialChunkInfo->surfaceProps.ambient = 1.0f;
        materialChunkInfo->surfaceProps.specular = 1.0f;
        materialChunkInfo->surfaceProps.diffuse = 1.0f;
    }
    else
        RwMemFloat32ToReal(&materialChunkInfo->surfaceProps, sizeof(materialChunkInfo->surfaceProps));

    return materialChunkInfo;
}
#endif

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (bamateri.obj, 48 build 9044). That compiler inlines
 * RpMaterialCreate and RpMaterialDestroy (three times): cl inlines RpMaterialDestroy by itself at /d2inlS100, and
 * RpMaterialCreate only when it's __forceinline (early=130 against a limit of 105). With that, all that differs is the
 * frame: the original keeps the inlined RpMaterialCreate's color in stream's argument slot, as stream
 * is in ebx, which puts version and size at esp+0 and +4 and the RwError at +8; cl gives the color the RwError's slot
 * and so has version and size at +8 and +0xc. */
RpMaterial *RpMaterialStreamRead(RwStream *stream)
{
    RwUInt32 size, version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
        return NULL;

    if (version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION)
    {
        RpMaterial *material;
        _rpMaterial mat;

        memset(&mat, 0, sizeof(mat));
        if (RwStreamRead(stream, &mat, size) != size)
            return NULL;
        RwMemNative32(&mat, sizeof(mat));

        material = RpMaterialCreate();
        if (!material)
            return NULL;

        material->color = mat.color;
        RwMemFloat32ToReal(&mat.surfaceProps, sizeof(mat.surfaceProps));
        material->surfaceProps = mat.surfaceProps;
        material->texture = NULL;

        if (mat.textured)
        {
            if (!RwStreamFindChunk(stream, rwID_TEXTURE, NULL, &version))
            {
                RpMaterialDestroy(material);
                return NULL;
            }

            if (version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION)
                material->texture = RwTextureStreamRead(stream);
            else
            {
                RpMaterialDestroy(material);
                RWERROR((E_RW_BADVERSION));
                return NULL;
            }
        }

        /* not in Android: the rights _rpReadMaterialRights reads in the plugin data are invoked after it */
        materialRightsPlugin = 0;
        materialRightsValue = 0;

        if (!_rwPluginRegistryReadDataChunks(&materialTKList, stream, material))
        {
            RpMaterialDestroy(material);
            return NULL;
        }

        if (materialRightsPlugin)
            _rwPluginRegistryInvokeRights(&materialTKList, materialRightsPlugin, material, materialRightsValue);

        return material;
    }
    else
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }
}
#endif

RwUInt32 RpMaterialStreamGetSize(const RpMaterial *material)
{
    RwUInt32 size;

    size = sizeof(RpMaterialChunkInfo) + rwCHUNKHEADERSIZE;
    if (material->texture)
        size += RwTextureStreamGetSize(material->texture) + rwCHUNKHEADERSIZE;
    size += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&materialTKList, material);

    return size;
}

#ifdef NONMATCHING
/* The SDK's rpworld.lib has this function with the game's bytes (bamateri.obj, 48 build 9044). All that differs is the
 * four return NULLs: that compiler gives each its own epilogue right after its test, returning the failed call's 0 left
 * in eax, while cl shares one epilogue with an "xor eax, eax" between them. RpMaterialStreamGetSize is inlined by both. */
const RpMaterial *RpMaterialStreamWrite(const RpMaterial *material, RwStream *stream)
{
    RpMaterialChunkInfo matChunk;

    if (!RwStreamWriteChunkHeader(stream, rwID_MATERIAL, RpMaterialStreamGetSize(material)))
        return NULL;

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(RpMaterialChunkInfo)))
        return NULL;

    matChunk.flags = 0;
    matChunk.textured = material->texture != NULL;
    matChunk.surfaceProps = material->surfaceProps;
    RwMemRealToFloat32(&matChunk.surfaceProps, sizeof(matChunk.surfaceProps));
    RwMemLittleEndian32(&matChunk, sizeof(matChunk));
    matChunk.color = material->color;

    if (!RwStreamWrite(stream, &matChunk, sizeof(matChunk)))
        return NULL;

    if (material->texture)
    {
        if (!RwTextureStreamWrite(material->texture, stream))
            return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&materialTKList, stream, material))
        return NULL;

    return material;
}
#endif

#ifdef NONMATCHING
/* As _rpReadAtomicRights in baclump.c: the original gives the first `return NULL` its own `pop esi / ret` */
RwStream *_rpReadMaterialRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size)
{
    if (!RwStreamReadInt32(s, (RwInt32 *)&materialRightsPlugin, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (len == sizeof(RwInt32) * 2)
    {
        if (!RwStreamReadInt32(s, (RwInt32 *)&materialRightsValue, sizeof(RwInt32)))
        {
            return NULL;
        }
    }

    return s;
}
#endif

RwStream *_rpWriteMaterialRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size)
{
    const RpMaterial *material = (const RpMaterial *)obj;

    if (!RwStreamWriteInt32(s, (RwInt32 *)&material->pipeline->pluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (!RwStreamWriteInt32(s, (RwInt32 *)&material->pipeline->pluginData, sizeof(RwInt32)))
    {
        return NULL;
    }

    return s;
}

RwInt32 _rpSizeMaterialRights(const void *obj, RwInt32 off, RwInt32 size)
{
    const RpMaterial *material = (const RpMaterial *)obj;

    if (material->pipeline && material->pipeline->pluginId)
    {
        return sizeof(RwInt32) * 2;
    }

    return 0;
}

void _rpMaterialSetDefaultSurfaceProperties(const RwSurfaceProperties *surfaceProps)
{
    if (!surfaceProps)
    {
        defaultSurfaceProperties.ambient = 1.0f;
        defaultSurfaceProperties.diffuse = 1.0f;
        defaultSurfaceProperties.specular = 1.0f;
    }
    else
    {
        defaultSurfaceProperties = *surfaceProps;
    }
}

void RpMaterialSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpMaterialFreeListBlockSize = blockSize;
    _rpMaterialFreeListPreallocBlocks = numBlocksToPrealloc;
}
