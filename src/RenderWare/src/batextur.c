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

/* FAKEMATCH (#763): static in the SDK's object, but cl keeps a static whose address isn't taken in a register across stores
   the original reloads it after */
extern RwModuleInfo textureModule;

/* Declared only, with alias rows, as the freelists and the dummy dictionary have no names in the asm */
extern RwFreeList _rwTextureFreeList;
extern RwFreeList _rwTexDictionaryFreeList;
extern RwTexDictionary *dummyTexDict;

/* Still in asm, or drafts: static in the SDK's object */
extern RwTexture *TextureDefaultFind(const RwChar *name);
extern RwTexture *TextureDefaultRead(const RwChar *name, const RwChar *maskName);
extern RwImage *TextureImageReadAndSize(const RwChar *name, const RwChar *maskName, RwInt32 format, RwInt32 *width,
                                        RwInt32 *height, RwInt32 *depth, RwInt32 *flags);
extern RwTexture *TextureDefaultMipmapRead(const RwChar *name, const RwChar *maskName);
extern RwBool PalettizeMipmaps(RwRGBA *MipPalette, RwImage *sourceImage, RwImage **mipArray, RwInt32 totalMipLevels,
                               RwInt32 depth);
extern RwRaster *TextureRasterDefaultBuildMipmaps(RwRaster *raster, RwImage *sourceImage);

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

#ifdef NONMATCHING
/* The original saves esi and edi on entry, as in
   docs/symptoms/2026-11-06-1549-renderwares-compiler-saves-registers-and-returns-differently.md, where cl saves esi only
   once past the test of the current dictionary. Calling RwTexDictionaryForAllTextures didn't change that. */
RwBool RwTexDictionaryDestroy(RwTexDictionary *dict)
{
    RwLLLink *cur;
    RwLLLink *end;

    if (RWTEXTUREGLOBAL(currentTexDict) == dict)
    {
        RWTEXTUREGLOBAL(currentTexDict) = NULL;
    }

    end = rwLinkListGetTerminator(&dict->texturesInDict);
    cur = rwLinkListGetFirstLLLink(&dict->texturesInDict);

    while (cur != end)
    {
        RwLLLink *next = rwLLLinkGetNext(cur);
        RwTexture *texture = rwLLLinkGetData(cur, RwTexture, lInDictionary);

        if (!((RwTextureCallBack)RwTextureDestroy)(texture, NULL))
        {
            break;
        }

        cur = next;
    }

    _rwPluginRegistryDeInitObject(&texDictTKList, dict);
    rwLinkListRemoveLLLink(&dict->lInInstance);
    RwFreeListFree(RWTEXTUREGLOBAL(texDictFreeList), dict);

    return TRUE;
}
#endif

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

#ifdef NONMATCHING
/* The stores' order: the original has the filter mode's byte last, sharing a register with refCount's 1, then the push of the
   registry straight after the addressing's. Fifteen orders of these statements got no closer than 11 bytes. */
RwTexture *RwTextureCreate(RwRaster *raster)
{
    RwTexture *texture;

    texture = (RwTexture *)RwFreeListAlloc(RWTEXTUREGLOBAL(textureFreeList), rwMEMHINTDUR_EVENT | rwID_TEXTURE);
    if (texture)
    {
        texture->filterAddressing = 0;
        texture->raster = raster;
        RwTextureSetAddressing(texture, rwTEXTUREADDRESSWRAP);
        RwTextureSetFilterMode(texture, rwFILTERNEAREST);
        texture->dict = NULL;
        texture->name[0] = 0;
        texture->mask[0] = 0;
        texture->refCount = 1;
        _rwPluginRegistryInitObject(&textureTKList, texture);
    }

    return texture;
}
#endif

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

#ifdef NONMATCHING
/* The original copies mipLevel's slot to itself before the tail jump (`mov ecx, [esp + 0xc]`, `mov [esp + 0xc], ecx`), where
   cl leaves it alone */
RwBool RwTextureGenerateMipmapName(RwChar *name, RwChar *maskName, RwUInt8 mipLevel, RwInt32 format)
{
    if (RWTEXTUREGLOBAL(mipmapNameFunc))
    {
        return RWTEXTUREGLOBAL(mipmapNameFunc)(name, maskName, mipLevel, format);
    }

    return FALSE;
}
#endif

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

#ifdef NONMATCHING
/* Registers, and 0x11 bytes short: the original keeps the end of the list in eax and then an argument slot, the texture in
   eax, and rereads both characters after the loop. Some helper for the name compare, inlined, is likely behind it. */
RwTexture *RwTexDictionaryFindNamedTexture(RwTexDictionary *dict, const RwChar *name)
{
    RwLLLink *cur;
    RwLLLink *end;

    end = rwLinkListGetTerminator(&dict->texturesInDict);
    cur = rwLinkListGetFirstLLLink(&dict->texturesInDict);

    while (cur != end)
    {
        RwTexture *texture = rwLLLinkGetData(cur, RwTexture, lInDictionary);
        const RwChar *a = texture->name;

        if (a)
        {
            const RwChar *b = name;

            while (*a && *b)
            {
                RwChar ca = *a;
                RwChar cb = *b;

                if (ca >= 'a' && ca <= 'z')
                {
                    ca -= 'a' - 'A';
                }

                if (cb >= 'a' && cb <= 'z')
                {
                    cb -= 'a' - 'A';
                }

                if (ca != cb)
                {
                    break;
                }

                a++;
                b++;
            }

            if (*a == *b)
            {
                return texture;
            }
        }

        cur = rwLLLinkGetNext(cur);
    }

    return NULL;
}
#endif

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

/* A draft, kept out of NONMATCHING's #ifdef as it's all that refers to TextureDefaultMipmapName, which cl would otherwise
   drop. The original's size, 7 bytes off: the first failure's return NULL jumps to the last failure's copy, where the
   original keeps its own in place, as with RwTextureStreamRead (docs/decompiling.md's 9044 rows) */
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

#ifdef NONMATCHING
/* The original inlines RwTexDictionaryDestroy, which cl doesn't: 0x6e bytes short. With Destroy's body written out in
   its place, only the register saves differ (34 bytes): the original pushes esi and edi before the freelist tests, cl
   only once past them, as in Destroy's own draft. Nested ifs for the && don't change it */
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
#endif

#ifdef NONMATCHING
/* The original inlines RwTexDictionaryFindNamedTexture, a draft itself, in both places */
RwTexture *TextureDefaultFind(const RwChar *name)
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
#endif

#ifdef NONMATCHING
/* Static in the SDK's object. Every level sharing the first level's palette keeps it: a difference sets mipLevel past
   any level count, which ends both loops and fails the test after them. 10 bytes short, in register allocation: the
   original keeps the first palette in esi and mipLevel on the stack, rereading totalMipLevels each pass; cl keeps
   mipLevel in esi and the palette on the stack. Declaring pal1 outside the loop, or the palette test as an if/else, gives
   the same code */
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
#endif

#ifdef NONMATCHING
/* 0x17 bytes short, in the register saves and epilogues: the original saves ebx, ebp, esi and edi on entry, keeps
   mipArray[0] in edi and gives each RwImageAllocatePixels failure its own epilogue, with no xor as eax is already 0.
   cl saves ebx and ebp only past those tests, which share one epilogue. Testing with ! or with the work inside the if
   doesn't change it. Static in the SDK's object */
RwRaster *TextureRasterDefaultBuildMipmaps(RwRaster *raster, RwImage *sourceImage)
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
            while (mipLevel-- > 0)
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
#endif

#ifdef NONMATCHING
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

/* Inlined in both places, so a macro here: its failures skip the rest, as the result isn't used */
#define PalettizeImage(_image, _depth)                                                                                 \
    do                                                                                                                 \
    {                                                                                                                  \
        RwRGBA palette[256];                                                                                           \
        RwImage *palImage;                                                                                             \
        RwPalQuant palQuant;                                                                                           \
                                                                                                                       \
        if (!RwPalQuantInit(&palQuant))                                                                                \
        {                                                                                                              \
            break;                                                                                                     \
        }                                                                                                              \
                                                                                                                       \
        RwPalQuantAddImage(&palQuant, *(_image), 1.0f);                                                                \
        RwPalQuantResolvePalette(palette, 1UL << (_depth), &palQuant);                                                 \
                                                                                                                       \
        palImage = RwImageCreate((*(_image))->width, (*(_image))->height, (_depth));                                   \
        if (!palImage)                                                                                                 \
        {                                                                                                              \
            break;                                                                                                     \
        }                                                                                                              \
                                                                                                                       \
        RwImageAllocatePixels(palImage);                                                                               \
        RwPalQuantMatchImage(palImage->cpPixels, palImage->stride, palImage->depth, FALSE, &palQuant, *(_image));      \
        memcpy(palImage->palette, palette, sizeof(RwRGBA) * (1UL << (_depth)));                                        \
                                                                                                                       \
        RwImageDestroy(*(_image));                                                                                     \
        *(_image) = palImage;                                                                                          \
                                                                                                                       \
        RwPalQuantTerm(&palQuant);                                                                                     \
                                                                                                                       \
    } while (0)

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

/* Static in the SDK's object */
RwTexture *TextureDefaultMipmapRead(const RwChar *name, const RwChar *maskName)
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
        if (!(rasterFlags & rwRASTERFORMATAUTOMIPMAP))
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
                    while (mipLevel-- > 0)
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
        else
        {
            if (!RwRasterSetFromImage(raster, mipArray[0]))
            {
                RwRasterDestroy(raster);
                RwImageDestroy(mipArray[0]);
                return NULL;
            }

            RwImageDestroy(mipArray[0]);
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


/* Static in the SDK's object. The original inlines TextureDefaultNormalRead (written out here, as cl doesn't, __inline or not) and, in it, RwTextureCreate (a draft) and
   RwTextureSetName */
RwTexture *TextureDefaultRead(const RwChar *name, const RwChar *maskName)
{
    if (RWTEXTUREGLOBAL(mipmapping))
    {
        return TextureDefaultMipmapRead(name, maskName);
    }
    else
    {
        /* TextureDefaultNormalRead, inlined */
        RwRGBA MipPalette[256];
        RwChar mipName[rwTEXTUREMIPMAPNAMELENGTH];
        RwChar mipmaskName[rwTEXTUREMIPMAPNAMELENGTH];
        RwImage *image;
        RwInt32 rasterWidth, rasterHeight, rasterDepth, rasterFlags;
        RwRaster *raster;
        RwTexture *texture;

        rwstrncpyChecked(mipName, name, rwTEXTUREMIPMAPNAMELENGTH);

        mipmaskName[0] = '\0';
        if (maskName && maskName[0])
        {
            rwstrncpyChecked(mipmaskName, maskName, rwTEXTUREMIPMAPNAMELENGTH);
        }

        RwTextureGenerateMipmapName(mipName, mipmaskName, 0, rwRASTERTYPETEXTURE);

        rasterWidth = 0;
        rasterHeight = 0;
        image = TextureImageReadAndSize(mipName, mipmaskName, rwRASTERTYPETEXTURE, &rasterWidth, &rasterHeight,
                                        &rasterDepth, &rasterFlags);
        if (!image)
        {
            return NULL;
        }

        raster = RwRasterCreate(rasterWidth, rasterHeight, rasterDepth, rasterFlags);
        if (!raster)
        {
            RwImageDestroy(image);
            return NULL;
        }

        if (RwRasterGetFormat(raster) & (rwRASTERFORMATPAL4 | rwRASTERFORMATPAL8))
        {
            if (RwRasterGetFormat(raster) & rwRASTERFORMATPAL4)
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

        if (!RwRasterSetFromImage(raster, image))
        {
            RwRasterDestroy(raster);
            RwImageDestroy(image);
            return NULL;
        }

        RwImageDestroy(image);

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
}
#endif
