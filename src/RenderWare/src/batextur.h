#pragma once

#include <rwcore.h>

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

/* _rwTextureOpen and _rwTextureClose stay undeclared here (badevice.c declares them, FAKEMATCH #4061): a prototype
 * ahead of their definitions in batextur.c moves one byte of _rwTextureOpen (+0xd2) */

/* functions and globals (defined in batextur.c) that other files use, not in the SDK's headers */
extern RwPluginRegistry textureTKList;
extern RwPluginRegistry texDictTKList;
