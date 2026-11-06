#include "baerr.h"

#define RWERRORGLOBAL(var) (RWPLUGINOFFSET(rwErrorGlobals, RwEngineInstance, errorModule.globalsOffset)->var)

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwModuleInfo errorModule;

void *_rwErrorOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    errorModule.globalsOffset = offset;
    errorModule.numInstances++;

    RWERRORGLOBAL(errorCode.pluginID) = 0;
    RWERRORGLOBAL(errorCode.errorCode) = E_RW_NOERROR;

    return instance;
}

void *_rwErrorClose(void *instance, RwInt32 offset, RwInt32 size)
{
    errorModule.numInstances--;

    return instance;
}
