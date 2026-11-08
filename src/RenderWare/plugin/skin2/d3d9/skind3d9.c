#include <stdlib.h>
#include <string.h>

#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>

#include "../skin.h"

/* The skin plugin's D3D9 platform code (the SDK's plugin/skin2/d3d9/skind3d9.obj in rpskin.lib, which has the game's
   bytes). Android's mbr/skinmbr.cpp is its OpenGL driver's, so only the names and signatures come from it, and the
   bodies come from the asm. */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the skin plugin's ID */
#define rwPLUGIN_ID rwID_SKINPLUGIN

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

/* weights are compared by their bits: positive floats order as their bits do */
#define WEIGHTBITS(_w) (*(const RwInt32 *)&(_w))

SkinGlobals _rpSkinGlobals;

RwBool _rpSkinPipelinesDestroy(void)
{
    RwInt32 i;

    for (i = 0; i < rpSKIND3D9PIPELINEMAX - 1; i++)
    {
        if (_rpSkinGlobals.platform.pipelines[i])
        {
            RxPipelineDestroy(_rpSkinGlobals.platform.pipelines[i]);
            _rpSkinGlobals.platform.pipelines[i] = NULL;
        }
    }

    return TRUE;
}

/* qsort's comparison of two used bone indices */
int BonesUsedSort(const void *a, const void *b)
{
    return *(const RwUInt8 *)a - *(const RwUInt8 *)b;
}

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9.obj (48 build 9044) has the game's bytes, which push esi on entry and ebx only once
   the loop is known to run; cl 13 pushes esi and ebx together just before the loop and pops esi after it
   (`*renderwares-compiler-saves-registers-and-returns-differently*`). Everything else is the same */
RpGeometry *_rpSkinInitialize(RpGeometry *geometry)
{
    RpSkin *skin;

    skin = *RPSKINGEOMETRYGETDATA(geometry);

    if (skin)
    {
        RwMatrixWeights *matrixWeights;
        RwUInt32 *matrixIndexMap;
        RwInt32 idx;

        matrixWeights = skin->vertexMaps.matrixWeights;
        matrixIndexMap = skin->vertexMaps.matrixIndices;

        for (idx = 0; idx < geometry->numVertices; idx++)
        {
            /* a first weight below 1.0f: sort the four weights, largest first, with their indices */
            if (WEIGHTBITS(matrixWeights->w0) < 0x3F800000)
            {
                RwBool bCheck;

                do
                {
                    bCheck = FALSE;

                    if (WEIGHTBITS(matrixWeights->w0) < WEIGHTBITS(matrixWeights->w1))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[0];
                        const RwReal tempf = matrixWeights->w0;

                        indices[0] = indices[1];
                        indices[1] = temp;
                        matrixWeights->w0 = matrixWeights->w1;
                        matrixWeights->w1 = tempf;
                        bCheck = TRUE;
                    }

                    if (WEIGHTBITS(matrixWeights->w1) < WEIGHTBITS(matrixWeights->w2))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[1];
                        const RwReal tempf = matrixWeights->w1;

                        indices[1] = indices[2];
                        indices[2] = temp;
                        matrixWeights->w1 = matrixWeights->w2;
                        matrixWeights->w2 = tempf;
                        bCheck = TRUE;
                    }

                    if (WEIGHTBITS(matrixWeights->w2) < WEIGHTBITS(matrixWeights->w3))
                    {
                        RwUInt8 *indices = (RwUInt8 *)&matrixIndexMap[idx];
                        const RwUInt8 temp = indices[2];
                        const RwReal tempf = matrixWeights->w2;

                        indices[2] = indices[3];
                        indices[3] = temp;
                        matrixWeights->w2 = matrixWeights->w3;
                        matrixWeights->w3 = tempf;
                        bCheck = TRUE;
                    }
                } while (bCheck);
            }

            matrixWeights++;
        }
    }

    /* the game reads usedBoneList whether there's a skin or not */
    if (skin->boneData.usedBoneList)
        qsort(skin->boneData.usedBoneList, skin->boneData.numUsedBones, sizeof(RwUInt8), BonesUsedSort);

    return geometry;
}
#endif

RpGeometry *_rpSkinDeinitialize(RpGeometry *geometry)
{
    return geometry;
}

RwInt32 _rpSkinGeometryNativeSize(const RpGeometry *geometry)
{
    return 0;
}

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9.obj (48 build 9044) has the game's bytes, which give each of the first two failed
   writes its own pops and ret, returning the 0 left in eax; cl 13 has one epilogue with an `xor eax, eax` for both
   (`*renderwares-compiler-saves-registers-and-returns-differently*`). Everything else is the same */
RwStream *_rpSkinGeometryNativeWrite(RwStream *stream, const RpGeometry *geometry)
{
    RwPlatformID id = rwID_PCD3D9;
    RwInt32 size;
    const RpSkin *skin;

    size = _rpSkinGeometryNativeSize(geometry) - rwCHUNKHEADERSIZE;

    if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
        return NULL;

    if (!RwStreamWriteInt32(stream, (RwInt32 *)&id, sizeof(RwPlatformID)))
        return NULL;

    skin = *RPSKINGEOMETRYGETCONSTDATA(geometry);

    if (!RwStreamWriteInt32(stream, (const RwInt32 *)&skin->boneData.numBones, sizeof(RwUInt32)))
        return NULL;

    return stream;
}
#endif

#ifdef NONMATCHING
/* Not matching: the SDK's skind3d9.obj (48 build 9044) has the game's bytes, which keep version in stream's argument
   slot once stream is in ebx (a 0x10-byte frame); cl 13 gives it a slot of its own (0x14), which moves every other
   local (`*keeps-locals-in-argument-slots*`). Everything else is the same */
RwStream *_rpSkinGeometryNativeRead(RwStream *stream, RpGeometry *geometry)
{
    RwUInt32 version;
    RwUInt32 size;
    RwPlatformID id;
    RpSkin *skin;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
        return NULL;

    if (version < rwLIBRARYBASEVERSION || version > rwLIBRARYCURRENTVERSION)
    {
        RWERROR((E_RW_BADVERSION));
        return NULL;
    }

    if (!RwStreamReadInt32(stream, (RwInt32 *)&id, sizeof(RwPlatformID)))
        return NULL;

    if (id != rwID_PCD3D9)
        return NULL;

    skin = (RpSkin *)RwFreeListAlloc(_rpSkinGlobals.freeList, rwID_SKINPLUGIN | rwMEMHINTDUR_EVENT);
    memset(skin, 0, sizeof(RpSkin));

    if (!RwStreamReadInt32(stream, (RwInt32 *)&skin->boneData.numBones, sizeof(RwUInt32)))
        return NULL;

    RpSkinGeometrySetSkin(geometry, skin);

    return stream;
}
#endif
