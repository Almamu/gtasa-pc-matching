#include <rwcore.h>

#include "babinary.h"
#include "baerr.h"

/* The _rwPluginRegistry stream functions' declarations come from rwplcore.h */

RwInt32 _rwPluginRegistryAddPluginStream(RwPluginRegistry *reg, RwUInt32 pluginID, RwPluginDataChunkReadCallBack readCB,
                                         RwPluginDataChunkWriteCallBack writeCB,
                                         RwPluginDataChunkGetSizeCallBack getSizeCB)
{
    RwPluginRegEntry *entry = reg->firstRegEntry;

    while (entry)
    {
        if (entry->pluginID == pluginID)
        {
            break;
        }

        entry = entry->nextRegEntry;
    }

    if (!entry)
    {
        return -1;
    }

    entry->readCB = readCB;
    entry->writeCB = writeCB;
    entry->getSizeCB = getSizeCB;

    return entry->offset;
}

RwInt32 _rwPluginRegistryAddPlgnStrmlwysCB(RwPluginRegistry *reg, RwUInt32 pluginID,
                                           RwPluginDataChunkAlwaysCallBack alwaysCB)
{
    RwPluginRegEntry *entry = reg->firstRegEntry;

    while (entry)
    {
        if (entry->pluginID == pluginID)
        {
            break;
        }

        entry = entry->nextRegEntry;
    }

    if (!entry)
    {
        return -1;
    }

    entry->alwaysCB = alwaysCB;

    return entry->offset;
}

RwInt32 _rwPluginRegistryAddPlgnStrmRightsCB(RwPluginRegistry *reg, RwUInt32 pluginID,
                                             RwPluginDataChunkRightsCallBack rightsCB)
{
    RwPluginRegEntry *entry = reg->firstRegEntry;

    while (entry)
    {
        if (entry->pluginID == pluginID)
        {
            break;
        }

        entry = entry->nextRegEntry;
    }

    if (!entry)
    {
        return -1;
    }

    entry->rightsCB = rightsCB;

    return entry->offset;
}

/* FAKEMATCH (no issue yet): stream and object are copied for nothing but to free their argument slots for readLength and
 * readType, which is where the original (and the SDK's batkbin.obj) keeps them, and cl gives them slots of their own
 * otherwise (sub esp, 0x14 against 0x10). Android also sets a ChunkError global when the extension chunk is missing; PC
 * has no such store */
const RwPluginRegistry *_rwPluginRegistryReadDataChunks(const RwPluginRegistry *reg, RwStream *streamArg, void *objectArg)
{
    RwStream *stream = streamArg;
    void *object = objectArg;
    RwUInt32 length, version;

    if (!RwStreamFindChunk(stream, rwID_EXTENSION, &length, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        {
            RwPluginRegEntry *entry;

            while (length > 0)
            {
                RwUInt32 readType, readLength;

                if (!_rwStreamReadChunkHeader(stream, &readType, &readLength, NULL, NULL))
                {
                    return NULL;
                }

                entry = reg->firstRegEntry;
                while (entry)
                {
                    if (entry->pluginID == readType)
                    {
                        break;
                    }

                    entry = entry->nextRegEntry;
                }

                if (entry && entry->readCB)
                {
                    if (!entry->readCB(stream, readLength, object, entry->offset, entry->size))
                    {
                        return NULL;
                    }
                }
                else
                {
                    if (!RwStreamSkip(stream, readLength))
                    {
                        return NULL;
                    }
                }

                length -= readLength + rwCHUNKHEADERSIZE;
            }

            entry = reg->firstRegEntry;
            while (entry)
            {
                if (entry->alwaysCB)
                {
                    if (!entry->alwaysCB(object, entry->offset, entry->size))
                    {
                        return NULL;
                    }
                }

                entry = entry->nextRegEntry;
            }
        }

        return reg;
    }

    RWERRORCORE((E_RW_BADVERSION));
    return NULL;
}

const RwPluginRegistry *_rwPluginRegistryInvokeRights(const RwPluginRegistry *reg, RwUInt32 id, void *obj,
                                                      RwUInt32 extraData)
{
    RwPluginRegEntry *entry = reg->firstRegEntry;

    while (entry)
    {
        if (entry->pluginID == id)
        {
            if (entry->rightsCB)
            {
                if (!entry->rightsCB(obj, entry->offset, entry->size, extraData))
                {
                    return NULL;
                }

                return reg;
            }

            return NULL;
        }

        entry = entry->nextRegEntry;
    }

    return NULL;
}

RwInt32 _rwPluginRegistryGetSize(const RwPluginRegistry *reg, const void *object)
{
    RwInt32 size = 0;
    RwPluginRegEntry *entry = reg->firstRegEntry;

    while (entry)
    {
        RwInt32 thisSize;

        if (entry->getSizeCB)
        {
            thisSize = entry->getSizeCB(object, entry->offset, entry->size);

            if (thisSize > 0)
            {
                size += (thisSize + rwCHUNKHEADERSIZE);
            }
        }

        entry = entry->nextRegEntry;
    }

    return size;
}

#ifdef NONMATCHING
/* The SDK's batkbin.obj has the game's bytes. Its compiler inlines _rwPluginRegistryGetSize here, as cl does at /d2inlS100,
 * and a difference stays: the original
 * puts the failed header write's return (its own pops, xor eax, eax and ret) straight after the test, where the later
 * failures jump back to it, and cl puts that epilogue at the end. Neither a single test of the header's write wrapping
 * the rest nor a local for the size changed that */
const RwPluginRegistry *_rwPluginRegistryWriteDataChunks(const RwPluginRegistry *reg, RwStream *stream,
                                                         const void *object)
{
    RwPluginRegEntry *entry;

    if (!RwStreamWriteChunkHeader(stream, rwID_EXTENSION, _rwPluginRegistryGetSize(reg, object)))
    {
        return NULL;
    }

    entry = reg->firstRegEntry;
    while (entry)
    {
        if (entry->getSizeCB && entry->writeCB)
        {
            RwInt32 size = entry->getSizeCB(object, entry->offset, entry->size);

            if (size > 0)
            {
                if (!RwStreamWriteChunkHeader(stream, entry->pluginID, size))
                {
                    return NULL;
                }

                if (!entry->writeCB(stream, size, object, entry->offset, entry->size))
                {
                    return NULL;
                }
            }
        }

        entry = entry->nextRegEntry;
    }

    return reg;
}
#endif

#ifdef NONMATCHING
/* The SDK's batkbin.obj has the game's bytes. Its compiler keeps length in stream's stack slot, once stream is in esi
 * (push ecx for readLength alone, where cl has sub esp, 8), and gives the first failure its own epilogue ahead of the
 * loop, where cl jumps to a shared one at the end (docs/symptoms/*keeps-locals-in-argument-slots*,
 * *saves-registers-and-returns-differently*)
 * Copying stream into a local, as _rwPluginRegistryReadDataChunks does, gets the frame (76 bytes differ then), and only the epilogue is left. */
const RwPluginRegistry *_rwPluginRegistrySkipDataChunks(const RwPluginRegistry *reg, RwStream *stream)
{
    RwUInt32 length;

    if (!RwStreamFindChunk(stream, rwID_EXTENSION, &length, NULL))
    {
        return NULL;
    }

    while (length > 0)
    {
        RwUInt32 readLength;

        if (!_rwStreamReadChunkHeader(stream, NULL, &readLength, NULL, NULL))
        {
            return NULL;
        }

        if (!RwStreamSkip(stream, readLength))
        {
            return NULL;
        }

        length -= readLength + rwCHUNKHEADERSIZE;
    }

    return reg;
}
#endif
