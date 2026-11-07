// Partial: declarations are added as decompiled units need them.
#pragma once

#include <rwcore.h>

#include "../Core/dma.h"
#include "../Maths/Vector.h"

struct PPTriPlant
{
    CVector V1;
    CVector V2;
    CVector V3;
    CVector center;
    uint16 model_id;
    uint16 num_plants;
    RwV2d scale;
    RwTexture *texture_ptr;
    RwRGBA color;
    uint8 intensity;
    uint8 intensity_var;
    float seed;
    float scale_var_xy;
    float scale_var_z;
    float wind_bend_scale;
    float wind_bend_var;
};
