#include <rwcore.h>
#include <rpworld.h>

#include "baclump.h"

/* The atomic's rights to render, as the SDK's world/baclump.c (rpworld.lib's baclump.obj has the game's bytes) and
   Android's baclump.cpp write them */

static RwUInt32 lastSeenRightsPluginId;

static RwUInt32 lastSeenExtraData;

#ifdef NONMATCHING
/* The SDK's baclump.obj has the game's bytes. Its compiler (48 build 9044) gives each `return NULL` its own `pop esi / ret`
   in line after a `jne`, where cl 13 merges the two into one block at the end, reached with `je`
   (docs/symptoms/2026-11-06-1805-renderwares-compiler-doesnt-merge-identical-tails.md). Joining the second test into one
   condition merges the same way. */
RwStream *_rpReadAtomicRights(RwStream *s, RwInt32 len, void *obj, RwInt32 off, RwInt32 size)
{
    if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenRightsPluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (len == sizeof(RwInt32) * 2)
    {
        if (!RwStreamReadInt32(s, (RwInt32 *)&lastSeenExtraData, sizeof(RwInt32)))
        {
            return NULL;
        }
    }

    return s;
}
#endif

RwStream *_rpWriteAtomicRights(RwStream *s, RwInt32 len, const void *obj, RwInt32 off, RwInt32 size)
{
    const RpAtomic *at = (const RpAtomic *)obj;

    if (!RwStreamWriteInt32(s, (RwInt32 *)&at->pipeline->pluginId, sizeof(RwInt32)))
    {
        return NULL;
    }

    if (!RwStreamWriteInt32(s, (RwInt32 *)&at->pipeline->pluginData, sizeof(RwInt32)))
    {
        return NULL;
    }

    return s;
}

RwInt32 _rpSizeAtomicRights(const void *obj, RwInt32 off, RwInt32 size)
{
    const RpAtomic *at = (const RpAtomic *)obj;

    if (at->pipeline && at->pipeline->pluginId)
    {
        return sizeof(RwInt32) * 2;
    }

    return 0;
}
