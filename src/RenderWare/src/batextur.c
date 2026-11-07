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
    void *pad24;
    void *pad28;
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

        return texture;
    }

    texture = RWTEXTUREGLOBAL(textureReadFunc)(name, maskName);
    if (!texture)
    {
        if (maskName)
        {
            RWERRORCORE((E_RW_READTEXMASK, name, maskName));
        }
        else
        {
            RWERRORCORE((E_RW_READTEXMASK, name, RWSTRING("NULL")));
        }

        return NULL;
    }

    if (RWTEXTUREGLOBAL(currentTexDict))
    {
        RwTexDictionaryAddTexture(RWTEXTUREGLOBAL(currentTexDict), texture);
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
