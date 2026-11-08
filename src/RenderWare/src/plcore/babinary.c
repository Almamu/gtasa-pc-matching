#include "babinary.h"

#include "baerr.h"

#include <string.h>

/* The SDK's babinary.obj (rwcore.lib, stamped 48 build 9044) has the game's bytes for the drafts below, so what differs in
   them is that compiler's against cl 13.00.9466 */

/* RenderWare's (macros, not in the DWARF) */
#define RWLIBRARYIDPACK(_version, _buildNum) \
    ((((((_version) - 0x30000) & 0x3ff00) << 14) | (((_version) & 0x3f) << 16) | ((_buildNum) & 0xffff)))

typedef struct __rwMark _rwMark;

struct __rwMark
{
    RwUInt32 type;
    RwUInt32 length;
    RwUInt32 libraryID;
};

/* FAKEMATCH (#458): static in Android. cl gives a static function that's only called directly a register convention of
   its own, where the original passes the argument on the stack */
RwBool ChunkIsComplex(RwChunkHeaderInfo *chunkHeaderInfo);

#ifdef NONMATCHING
/* PC fills in a whole RwChunkHeaderInfo here, unlike Android, and calls ChunkIsComplex for it, throwing the answer away.
   cl drops that call, as it can see ChunkIsComplex changes nothing, and the RwChunkHeaderInfo with it: a 0x14 frame where
   the original's is 0x28, with the outputs written straight from registers. Defining ChunkIsComplex after this function
   and under auto_inline(off) didn't keep the call either */
RwBool _rwStreamReadChunkHeader(RwStream *stream, RwUInt32 *type, RwUInt32 *length, RwUInt32 *version,
                                RwUInt32 *buildNum)
{
    _rwMark mark;
    RwChunkHeaderInfo chunkHeaderInfo;

    if (RwStreamRead(stream, &mark, sizeof(_rwMark)) != sizeof(_rwMark))
    {
        RWERRORCORE((E_RW_READ));
        return FALSE;
    }

    RwMemNative32(&mark, sizeof(mark));

    chunkHeaderInfo.type = mark.type;
    chunkHeaderInfo.length = mark.length;
    /* older streams store a plain version number (its top half clear) and no build number; newer ones pack both
       (RWLIBRARYIDPACK) */
    if (!(mark.libraryID & 0xffff0000))
    {
        chunkHeaderInfo.version = mark.libraryID << 8;
        chunkHeaderInfo.buildNum = 0;
    }
    else
    {
        chunkHeaderInfo.version = (((mark.libraryID >> 14) & 0x3ff00) + 0x30000) | ((mark.libraryID >> 16) & 0x3f);
        chunkHeaderInfo.buildNum = mark.libraryID & 0xffff;
    }
    chunkHeaderInfo.isComplex = ChunkIsComplex(&chunkHeaderInfo);

    if (type)
    {
        *type = chunkHeaderInfo.type;
    }
    if (length)
    {
        *length = chunkHeaderInfo.length;
    }
    if (buildNum)
    {
        *buildNum = chunkHeaderInfo.buildNum;
    }
    if (version)
    {
        *version = chunkHeaderInfo.version;
    }

    return TRUE;
}
#endif

/* The chunk types that hold other chunks: camera, texture, material, material list, atomic sector, plane sector, world,
   frame list, geometry, clump, light, atomic and geometry list. Each case returns on its own, as the original's jump table
   has an entry for every type from rwID_STRUCT to rwID_GEOMETRYLIST; listed together, they give a table of bytes into a
   table of two */
/* auto_inline(off) is only for the drafts that call it: cl inlines it into them, where the original calls it */
#pragma auto_inline(off)
RwBool ChunkIsComplex(RwChunkHeaderInfo *chunkHeaderInfo)
{
    switch (chunkHeaderInfo->type)
    {
    case rwID_STRUCT:
        return FALSE;
    case rwID_STRING:
        return FALSE;
    case rwID_EXTENSION:
        return FALSE;
    case rwID_CAMERA:
        return TRUE;
    case rwID_TEXTURE:
        return TRUE;
    case rwID_MATERIAL:
        return TRUE;
    case rwID_MATLIST:
        return TRUE;
    case rwID_ATOMICSECT:
        return TRUE;
    case rwID_PLANESECT:
        return TRUE;
    case rwID_WORLD:
        return TRUE;
    case rwID_SPLINE:
        return FALSE;
    case rwID_MATRIX:
        return FALSE;
    case rwID_FRAMELIST:
        return TRUE;
    case rwID_GEOMETRY:
        return TRUE;
    case rwID_CLUMP:
        return TRUE;
    case rwID_LIGHT:
        return TRUE;
    case rwID_UNICODESTRING:
        return FALSE;
    case rwID_ATOMIC:
        return TRUE;
    case rwID_TEXTURENATIVE:
        return FALSE;
    case rwID_TEXDICTIONARY:
        return FALSE;
    case rwID_ANIMDATABASE:
        return FALSE;
    case rwID_IMAGE:
        return FALSE;
    case rwID_SKINANIMATION:
        return FALSE;
    case rwID_GEOMETRYLIST:
        return TRUE;
    }

    return FALSE;
}
#pragma auto_inline(on)

RwStream *_rwStreamWriteVersionedChunkHeader(RwStream *stream, RwInt32 type, RwInt32 size, RwUInt32 version,
                                             RwUInt32 buildNum)
{
    _rwMark mark;
    RwStream *streamRet;

    mark.type = type;
    mark.length = size;
    mark.libraryID = RWLIBRARYIDPACK(version, buildNum);
    RwMemLittleEndian32(&mark, sizeof(mark));

    streamRet = RwStreamWrite(stream, &mark, sizeof(mark));

    return streamRet;
}

#ifdef NONMATCHING
/* Only the frame differs: the original keeps readLength in stream's argument slot, as stream is in esi, where cl gives it
   a slot of its own (0x10 against 0xc), so every esp offset is 4 out. The declaration order of the locals doesn't
   change it */
RwBool RwStreamFindChunk(RwStream *stream, RwUInt32 type, RwUInt32 *lengthOut, RwUInt32 *versionOut)
{
    RwUInt32 readType;
    RwUInt32 readLength;
    RwUInt32 readVersion;

    /* PC has no test of the other chunk types here, where Android stops at one past rwID_ATOMIC that isn't 0x2b */
    while (_rwStreamReadChunkHeader(stream, &readType, &readLength, &readVersion, NULL))
    {
        if (readType == type)
        {
            if (readVersion < rwLIBRARYBASEVERSION)
            {
                RWERRORCORE((E_RW_BADVERSION));
                return FALSE;
            }

            /* PC refuses a version newer than its own, where Android clamps it */
            if (readVersion > rwLIBRARYCURRENTVERSION)
            {
                RWERRORCORE((E_RW_BADVERSION));
                return FALSE;
            }

            if (lengthOut)
            {
                *lengthOut = readLength;
            }
            if (versionOut)
            {
                *versionOut = readVersion;
            }

            return TRUE;
        }

        if (!RwStreamSkip(stream, readLength))
        {
            return FALSE;
        }
    }

    return FALSE;
}

/* cl aligns the frame for the inlined memcpy into convertBuffer (push ebp; mov ebp, esp; and esp, -8, with the arguments
   read from ebp), where the original has a plain sub esp, 0x100 and keeps numBytes in ebp. It's the copy: without it, or
   with a 16-byte buffer, cl doesn't align. RwUInt32, RwInt32 or RwReal [64], &convertBuffer[0] and casts on memcpy's
   arguments all align too */
RwStream *RwStreamWriteReal(RwStream *stream, const RwReal *reals, RwUInt32 numBytes)
{
    RwUInt8 convertBuffer[256];

    while (numBytes > 0)
    {
        RwUInt32 bytesToWrite = (numBytes >= sizeof(convertBuffer)) ? sizeof(convertBuffer) : numBytes;

        memcpy(convertBuffer, reals, bytesToWrite);
        RwMemRealToFloat32(convertBuffer, bytesToWrite);
        RwMemLittleEndian32(convertBuffer, bytesToWrite);

        if (!RwStreamWrite(stream, convertBuffer, bytesToWrite))
        {
            return NULL;
        }

        numBytes -= bytesToWrite;
        reals = (const RwReal *)(((const RwUInt8 *)reals) + bytesToWrite);
    }

    return stream;
}
#endif

RwStream *RwStreamWriteInt32(RwStream *stream, const RwInt32 *ints, RwUInt32 numBytes)
{
    RwStreamWrite(stream, ints, numBytes);

    return stream;
}

RwStream *RwStreamWriteInt16(RwStream *stream, const RwInt16 *ints, RwUInt32 numBytes)
{
    RwStreamWrite(stream, ints, numBytes);

    return stream;
}

RwStream *RwStreamReadInt16(RwStream *stream, RwInt16 *ints, RwUInt32 numBytes)
{
    if (!RwStreamRead(stream, ints, numBytes))
    {
        RWERRORCORE((E_RW_READ));
        return NULL;
    }

    RwMemNative16(ints, numBytes);

    return stream;
}

RwStream *RwStreamReadReal(RwStream *stream, RwReal *reals, RwUInt32 numBytes)
{
    if (!RwStreamRead(stream, reals, numBytes))
    {
        RWERRORCORE((E_RW_READ));
        return NULL;
    }

    RwMemNative32(reals, numBytes);
    RwMemFloat32ToReal(reals, numBytes);

    return stream;
}

RwStream *RwStreamReadInt32(RwStream *stream, RwInt32 *ints, RwUInt32 numBytes)
{
    if (!RwStreamRead(stream, ints, numBytes))
    {
        RWERRORCORE((E_RW_READ));
        return NULL;
    }

    RwMemNative32(ints, numBytes);

    return stream;
}

#ifdef NONMATCHING
/* Only the frame differs, as in RwStreamFindChunk: the original keeps readType in stream's argument slot (a 0xc frame,
   against cl's 0x10). That it uses ecx again after calling ChunkIsComplex is cl's too, as it has compiled ChunkIsComplex
   by then */
RwStream *RwStreamReadChunkHeaderInfo(RwStream *stream, RwChunkHeaderInfo *chunkHeaderInfo)
{
    RwUInt32 readType, readLength, readVersion, readBuildNum;

    if (!_rwStreamReadChunkHeader(stream, &readType, &readLength, &readVersion, &readBuildNum))
    {
        return NULL;
    }

    chunkHeaderInfo->type = readType;
    chunkHeaderInfo->length = readLength;
    chunkHeaderInfo->version = readVersion;
    chunkHeaderInfo->buildNum = readBuildNum;
    chunkHeaderInfo->isComplex = ChunkIsComplex(chunkHeaderInfo);

    return stream;
}
#endif
