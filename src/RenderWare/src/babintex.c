#include <rwcore.h>

#include "plcore/badevice.h"
#include "plcore/baerr.h"

#include <string.h>

/* defined in batextur.c */
extern RwPluginRegistry textureTKList;
extern RwPluginRegistry texDictTKList;

/* defined in plcore/rwstring.c */
extern RwUInt32 _rwStringStreamGetSize(const RwChar *string);
extern const RwChar *_rwStringStreamWrite(const RwChar *string, RwStream *stream);
extern RwChar *_rwStringStreamFindAndRead(RwChar *string, RwStream *stream);

typedef struct _rwStreamTexture rwStreamTexture;

struct _rwStreamTexture
{
    /* bits 0-7: the RwTextureFilterMode; 8-11 and 12-15: the U and V RwTextureAddressMode; 16-23: the
     * RwTextureStreamFlags */
    RwUInt32 filterAndAddress;
};

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwTexture *addNativeTextureSize(RwTexture *texture, void *data);
RwTexture *countTexturesInDictionary(RwTexture *texture, void *data);
RwTexture *writeNativeTexture(RwTexture *texture, void *data);
RwTexture *destroyTexture(RwTexture *texture, void *data);

typedef struct _rwStreamTexDictionary rwStreamTexDictionary;

struct _rwStreamTexDictionary
{
    RwUInt16 numTextures;
    RwUInt16 deviceId;
};

typedef union _unionStreamSize unionStreamSize;

union _unionStreamSize
{
    RwStream *stream;
    RwUInt32 size;
};

typedef struct _nativeTextureWriteInfo nativeTextureWriteInfo;

struct _nativeTextureWriteInfo
{
    unionStreamSize u;
    RwBool allOK;
};

RwInt32 RwTextureRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                      RwPluginDataChunkWriteCallBack writeCB,
                                      RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPluginStream(&textureTKList, pluginID, readCB, writeCB, getSizeCB);

    return plug;
}

RwInt32 RwTextureSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlgnStrmlwysCB(&textureTKList, pluginID, alwaysCB);

    return plug;
}

RwUInt32 RwTextureStreamGetSize(const RwTexture *texture)
{
    RwUInt32 size;

    size = rwCHUNKHEADERSIZE + sizeof(rwStreamTexture);
    size += rwCHUNKHEADERSIZE + _rwStringStreamGetSize(texture->name);
    size += rwCHUNKHEADERSIZE + _rwStringStreamGetSize(texture->mask);
    size += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&textureTKList, texture);

    return size;
}

#ifdef NONMATCHING
/* The SDK's compiler (48 build 9044) gives each return NULL its own epilogue and returns the failed call's 0 left in
 * eax. cl shares one epilogue between them, jumping back to the first, with an xor eax, eax. Returning the call's result
 * instead drops the xor but moves the shared epilogue to the end. */
const RwTexture *RwTextureStreamWrite(const RwTexture *texture, RwStream *stream)
{
    RwTextureStreamFlags flags;
    rwStreamTexture texFiltAddr;

    if (!RwStreamWriteChunkHeader(stream, rwID_TEXTURE, RwTextureStreamGetSize(texture)))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(rwStreamTexture)))
    {
        return NULL;
    }

    if (texture->raster && !(RwRasterGetFormat(texture->raster) & rwRASTERFORMATAUTOMIPMAP))
    {
        flags = rwTEXTURESTREAMFLAGSUSERMIPMAPS;
    }
    else
    {
        flags = rwNATEXTURESTREAMFLAG;
    }

    texFiltAddr.filterAndAddress = texture->filterAddressing & (rwTEXTUREFILTERMODEMASK | rwTEXTUREADDRESSINGMASK);

    texFiltAddr.filterAndAddress |= (flags << 16) & 0xFF0000;

    RwMemLittleEndian32(&texFiltAddr, sizeof(rwStreamTexture));

    if (!RwStreamWrite(stream, &texFiltAddr, sizeof(rwStreamTexture)))
    {
        return NULL;
    }

    if (!_rwStringStreamWrite(texture->name, stream))
    {
        return NULL;
    }

    if (!_rwStringStreamWrite(texture->mask, stream))
    {
        return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&textureTKList, stream, texture))
    {
        return NULL;
    }

    return texture;
}
#endif

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. Everything matches but the failed reads of textureName
 * and textureMask: that compiler gives each its own copy of the restore-and-return, where cl jumps from the first to the
 * second's, as their code is the same. */
RwTexture *RwTextureStreamRead(RwStream *stream)
{
    RwUInt32 size, version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RwTexture *texture;
        RwChar textureName[128];
        RwChar textureMask[128];
        RwTextureFilterMode filtering;
        RwTextureAddressMode addressingU;
        RwTextureAddressMode addressingV;
        rwStreamTexture texFiltAddr;
        RwBool mipmapState;
        RwBool autoMipmapState;
        RwTextureStreamFlags flags;

        memset(&texFiltAddr, 0, sizeof(texFiltAddr));
        /* original bug: reads the whole chunk into texFiltAddr, past its end if the chunk is bigger */
        if (RwStreamRead(stream, &texFiltAddr, size) != size)
        {
            return NULL;
        }

        RwMemNative32(&texFiltAddr, sizeof(texFiltAddr));

        filtering = (RwTextureFilterMode)(texFiltAddr.filterAndAddress & rwTEXTUREFILTERMODEMASK);
        addressingU = (RwTextureAddressMode)((texFiltAddr.filterAndAddress >> 8) & 0x0F);
        addressingV = (RwTextureAddressMode)((texFiltAddr.filterAndAddress >> 12) & 0x0F);

        /* older streams only stored one addressing mode, for both directions */
        if (addressingV == rwTEXTUREADDRESSNATEXTUREADDRESS)
        {
            addressingV = addressingU;
            texFiltAddr.filterAndAddress |= ((addressingV & 0x0F) << 12);
        }

        flags = (RwTextureStreamFlags)((texFiltAddr.filterAndAddress >> 16) & 0xFF);

        mipmapState = RwTextureGetMipmapping();
        autoMipmapState = RwTextureGetAutoMipmapping();

        if ((filtering == rwFILTERMIPNEAREST) || (filtering == rwFILTERMIPLINEAR) ||
            (filtering == rwFILTERLINEARMIPNEAREST) || (filtering == rwFILTERLINEARMIPLINEAR))
        {
            RwTextureSetMipmapping(TRUE);
            if (flags & rwTEXTURESTREAMFLAGSUSERMIPMAPS)
            {
                RwTextureSetAutoMipmapping(FALSE);
            }
            else
            {
                RwTextureSetAutoMipmapping(TRUE);
            }
        }
        else
        {
            RwTextureSetMipmapping(FALSE);
            RwTextureSetAutoMipmapping(FALSE);
        }

        if (!_rwStringStreamFindAndRead(textureName, stream))
        {
            RwTextureSetMipmapping(mipmapState);
            RwTextureSetAutoMipmapping(autoMipmapState);
            return NULL;
        }

        if (!_rwStringStreamFindAndRead(textureMask, stream))
        {
            RwTextureSetMipmapping(mipmapState);
            RwTextureSetAutoMipmapping(autoMipmapState);
            return NULL;
        }

        texture = RwTextureRead(textureName, textureMask);
        if (!texture)
        {
            _rwPluginRegistrySkipDataChunks(&textureTKList, stream);
            RwTextureSetMipmapping(mipmapState);
            RwTextureSetAutoMipmapping(autoMipmapState);
            return NULL;
        }

        /* only a texture just created takes the stream's filtering and addressing; one already loaded keeps its own */
        if (texture->refCount == 1)
        {
            texture->filterAddressing =
                texFiltAddr.filterAndAddress & (rwTEXTUREFILTERMODEMASK | rwTEXTUREADDRESSINGMASK);
        }

        RwTextureSetMipmapping(mipmapState);
        RwTextureSetAutoMipmapping(autoMipmapState);

        if (!_rwPluginRegistryReadDataChunks(&textureTKList, stream, texture))
        {
            return NULL;
        }

        return texture;
    }
    else
    {
        RWERRORCORE((E_RW_BADVERSION));
        return NULL;
    }
}
#endif

RwInt32 RwTexDictionaryRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                            RwPluginDataChunkWriteCallBack writeCB,
                                            RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPluginStream(&texDictTKList, pluginID, readCB, writeCB, getSizeCB);

    return plug;
}

RwInt32 RwTexDictionarySetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlgnStrmlwysCB(&texDictTKList, pluginID, alwaysCB);

    return plug;
}

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. That compiler keeps length in texture's argument slot,
 * once texture is in edi, where cl pushes ecx for a slot of its own. */
/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwTexture *addNativeTextureSize(RwTexture *texture, void *data)
{
    nativeTextureWriteInfo *info = (nativeTextureWriteInfo *)data;
    RwUInt32 length;

    if (!RWSRCGLOBAL(stdFunc[rwSTANDARDNATIVETEXTUREGETSIZE])((void *)&length, (void *)texture, 0))
    {
        info->allOK = FALSE;
        return NULL;
    }

    info->u.size += rwCHUNKHEADERSIZE + length;

    info->u.size += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&textureTKList, texture);

    return texture;
}
#endif

RwUInt32 RwTexDictionaryStreamGetSize(const RwTexDictionary *texDict)
{
    nativeTextureWriteInfo info;

    info.u.size = rwCHUNKHEADERSIZE + sizeof(rwStreamTexDictionary);

    info.allOK = TRUE;
    RwTexDictionaryForAllTextures(texDict, addNativeTextureSize, &info);

    if (!info.allOK)
    {
        return 0;
    }

    info.u.size += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&texDictTKList, texDict);

    return info.u.size;
}

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwTexture *countTexturesInDictionary(RwTexture *texture, void *data)
{
    RwInt32 *countPtr = (RwInt32 *)data;
    RwInt32 count = *countPtr;

    *countPtr = count + 1;

    return texture;
}

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. That compiler keeps length in texture's argument slot
 * (cl pushes ecx for one), pushes esi on entry where cl pushes it after the first failure, and gives each failure its
 * own epilogue, returning the 0 left in eax; cl jumps back to one with an xor eax, eax. */
/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwTexture *writeNativeTexture(RwTexture *texture, void *data)
{
    nativeTextureWriteInfo *info = (nativeTextureWriteInfo *)data;
    RwUInt32 length;

    if (!RWSRCGLOBAL(stdFunc[rwSTANDARDNATIVETEXTUREGETSIZE])((void *)&length, (void *)texture, 0))
    {
        info->allOK = FALSE;
        return NULL;
    }

    length += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&textureTKList, texture);

    if (!RwStreamWriteChunkHeader(info->u.stream, rwID_TEXTURENATIVE, length))
    {
        info->allOK = FALSE;
        return NULL;
    }

    if (!RWSRCGLOBAL(stdFunc[rwSTANDARDNATIVETEXTUREWRITE])((void *)info->u.stream, (void *)texture, length))
    {
        info->allOK = FALSE;
        return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&textureTKList, info->u.stream, texture))
    {
        info->allOK = FALSE;
        return NULL;
    }

    return texture;
}
#endif

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. That compiler inlines RwTexDictionaryStreamGetSize (with
 * RWSRCGLOBAL(dOpenDevice)'s address loaded into ebx up front), keeps binTexDict in texDict's argument slot, and gives
 * each failure its own epilogue; cl calls RwTexDictionaryStreamGetSize, gives binTexDict a slot of its own and shares one
 * epilogue. The rest is the same code. */
const RwTexDictionary *RwTexDictionaryStreamWrite(const RwTexDictionary *texDict, RwStream *stream)
{
    rwStreamTexDictionary binTexDict;
    nativeTextureWriteInfo info;
    RwUInt32 length;
    RwUInt32 count;

    length = RwTexDictionaryStreamGetSize(texDict);
    if (!length)
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_TEXDICTIONARY, length))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(binTexDict)))
    {
        return NULL;
    }

    count = 0;
    binTexDict.numTextures = 0;
    RwTexDictionaryForAllTextures(texDict, countTexturesInDictionary, &count);

    /* not in Android's source, but in this binary: the count has to fit in the stream's 16 bits */
    if (count >= 0x10000)
    {
        return NULL;
    }

    binTexDict.numTextures = (RwUInt16)count;
    binTexDict.deviceId = 0;
    _rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETID, &binTexDict.deviceId, NULL, 0);
    binTexDict.deviceId &= 0xFF;

    RwMemLittleEndian32(&binTexDict, sizeof(binTexDict));
    if (!RwStreamWrite(stream, &binTexDict, sizeof(binTexDict)))
    {
        return NULL;
    }

    info.u.stream = stream;
    info.allOK = TRUE;
    RwTexDictionaryForAllTextures(texDict, writeNativeTexture, &info);

    if (!_rwPluginRegistryWriteDataChunks(&texDictTKList, stream, texDict))
    {
        info.allOK = FALSE;
        return NULL;
    }

    if (!info.allOK)
    {
        return NULL;
    }

    return texDict;
}
#endif

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwTexture *destroyTexture(RwTexture *texture, void *data)
{
    RwTextureDestroy(texture);

    return texture;
}

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. That compiler keeps binTexDict in stream's argument slot
 * (a 0x18 frame, where cl's is 0x1c) and loads RWSRCGLOBAL(dOpenDevice)'s address into esi before RwStreamRead, where cl
 * loads it after. The rest is the same code. */
RwTexDictionary *RwTexDictionaryStreamRead(RwStream *stream)
{
    RwUInt32 size, version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RwTexDictionary *texDict;
        rwStreamTexDictionary binTexDict;
        RwUInt32 deviceId;

        memset(&binTexDict, 0, sizeof(binTexDict));
        /* original bug: reads the whole chunk into binTexDict, past its end if the chunk is bigger */
        if (RwStreamRead(stream, &binTexDict, size) != size)
        {
            return NULL;
        }

        RwMemNative32(&binTexDict, sizeof(binTexDict));

        /* not in Android's source, but in this binary: a dictionary for another device isn't read */
        deviceId = 0;
        _rwDeviceSystemRequest(&RWSRCGLOBAL(dOpenDevice), rwDEVICESYSTEMGETID, &deviceId, NULL, 0);
        deviceId &= 0xFF;
        if ((RwUInt16)deviceId && binTexDict.deviceId && (RwUInt16)deviceId != binTexDict.deviceId)
        {
            return NULL;
        }

        texDict = RwTexDictionaryCreate();
        if (!texDict)
        {
            return NULL;
        }

        while (binTexDict.numTextures--)
        {
            RwTexture *newTex;

            if (!RwStreamFindChunk(stream, rwID_TEXTURENATIVE, &size, &version))
            {
                RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
                RwTexDictionaryDestroy(texDict);
                return NULL;
            }

            if ((version < rwLIBRARYBASEVERSION) || (version > rwLIBRARYCURRENTVERSION))
            {
                RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
                RwTexDictionaryDestroy(texDict);
                RWERRORCORE((E_RW_BADVERSION));
                return NULL;
            }

            if (!RWSRCGLOBAL(stdFunc[rwSTANDARDNATIVETEXTUREREAD])((void *)stream, (void *)&newTex, size))
            {
                RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
                RwTexDictionaryDestroy(texDict);
                return NULL;
            }

            if (!newTex)
            {
                RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
                RwTexDictionaryDestroy(texDict);
                return NULL;
            }

            if (!_rwPluginRegistryReadDataChunks(&textureTKList, stream, newTex))
            {
                RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
                RwTexDictionaryDestroy(texDict);
                return NULL;
            }

            RwTexDictionaryAddTexture(texDict, newTex);
        }

        if (!_rwPluginRegistryReadDataChunks(&texDictTKList, stream, texDict))
        {
            RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
            RwTexDictionaryDestroy(texDict);
            return NULL;
        }

        return texDict;
    }
    else
    {
        RWERRORCORE((E_RW_BADVERSION));
        return NULL;
    }
}
#endif

/* Not a recorded draft, so under #if 0 rather than NONMATCHING: its references sit at other offsets than the original's,
 * and try-func.py --all would take the bytes there for their targets and fail every later function that uses the same
 * names. Compiled but not placed, a C function with its asm label's name would also be defined twice in --nonmatching
 * builds. It compiles under NONMATCHING as it is. */
#if 0
/* The SDK's babintex.obj (48 build 9044) has the game's bytes. That compiler keeps texFiltAddr in stream's argument slot,
 * with a push ecx for size where cl subtracts 8, and returns the failed RwStreamFindChunk's 0 through an epilogue of its
 * own. The rest is the same code. */
RwTextureChunkInfo *_rwTextureChunkInfoRead(RwStream *stream, RwTextureChunkInfo *textureChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size, readSize;
    rwStreamTexture texFiltAddr;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, NULL))
    {
        return NULL;
    }

    readSize = sizeof(texFiltAddr);
    memset(&texFiltAddr, 0, readSize);
    if (RwStreamRead(stream, &texFiltAddr, readSize) != readSize)
    {
        return NULL;
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;

    RwStreamSkip(stream, size - readSize);

    RwMemNative32(&texFiltAddr, sizeof(texFiltAddr));

    textureChunkInfo->filtering = (RwTextureFilterMode)(texFiltAddr.filterAndAddress & rwTEXTUREFILTERMODEMASK);
    textureChunkInfo->addressingU = (RwTextureAddressMode)((texFiltAddr.filterAndAddress >> 8) & 0x0F);
    textureChunkInfo->addressingV = (RwTextureAddressMode)((texFiltAddr.filterAndAddress >> 12) & 0x0F);

    return textureChunkInfo;
}
#endif
