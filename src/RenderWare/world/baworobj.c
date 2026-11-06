#include <rwcore.h>
#include <rpworld.h>

#include "baworobj.h"

/* Android's (baworobj.cpp): not in the SDK's headers */
typedef struct rpWorldObjGlobals rpWorldObjGlobals;

struct rpWorldObjGlobals
{
    RwFreeList *tieFreeList;
    RwFreeList *lightTieFreeList;
};

/* RenderWare's (not in the DWARF) */
#define RWWORLDOBJGLOBAL(var) (RWPLUGINOFFSET(rpWorldObjGlobals, RwEngineInstance, worldObjModule.globalsOffset)->var)

/* FAKEMATCH (#404): worldObjModule is static in Android; the tools can't handle static here yet */
RwModuleInfo worldObjModule;

/* These are static in Android, and stay declared only: a C definition would have the asm label's own name and the build
 * would have two of it. Android's initial values are 256, 1, 32 and 1, which is what the asm's data holds. */
extern RwInt32 _rpTieFreeListBlockSize;
extern RwInt32 _rpTieFreeListPreallocBlocks;
extern RwInt32 _rpLightTieFreeListBlockSize;
extern RwInt32 _rpLightTieFreeListPreallocBlocks;

void RpTieSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpTieFreeListBlockSize = blockSize;
    _rpTieFreeListPreallocBlocks = numBlocksToPrealloc;
}

void RpLightTieSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rpLightTieFreeListBlockSize = blockSize;
    _rpLightTieFreeListPreallocBlocks = numBlocksToPrealloc;
}

RwBool _rpLightTieDestroy(RpLightTie *tie)
{
    rwLinkListRemoveLLLink(&tie->WorldSectorInLight);
    rwLinkListRemoveLLLink(&tie->lightInWorldSector);

    RwFreeListFree(RWWORLDOBJGLOBAL(lightTieFreeList), tie);

    return TRUE;
}

RwBool _rpTieDestroy(RpTie *tie)
{
    if (tie->apAtom && tie->worldSector)
    {
        rwLinkListRemoveLLLink(&tie->lWorldSectorInAtomic);
        rwLinkListRemoveLLLink(&tie->lAtomicInWorldSector);

        RwFreeListFree(RWWORLDOBJGLOBAL(tieFreeList), tie);
    }

    return TRUE;
}
