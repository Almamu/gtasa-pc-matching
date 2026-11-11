#include "wrldpipe.h"

#include <rpworld.h>

/* The D3D9 world pipelines (the SDK's world/pipe/p2/d3d9/wrldpipe.c, rpworld.lib's wrldpipe.obj, which has the game's
   bytes except for _rpCreatePlatformMaterialPipelines and _rpDestroyPlatformMaterialPipelines). Android's is the OpenGL
   one, so only RenderWare's names carry over: function and global names are the SDK object's symbols, and the bodies
   come from the asm. The SDK's headers don't have the dynamic geometry list's entry, so its type's name is ours */

/* defined in the D3D9 driver */
extern RwBool _rpD3D9LightPluginAttach(void);
extern RwBool _rpD3D9UsageFlagPluginAttach(void);
extern RwBool _rpD3D9VertexShaderCacheOpen(void);

/* One geometry whose vertices are rebuilt by D3D9WorldRestoreCallback after the device is lost */
typedef struct rpD3D9DynamicGeometryEntry rpD3D9DynamicGeometryEntry;

struct rpD3D9DynamicGeometryEntry
{
    RpGeometry *geometry;
    rpD3D9DynamicGeometryEntry *next;
};

#define WRLDPIPE_MEMHINT (rwMEMHINTDUR_EVENT | rwID_WORLDPIPEMODULE)

/* FAKEMATCH (#967): all static in the SDK's object (zero at start, in .bss). As file statics, cl keeps their values in
   registers across stores through pointers and calls, where the 9044 compiler reloads them as it does an extern's.
   Declared, not defined, as a defined C global would be allocated a second time */

/* the restore callback that was set before this one, which D3D9WorldRestoreCallback calls first */
extern rwD3D9DeviceRestoreCallBack D3D9OldRestoreDeviceCallback;
extern rpD3D9DynamicGeometryEntry *D3D9DynamicGeometry;
extern RwFreeList *D3D9DynamicGeometryFreeList;

void
_rpD3D9AddDynamicGeometry(RpGeometry *geometry)
{
    rpD3D9DynamicGeometryEntry *entry;

    entry = D3D9DynamicGeometry;
    while (entry != NULL)
    {
        if (entry->geometry == geometry)
        {
            return;
        }

        entry = entry->next;
    }

    if (D3D9DynamicGeometryFreeList == NULL)
    {
        D3D9DynamicGeometryFreeList = RwFreeListCreate(sizeof(rpD3D9DynamicGeometryEntry), 128, 4, WRLDPIPE_MEMHINT);
    }

    entry = (rpD3D9DynamicGeometryEntry *)RwFreeListAlloc(D3D9DynamicGeometryFreeList, WRLDPIPE_MEMHINT);

    entry->geometry = geometry;
    entry->next = D3D9DynamicGeometry;

    D3D9DynamicGeometry = entry;
}

#ifdef NONMATCHING
/* The 9044 compiler's prologue: the original saves esi on entry, before it tests the list head, where cl sinks the
   push past that test (docs/symptoms/2026-11-11-1114-the-sdks-idioms-dont-move-the-sunk-pushes.md), 7 bytes. With
   D3D9DynamicGeometry read for both the start and the test, cl also kept the head in esi and the geometry in edx, the
   other way round from the original; the head in a local gives the original's registers */
void
_rpD3D9RemoveDynamicGeometry(RpGeometry *geometry)
{
    rpD3D9DynamicGeometryEntry *head = D3D9DynamicGeometry;
    rpD3D9DynamicGeometryEntry *prev = NULL;
    rpD3D9DynamicGeometryEntry *entry = head;

    while (entry != NULL)
    {
        if (entry->geometry == geometry)
        {
            if (entry == head)
            {
                D3D9DynamicGeometry = entry->next;
            }
            else
            {
                prev->next = entry->next;
            }

            entry->geometry = NULL;

            RwFreeListFree(D3D9DynamicGeometryFreeList, entry);

            return;
        }

        prev = entry;
        entry = entry->next;
    }
}
#endif

static void D3D9WorldRestoreCallback(void);

RwBool
_rxWorldDevicePluginAttach(void)
{
    RwBool result;

    result = (_rpD3D9LightPluginAttach() && _rpD3D9UsageFlagPluginAttach());

    D3D9OldRestoreDeviceCallback = _rwD3D9DeviceGetRestoreCallback();
    _rwD3D9DeviceSetRestoreCallback(D3D9WorldRestoreCallback);

    return result;
}

static void
D3D9WorldRestoreCallback(void)
{
    rpD3D9DynamicGeometryEntry *entry;

    if (D3D9OldRestoreDeviceCallback != NULL)
    {
        D3D9OldRestoreDeviceCallback();
    }

    entry = D3D9DynamicGeometry;
    while (entry != NULL)
    {
        entry->geometry->lockedSinceLastInst = rpGEOMETRYLOCKALL;

        entry = entry->next;
    }
}

RwBool
_rpCreatePlatformMaterialPipelines(void)
{
    return TRUE;
}

void
_rpDestroyPlatformMaterialPipelines(void)
{
}

RwBool
_rpCreatePlatformWorldSectorPipelines(void)
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();
    if (pipe != NULL)
    {
        RxLockedPipe *lpipe;

        pipe->pluginId = rwID_WORLDPLUGIN;

        lpipe = RxPipelineLock(pipe);
        if (lpipe != NULL)
        {
            lpipe = RxLockedPipeAddFragment(lpipe, NULL, RxNodeDefinitionGetD3D9WorldSectorAllInOne(), NULL);

            lpipe = RxLockedPipeUnlock(lpipe);
            if (lpipe != NULL)
            {
                RXPIPELINEGLOBAL(platformWorldSectorPipeline) = pipe;

                RpWorldSetDefaultSectorPipeline(pipe);

                return TRUE;
            }
        }

        _rxPipelineDestroy(pipe);
    }

    return FALSE;
}

void
_rpDestroyPlatformWorldSectorPipelines(void)
{
    RpWorldSetDefaultSectorPipeline(NULL);

    if (RXPIPELINEGLOBAL(platformWorldSectorPipeline) != NULL)
    {
        _rxPipelineDestroy(RXPIPELINEGLOBAL(platformWorldSectorPipeline));

        RXPIPELINEGLOBAL(platformWorldSectorPipeline) = NULL;
    }
}

RwBool
_rpCreatePlatformAtomicPipelines(void)
{
    RxPipeline *pipe;

    pipe = RxPipelineCreate();
    if (pipe != NULL)
    {
        RxLockedPipe *lpipe;

        pipe->pluginId = rwID_WORLDPLUGIN;

        lpipe = RxPipelineLock(pipe);
        if (lpipe != NULL)
        {
            lpipe = RxLockedPipeAddFragment(lpipe, NULL, RxNodeDefinitionGetD3D9AtomicAllInOne(), NULL);

            lpipe = RxLockedPipeUnlock(lpipe);
            if (lpipe != NULL)
            {
                RXPIPELINEGLOBAL(platformAtomicPipeline) = pipe;

                RpAtomicSetDefaultPipeline(pipe);

                if (_rwD3D9LightsOpen())
                {
                    _rpD3D9VertexShaderCacheOpen();

                    return TRUE;
                }
            }
        }

        _rxPipelineDestroy(pipe);
    }

    return FALSE;
}

void
_rpDestroyPlatformAtomicPipelines(void)
{
    rpD3D9DynamicGeometryEntry *entry;

    entry = D3D9DynamicGeometry;
    if (entry != NULL)
    {
        do
        {
            entry->geometry = NULL;

            RwFreeListFree(D3D9DynamicGeometryFreeList, entry);

            entry = entry->next;
        } while (entry != NULL);

        D3D9DynamicGeometry = NULL;
    }

    if (D3D9DynamicGeometryFreeList != NULL)
    {
        RwFreeListDestroy(D3D9DynamicGeometryFreeList);
        D3D9DynamicGeometryFreeList = NULL;
    }

    _rpD3D9VertexShaderCachePurge();

    _rwD3D9LightsClose();

    RpAtomicSetDefaultPipeline(NULL);

    if (RXPIPELINEGLOBAL(platformAtomicPipeline) != NULL)
    {
        _rxPipelineDestroy(RXPIPELINEGLOBAL(platformAtomicPipeline));

        RXPIPELINEGLOBAL(platformAtomicPipeline) = NULL;
    }
}
