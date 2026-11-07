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
/* Draft: the SDK's rwstring.obj has the game's bytes, and the code is the same, but its compiler gives the frame one more
   slot (0x9c against 0x94..0x98, with the length, the result and the error structure each on their own) and places the
   bad-version error block straight after the loop, before the two string readers, where cl 13 puts it last */
#define rwSTRINGBUFFERSIZE 64

static RwChar *StringStreamReadAscii(RwChar *string, RwStream *stream, RwUInt32 length)
{
    RwChar buffer[rwSTRINGBUFFERSIZE];
    RwChar *result = string;
    RwChar *dst;

    if (!result)
    {
        result = (RwChar *)RwMalloc(length, rwMEMHINTDUR_EVENT | rwID_STRING);
        if (!result)
        {
            RWERRORCORE((E_RW_NOMEM, length));
            return NULL;
        }
    }

    dst = result;
    while (length > 0)
    {
        RwUInt32 size = length > rwSTRINGBUFFERSIZE ? rwSTRINGBUFFERSIZE : length;
        RwUInt32 i;

        if (RwStreamRead(stream, buffer, size) != size)
        {
            return NULL;
        }

        length -= size;
        for (i = 0; i < size; i++)
        {
            dst[i] = buffer[i];
        }
        dst += size;
    }

    return result;
}

static RwChar *StringStreamReadUnicode(RwChar *string, RwStream *stream, RwUInt32 length)
{
    RwUInt16 buffer[rwSTRINGBUFFERSIZE];
    RwBool allocated = FALSE;
    RwChar *result = string;
    RwChar *dst;

    if (!result)
    {
        result = (RwChar *)RwMalloc(length, rwMEMHINTDUR_EVENT | rwID_STRING);
        if (!result)
        {
            RWERRORCORE((E_RW_NOMEM, length));
            return NULL;
        }
        allocated = TRUE;
    }

    dst = result;
    while (length > 0)
    {
        RwUInt32 size = length > sizeof(buffer) ? sizeof(buffer) : length;
        RwUInt32 i;

        if (RwStreamRead(stream, buffer, size) != size)
        {
            if (allocated)
            {
                RwFree(result);
            }
            return NULL;
        }

        length -= size;
        size >>= 1;
        for (i = 0; i < size; i++)
        {
            dst[i] = (RwChar)buffer[i];
        }
        dst += size;
    }

    return result;
}

RwChar *_rwStringStreamFindAndRead(RwChar *string, RwStream *stream)
{
    RwUInt32 type;
    RwUInt32 length;
    RwUInt32 version;

    while (_rwStreamReadChunkHeader(stream, &type, &length, &version, NULL))
    {
        if (!(version >= rwLIBRARYBASEVERSION && version <= rwLIBRARYCURRENTVERSION))
        {
            RWERRORCORE((E_RW_BADVERSION));
            return NULL;
        }

        if (type == rwID_STRING)
        {
            return StringStreamReadAscii(string, stream, length);
        }

        if (type == rwID_UNICODESTRING)
        {
            return StringStreamReadUnicode(string, stream, length);
        }

        if (!RwStreamSkip(stream, length))
        {
            return NULL;
        }
    }

    return NULL;
}
#endif
