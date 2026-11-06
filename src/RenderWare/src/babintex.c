#include <rwcore.h>

/* defined in batextur.c */
extern RwPluginRegistry textureTKList;

/* defined in plcore/rwstring.c */
extern RwUInt32 _rwStringStreamGetSize(const RwChar *string);
extern const RwChar *_rwStringStreamWrite(const RwChar *string, RwStream *stream);

typedef struct _rwStreamTexture rwStreamTexture;

struct _rwStreamTexture
{
    /* bits 0-7: the RwTextureFilterMode; 8-11 and 12-15: the U and V RwTextureAddressMode; 16-23: the
     * RwTextureStreamFlags */
    RwUInt32 filterAndAddress;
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
