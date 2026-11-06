#include <rwcore.h>
#include <rpworld.h>

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
RwModuleInfo binWorldModule;

void *_rpBinaryWorldClose(void *instance, RwInt32 offset, RwInt32 size)
{
    binWorldModule.numInstances--;

    return instance;
}

/* PC's doesn't store globalsOffset, as Android's does (the SDK's babinwor.obj has the game's bytes) */
void *_rpBinaryWorldOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    binWorldModule.numInstances++;

    return instance;
}
