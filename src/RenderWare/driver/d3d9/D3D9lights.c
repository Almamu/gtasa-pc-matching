#include "d3d9device.h"
#include <rpworld.h>

/* The D3D9 driver's lights (the SDK's world/pipe/p2/d3d9/D3D9lights.c, rpworld.lib's D3D9lights.obj, which has the
   game's bytes). Android's driver is OpenGL, so only RenderWare's names carry over: the names of functions and globals
   here are the SDK object's symbols, and the bodies come from the asm. The SDK's headers don't have the light's plugin
   data, so its name is ours */

/* What the plugin keeps in each RpLight, at D3D9LightOffset */
typedef struct _rpD3D9LightData _rpD3D9LightData;

struct _rpD3D9LightData
{
    RwInt32 index; /* the D3D light index it's set as, -1 while it has none */
    RpD3D9AttenuationParams attenuation;
};

#define D3D9LIGHTDATAFROMLIGHT(light) ((_rpD3D9LightData *)(((RwUInt8 *)(light)) + D3D9LightOffset))

#define D3D9LIGHTS_MEMHINT (rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_WORLDPIPEMODULE)

/* The ambient light, summed from the world's ambient lights (an extern of the SDK object's, defined elsewhere) */
extern RwRGBAReal AmbientSaturated;

/* FAKEMATCH (#967): all static in the SDK's object (zero at start, in .bss). As file statics, cl keeps their values in
   registers across stores through pointers and calls, where the 9044 compiler reloads them as it does an extern's.
   Declared, not defined, as a defined C global would be allocated a second time */
extern D3DLIGHT9 PointLight;
extern D3DLIGHT9 DirectionalLight;
extern RwInt32 D3D9LightOffset;
extern RwUInt32 VideoCardMaxActiveLights;
extern RwInt32 NumLightIndexFree;
extern RwInt32 MaxLightIndexFree;
extern RwInt32 MaxLightIndex;
extern RwInt32 *LightIndexFree;
extern RwInt32 *LightsToEnable;
extern RwUInt32 NumLightsToEnable;
extern RwUInt32 MaxLightsToEnable;
extern RwInt32 *LightsToDisable;
extern RwUInt32 NumLightsToDisable;
extern RwUInt32 MaxLightsToDisable;

/* Gives a light a D3D index if it has none, reusing a freed one first */
#define D3D9LIGHTGETINDEX(lightData)                                                                                   \
    if ((lightData)->index < 0)                                                                                        \
    {                                                                                                                  \
        if (NumLightIndexFree)                                                                                         \
        {                                                                                                              \
            NumLightIndexFree--;                                                                                       \
            (lightData)->index = LightIndexFree[NumLightIndexFree];                                                    \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            (lightData)->index = MaxLightIndex;                                                                        \
            MaxLightIndex++;                                                                                           \
        }                                                                                                              \
    }

/* Adds a light index to the ones _rwD3D9LightsEnable enables, growing the list 8 at a time */
#define D3D9LIGHTADDTOENABLE(lightIndex)                                                                               \
    {                                                                                                                  \
        RwInt32 index = (lightIndex);                                                                                  \
                                                                                                                       \
        if (NumLightsToEnable >= MaxLightsToEnable)                                                                    \
        {                                                                                                              \
            RwUInt32 n = MaxLightsToEnable;                                                                            \
                                                                                                                       \
            MaxLightsToEnable += 8;                                                                                    \
                                                                                                                       \
            if (LightsToEnable == NULL)                                                                                \
            {                                                                                                          \
                LightsToEnable = (RwInt32 *)RwMalloc(MaxLightsToEnable * sizeof(RwInt32), D3D9LIGHTS_MEMHINT);         \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                LightsToEnable = (RwInt32 *)RwRealloc(LightsToEnable, MaxLightsToEnable * sizeof(RwInt32),             \
                                                      D3D9LIGHTS_MEMHINT);                                             \
            }                                                                                                          \
                                                                                                                       \
            while (n < MaxLightsToEnable)                                                                              \
            {                                                                                                          \
                LightsToEnable[n++] = 0;                                                                               \
            }                                                                                                          \
        }                                                                                                              \
                                                                                                                       \
        LightsToEnable[NumLightsToEnable] = index;                                                                     \
        NumLightsToEnable++;                                                                                           \
    }

static void *_rpD3D9LightConstructor(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
static void *_rpD3D9LightDestructor(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject);
static void *_rpD3D9LightCopy(void *dstObject, const void *srcObject, RwInt32 offsetInObject, RwInt32 sizeInObject);

RwBool
_rpD3D9LightPluginAttach(void)
{
    D3D9LightOffset = RpLightRegisterPlugin(sizeof(_rpD3D9LightData), rwID_LIGHTMODULE, _rpD3D9LightConstructor,
                                            _rpD3D9LightDestructor, _rpD3D9LightCopy);

    return (D3D9LightOffset >= 0);
}

static void *
_rpD3D9LightConstructor(void *object, RwInt32 offsetInObject __RWUNUSED__, RwInt32 sizeInObject __RWUNUSED__)
{
    if (object)
    {
        _rpD3D9LightData *lightData = D3D9LIGHTDATAFROMLIGHT(object);

        lightData->index = -1;
        lightData->attenuation.constant = 1.0f;
        lightData->attenuation.linear = 0.0f;
        lightData->attenuation.quadratic = 5.0f;

        return object;
    }

    return NULL;
}

/* Draft, kept compiled as _rpD3D9LightPluginAttach takes its address: register allocation. The original keeps object in esi,
   0 in ebx and the light's data in edi, and pushes edi before the test of object, where cl has object in ebx, 0 in edi and
   the data in esi; the rest is the same. Declaring lightData at the top changed nothing */
static void *
_rpD3D9LightDestructor(void *object, RwInt32 offsetInObject __RWUNUSED__, RwInt32 sizeInObject __RWUNUSED__)
{
    _rpD3D9LightData *lightData;

    if (object)
    {
        lightData = D3D9LIGHTDATAFROMLIGHT(object);

        if (lightData->index >= 0)
        {
            if (NumLightIndexFree >= MaxLightIndex - 1)
            {
                /* Every index is free again */
                NumLightIndexFree = 0;
                MaxLightIndexFree = 0;
                MaxLightIndex = 0;

                if (LightIndexFree)
                {
                    RwFree(LightIndexFree);
                    LightIndexFree = NULL;
                }

                return object;
            }
            else
            {
                if (NumLightIndexFree >= MaxLightIndexFree)
                {
                    MaxLightIndexFree += 256;

                    if (LightIndexFree == NULL)
                    {
                        LightIndexFree = (RwInt32 *)RwMalloc(MaxLightIndexFree * sizeof(RwInt32), D3D9LIGHTS_MEMHINT);
                    }
                    else
                    {
                        LightIndexFree = (RwInt32 *)RwRealloc(LightIndexFree, MaxLightIndexFree * sizeof(RwInt32),
                                                              D3D9LIGHTS_MEMHINT);
                    }
                }

                LightIndexFree[NumLightIndexFree] = lightData->index;
                NumLightIndexFree++;
            }
        }
    }

    return object;
}

static void *
_rpD3D9LightCopy(void *dstObject, const void *srcObject, RwInt32 offsetInObject __RWUNUSED__,
                 RwInt32 sizeInObject __RWUNUSED__)
{
    if (srcObject && dstObject)
    {
        *D3D9LIGHTDATAFROMLIGHT(dstObject) = *D3D9LIGHTDATAFROMLIGHT(srcObject);
    }

    return dstObject;
}

void
RpD3D9LightSetAttenuationParams(RpLight *light, const RpD3D9AttenuationParams *params)
{
    D3D9LIGHTDATAFROMLIGHT(light)->attenuation = *params;
}

void
RpD3D9LightGetAttenuationParams(const RpLight *light, RpD3D9AttenuationParams *params)
{
    *params = D3D9LIGHTDATAFROMLIGHT(light)->attenuation;
}

RwBool
_rwD3D9LightsOpen(void)
{
    if (LightIndexFree)
    {
        RwFree(LightIndexFree);
        LightIndexFree = NULL;
    }

    NumLightIndexFree = 0;
    MaxLightIndexFree = 0;
    MaxLightIndex = 0;

    if (LightsToEnable)
    {
        RwFree(LightsToEnable);
        LightsToEnable = NULL;
    }

    NumLightsToEnable = 0;
    MaxLightsToEnable = 0;

    if (LightsToDisable)
    {
        RwFree(LightsToDisable);
        LightsToDisable = NULL;
    }

    NumLightsToDisable = 0;
    MaxLightsToDisable = 0;

    VideoCardMaxActiveLights = ((const D3DCAPS9 *)RwD3D9GetCaps())->MaxActiveLights;
    if (VideoCardMaxActiveLights == 0)
    {
        VideoCardMaxActiveLights = 0xffffffff;
    }

    AmbientSaturated.red = 0.0f;
    AmbientSaturated.green = 0.0f;
    AmbientSaturated.blue = 0.0f;
    AmbientSaturated.alpha = 1.0f;

    DirectionalLight.Type = D3DLIGHT_DIRECTIONAL;
    DirectionalLight.Diffuse.r = 0.0f;
    DirectionalLight.Diffuse.g = 0.0f;
    DirectionalLight.Diffuse.b = 0.0f;
    DirectionalLight.Diffuse.a = 1.0f;
    DirectionalLight.Direction.x = 0.0f;
    DirectionalLight.Direction.y = 0.0f;
    DirectionalLight.Direction.z = 0.0f;
    DirectionalLight.Specular.r = 0.0f;
    DirectionalLight.Specular.g = 0.0f;
    DirectionalLight.Specular.b = 0.0f;
    DirectionalLight.Specular.a = 1.0f;
    DirectionalLight.Ambient.r = 0.0f;
    DirectionalLight.Ambient.g = 0.0f;
    DirectionalLight.Ambient.b = 0.0f;
    DirectionalLight.Ambient.a = 1.0f;
    DirectionalLight.Position.x = 0.0f;
    DirectionalLight.Position.y = 0.0f;
    DirectionalLight.Position.z = 0.0f;
    DirectionalLight.Range = 0.0f;
    DirectionalLight.Falloff = 0.0f;
    DirectionalLight.Attenuation0 = 0.0f;
    DirectionalLight.Attenuation1 = 0.0f;
    DirectionalLight.Attenuation2 = 0.0f;
    DirectionalLight.Theta = 0.0f;
    DirectionalLight.Phi = 0.0f;

    PointLight.Diffuse.r = 0.0f;
    PointLight.Diffuse.g = 0.0f;
    PointLight.Diffuse.b = 0.0f;
    PointLight.Diffuse.a = 1.0f;
    PointLight.Specular.r = 0.0f;
    PointLight.Specular.g = 0.0f;
    PointLight.Specular.b = 0.0f;
    PointLight.Specular.a = 1.0f;
    PointLight.Ambient.r = 0.0f;
    PointLight.Ambient.g = 0.0f;
    PointLight.Ambient.b = 0.0f;
    PointLight.Ambient.a = 1.0f;
    PointLight.Falloff = 1.0f;

    return TRUE;
}

void
_rwD3D9LightsClose(void)
{
    if (LightIndexFree)
    {
        RwFree(LightIndexFree);
        LightIndexFree = NULL;
    }

    NumLightIndexFree = 0;
    MaxLightIndexFree = 0;
    MaxLightIndex = 0;

    if (LightsToEnable)
    {
        RwFree(LightsToEnable);
        LightsToEnable = NULL;
    }

    NumLightsToEnable = 0;
    MaxLightsToEnable = 0;

    if (LightsToDisable)
    {
        RwFree(LightsToDisable);
        LightsToDisable = NULL;
    }

    NumLightsToDisable = 0;
    MaxLightsToDisable = 0;
}

/* Draft, kept compiled as _rwD3D9LightsGlobalEnable inlines it: the original saves edi on entry, where cl only pushes it
   around the growing of LightsToEnable, which also moves the push of the memory hint and the pop of edi; the rest is the
   same. FAKEMATCH (#LIGHTS): __forceinline, as the SDK's compiler inlines it into _rwD3D9LightsGlobalEnable, which
   comes first in its object, and cl only does that with __forceinline and the definition ahead of its caller */
__forceinline RwBool
_rwD3D9LightDirectionalEnable(RpLight *light)
{
    _rpD3D9LightData *lightData = D3D9LIGHTDATAFROMLIGHT(light);
    const RwV3d *at;

    D3D9LIGHTGETINDEX(lightData);

    DirectionalLight.Diffuse.r = light->color.red;
    DirectionalLight.Diffuse.g = light->color.green;
    DirectionalLight.Diffuse.b = light->color.blue;

    at = RwMatrixGetAt(RwFrameGetLTM(RpLightGetFrame(light)));

    DirectionalLight.Direction.x = at->x;
    DirectionalLight.Direction.y = at->y;
    DirectionalLight.Direction.z = at->z;

    RwD3D9SetLight(lightData->index, &DirectionalLight);

    D3D9LIGHTADDTOENABLE(lightData->index);

    return TRUE;
}

RwBool
_rwD3D9LightsGlobalEnable(RpLightFlag flags)
{
    RpWorld *world;
    RwLLLink *cur, *end;
    RwBool lighting = FALSE;

    AmbientSaturated.red = 0.0f;
    AmbientSaturated.green = 0.0f;
    AmbientSaturated.blue = 0.0f;
    AmbientSaturated.alpha = 1.0f;

    world = (RpWorld *)RWSRCGLOBAL(curWorld);

    cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
    end = rwLinkListGetTerminator(&world->directionalLightList);
    while (cur != end)
    {
        RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

        /* NB light may actually be a dummyTie from a enclosing ForAll */
        if (light && (rwObjectTestFlags(light, flags)))
        {
            if (RpLightGetType(light) == rpLIGHTDIRECTIONAL)
            {
                _rwD3D9LightDirectionalEnable(light);
            }
            else
            {
                AmbientSaturated.red += light->color.red;
                AmbientSaturated.green += light->color.green;
                AmbientSaturated.blue += light->color.blue;
            }

            lighting = TRUE;
        }

        cur = rwLLLinkGetNext(cur);
    }

    if (lighting)
    {
        RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_AMBIENT, 0);
    }

    return lighting;
}

RwBool
_rwD3D9LightLocalEnable(RpLight *light)
{
    _rpD3D9LightData *lightData = D3D9LIGHTDATAFROMLIGHT(light);
    const RwMatrix *ltm;
    RwReal radius;

    D3D9LIGHTGETINDEX(lightData);

    PointLight.Diffuse.r = light->color.red;
    PointLight.Diffuse.g = light->color.green;
    PointLight.Diffuse.b = light->color.blue;

    ltm = RwFrameGetLTM(RpLightGetFrame(light));

    PointLight.Position.x = ltm->pos.x;
    PointLight.Position.y = ltm->pos.y;
    PointLight.Position.z = ltm->pos.z;

    radius = light->radius;
    PointLight.Range = radius;

    if (radius != 0.0f)
    {
        RwUInt32 type;

        PointLight.Attenuation0 = lightData->attenuation.constant;
        PointLight.Attenuation1 = lightData->attenuation.linear / radius;
        PointLight.Attenuation2 = lightData->attenuation.quadratic / (radius * radius);

        type = RpLightGetType(light);
        if (type == rpLIGHTPOINT)
        {
            PointLight.Type = D3DLIGHT_POINT;
            PointLight.Direction.x = 0.0f;
            PointLight.Direction.y = 0.0f;
            PointLight.Direction.z = 0.0f;
            PointLight.Theta = 0.0f;
            PointLight.Phi = 0.0f;
        }
        else if (type == rpLIGHTSPOT)
        {
            RwReal angle;

            PointLight.Type = D3DLIGHT_SPOT;
            PointLight.Direction.x = ltm->at.x;
            PointLight.Direction.y = ltm->at.y;
            PointLight.Direction.z = ltm->at.z;

            angle = RpLightGetConeAngle(light) * 2.0f;
            if (angle < rwPI)
            {
                PointLight.Theta = angle;
            }
            else
            {
                PointLight.Theta = angle - 0.001f;
            }
            PointLight.Phi = angle;
        }
        else if (type == rpLIGHTSPOTSOFT)
        {
            PointLight.Type = D3DLIGHT_SPOT;
            PointLight.Direction.x = ltm->at.x;
            PointLight.Direction.y = ltm->at.y;
            PointLight.Direction.z = ltm->at.z;
            PointLight.Theta = 0.0f;
            PointLight.Phi = RpLightGetConeAngle(light) * 2.0f;
        }
        else
        {
            return FALSE;
        }

        RwD3D9SetLight(lightData->index, &PointLight);

        D3D9LIGHTADDTOENABLE(lightData->index);

        return TRUE;
    }

    return FALSE;
}

void
_rwD3D9LightsEnable(RwBool enable, RwUInt32 type __RWUNUSED__)
{
    if (enable)
    {
        RwUInt32 n;

        if (NumLightsToEnable > VideoCardMaxActiveLights)
        {
            NumLightsToEnable = VideoCardMaxActiveLights;
        }

        /* Disable the lights that were on and aren't any more. FAKEMATCH (#LIGHTS): the 9044 compiler tests a for loop's
           first n < NumLightsToDisable as != 0 (je), where cl keeps jbe; the if and do-while give the same code */
        if (NumLightsToDisable)
        {
            n = 0;
            do
            {
                const RwInt32 index = LightsToDisable[n];
                RwUInt32 i;

                for (i = 0; i < NumLightsToEnable; i++)
                {
                    if (LightsToEnable[i] == index)
                    {
                        break;
                    }
                }

                if (i >= NumLightsToEnable)
                {
                    RwD3D9EnableLight(index, FALSE);
                }
            } while (++n < NumLightsToDisable);
        }

        if (NumLightsToEnable)
        {
            RwInt32 *lights;
            RwUInt32 maxLights;

            for (n = 0; n < NumLightsToEnable; n++)
            {
                RwD3D9EnableLight(LightsToEnable[n], TRUE);
            }

            /* What's on now is what to disable next time */
            lights = LightsToDisable;
            LightsToDisable = LightsToEnable;
            LightsToEnable = lights;

            maxLights = MaxLightsToDisable;
            MaxLightsToDisable = MaxLightsToEnable;
            MaxLightsToEnable = maxLights;

            NumLightsToDisable = NumLightsToEnable;
        }
        else
        {
            NumLightsToDisable = 0;
        }

        NumLightsToEnable = 0;

        RwD3D9SetRenderState(D3DRS_LIGHTING, TRUE);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);
    }
}
