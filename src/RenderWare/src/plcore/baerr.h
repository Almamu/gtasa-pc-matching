#pragma once

#include <rwcore.h>

typedef struct rwErrorGlobals rwErrorGlobals;

struct rwErrorGlobals
{
    RwError errorCode;
};

/* As the SDK's RWERROR (rpdbgerr.h), for the error sites that set the core plugin's ID (Android's name) */
#define RWERRORCORE(ecode)                                  \
    do                                                      \
    {                                                       \
        RwError _rwErrorCode;                               \
                                                            \
        _rwErrorCode.pluginID = rwID_COREPLUGIN;            \
        _rwErrorCode.errorCode = _rwerror ecode;            \
                                                            \
        RwErrorSet(&_rwErrorCode);                          \
    }                                                       \
    while (0)

/* functions (defined in baerr.c) */
void *_rwErrorOpen(void *instance, RwInt32 offset, RwInt32 size);

void *_rwErrorClose(void *instance, RwInt32 offset, RwInt32 size);
