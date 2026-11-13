#include <rwcore.h>

#include "plcore/baerr.h"

/* Reversed from this binary, with the RW36 SDK's headers for the types; names of statics from the SDK's batextur.obj. What
 * isn't in the headers keeps a plain name of ours. */

typedef struct rwTextureGlobals rwTextureGlobals;

struct rwTextureGlobals
{
    RwLinkList texDictList;
    RwFreeList *textureFreeList;
    RwFreeList *texDictFreeList;
    RwTexDictionary *currentTexDict;
    RwTextureCallBackRead textureReadFunc;
    RwTextureCallBackFind textureFindFunc;
    RwBool mipmapping;
    RwBool autoMipmapping;
    RwUInt8 *scratchMem;
    RwInt16 scratchMemSize;
    RwInt16 pad;
    RwTextureCallBackMipmapGeneration mipmapGenerationFunc;
    RwTextureCallBackMipmapName mipmapNameFunc;
};

#define RWTEXTUREGLOBAL(var) (((rwTextureGlobals *)(((RwUInt8 *)RwEngineInstance) + textureModule.globalsOffset))->var)

/* These stay declared only, as a C global defined here would have the same symbol as its asm label */
extern RwPluginRegistry textureTKList;
extern RwPluginRegistry texDictTKList;
extern RwInt32 _rwTextureFreeListBlockSize;
extern RwInt32 _rwTextureFreeListPreallocBlocks;
extern RwInt32 _rwTexDictionaryFreeListBlockSize;
extern RwInt32 _rwTexDictionaryFreeListPreallocBlocks;

static RwModuleInfo textureModule;

/* Declared only, with alias rows, as the freelists and the dummy dictionary have no names in the asm (the freelists
   ahead of _rwTextureOpen) */
extern RwTexDictionary *dummyTexDict;

static RwTexture *TextureDefaultFind(const RwChar *name);

/* Still in asm, or drafts: static in the SDK's object */
extern RwTexture *TextureDefaultRead(const RwChar *name, const RwChar *maskName);
extern RwImage *TextureImageReadAndSize(const RwChar *name, const RwChar *maskName, RwInt32 format, RwInt32 *width,
                                        RwInt32 *height, RwInt32 *depth, RwInt32 *flags);
static RwTexture *TextureDefaultMipmapRead(const RwChar *name, const RwChar *maskName);
extern RwBool PalettizeMipmaps(RwRGBA *MipPalette, RwImage *sourceImage, RwImage **mipArray, RwInt32 totalMipLevels,
                               RwInt32 depth);
static RwRaster *TextureRasterDefaultBuildMipmaps(RwRaster *raster, RwImage *sourceImage);

RwBool RwTextureSetFindCallBack(RwTextureCallBackFind fpCallBack)
{
    RWTEXTUREGLOBAL(textureFindFunc) = fpCallBack;

    return TRUE;
}

RwTextureCallBackFind RwTextureGetFindCallBack(void)
{
    return RWTEXTUREGLOBAL(textureFindFunc);
}

RwBool RwTextureSetReadCallBack(RwTextureCallBackRead fpCallBack)
{
    RWTEXTUREGLOBAL(textureReadFunc) = fpCallBack;

    return TRUE;
}

RwTextureCallBackRead RwTextureGetReadCallBack(void)
{
    return RWTEXTUREGLOBAL(textureReadFunc);
}

RwBool RwTextureSetMipmapping(RwBool enable)
{
    RWTEXTUREGLOBAL(mipmapping) = enable;

    return TRUE;
}

RwBool RwTextureGetMipmapping(void)
{
    return RWTEXTUREGLOBAL(mipmapping);
}

RwBool RwTextureSetAutoMipmapping(RwBool enable)
{
    RWTEXTUREGLOBAL(autoMipmapping) = enable;

    return TRUE;
}

RwBool RwTextureGetAutoMipmapping(void)
{
    return RWTEXTUREGLOBAL(autoMipmapping);
}

RwBool _rwTextureSetAutoMipMapState(RwBool enable)
{
    RwTextureSetMipmapping(enable);
    RwTextureSetAutoMipmapping(enable);

    return TRUE;
}

RwBool _rwTextureGetAutoMipMapState(void)
{
    return RWTEXTUREGLOBAL(autoMipmapping);
}

RwTexture *RwTextureSetRaster(RwTexture *texture, RwRaster *raster)
{
    if (raster)
    {
        if (RWSRCGLOBAL(stdFunc[rwSTANDARDTEXTURESETRASTER])(texture, raster, 0))
        {
            return texture;
        }

        return NULL;
    }

    texture->raster = NULL;

    return texture;
}

RwTexDictionary *RwTexDictionaryCreate(void)
{
    RwTexDictionary *dict;

    dict = (RwTexDictionary *)RwFreeListAlloc(RWTEXTUREGLOBAL(texDictFreeList), rwMEMHINTDUR_EVENT | rwID_TEXDICTIONARY);
    if (!dict)
    {
        return NULL;
    }

    rwObjectInitialize(dict, rwTEXDICTIONARY, 0);
    rwLinkListAddLLLink(&RWTEXTUREGLOBAL(texDictList), &dict->lInInstance);
    rwLinkListInitialize(&dict->texturesInDict);
    _rwPluginRegistryInitObject(&texDictTKList, dict);

    return dict;
}

const RwTexDictionary *RwTexDictionaryForAllTextures(const RwTexDictionary *dict, RwTextureCallBack fpCallBack, void *pData)
{
    const RwLLLink *cur;
    const RwLLLink *end;

    end = rwLinkListGetTerminator(&dict->texturesInDict);
    cur = rwLinkListGetFirstLLLink(&dict->texturesInDict);

    while (cur != end)
    {
        const RwLLLink *next = rwLLLinkGetNext(cur);
        RwTexture *texture = rwLLLinkGetData(cur, RwTexture, lInDictionary);

        if (!fpCallBack(texture, pData))
        {
            break;
        }

        cur = next;
    }

    return dict;
}

RwBool RwTexDictionaryDestroy(RwTexDictionary *dict)
{
    if (RWTEXTUREGLOBAL(currentTexDict) == dict)
    {
        RWTEXTUREGLOBAL(currentTexDict) = NULL;
    }

    RwTexDictionaryForAllTextures(dict, (RwTextureCallBack)RwTextureDestroy, NULL);

    _rwPluginRegistryDeInitObject(&texDictTKList, dict);

    rwLinkListRemoveLLLink(&dict->lInInstance);

    RwFreeListFree(RWTEXTUREGLOBAL(texDictFreeList), dict);

    return TRUE;
}

RwBool RwTexDictionaryForAllTexDictionaries(RwTexDictionaryCallBack fpCallBack, void *pData)
{
    RwLLLink *cur;
    RwLLLink *end;

    end = rwLinkListGetTerminator(&RWTEXTUREGLOBAL(texDictList));
    cur = rwLinkListGetFirstLLLink(&RWTEXTUREGLOBAL(texDictList));

    while (cur != end)
    {
        RwLLLink *next = rwLLLinkGetNext(cur);
        RwTexDictionary *dict = rwLLLinkGetData(cur, RwTexDictionary, lInInstance);

        if (!fpCallBack(dict, pData))
        {
            break;
        }

        cur = next;
    }

    return TRUE;
}

/* The original also inlines it into TextureDefaultMipmapRead and TextureDefaultRead. It matches in this form, standalone
   and inlined. */
RwTexture *RwTextureCreate(RwRaster *raster)
{
    RwTexture *texture;

    texture = (RwTexture *)RwFreeListAlloc(RWTEXTUREGLOBAL(textureFreeList), rwMEMHINTDUR_EVENT | rwID_TEXTURE);
    if (texture)
    {
        texture->dict = NULL;
        texture->name[0] = '\0';
        texture->mask[0] = '\0';
        texture->raster = raster;
        /* FAKEMATCH (#1893): Android sets refCount after filterAddressing, which matches only the inlined copies */
        texture->refCount = 1;
        texture->filterAddressing = 0;
        RwTextureSetAddressing(texture, rwTEXTUREADDRESSWRAP);
        RwTextureSetFilterMode(texture, rwFILTERNEAREST);
        _rwPluginRegistryInitObject(&textureTKList, texture);
    }

    return texture;
}

RwBool RwTextureDestroy(RwTexture *texture)
{
    if (--texture->refCount <= 0)
    {
        texture->refCount++;
        _rwPluginRegistryDeInitObject(&textureTKList, texture);

        if (texture->dict)
        {
            rwLinkListRemoveLLLink(&texture->lInDictionary);
        }

        if (texture->raster)
        {
            RwRasterDestroy(texture->raster);
            texture->raster = NULL;
        }

        texture->refCount--;
        RwFreeListFree(RWTEXTUREGLOBAL(textureFreeList), texture);
    }

    return TRUE;
}

RwTexture *RwTextureSetName(RwTexture *texture, const RwChar *name)
{
    rwstrncpy(texture->name, name, rwTEXTUREBASENAMELENGTH);

    if (rwstrlen(name) >= rwTEXTUREBASENAMELENGTH)
    {
        RWERRORCORE((E_RW_STRING_TRUNCATION, name, rwTEXTUREBASENAMELENGTH, rwTEXTUREBASENAMELENGTH - 1,
                     name[rwTEXTUREBASENAMELENGTH - 1]));
        texture->name[rwTEXTUREBASENAMELENGTH - 1] = '\0';
    }

    return texture;
}

RwTexture *RwTextureSetMaskName(RwTexture *texture, const RwChar *maskName)
{
    rwstrncpy(texture->mask, maskName, rwTEXTUREBASENAMELENGTH);

    if (rwstrlen(maskName) >= rwTEXTUREBASENAMELENGTH)
    {
        RWERRORCORE((E_RW_STRING_TRUNCATION, maskName, rwTEXTUREBASENAMELENGTH, rwTEXTUREBASENAMELENGTH - 1,
                     maskName[rwTEXTUREBASENAMELENGTH - 1]));
        texture->mask[rwTEXTUREBASENAMELENGTH - 1] = '\0';
    }

    return texture;
}

RwTexture *RwTexDictionaryAddTexture(RwTexDictionary *dict, RwTexture *texture)
{
    if (texture->dict)
    {
        rwLinkListRemoveLLLink(&texture->lInDictionary);
    }

    texture->dict = dict;
    rwLinkListAddLLLink(&dict->texturesInDict, &texture->lInDictionary);

    return texture;
}

RwTexture *RwTexDictionaryRemoveTexture(RwTexture *texture)
{
    if (texture->dict)
    {
        texture->dict = NULL;
        rwLinkListRemoveLLLink(&texture->lInDictionary);
    }

    return texture;
}

RwTexDictionary *RwTexDictionarySetCurrent(RwTexDictionary *dict)
{
    RWTEXTUREGLOBAL(currentTexDict) = dict;

    return dict;
}

RwTexDictionary *RwTexDictionaryGetCurrent(void)
{
    return RWTEXTUREGLOBAL(currentTexDict);
}

/* The original copies mipLevel's slot to itself before the tail jump (`mov ecx, [esp + 0xc]`, `mov [esp + 0xc], ecx`) */
RwBool RwTextureGenerateMipmapName(RwChar *name, RwChar *maskName, RwUInt8 mipLevel, RwInt32 format)
{
    if (RWTEXTUREGLOBAL(mipmapNameFunc))
    {
        return RWTEXTUREGLOBAL(mipmapNameFunc)(name, maskName, mipLevel, format);
    }

    return FALSE;
}

RwInt32 RwTextureRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                                RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&textureTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RwTextureGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&textureTKList, pluginID);
}

RwBool RwTextureValidatePlugins(const RwTexture *texture)
{
    return TRUE;
}

RwInt32 RwTexDictionaryRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                                      RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&texDictTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RwTexDictionaryGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&texDictTKList, pluginID);
}

RwBool RwTexDictionaryValidatePlugins(const RwTexDictionary *dict)
{
    return TRUE;
}

RwBool RwTextureSetMipmapGenerationCallBack(RwTextureCallBackMipmapGeneration callback)
{
    RWTEXTUREGLOBAL(mipmapGenerationFunc) = callback;

    return TRUE;
}

RwTextureCallBackMipmapGeneration RwTextureGetMipmapGenerationCallBack(void)
{
    return RWTEXTUREGLOBAL(mipmapGenerationFunc);
}

RwBool RwTextureSetMipmapNameCallBack(RwTextureCallBackMipmapName callback)
{
    RWTEXTUREGLOBAL(mipmapNameFunc) = callback;

    return TRUE;
}

RwTextureCallBackMipmapName RwTextureGetMipmapNameCallBack(void)
{
    return RWTEXTUREGLOBAL(mipmapNameFunc);
}

RwBool RwTextureRasterGenerateMipmaps(RwRaster *raster, RwImage *image)
{
    return RWTEXTUREGLOBAL(mipmapGenerationFunc)(raster, image) != NULL;
}

void RwTextureSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwTextureFreeListBlockSize = blockSize;
    _rwTextureFreeListPreallocBlocks = numBlocksToPrealloc;
}

void RwTexDictionarySetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwTexDictionaryFreeListBlockSize = blockSize;
    _rwTexDictionaryFreeListPreallocBlocks = numBlocksToPrealloc;
}

RwTexture *RwTextureRead(const RwChar *name, const RwChar *maskName)
{
    RwTexture *texture;

    texture = RWTEXTUREGLOBAL(textureFindFunc)(name);
    if (texture)
    {
        texture->refCount++;
    }
    else
    {
        texture = RWTEXTUREGLOBAL(textureReadFunc)(name, maskName);
        if (!texture)
        {
            if (maskName)
            {
                RWERRORCORE((E_RW_READTEXMASK, name, maskName));
            }
            else
            {
                RWERRORCORE((E_RW_READTEXMASK, name, RWSTRING("(null)")));
            }

            return NULL;
        }

        if (RWTEXTUREGLOBAL(currentTexDict))
        {
            RwTexDictionaryAddTexture(RWTEXTUREGLOBAL(currentTexDict), texture);
        }
    }

    return texture;
}

/* The last test returns TRUE or FALSE from an if, as the original branches on the compare (cmp cl, dl / je to the found
   return in its inlined copies); Android's return *cpA == *cpB, or a ?:, gives VC6's sete and a test (#1875) */
static RwBool StringCompare(const RwChar *cpA, const RwChar *cpB)
{
    while (*cpA && *cpB)
    {
        RwChar cA = *cpA;
        RwChar cB = *cpB;

        if ((cA >= 'a') && (cA <= 'z'))
        {
            cA = cA - 'a' + 'A';
        }

        if ((cB >= 'a') && (cB <= 'z'))
        {
            cB = cB - 'a' + 'A';
        }

        if (cA != cB)
        {
            return FALSE;
        }

        cpA++;
        cpB++;
    }

    if (*cpA == *cpB)
    {
        return TRUE;
    }

    return FALSE;
}

RwTexture *RwTexDictionaryFindNamedTexture(RwTexDictionary *dict, const RwChar *name)
{
    RwLLLink *cur, *end;

    cur = rwLinkListGetFirstLLLink(&dict->texturesInDict);
    end = rwLinkListGetTerminator(&dict->texturesInDict);

    while (cur != end)
    {
        /* the texture in a local: the original works it out first (lea eax, [ebx - 8]), returns it and takes the name
           from it (lea ecx, [eax + 10h]), where Android's rwLLLinkGetData(...)->name in the call and again in the
           return gives VC6's lea ecx, [ebx + 8] (#1875) */
        RwTexture *texture = rwLLLinkGetData(cur, RwTexture, lInDictionary);

        /* PC tests the name's address (Android doesn't) */
        if (texture->name && StringCompare(texture->name, name))
        {
            return texture;
        }

        cur = rwLLLinkGetNext(cur);
    }

    return NULL;
}

static RwChar CalculateIndexCharacter(RwUInt8 mipLevel)
{
    static const RwChar character[] = "0123456789abcdef";
    RwChar result;

    if (mipLevel > 0 && mipLevel < 16)
    {
        result = character[mipLevel];
    }
    else
    {
        result = '\0';
    }

    return result;
}

static RwBool TextureDefaultMipmapName(RwChar *name, RwChar *maskName, RwUInt8 mipLevel, RwInt32 format)
{
    RwChar mipCharacterString[3];

    mipCharacterString[0] = 'm';
    mipCharacterString[1] = CalculateIndexCharacter(mipLevel);
    mipCharacterString[2] = '\0';

    if (mipCharacterString[1])
    {
        rwstrcat(name, mipCharacterString);

        if (maskName && maskName[0])
        {
            rwstrcat(maskName, mipCharacterString);
        }
    }

    return TRUE;
}

/* FAKEMATCH (#2045): the two freelists are declared here, by their only user, for their symbol numbers. VC6's C2 keeps
   cl 13's buckets mod 64 (docs/decompiling.md#symbol-numbers), and their pushed addresses' buckets decide which
   register RwEngineInstance and the module's offset load into where their sum is kept: _rwTextureFreeList's for the
   list's lea, _rwTexDictionaryFreeList's for the second free list test. With the other globals at the top of the file
   both come out the other way round (the draft's last byte, which forty-odd forms of the sum, the list init and the
   tests didn't move). It's kept out of NONMATCHING's #ifdef as it's all that refers to TextureDefaultMipmapName, which
   cl would otherwise drop */
extern RwFreeList _rwTextureFreeList;
extern RwFreeList _rwTexDictionaryFreeList;

void *_rwTextureOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    textureModule.globalsOffset = offset;

    RWTEXTUREGLOBAL(textureFreeList) =
        RwFreeListCreateAndPreallocateSpace(textureTKList.sizeOfStruct, _rwTextureFreeListBlockSize, sizeof(void *),
                                            _rwTextureFreeListPreallocBlocks, &_rwTextureFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_TEXTURE);
    if (!RWTEXTUREGLOBAL(textureFreeList))
    {
        return NULL;
    }

    RWTEXTUREGLOBAL(texDictFreeList) =
        RwFreeListCreateAndPreallocateSpace(texDictTKList.sizeOfStruct, _rwTexDictionaryFreeListBlockSize,
                                            sizeof(void *), _rwTexDictionaryFreeListPreallocBlocks,
                                            &_rwTexDictionaryFreeList, rwMEMHINTDUR_GLOBAL | rwID_TEXTUREMODULE);
    if (!RWTEXTUREGLOBAL(texDictFreeList))
    {
        RwFreeListDestroy(RWTEXTUREGLOBAL(textureFreeList));
        RWTEXTUREGLOBAL(textureFreeList) = NULL;
        return NULL;
    }

    rwLinkListInitialize(&RWTEXTUREGLOBAL(texDictList));

    textureModule.numInstances++;

    dummyTexDict = RwTexDictionaryCreate();
    RWTEXTUREGLOBAL(currentTexDict) = dummyTexDict;
    if (!RWTEXTUREGLOBAL(currentTexDict))
    {
        RwFreeListDestroy(RWTEXTUREGLOBAL(texDictFreeList));
        RWTEXTUREGLOBAL(texDictFreeList) = NULL;
        RwFreeListDestroy(RWTEXTUREGLOBAL(textureFreeList));
        RWTEXTUREGLOBAL(textureFreeList) = NULL;
        return NULL;
    }

    RWTEXTUREGLOBAL(mipmapping) = FALSE;
    RWTEXTUREGLOBAL(autoMipmapping) = FALSE;

    RwTextureSetFindCallBack(TextureDefaultFind);
    RwTextureSetReadCallBack(TextureDefaultRead);
    RwTextureSetMipmapGenerationCallBack(TextureRasterDefaultBuildMipmaps);
    RwTextureSetMipmapNameCallBack(TextureDefaultMipmapName);

    RWTEXTUREGLOBAL(scratchMem) = NULL;
    RWTEXTUREGLOBAL(scratchMemSize) = 0;

    return instance;
}

/* RwTexDictionaryDestroy is inlined, with the RwTexDictionaryForAllTextures it inlines in turn */
void *_rwTextureClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWTEXTUREGLOBAL(scratchMem))
    {
        RwFree(RWTEXTUREGLOBAL(scratchMem));
        RWTEXTUREGLOBAL(scratchMem) = NULL;
        RWTEXTUREGLOBAL(scratchMemSize) = 0;
    }

    if (RWTEXTUREGLOBAL(textureFreeList) && RWTEXTUREGLOBAL(texDictFreeList))
    {
        RwLLLink *cur, *end;

        cur = rwLinkListGetFirstLLLink(&RWTEXTUREGLOBAL(texDictList));
        end = rwLinkListGetTerminator(&RWTEXTUREGLOBAL(texDictList));

        while (cur != end)
        {
            RwTexDictionary *dict = rwLLLinkGetData(cur, RwTexDictionary, lInInstance);
            RwLLLink *next = rwLLLinkGetNext(cur);

            if (dict == dummyTexDict)
            {
                RwTexDictionaryDestroy(dummyTexDict);
                dummyTexDict = NULL;
                break;
            }

            cur = next;
        }
    }

    if (RWTEXTUREGLOBAL(textureFreeList))
    {
        RwFreeListDestroy(RWTEXTUREGLOBAL(textureFreeList));
        RWTEXTUREGLOBAL(textureFreeList) = NULL;
    }

    if (RWTEXTUREGLOBAL(texDictFreeList))
    {
        RwFreeListDestroy(RWTEXTUREGLOBAL(texDictFreeList));
        RWTEXTUREGLOBAL(texDictFreeList) = NULL;
    }

    textureModule.numInstances--;

    return instance;
}

/* RwTexDictionaryFindNamedTexture is inlined in both places */
static RwTexture *TextureDefaultFind(const RwChar *name)
{
    RwTexDictionary *dict;
    RwTexture *result;

    dict = RWTEXTUREGLOBAL(currentTexDict);
    if (dict)
    {
        result = RwTexDictionaryFindNamedTexture(dict, name);
        return result;
    }
    else
    {
        RwLLLink *end, *cur;

        end = rwLinkListGetTerminator(&RWTEXTUREGLOBAL(texDictList));
        cur = rwLinkListGetFirstLLLink(&RWTEXTUREGLOBAL(texDictList));

        while (cur != end)
        {
            dict = rwLLLinkGetData(cur, RwTexDictionary, lInInstance);

            result = RwTexDictionaryFindNamedTexture(dict, name);
            if (result)
            {
                return result;
            }

            cur = rwLLLinkGetNext(cur);
        }
    }

    return NULL;
}

/* Static in the SDK's object. Every level sharing the first level's palette keeps it: a difference sets mipLevel past
   any level count, which ends both loops and fails the test after them */
RwBool PalettizeMipmaps(RwRGBA *MipPalette, RwImage *sourceImage, RwImage **mipArray, RwInt32 totalMipLevels,
                        RwInt32 logpalsize)
{
    RwInt32 mipLevel, i;
    RwPalQuant palQuant;

    if (mipArray[0]->palette)
    {
        for (mipLevel = 1; mipLevel < totalMipLevels; mipLevel++)
        {
            RwUInt32 *pal1 = (RwUInt32 *)mipArray[0]->palette;
            RwUInt32 *pal2 = (RwUInt32 *)mipArray[mipLevel]->palette;

            if (!pal1 || !pal2)
            {
                mipLevel = 64;
                break;
            }

            for (i = 0; i < (1 << logpalsize); i++)
            {
                if (pal1[i] != pal2[i])
                {
                    mipLevel = 64;
                    break;
                }
            }
        }

        if (mipLevel == totalMipLevels)
        {
            memcpy(MipPalette, mipArray[0]->palette, (1 << mipArray[0]->depth) * sizeof(RwRGBA));

            return TRUE;
        }
    }

    if (!RwPalQuantInit(&palQuant))
    {
        return FALSE;
    }

    for (i = 0; i < totalMipLevels; i++)
    {
        RwPalQuantAddImage(&palQuant, mipArray[i], 1.0f);
    }

    RwPalQuantResolvePalette(MipPalette, 1 << logpalsize, &palQuant);

    for (i = 0; i < totalMipLevels; i++)
    {
        RwImage *dcimg = mipArray[i];
        RwImage *palImage = RwImageCreate(dcimg->width, dcimg->height, logpalsize);

        if (!palImage)
        {
            return FALSE;
        }

        RwImageAllocatePixels(palImage);
        RwPalQuantMatchImage(palImage->cpPixels, palImage->stride, palImage->depth, FALSE, &palQuant, dcimg);
        palImage->palette = MipPalette;
        mipArray[i] = palImage;

        if (dcimg != sourceImage)
        {
            RwImageDestroy(dcimg);
        }
    }

    RwPalQuantTerm(&palQuant);

    return TRUE;
}

/* Static in the SDK's object. The cleanup loop pre-decrements, as the original's layout has it (Android has
   `while (mipLevel-- > 0)`) */
static RwRaster *TextureRasterDefaultBuildMipmaps(RwRaster *raster, RwImage *sourceImage)
{
    RwInt32 mipLevel, totalMipLevels;
    RwImage *mipArray[16];
    RwInt32 rasterWidth;
    RwInt32 rasterHeight;
    RwInt32 rasterDepth;
    RwUInt32 autoMipmap;
    RwRGBA MipPalette[256];

    rasterWidth = RwRasterGetWidth(raster);
    rasterHeight = RwRasterGetHeight(raster);
    rasterDepth = 32;

    if (!sourceImage)
    {
        mipArray[0] = RwImageCreate(rasterWidth, rasterHeight, rasterDepth);
        if (mipArray[0])
        {
            if (RwImageAllocatePixels(mipArray[0]) == NULL)
            {
                return NULL;
            }
            RwImageSetFromRaster(mipArray[0], raster);
        }
    }
    else
    {
        if (RwImageGetDepth(sourceImage) != 32)
        {
            mipArray[0] = RwImageCreate(rasterWidth, rasterHeight, rasterDepth);
            if (mipArray[0])
            {
                if (RwImageAllocatePixels(mipArray[0]) == NULL)
                {
                    return NULL;
                }
                RwImageCopy(mipArray[0], sourceImage);
            }
        }
        else
        {
            mipArray[0] = sourceImage;
        }
    }

    if (!mipArray[0])
    {
        return NULL;
    }

    /* the levels are built here: auto-mipmapping is off until they're written, and restored after */
    autoMipmap = raster->cFormat & (rwRASTERFORMATAUTOMIPMAP >> 8);
    raster->cFormat &= ~autoMipmap;

    totalMipLevels = RwRasterGetNumLevels(raster);

    for (mipLevel = 1; mipLevel < totalMipLevels; mipLevel++)
    {
        mipArray[mipLevel] = NULL;

        if (RwRasterLock(raster, (RwUInt8)mipLevel, rwRASTERLOCKREAD))
        {
            mipArray[mipLevel] =
                RwImageCreateResample(mipArray[mipLevel - 1], RwRasterGetWidth(raster), RwRasterGetHeight(raster));
            RwRasterUnlock(raster);
        }

        if (!mipArray[mipLevel])
        {
            while (--mipLevel >= 0)
            {
                if (mipArray[mipLevel] != sourceImage)
                {
                    RwImageDestroy(mipArray[mipLevel]);
                }
            }

            raster->cFormat |= autoMipmap;
            return NULL;
        }
    }

    if (RwRasterGetFormat(raster) & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8))
    {
        if (RwRasterGetFormat(raster) & rwRASTERFORMATPAL4)
        {
            if (!PalettizeMipmaps(MipPalette, sourceImage, mipArray, totalMipLevels, 4))
            {
                for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
                {
                    if (mipArray[mipLevel] != sourceImage)
                    {
                        RwImageDestroy(mipArray[mipLevel]);
                    }

                    raster->cFormat |= autoMipmap;
                    return NULL;
                }
            }
        }
        else
        {
            if (!PalettizeMipmaps(MipPalette, sourceImage, mipArray, totalMipLevels, 8))
            {
                for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
                {
                    if (mipArray[mipLevel] != sourceImage)
                    {
                        RwImageDestroy(mipArray[mipLevel]);
                    }

                    raster->cFormat |= autoMipmap;
                    return NULL;
                }
            }
        }

        /* the levels share MipPalette: correcting the first level's corrects them all */
        RwImageGammaCorrect(mipArray[0]);
    }
    else
    {
        for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
        {
            RwImageGammaCorrect(mipArray[mipLevel]);
        }
    }

    for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
    {
        if (RwRasterLock(raster, (RwUInt8)mipLevel, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH))
        {
            RwRasterSetFromImage(raster, mipArray[mipLevel]);
            RwRasterUnlock(raster);
        }

        if (mipArray[mipLevel] != sourceImage)
        {
            RwImageDestroy(mipArray[mipLevel]);
        }
    }

    raster->cFormat |= autoMipmap;

    return raster;
}

#define rwTEXTUREMIPMAPNAMELENGTH 256

/* RenderWare's bounded string copy, as RwTextureSetName has it */
#define rwstrncpyChecked(_dst, _src, _size)                                                                           \
    {                                                                                                                  \
        rwstrncpy(_dst, _src, _size);                                                                                  \
        if (rwstrlen(_src) >= (_size))                                                                                 \
        {                                                                                                              \
            RWERRORCORE((E_RW_STRING_TRUNCATION, _src, (_size), (_size)-1, (_src)[(_size)-1]));                        \
            (_dst)[(_size)-1] = '\0';                                                                                  \
        }                                                                                                              \
    }

/* Inlined in both places */
static RwBool PalettizeImage(RwImage **image, RwInt32 depth)
{
    RwRGBA palette[256];
    RwImage *palImage;
    RwPalQuant palQuant;

    if (!RwPalQuantInit(&palQuant))
    {
        return FALSE;
    }

    RwPalQuantAddImage(&palQuant, *image, 1.0f);
    RwPalQuantResolvePalette(palette, 1UL << depth, &palQuant);

    palImage = RwImageCreate((*image)->width, (*image)->height, depth);
    if (!palImage)
    {
        return FALSE;
    }

    RwImageAllocatePixels(palImage);
    RwPalQuantMatchImage(palImage->cpPixels, palImage->stride, palImage->depth, FALSE, &palQuant, *image);
    memcpy(palImage->palette, palette, sizeof(RwRGBA) * (1UL << depth));

    RwImageDestroy(*image);
    *image = palImage;

    RwPalQuantTerm(&palQuant);

    return TRUE;
}

/* Static in the SDK's object. The original inlines PalettizeImage in both places */
RwImage *TextureImageReadAndSize(const RwChar *name, const RwChar *maskName, RwInt32 format,
                                        RwInt32 *rasterWidth, RwInt32 *rasterHeight, RwInt32 *rasterDepth,
                                        RwInt32 *rasterFlags)
{
    RwChar mipName[rwTEXTUREMIPMAPNAMELENGTH];
    RwChar mipmaskName[rwTEXTUREMIPMAPNAMELENGTH];
    const RwChar *filenameExt;
    const RwChar *masknameExt;
    RwImage *image;

    rwstrncpyChecked(mipName, name, rwTEXTUREMIPMAPNAMELENGTH);

    filenameExt = RwImageFindFileType(name);
    if (filenameExt)
    {
        rwstrcat(mipName, filenameExt);
    }

    mipmaskName[0] = '\0';
    if (maskName && maskName[0])
    {
        rwstrncpyChecked(mipmaskName, maskName, rwTEXTUREMIPMAPNAMELENGTH);

        masknameExt = RwImageFindFileType(maskName);
        if (masknameExt)
        {
            rwstrcat(mipmaskName, masknameExt);
        }
    }

    image = RwImageReadMaskedImage(mipName, mipmaskName);
    if (!image)
    {
        return NULL;
    }

    if (*rasterWidth == 0 || *rasterHeight == 0)
    {
        if (!RwImageFindRasterFormat(image, format, rasterWidth, rasterHeight, rasterDepth, rasterFlags))
        {
            RwImageDestroy(image);
            RWERRORCORE((E_RW_INVIMAGEFORMAT));
            return NULL;
        }
    }

    if (image->width != *rasterWidth || image->height != *rasterHeight)
    {
        RwImage *resampledImage;
        RwImage *origImage;
        RwInt32 originalDepth;

        originalDepth = image->depth;

        if (originalDepth != 32)
        {
            origImage = image;

            image = RwImageCreate(origImage->width, origImage->height, 32);
            if (!image)
            {
                RwImageDestroy(origImage);
                return NULL;
            }

            if (!RwImageAllocatePixels(image))
            {
                RwImageDestroy(image);
                RwImageDestroy(origImage);
                return NULL;
            }

            RwImageCopy(image, origImage);
            RwImageDestroy(origImage);
        }

        resampledImage = RwImageCreate(*rasterWidth, *rasterHeight, 32);
        if (!resampledImage)
        {
            RwImageDestroy(image);
            return NULL;
        }

        if (!RwImageAllocatePixels(resampledImage))
        {
            RwImageDestroy(resampledImage);
            RwImageDestroy(image);
            return NULL;
        }

        RwImageResample(resampledImage, image);
        RwImageDestroy(image);
        image = resampledImage;

        if (originalDepth == 4)
        {
            PalettizeImage(&image, 4);
        }
        else if (originalDepth == 8)
        {
            PalettizeImage(&image, 8);
        }
    }

    return image;
}

/* Static in the SDK's object; TextureDefaultRead, its only caller, is a draft compiled in the matching build for it. The
   automatic mipmaps' arm comes first and the cleanup loop pre-decrements, as the original's layout has them (Android
   has the arms the other way round and `while (mipLevel-- > 0)`). */
static RwTexture *TextureDefaultMipmapRead(const RwChar *name, const RwChar *maskName)
{
    RwImage *mipArray[16];
    RwRGBA MipPalette[256];
    RwChar mipName[rwTEXTUREMIPMAPNAMELENGTH];
    RwChar mipmaskName[rwTEXTUREMIPMAPNAMELENGTH];
    RwInt32 format;
    RwInt32 rasterWidth, rasterHeight, rasterDepth, rasterFlags;
    RwRaster *raster;
    RwTexture *texture;

    rwstrncpyChecked(mipName, name, rwTEXTUREMIPMAPNAMELENGTH);

    mipmaskName[0] = '\0';
    if (maskName && maskName[0])
    {
        rwstrncpyChecked(mipmaskName, maskName, rwTEXTUREMIPMAPNAMELENGTH);
    }

    format = rwRASTERTYPETEXTURE;
    if (RWTEXTUREGLOBAL(mipmapping))
    {
        format |= rwRASTERFORMATMIPMAP;

        if (RWTEXTUREGLOBAL(autoMipmapping))
        {
            format |= rwRASTERFORMATAUTOMIPMAP;
        }
    }

    RwTextureGenerateMipmapName(mipName, mipmaskName, 0, format);

    rasterWidth = 0;
    rasterHeight = 0;
    mipArray[0] =
        TextureImageReadAndSize(mipName, mipmaskName, format, &rasterWidth, &rasterHeight, &rasterDepth, &rasterFlags);
    if (!mipArray[0])
    {
        return NULL;
    }

    raster = RwRasterCreate(rasterWidth, rasterHeight, rasterDepth, rasterFlags);
    if (!raster)
    {
        RwImageDestroy(mipArray[0]);
        return NULL;
    }

    if (rasterFlags & rwRASTERFORMATMIPMAP)
    {
        if (rasterFlags & rwRASTERFORMATAUTOMIPMAP)
        {
            if (!RwRasterSetFromImage(raster, mipArray[0]))
            {
                RwRasterDestroy(raster);
                RwImageDestroy(mipArray[0]);
                return NULL;
            }

            RwImageDestroy(mipArray[0]);
        }
        else
        {
            RwInt32 mipLevel;
            RwInt32 totalMipLevels;

            totalMipLevels = RwRasterGetNumLevels(raster);

            for (mipLevel = 1; mipLevel < totalMipLevels; mipLevel++)
            {
                rwstrncpyChecked(mipName, name, rwTEXTUREMIPMAPNAMELENGTH);

                mipmaskName[0] = '\0';
                if (maskName && maskName[0])
                {
                    rwstrncpyChecked(mipmaskName, maskName, rwTEXTUREMIPMAPNAMELENGTH);
                }

                RwTextureGenerateMipmapName(mipName, mipmaskName, (RwUInt8)mipLevel, format);

                RwRasterLock(raster, (RwUInt8)mipLevel, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH);
                rasterWidth = raster->width;
                rasterHeight = raster->height;
                rasterDepth = raster->depth;
                rasterFlags = RwRasterGetFormat(raster) | raster->cType;
                RwRasterUnlock(raster);

                mipArray[mipLevel] = TextureImageReadAndSize(mipName, mipmaskName, format, &rasterWidth, &rasterHeight,
                                                             &rasterDepth, &rasterFlags);
                if (!mipArray[mipLevel])
                {
                    while (--mipLevel >= 0)
                    {
                        RwImageDestroy(mipArray[mipLevel]);
                    }

                    RwRasterDestroy(raster);
                    return NULL;
                }
            }

            if (RwRasterGetFormat(raster) & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8))
            {
                if (RwRasterGetFormat(raster) & rwRASTERFORMATPAL4)
                {
                    PalettizeMipmaps(MipPalette, NULL, mipArray, totalMipLevels, 4);
                }
                else
                {
                    PalettizeMipmaps(MipPalette, NULL, mipArray, totalMipLevels, 8);
                }

                /* the levels share MipPalette: correcting the first level's corrects them all */
                RwImageGammaCorrect(mipArray[0]);
            }
            else
            {
                for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
                {
                    RwImageGammaCorrect(mipArray[mipLevel]);
                }
            }

            for (mipLevel = 0; mipLevel < totalMipLevels; mipLevel++)
            {
                if (RwRasterLock(raster, (RwUInt8)mipLevel, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH))
                {
                    if (!RwRasterSetFromImage(raster, mipArray[mipLevel]))
                    {
                        for (; mipLevel < totalMipLevels; mipLevel++)
                        {
                            RwImageDestroy(mipArray[mipLevel]);
                        }

                        RwRasterDestroy(raster);
                        return NULL;
                    }

                    RwRasterUnlock(raster);
                }

                RwImageDestroy(mipArray[mipLevel]);
            }
        }
    }
    else
    {
        RwImageGammaCorrect(mipArray[0]);

        if (!RwRasterSetFromImage(raster, mipArray[0]))
        {
            RwRasterDestroy(raster);
            RwImageDestroy(mipArray[0]);
            return NULL;
        }

        RwImageDestroy(mipArray[0]);
    }

    texture = RwTextureCreate(raster);
    if (!texture)
    {
        RwRasterDestroy(raster);
        return NULL;
    }

    RwTextureSetName(texture, name);

    if (maskName)
    {
        RwTextureSetMaskName(texture, maskName);
    }
    else
    {
        RwTextureSetMaskName(texture, "");
    }

    return texture;
}


/* Static in the SDK's object, as Android's: the original inlines it into TextureDefaultRead, and in it
   RwTextureCreate (a draft) and RwTextureSetName. Its tests are written out because VC6's inline budget needs it 480 or more
   for the original's call to the second RwTextureSetMaskName (see TextureDefaultRead) */
static RwTexture *TextureDefaultNormalRead(const RwChar *name, const RwChar *maskName)
{
    RwRGBA MipPalette[256];
    RwChar mipName[rwTEXTUREMIPMAPNAMELENGTH];
    RwChar mipmaskName[rwTEXTUREMIPMAPNAMELENGTH];
    RwImage *image;
    RwInt32 rasterWidth, rasterHeight, rasterDepth, rasterFlags;
    RwRaster *raster;
    RwTexture *texture;

    rwstrncpyChecked(mipName, name, rwTEXTUREMIPMAPNAMELENGTH);

    mipmaskName[0] = '\0';
    if (maskName != NULL && maskName[0] != '\0')
    {
        rwstrncpyChecked(mipmaskName, maskName, rwTEXTUREMIPMAPNAMELENGTH);
    }

    RwTextureGenerateMipmapName(mipName, mipmaskName, 0, rwRASTERTYPETEXTURE);

    rasterWidth = 0;
    rasterHeight = 0;
    image = TextureImageReadAndSize(mipName, mipmaskName, rwRASTERTYPETEXTURE, &rasterWidth, &rasterHeight,
                                    &rasterDepth, &rasterFlags);
    if (image == NULL)
    {
        return NULL;
    }

    raster = RwRasterCreate(rasterWidth, rasterHeight, rasterDepth, rasterFlags);
    if (raster == NULL)
    {
        RwImageDestroy(image);
        return NULL;
    }

    if ((RwRasterGetFormat(raster) & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8)) != 0)
    {
        if ((RwRasterGetFormat(raster) & rwRASTERFORMATPAL4) != 0)
        {
            PalettizeMipmaps(MipPalette, NULL, &image, 1, 4);
        }
        else
        {
            PalettizeMipmaps(MipPalette, NULL, &image, 1, 8);
        }

        image->palette = MipPalette;
    }

    RwImageGammaCorrect(image);

    if (RwRasterSetFromImage(raster, image) == FALSE)
    {
        RwRasterDestroy(raster);
        RwImageDestroy(image);
        return NULL;
    }

    RwImageDestroy(image);

    texture = RwTextureCreate(raster);
    if (texture == NULL)
    {
        RwRasterDestroy(raster);
        return NULL;
    }

    RwTextureSetName(texture, name);

    if (maskName != NULL)
    {
        RwTextureSetMaskName(texture, maskName);
    }
    else
    {
        RwTextureSetMaskName(texture, "");
    }

    return texture;
}

/* (rwl, VC6 inliner log) The original's call to RwTextureSetMaskName for "" is VC6's inline budget: TextureDefaultRead
   (1000) gives the inlined TextureDefaultNormalRead's calls 1000 less its size, and RwTextureGenerateMipmapName (66),
   RwTextureCreate (143), RwTextureSetName (104) and the first RwTextureSetMaskName (104) are paid from it, so the second
   is called only if less than 104 is left: TextureDefaultNormalRead must be 480 or more. Android's form is 463 (17
   left); with every test written out (`== NULL`, `!= '\0'`, `== FALSE`, `!= 0`) it's 482 and the call comes out
   (478 isn't enough, as the arithmetic says), 194 -> 171 lines (54 aligned). Left, the register allocator: VC6 keeps
   the image in esi until its address is taken (the PalettizeMipmaps arms), where the original has it only in memory
   and its zero in esi; `image = NULL` at its declaration or declared first change nothing. */
/* (rw8) TextureDefaultNormalRead with one result local (NULL at its declaration, the success path nested, each
   failure freeing in its else: 232), returning texture once after a positive RwTextureCreate test (132), the nested
   form returning texture (182), TextureDefaultRead returning each call (155): all worse than 119 */
/* Static in the SDK's object. Draft, compiled in the matching build, though not linked, so that the static
   TextureDefaultMipmapRead is kept. Android's form, with TextureDefaultNormalRead inlined, gives the original's frame
   (0x61c) under VC6, but the original calls RwTextureSetMaskName for "" where VC6 inlines it here too (0x3f0 bytes
   against 0x3d0), keeps its zero in esi and the image only in memory. A plain return in each arm, the arms swapped and
   the helpers static (TextureDefaultMipmapRead stays out of line either way) didn't change it. Nor did (nlead) the mask
   arms swapped, a ternary or a local for the mask name, or a return in either arm. */
RwTexture *TextureDefaultRead(const RwChar *name, const RwChar *maskName)
{
    RwTexture *texture;

    if (RWTEXTUREGLOBAL(mipmapping))
    {
        texture = TextureDefaultMipmapRead(name, maskName);
    }
    else
    {
        texture = TextureDefaultNormalRead(name, maskName);
    }

    return texture;
}
