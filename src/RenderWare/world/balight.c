#include <string.h>
#include <rwcore.h>
#include <rpworld.h>

#include "balight.h"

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

#define RWLIGHTGLOBAL(var) (RWPLUGINOFFSET(rpLightGlobals, RwEngineInstance, lightModule.globalsOffset)->var)

/* FAKEMATCH (#404): lightModule, _rpLightFreeList, _rpLightFreeListBlockSize, _rpLightFreeListPreallocBlocks,
 * LightTidyDestroyLight and LightSync are static in Android; the tools can't handle static here yet */
RwModuleInfo lightModule;

/* Only declared, as a C definition has the asm label's own name and the build would have two of it. Android has
 * lightTKList = {sizeof(RpLight), sizeof(RpLight), 0, 0, NULL, NULL}, _rpLightFreeListBlockSize = 32 and
 * _rpLightFreeListPreallocBlocks = 1; the asm has {0x40, 0x40, 0, 0, NULL, NULL}, 32 and 1. */
extern RwPluginRegistry lightTKList;

void LightTidyDestroyLight(void *object, void *data)
{
    RpLightDestroy((RpLight *)object);
}

RwObjectHasFrame *LightSync(RwObjectHasFrame *type)
{
    return type;
}

RpLight *RpLightSetRadius(RpLight *light, RwReal radius)
{
    RwFrame *frame = RpLightGetFrame(light);

    light->radius = radius;

    if (frame)
    {
        RwFrameUpdateObjects(frame);
    }

    return light;
}

RpLight *RpLightSetColor(RpLight *light, const RwRGBAReal *color)
{
    light->color = *color;

    if ((light->color.red == light->color.green) && (light->color.red == light->color.blue))
    {
        rwObjectSetPrivateFlags(light, rpLIGHTPRIVATENOCHROMA);
    }
    else
    {
        rwObjectSetPrivateFlags(light, 0);
    }

    return light;
}

/* The SDK's balight.obj (rpworld.lib) has the game's bytes. This differs from them only in the x > 0.5 branch, where
 * the original keeps s on the stack with fld st(0) and fstp to the union, and cl stores it with one fst. With
 * -light->minusCosAngle given to the macro straight away, as Android does, cl evaluates it more than once instead of
 * keeping it in the argument's slot as the original does. */
#ifdef NONMATCHING
RwReal RpLightGetConeAngle(const RpLight *light)
{
    RwReal result;
    RwReal cosAngle = -light->minusCosAngle;

    RwIEEEACosfMacro(result, cosAngle);

    return result;
}
#endif

RpLight *RpLightSetConeAngle(RpLight *light, RwReal angle)
{
    RwReal minusCosAngle;

    if ((angle < rpLIGHTMINCONEANGLE) || (angle > rpLIGHTMAXCONEANGLE))
    {
        return NULL;
    }

    minusCosAngle = -(RwReal)RwCos(angle);
    light->minusCosAngle = minusCosAngle;

    return light;
}

RwInt32 RpLightRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                              RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlugin(&lightTKList, size, pluginID, constructCB, destructCB, copyCB);

    return plug;
}

RwInt32 RpLightRegisterPluginStream(RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                    RwPluginDataChunkWriteCallBack writeCB, RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPluginStream(&lightTKList, pluginID, readCB, writeCB, getSizeCB);

    return plug;
}

RwInt32 RpLightSetStreamAlwaysCallBack(RwUInt32 pluginID, RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    RwInt32 plug;

    plug = _rwPluginRegistryAddPlgnStrmlwysCB(&lightTKList, pluginID, alwaysCB);

    return plug;
}

RwInt32 RpLightGetPluginOffset(RwUInt32 pluginID)
{
    RwInt32 offset;

    offset = _rwPluginRegistryGetPluginOffset(&lightTKList, pluginID);

    return offset;
}

RwBool RpLightValidatePlugins(const RpLight *light)
{
    return TRUE;
}

RwUInt32 RpLightStreamGetSize(const RpLight *light)
{
    RwUInt32 size;

    size = sizeof(_rpLight) + rwCHUNKHEADERSIZE;
    size += rwCHUNKHEADERSIZE + _rwPluginRegistryGetSize(&lightTKList, light);

    return size;
}

/* The SDK's balight.obj (rpworld.lib) has the game's bytes. Its compiler gives each of the three failed calls an
 * epilogue of its own, returning the zero the call left in eax, while cl sends them all to one that does xor eax, eax
 * (as in bamatlst's _rpMaterialListStreamWrite). The code is otherwise the same. */
#ifdef NONMATCHING
const RpLight *RpLightStreamWrite(const RpLight *light, RwStream *stream)
{
    _rpLight lite;
    RpLightType type;

    if (!RwStreamWriteChunkHeader(stream, rwID_LIGHT, RpLightStreamGetSize(light)))
    {
        return NULL;
    }

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, sizeof(lite)))
    {
        return NULL;
    }

    lite.radius = light->radius;
    lite.red = light->color.red;
    lite.green = light->color.green;
    lite.blue = light->color.blue;
    lite.minusCosAngle = light->minusCosAngle;
    type = RpLightGetType(light);
    lite.typeAndFlags = (type << 16) | RpLightGetFlags(light);

    RwMemRealToFloat32(&lite.radius, sizeof(lite.radius));
    RwMemRealToFloat32(&lite.red, sizeof(lite.red));
    RwMemRealToFloat32(&lite.green, sizeof(lite.green));
    RwMemRealToFloat32(&lite.blue, sizeof(lite.blue));
    RwMemRealToFloat32(&lite.minusCosAngle, sizeof(lite.minusCosAngle));
    RwMemLittleEndian32(&lite, sizeof(lite));

    if (!RwStreamWrite(stream, &lite, sizeof(lite)))
    {
        return NULL;
    }

    if (!_rwPluginRegistryWriteDataChunks(&lightTKList, stream, light))
    {
        return NULL;
    }

    return light;
}
#endif

/* The SDK's balight.obj (rpworld.lib) has the game's bytes. Its compiler keeps size in the stream argument's slot once
 * stream is in ebx, so its frame is 0x24 bytes, where cl gives size a slot of its own in a 0x28-byte frame. Every stack
 * offset differs by that; the instructions are otherwise the same. */
#ifdef NONMATCHING
RpLight *RpLightStreamRead(RwStream *stream)
{
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RpLight *light;
        _rpLight lite;

        memset(&lite, 0, sizeof(lite));
        if (RwStreamRead(stream, &lite, size) != size)
        {
            return NULL;
        }

        RwMemNative32(&lite, sizeof(lite));

        light = RpLightCreate((lite.typeAndFlags >> 16) & 0xff);
        if (!light)
        {
            return NULL;
        }

        RwMemFloat32ToReal(&lite.radius, sizeof(lite.radius));
        RwMemFloat32ToReal(&lite.red, sizeof(lite.red));
        RwMemFloat32ToReal(&lite.green, sizeof(lite.green));
        RwMemFloat32ToReal(&lite.blue, sizeof(lite.blue));
        RwMemFloat32ToReal(&lite.minusCosAngle, sizeof(lite.minusCosAngle));

        light->radius = lite.radius;

        light->color.red = lite.red;
        light->color.green = lite.green;
        light->color.blue = lite.blue;

        if (version < 0x30300)
        {
            /* older streams store the cone angle's tangent */
            RWMINUSCOSFROMTAN(light->minusCosAngle, lite.minusCosAngle);
        }
        else
        {
            light->minusCosAngle = lite.minusCosAngle;
        }

        if ((light->color.red == light->color.green) && (light->color.red == light->color.blue))
        {
            rwObjectSetPrivateFlags(light, rpLIGHTPRIVATENOCHROMA);
        }
        else
        {
            rwObjectSetPrivateFlags(light, 0);
        }

        RpLightSetFlags(light, lite.typeAndFlags & 0xff);

        if (!_rwPluginRegistryReadDataChunks(&lightTKList, stream, light))
        {
            return NULL;
        }

        return light;
    }
    else
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }
}
#endif

/* The SDK's balight.obj (rpworld.lib) has the game's bytes. As in RpLightStreamRead, its compiler keeps size in the
 * stream argument's slot, so it pushes ebx and esi in the prologue, where cl does push ecx for size and pushes esi
 * after the first call. It also pops edi before the je after RwStreamRead, where cl branches first. */
#ifdef NONMATCHING
RpLightChunkInfo *_rpLightChunkInfoRead(RwStream *stream, RpLightChunkInfo *lightChunkInfo, RwInt32 *bytesRead)
{
    RwUInt32 size, readSize;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, NULL))
    {
        return NULL;
    }

    readSize = sizeof(RpLightChunkInfo);
    memset(lightChunkInfo, 0, readSize);
    if (RwStreamRead(stream, lightChunkInfo, readSize) != readSize)
    {
        return NULL;
    }

    *bytesRead = size + rwCHUNKHEADERSIZE;

    RwStreamSkip(stream, size - readSize);

    RwMemNative32(lightChunkInfo, size);
    RwMemFloat32ToReal(&lightChunkInfo->radius, sizeof(lightChunkInfo->radius));
    RwMemFloat32ToReal(&lightChunkInfo->red, sizeof(lightChunkInfo->red));
    RwMemFloat32ToReal(&lightChunkInfo->green, sizeof(lightChunkInfo->green));
    RwMemFloat32ToReal(&lightChunkInfo->blue, sizeof(lightChunkInfo->blue));
    RwMemFloat32ToReal(&lightChunkInfo->minusCosAngle, sizeof(lightChunkInfo->minusCosAngle));

    return lightChunkInfo;
}
#endif

RwBool RpLightDestroy(RpLight *light)
{
    _rwPluginRegistryDeInitObject(&lightTKList, light);

    _rwObjectHasFrameReleaseFrame(light);

    RwFreeListFree(RWLIGHTGLOBAL(lightFreeList), light);

    return TRUE;
}

/* PC's RpLight (RenderWare 3.6) has no isMainLight, and minusCosAngle starts at 0 where Android sets 1: the asm decides */
RpLight *RpLightCreate(RwInt32 type)
{
    RpLight *light;

    light = (RpLight *)RwFreeListAlloc(RWLIGHTGLOBAL(lightFreeList), rwMEMHINTDUR_EVENT | rwID_LIGHT);
    if (!light)
    {
        return NULL;
    }

    rwObjectHasFrameInitialize(light, rpLIGHT, type, LightSync);

    light->radius = (RwReal)(0);

    light->color.red = (RwReal)(1);
    light->color.green = (RwReal)(1);
    light->color.blue = (RwReal)(1);
    light->color.alpha = (RwReal)(1);
    light->minusCosAngle = (RwReal)(0);

    rwObjectSetPrivateFlags(light, rpLIGHTPRIVATENOCHROMA);

    rwLinkListInitialize(&light->WorldSectorsInLight);
    rwLLLinkInitialize(&light->inWorld);

    light->lightFrame = RWSRCGLOBAL(lightFrame) - 1;

    RpLightSetFlags(light, rpLIGHTLIGHTATOMICS | rpLIGHTLIGHTWORLD);

    _rwPluginRegistryInitObject(&lightTKList, light);

    return light;
}

void *_rpLightClose(void *instance, RwInt32 offset, RwInt32 size)
{
    RwFreeListForAllUsed(RWLIGHTGLOBAL(lightFreeList), LightTidyDestroyLight, NULL);
    RwFreeListDestroy(RWLIGHTGLOBAL(lightFreeList));
    RWLIGHTGLOBAL(lightFreeList) = NULL;

    lightModule.numInstances--;

    return instance;
}

extern RwInt32 _rpLightFreeListBlockSize;
extern RwInt32 _rpLightFreeListPreallocBlocks;
RwFreeList _rpLightFreeList;

void RpLightSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpLightFreeListBlockSize = blockSize;
    _rpLightFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rpLightOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    lightModule.globalsOffset = offset;

    RWLIGHTGLOBAL(lightFreeList) =
        RwFreeListCreateAndPreallocateSpace(lightTKList.sizeOfStruct, _rpLightFreeListBlockSize, sizeof(RwUInt32),
                                            _rpLightFreeListPreallocBlocks, &_rpLightFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_LIGHT);
    if (RWLIGHTGLOBAL(lightFreeList))
    {
        lightModule.numInstances++;

        return instance;
    }

    return NULL;
}
