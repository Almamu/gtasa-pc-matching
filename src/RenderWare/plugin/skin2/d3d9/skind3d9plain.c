#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>

#include "../skin.h"

/* The skin plugin's plain D3D9 pipeline (the SDK's plugin/skin2/d3d9/skind3d9plain.obj in rpskin.lib, which has the
   game's bytes). Android's skinmbrmatfx.cpp is its OpenGL driver's, so only the names and signatures come from it, and
   the bodies come from the asm. */

/* skind3d9pipesshared.obj */
extern RxPipeline *_rpSkinD3D9CreatePlainPipe(void);

RwBool _rpSkinPipelinesCreate(RwUInt32 pipes)
{
    RwBool result = TRUE;

    if (pipes & rpSKINPIPELINESKINGENERIC)
    {
        RxPipeline *pipe;

        pipe = _rpSkinD3D9CreatePlainPipe();

        if (!pipe)
            result = FALSE;

        _rpSkinGlobals.platform.pipelines[rpSKIND3D9PIPELINEGENERIC - 1] = pipe;
    }

    return result;
}

RpAtomic *_rpSkinPipelinesAttach(RpAtomic *atomic, RpSkinType type)
{
    RpAtomicSetPipeline(atomic, _rpSkinGlobals.platform.pipelines[rpSKIND3D9PIPELINEGENERIC - 1]);

    return atomic;
}
