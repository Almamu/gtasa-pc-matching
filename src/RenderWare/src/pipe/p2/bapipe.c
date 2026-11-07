#include "bapipe.h"

/* config/functions.csv files these four (807c40-807c8f) under babinfrm.cpp (#374), but the SDK's bapipe.obj
 * (rwcore.lib) has them, as Android's bapipe.cpp does */

RwInt32 _rxPipelineGlobalsOffset = 0;

void *_rwRenderPipelineOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    _rxPipelineGlobalsOffset = offset;

    if (!_rxPipelineOpen())
    {
        return NULL;
    }

    return instance;
}

void *_rwRenderPipelineClose(void *instance, RwInt32 offset, RwInt32 size)
{
    _rxPipelineClose();

    return instance;
}

RwBool _rwPipeAttach(void)
{
    return TRUE;
}

void _rwPipeInitForCamera(const RwCamera *camera)
{
}
