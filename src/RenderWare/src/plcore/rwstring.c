#include <rwcore.h>

#include "babinary.h"
#include "baerr.h"
#include "rwstring.h"

#include <stdio.h>
#include <string.h>

/* The SDK's rwstring.obj (rwcore.lib, stamped 48 build 9044) has the same bytes as the game. Android's rwstring.cpp has
   the string vector and its helpers; the string chunk functions come from the asm */

typedef union RwPtrChar RwPtrChar;

union RwPtrChar
{
    RwChar *ptrChar;
    const RwChar *constptrChar;
};

static const RwChar nullString[] = "";

static int StrICmp(const RwChar *s1, const RwChar *s2)
{
    if (s1 && s2)
    {
        RwChar c1, c2;

        do
        {
            c1 = *s1;
            c2 = *s2;

            if (c1 >= 'A' && c1 <= 'Z')
            {
                c1 = (RwChar)(c1 + ('a' - 'A'));
            }

            if (c2 >= 'A' && c2 <= 'Z')
            {
                c2 = (RwChar)(c2 + ('a' - 'A'));
            }

            if (c1 != c2)
            {
                return c1 - c2;
            }

            s1++;
            s2++;
        } while (c1 && c2);
    }

    return 0;
}

static RwChar *StrUpr(RwChar *s)
{
    if (s)
    {
        RwChar *p;

        for (p = s; *p; p++)
        {
            RwChar c = *p;

            if (c >= 'a' && c <= 'z')
            {
                *p = (RwChar)(c - ('a' - 'A'));
            }
        }
    }

    return s;
}

static RwChar *StrLwr(RwChar *s)
{
    if (s)
    {
        RwChar *p;

        for (p = s; *p; p++)
        {
            RwChar c = *p;

            if (c >= 'A' && c <= 'Z')
            {
                *p = (RwChar)(c + ('a' - 'A'));
            }
        }
    }

    return s;
}

static RwChar *StrChr(const RwChar *s, int c)
{
    RwPtrChar result;
    const RwChar match = (RwChar)c;
    RwChar ch;

    result.ptrChar = NULL;

    do
    {
        ch = *s;

        if (ch == match)
        {
            result.constptrChar = s;
            break;
        }

        s++;
    } while (ch);

    return result.ptrChar;
}

static RwChar *StrRChr(const RwChar *s, int c)
{
    RwPtrChar result;
    const RwChar match = (RwChar)c;
    RwChar ch;

    result.ptrChar = NULL;

    do
    {
        ch = *s;

        if (ch == match)
        {
            result.constptrChar = s;
        }

        s++;
    } while (ch);

    return result.ptrChar;
}

RwBool _rwStringOpen(void)
{
    RWSRCGLOBAL(stringFuncs).vecSprintf = (vecSprintfFunc)sprintf;
    RWSRCGLOBAL(stringFuncs).vecVsprintf = (vecVsprintfFunc)vsprintf;
    RWSRCGLOBAL(stringFuncs).vecStrcpy = (vecStrcpyFunc)strcpy;
    RWSRCGLOBAL(stringFuncs).vecStrncpy = (vecStrncpyFunc)strncpy;
    RWSRCGLOBAL(stringFuncs).vecStrcat = (vecStrcatFunc)strcat;
    RWSRCGLOBAL(stringFuncs).vecStrncat = (vecStrncatFunc)strncat;
    RWSRCGLOBAL(stringFuncs).vecStrrchr = (vecStrrchrFunc)StrRChr;
    RWSRCGLOBAL(stringFuncs).vecStrchr = (vecStrchrFunc)StrChr;
    RWSRCGLOBAL(stringFuncs).vecStrstr = (vecStrstrFunc)strstr;
    RWSRCGLOBAL(stringFuncs).vecStrcmp = (vecStrcmpFunc)strcmp;
    RWSRCGLOBAL(stringFuncs).vecStrncmp = (vecStrncmpFunc)strncmp;
    RWSRCGLOBAL(stringFuncs).vecStricmp = (vecStricmpFunc)StrICmp;
    RWSRCGLOBAL(stringFuncs).vecStrlen = (vecStrlenFunc)strlen;
    RWSRCGLOBAL(stringFuncs).vecStrupr = (vecStruprFunc)StrUpr;
    RWSRCGLOBAL(stringFuncs).vecStrlwr = (vecStrlwrFunc)StrLwr;
    RWSRCGLOBAL(stringFuncs).vecStrtok = (vecStrtokFunc)strtok;
    RWSRCGLOBAL(stringFuncs).vecSscanf = (vecSscanfFunc)sscanf;

    return TRUE;
}

void _rwStringClose(void)
{
}

RwBool _rwStringDestroy(RwChar *string)
{
    RwFree(string);

    return TRUE;
}

RwUInt32 _rwStringStreamGetSize(const RwChar *string)
{
    if (!string)
    {
        string = nullString;
    }

    /* the length with its terminator, padded to a multiple of four */
    return (rwstrlen(string) + 4) & ~3;
}

const RwChar *_rwStringStreamWrite(const RwChar *string, RwStream *stream)
{
    RwUInt32 size;

    if (!string)
    {
        string = nullString;
    }

    size = _rwStringStreamGetSize(string);

    if (!RwStreamWriteChunkHeader(stream, rwID_STRING, size))
    {
        return NULL;
    }

    if (!RwStreamWrite(stream, string, size))
    {
        return NULL;
    }

    return string;
}

#ifdef NONMATCHING
/* VC6 log (rwl2): not the inliner or the allocator. Both readers are inlined (sizes 179 and 213 against a budget of
   1000, total 534), as in the original. The registers differ inside the readers (the original keeps length in ebp and
   nativeString in baseString's slot; VC6 gives them ebx and edi), but the frame comes first. The original's
   frame from the SDK object: length 0, bad-version RwError and the readers' baseString 4, version 0xc, the readers'
   RwErrors 0x10, type 0x18, the readers' buffers 0x1c; VC6's frame has no log stage, so that and the bad-version
   block's place are open (an inlined helper holding the chunk-find loop and its version check would put that error in
   a helper's region, but nothing in Android has one).
   Draft: the SDK's rwstring.obj has the game's bytes. Android's StringStreamRead and UnicodeStringStreamRead, which the
   original inlines, with PC's version check: under VC6 that's the original's size (0x270), but its frame is one slot
   short (0x98 against 0x9c). The original gives the bad version's error structure a slot of its own, shared with the
   reader's baseString, and the readers' errors another; VC6 shares one between all three. It also places the
   bad-version block straight after the loop, before the readers, where VC6 puts it last. Android's switch (sub, not
   cmp), the version test with the arms the other way round and the three locals in any order didn't change that */
static RwChar *StringStreamRead(RwChar *nativeString, RwStream *stream, RwUInt32 length)
{
    char multiByteString[64];
    RwChar *baseString;

    if (!nativeString)
    {
        nativeString = (RwChar *)RwMalloc(length, rwMEMHINTDUR_EVENT | rwID_STRING);
        if (!nativeString)
        {
            RWERRORCORE((E_RW_NOMEM, length));
            return NULL;
        }
    }

    baseString = nativeString;

    while (length > 0)
    {
        RwUInt32 bytesToRead;
        RwUInt32 i;

        bytesToRead = (length > (RwUInt32)sizeof(multiByteString)) ? (RwUInt32)sizeof(multiByteString) : length;

        if (RwStreamRead(stream, multiByteString, bytesToRead) != bytesToRead)
        {
            return NULL;
        }

        length -= bytesToRead;

        for (i = 0; i < bytesToRead; i++)
        {
            nativeString[i] = multiByteString[i];
        }

        nativeString += bytesToRead;
    }

    return baseString;
}

static RwChar *UnicodeStringStreamRead(RwChar *nativeString, RwStream *stream, RwUInt32 length)
{
    RwUInt16 uniCodeString[64];
    RwBool mallocced = FALSE;
    RwChar *baseString;

    if (!nativeString)
    {
        nativeString = (RwChar *)RwMalloc(length, rwMEMHINTDUR_EVENT | rwID_STRING);
        if (!nativeString)
        {
            RWERRORCORE((E_RW_NOMEM, length));
            return NULL;
        }
        mallocced = TRUE;
    }

    baseString = nativeString;

    while (length > 0)
    {
        RwUInt32 bytesToRead;
        RwUInt32 i;
        RwUInt32 CharCount;

        bytesToRead = (length > (RwUInt32)sizeof(uniCodeString)) ? (RwUInt32)sizeof(uniCodeString) : length;

        if (RwStreamRead(stream, uniCodeString, bytesToRead) != bytesToRead)
        {
            if (mallocced)
            {
                RwFree(baseString);
            }
            return NULL;
        }

        length -= bytesToRead;

        CharCount = bytesToRead >> 1;
        for (i = 0; i < CharCount; i++)
        {
            nativeString[i] = (RwChar)uniCodeString[i];
        }

        nativeString += CharCount;
    }

    return baseString;
}

/* (rw8) one result local in the caller with a break per case (235), an else-if chain (same), a switch on the type
   (212), StringStreamRead's buffer test reordered (132) or the NULL test after the malloc arm (same), the helpers'
   loop locals at function level and the caller's declarations split or reordered (all byte-identical) */
RwChar *_rwStringStreamFindAndRead(RwChar *string, RwStream *stream)
{
    RwUInt32 type, length, version;

    while (_rwStreamReadChunkHeader(stream, &type, &length, &version, NULL))
    {
        if (!(version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION))
        {
            RWERRORCORE((E_RW_BADVERSION));
            return NULL;
        }

        if (type == rwID_STRING)
        {
            return StringStreamRead(string, stream, length);
        }

        if (type == rwID_UNICODESTRING)
        {
            return UnicodeStringStreamRead(string, stream, length);
        }

        if (!RwStreamSkip(stream, length))
        {
            return NULL;
        }
    }

    return NULL;
}
#endif
