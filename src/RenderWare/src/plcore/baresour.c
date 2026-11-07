#include <rwcore.h>

#include "baerr.h"
#include "resmem.h"

/* PC's resources arena is a heap of its own (resmem), made at the arena's size, where Android's entries come from
   RwMalloc. The SDK's baresour.obj (rwcore.lib, stamped 48 build 9044) has the same bytes as the game, so the
   differences in the drafts below are that compiler's against cl 13.00.9466 */

RwModuleInfo resourcesModule;

/* PC's makes the arena's heap here, at the size it's given, where Android's only sets the lists up */
static rwResources *ResourcesInit(rwResources *res, RwUInt32 size)
{
    if (size > 0)
    {
        res->memHeap = RwMalloc(size, rwID_RESOURCESMODULE | rwMEMHINTDUR_GLOBAL);
        if (!res->memHeap)
        {
            RWERRORCORE((E_RW_NOMEM, size));
            return NULL;
        }

        if (!_rwResHeapInit(res->memHeap, size))
        {
            RwFree(res->memHeap);
            RWERRORCORE((E_RW_INSUFFICIENTRESOURCES, 0));
            return NULL;
        }
    }
    else
    {
        res->memHeap = NULL;
    }

    rwLinkListInitialize(&res->entriesA);
    rwLinkListInitialize(&res->entriesB);
    res->usedEntries = &res->entriesA;
    res->freeEntries = &res->entriesB;
    res->maxSize = size;
    res->currentSize = 0;
    res->reusageSize = 0;

    return res;
}

/* _rwResourcesOpen (807c90), _rwResourcesClose (807d80) and RwResourcesFreeResEntry, from Android's baresour.cpp, are
   filed under #374's chunk (babinfrm.cpp). RwResourcesFreeResEntry is here as the functions below inline it */

void *_rwResourcesOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    RwUInt32 arenaSize;

    resourcesModule.globalsOffset = offset;

    arenaSize = RWSRCGLOBAL(resArenaInitSize);

    if (!ResourcesInit(&RWRESOURCESGLOBAL(res), arenaSize))
    {
        return NULL;
    }

    resourcesModule.numInstances++;

    return instance;
}

void *_rwResourcesClose(void *instance, RwInt32 offset, RwInt32 size)
{
    RwResourcesEmptyArena();

    _rwResHeapClose(RWRESOURCESGLOBAL(res.memHeap));
    RwFree(RWRESOURCESGLOBAL(res.memHeap));
    RWRESOURCESGLOBAL(res.memHeap) = NULL;

    resourcesModule.numInstances--;

    return instance;
}

RwBool RwResourcesFreeResEntry(RwResEntry *entry)
{
    if (entry->destroyNotify)
    {
        entry->destroyNotify(entry);
    }

    if (entry->ownerRef)
    {
        *entry->ownerRef = NULL;
    }

    /* an entry in a list is in the arena's heap */
    if (entry->link.next)
    {
        rwLinkListRemoveLLLink(&entry->link);
        RWRESOURCESGLOBAL(res.currentSize) -= entry->size;
        _rwResHeapFree(entry);
    }
    else
    {
        RwFree(entry);
    }

    return TRUE;
}

#ifdef NONMATCHING
/* The original loads RwEngineInstance and the module's offset into scratch registers and loads them again where the
   two paths join. cl 13 keeps them in esi and edi, loading them again only on the path that writes the lists, so the
   prologue and the registers differ. The order of the reads, a pointer to the globals and the shape of the ifs made
   no difference */
void _rwResourcesPurge(void)
{
    RwLinkList *freeEntries, *usedEntries;

    freeEntries = RWRESOURCESGLOBAL(res.freeEntries);
    usedEntries = RWRESOURCESGLOBAL(res.usedEntries);

    /* move the free entries to the end of the used list, then swap the lists: everything ends up free again */
    if (!rwLinkListEmpty(freeEntries))
    {
        if (rwLinkListEmpty(usedEntries))
        {
            usedEntries->link.next = freeEntries->link.next;
            usedEntries->link.next->prev = &usedEntries->link;
            usedEntries->link.prev = freeEntries->link.prev;
            usedEntries->link.prev->next = &usedEntries->link;
        }
        else
        {
            RwLLLink *first, *last;

            last = usedEntries->link.prev;
            first = freeEntries->link.next;

            last->next = first;
            first->prev = last;

            last = freeEntries->link.prev;

            last->next = &usedEntries->link;
            usedEntries->link.prev = last;
        }

        rwLinkListInitialize(freeEntries);
    }

    RWRESOURCESGLOBAL(res.usedEntries) = freeEntries;
    RWRESOURCESGLOBAL(res.freeEntries) = usedEntries;
    RWRESOURCESGLOBAL(res.reusageSize) = 0;
}

#endif

RwResEntry *RwResourcesAllocateResEntry(void *owner, RwResEntry **ownerRef, RwInt32 size,
                                        RwResEntryDestroyNotify destroyNotify)
{
    RwResEntry *entry;
    RwBool exhaustedOptions = FALSE;

    while (!exhaustedOptions)
    {
        RwLLLink *end, *cur;

        entry = (RwResEntry *)_rwResHeapAlloc(RWRESOURCESGLOBAL(res.memHeap), sizeof(RwResEntry) + size);

        if (entry)
        {
            rwLinkListAddLLLink(RWRESOURCESGLOBAL(res.usedEntries), &entry->link);
            entry->owner = owner;
            entry->size = size;
            entry->ownerRef = ownerRef;
            entry->destroyNotify = destroyNotify;
            RWRESOURCESGLOBAL(res.currentSize) += size;

            if (ownerRef)
            {
                *ownerRef = entry;
            }

            return entry;
        }

        cur = rwLinkListGetLastLLLink(RWRESOURCESGLOBAL(res.freeEntries));
        end = rwLinkListGetTerminator(RWRESOURCESGLOBAL(res.freeEntries));
        if (cur != end)
        {
            entry = rwLLLinkGetData(cur, RwResEntry, link);
            RwResourcesFreeResEntry(entry);
        }
        else
        {
            cur = rwLinkListGetLastLLLink(RWRESOURCESGLOBAL(res.usedEntries));
            end = rwLinkListGetTerminator(RWRESOURCESGLOBAL(res.usedEntries));
            if (cur != end)
            {
                entry = rwLLLinkGetData(cur, RwResEntry, link);
                RWRESOURCESGLOBAL(res.reusageSize) += entry->size;
                RwResourcesFreeResEntry(entry);
            }
            else
            {
                exhaustedOptions = TRUE;
            }
        }
    }

    if (ownerRef)
    {
        *ownerRef = NULL;
    }

    RWERRORCORE((E_RW_INSUFFICIENTRESOURCES, size));
    return NULL;
}

#ifdef NONMATCHING
/* One byte differs: the original loads the module's offset into edx and RwEngineInstance into eax for `lea esi,
   [edx + eax]`, and cl 13 swaps the two registers. Returning from the first branch gets the original's registers but
   gives each path a return of its own, without the pushes ahead of the test. Still so at /d2inlS100, and writing the
   sum the other way round or reading the offset into a local first changes nothing. Android's if (numInstances) puts
   the longer branch first, which is further off (172 bytes) */
RwBool RwResourcesSetArenaSize(RwUInt32 size)
{
    rwResources *res;

    if (!resourcesModule.numInstances)
    {
        RWSRCGLOBAL(resArenaInitSize) = size;
    }
    else
    {
        res = &RWRESOURCESGLOBAL(res);

        res->maxSize = size;

        /* empty the arena and make its heap again at the new size */
        RwResourcesEmptyArena();
        _rwResHeapClose(res->memHeap);
        RwFree(res->memHeap);

        res->memHeap = RwMalloc(size, rwID_RESOURCESMODULE | rwMEMHINTDUR_EVENT);
        if (!res->memHeap)
        {
            res->maxSize = 0;
            RWERRORCORE((E_RW_NOMEM, size));
            return FALSE;
        }

        if (!_rwResHeapInit(res->memHeap, size))
        {
            RwFree(res->memHeap);
            RWERRORCORE((E_RW_INSUFFICIENTRESOURCES, 0));
            return FALSE;
        }
    }

    return TRUE;
}
#endif

RwInt32 RwResourcesGetArenaSize(void)
{
    return RWRESOURCESGLOBAL(res.maxSize);
}

RwInt32 RwResourcesGetArenaUsage(void)
{
    RwLLLink *cur, *end;
    RwInt32 usage = RWRESOURCESGLOBAL(res.reusageSize);

    cur = rwLinkListGetFirstLLLink(RWRESOURCESGLOBAL(res.usedEntries));
    end = rwLinkListGetTerminator(RWRESOURCESGLOBAL(res.usedEntries));
    while (cur != end)
    {
        RwResEntry *entry = rwLLLinkGetData(cur, RwResEntry, link);

        usage += entry->size;
        cur = rwLLLinkGetNext(cur);
    }

    return usage;
}

RwBool RwResourcesEmptyArena(void)
{
    RwLLLink *cur, *end;

    rwLinkListGetLastLLLink(&RWRESOURCESGLOBAL(res.entriesA))->next =
        rwLinkListGetFirstLLLink(&RWRESOURCESGLOBAL(res.entriesB));

    cur = rwLinkListGetFirstLLLink(&RWRESOURCESGLOBAL(res.entriesA));
    end = rwLinkListGetTerminator(&RWRESOURCESGLOBAL(res.entriesB));

    while (cur != end)
    {
        RwResEntry *entry = rwLLLinkGetData(cur, RwResEntry, link);

        cur = rwLLLinkGetNext(cur);
        RwResourcesFreeResEntry(entry);
    }

    rwLinkListInitialize(&RWRESOURCESGLOBAL(res.entriesA));
    rwLinkListInitialize(&RWRESOURCESGLOBAL(res.entriesB));
    RWRESOURCESGLOBAL(res.reusageSize) = 0;

    return TRUE;
}
