#include "d3d9rendst.h"
#include "d3d9raster.h"

#include <string.h>

/* The D3D9 driver's render state cache (the SDK's driver/d3d9/d3d9rendst.obj in rwcore.lib, stamped 48 build 9044, which
   has the game's bytes). Android's driver is OpenGL, so only RenderWare's names carry over: the names of functions and
   globals here are the SDK object's symbols, and the bodies come from the asm. The types of the caches have no name in
   the SDK, so theirs are ours, and the fields of _RwD3D9StateCache are named after the render state each one keeps */

#define MAX_RENDERSTATE_CACHED 210 /* D3DRS_BLENDOPALPHA + 1 */
#define MAX_TEXTURESTAGESTATE_CACHED 33 /* D3DTSS_CONSTANT + 1 */
#define MAX_SAMPLERSTATE_CACHED 14 /* D3DSAMP_DMAPOFFSET + 1 */

/* A float's bits, as D3D takes them in a DWORD render state */
#define FLOATASDWORD(f) (*(const RwUInt32 *)&(f))

/* A render state the cache knows has changed: it's sent at the next flush without comparing it with the cached one */
#define RENDERSTATESETCHANGED(state, newValue) \
    do \
    { \
        RenderStateCache[state].value = (newValue); \
        if (!RenderStateCache[state].changed) \
        { \
            RenderStateCache[state].changed = TRUE; \
            RenderStateChanges[NumRenderStateChanges++] = (state); \
        } \
    } while (0)

/* A sampler state sent at once, without comparing it with the cached one */
#define SAMPLERSTATESET(stage, type, newValue) \
    do \
    { \
        SamplerStageStateD3D[stage][type] = (newValue); \
        IDirect3DDevice9_SetSamplerState(_RwD3DDevice, (stage), (type), (newValue)); \
    } while (0)

typedef struct _rwD3D9StateCacheEntry _rwD3D9StateCacheEntry;

struct _rwD3D9StateCacheEntry
{
    RwUInt32 value;
    RwBool changed;
};

typedef struct _rwD3D9TextureStageStateChange _rwD3D9TextureStageStateChange;

struct _rwD3D9TextureStageStateChange
{
    RwUInt32 stage;
    RwUInt32 type;
};

/* RenderWare's state, as last set through RwRenderStateSet (unk_c9a4c0, 0x118 bytes) */
typedef struct _rwD3D9StageCache _rwD3D9StageCache;

struct _rwD3D9StageCache
{
    RwRaster *curTexRaster;
    RwTextureAddressMode texAddressU;
    RwTextureAddressMode texAddressV;
    RwTextureFilterMode filterMode;
    RwUInt32 borderColor;
    RwInt32 maxAnisotropy;
};

typedef struct _rwD3D9RenderStateCache _rwD3D9RenderStateCache;

struct _rwD3D9RenderStateCache
{
    RwBool zWriteEnable;
    RwBool zTestEnable;
    RwBool stencilEnable;
    RwStencilOperation stencilFail;
    RwStencilOperation stencilZFail;
    RwStencilOperation stencilPass;
    RwStencilFunction stencilFunction;
    RwInt32 stencilRef;
    RwInt32 stencilMask;
    RwInt32 stencilWriteMask;
    RwBool vertexAlphaBlendEnable;
    RwBool textureAlphaBlendEnable;
    RwCullMode cullMode;
    RwBool fogEnable;
    RwFogType fogType;
    RwReal fogDensity;
    RwUInt32 fogColor;
    RwShadeMode shadeMode;
    _rwD3D9StageCache stage[RWD3D9_MAX_TEXTURE_STAGES];
    RwBlendFunction srcBlend;
    RwBlendFunction dstBlend;
    RwAlphaTestFunction alphaTestFunction;
    RwBool alphaTestEnable;
};

/* RenderWare's values as D3D's */
static const D3DSHADEMODE _RwD3D9ShadeModeConvTable[] = {
    (D3DSHADEMODE)0, D3DSHADE_FLAT, D3DSHADE_GOURAUD,
};

static const D3DFOGMODE _RwD3D9FogConvTable[] = {
    D3DFOG_NONE, D3DFOG_LINEAR, D3DFOG_EXP, D3DFOG_EXP2,
};

static const D3DBLEND _RwD3D9BlendConvTable[] = {
    (D3DBLEND)0, D3DBLEND_ZERO, D3DBLEND_ONE, D3DBLEND_SRCCOLOR, D3DBLEND_INVSRCCOLOR, D3DBLEND_SRCALPHA,
    D3DBLEND_INVSRCALPHA, D3DBLEND_DESTALPHA, D3DBLEND_INVDESTALPHA, D3DBLEND_DESTCOLOR, D3DBLEND_INVDESTCOLOR,
    D3DBLEND_SRCALPHASAT,
};

static const D3DTEXTUREADDRESS _RwD3D9AddressConvTable[] = {
    (D3DTEXTUREADDRESS)0, D3DTADDRESS_WRAP, D3DTADDRESS_MIRROR, D3DTADDRESS_CLAMP, D3DTADDRESS_BORDER,
};

/* Per RwTextureFilterMode (and 7 for anisotropic), the minification and magnification filter and the mipmap one */
static const struct
{
    D3DTEXTUREFILTERTYPE minmag;
    D3DTEXTUREFILTERTYPE mip;
} _RwD3D9FilterModeConvTable[] = {
    { D3DTEXF_NONE, D3DTEXF_NONE },
    { D3DTEXF_POINT, D3DTEXF_NONE },
    { D3DTEXF_LINEAR, D3DTEXF_NONE },
    { D3DTEXF_POINT, D3DTEXF_POINT },
    { D3DTEXF_LINEAR, D3DTEXF_POINT },
    { D3DTEXF_POINT, D3DTEXF_LINEAR },
    { D3DTEXF_LINEAR, D3DTEXF_LINEAR },
    { D3DTEXF_ANISOTROPIC, D3DTEXF_LINEAR },
};

static const D3DCULL _RwD3D9CullModeConvTable[] = {
    (D3DCULL)0, D3DCULL_NONE, D3DCULL_CW, D3DCULL_CCW,
};

static const D3DSTENCILOP _RwD3D9StencilOpConvTable[] = {
    (D3DSTENCILOP)0, D3DSTENCILOP_KEEP, D3DSTENCILOP_ZERO, D3DSTENCILOP_REPLACE, D3DSTENCILOP_INCRSAT,
    D3DSTENCILOP_DECRSAT, D3DSTENCILOP_INVERT, D3DSTENCILOP_INCR, D3DSTENCILOP_DECR,
};

static const D3DCMPFUNC _RwD3D9CmpFuncConvTable[] = {
    (D3DCMPFUNC)0, D3DCMP_NEVER, D3DCMP_LESS, D3DCMP_EQUAL, D3DCMP_LESSEQUAL, D3DCMP_GREATER, D3DCMP_NOTEQUAL,
    D3DCMP_GREATEREQUAL, D3DCMP_ALWAYS,
};

/* The ambient light, saturated, as the world plugin's lighting leaves it */
extern RwRGBAReal AmbientSaturated;

static _rwD3D9StateCacheEntry TextureStageStateCache[RWD3D9_MAX_TEXTURE_STAGES][MAX_TEXTURESTAGESTATE_CACHED];
static RwUInt32 SamplerStageStateD3D[RWD3D9_MAX_TEXTURE_STAGES][MAX_SAMPLERSTATE_CACHED];
static D3DMATERIAL9 LastMaterial;
static D3DRENDERSTATETYPE RenderStateChanges[MAX_RENDERSTATE_CACHED];
static RwUInt32 RenderStateD3D[MAX_RENDERSTATE_CACHED];
static _rwD3D9StateCacheEntry RenderStateCache[MAX_RENDERSTATE_CACHED];
static RwUInt32 TextureStageStateD3D[RWD3D9_MAX_TEXTURE_STAGES][MAX_TEXTURESTAGESTATE_CACHED];
static _rwD3D9TextureStageStateChange
    TextureStageStateChanges[RWD3D9_MAX_TEXTURE_STAGES * MAX_TEXTURESTAGESTATE_CACHED];
static _rwD3D9RenderStateCache _RwD3D9StateCache;
static RwRGBAReal LastMaterialAmbientSaturated;
static RwInt32 D3D9AnisotTextureOffset;
static RwUInt32 NumRenderStateChanges;
static RwUInt32 NumTextureStageStateChanges;
static RwUInt32 LastMaterialFlags;
static RwUInt32 LastMaterialColor;
static RwReal LastMaterialDiffuse;
static RwReal LastMaterialAmbient;

void
_rwD3D9RenderStateFlushCache(void)
{
    RwUInt32 n;

    if (NumRenderStateChanges)
    {
        n = 0;

        do
        {
            const D3DRENDERSTATETYPE state = RenderStateChanges[n];
            const RwUInt32 newValue = RenderStateCache[state].value;

            RenderStateCache[state].changed = FALSE;

            if (RenderStateD3D[state] != newValue)
            {
                RenderStateD3D[state] = newValue;

                IDirect3DDevice9_SetRenderState(_RwD3DDevice, state, newValue);
            }

            n++;
        }
        while (n < NumRenderStateChanges);

        NumRenderStateChanges = 0;
    }

    if (NumTextureStageStateChanges)
    {
        n = 0;

        do
        {
            const RwUInt32 stage = TextureStageStateChanges[n].stage;
            const RwUInt32 type = TextureStageStateChanges[n].type;
            const RwUInt32 newValue = TextureStageStateCache[stage][type].value;

            TextureStageStateCache[stage][type].changed = FALSE;

            if (TextureStageStateD3D[stage][type] != newValue)
            {
                TextureStageStateD3D[stage][type] = newValue;

                IDirect3DDevice9_SetTextureStageState(_RwD3DDevice, stage, type, newValue);
            }

            n++;
        }
        while (n < NumTextureStageStateChanges);

        NumTextureStageStateChanges = 0;
    }
}

void
RwD3D9SetRenderState(RwUInt32 state, RwUInt32 value)
{
    if (RenderStateCache[state].value != value)
    {
        RenderStateCache[state].value = value;

        if (!RenderStateCache[state].changed)
        {
            RenderStateCache[state].changed = TRUE;
            RenderStateChanges[NumRenderStateChanges++] = state;
        }
    }
}

void
RwD3D9GetRenderState(RwUInt32 state, void *value)
{
    *(RwUInt32 *)value = RenderStateCache[state].value;
}

void
RwD3D9SetTextureStageState(RwUInt32 stage, RwUInt32 type, RwUInt32 value)
{
    if (TextureStageStateCache[stage][type].value != value)
    {
        TextureStageStateCache[stage][type].value = value;

        if (!TextureStageStateCache[stage][type].changed)
        {
            TextureStageStateCache[stage][type].changed = TRUE;
            TextureStageStateChanges[NumTextureStageStateChanges].stage = stage;
            TextureStageStateChanges[NumTextureStageStateChanges].type = type;
            NumTextureStageStateChanges++;
        }
    }
}

void
RwD3D9GetTextureStageState(RwUInt32 stage, RwUInt32 type, void *value)
{
    *(RwUInt32 *)value = TextureStageStateCache[stage][type].value;
}

void
RwD3D9SetSamplerState(RwUInt32 stage, RwUInt32 type, RwUInt32 value)
{
    if (SamplerStageStateD3D[stage][type] != value)
    {
        SamplerStageStateD3D[stage][type] = value;

        IDirect3DDevice9_SetSamplerState(_RwD3DDevice, stage, type, value);
    }
}

void
RwD3D9GetSamplerState(RwUInt32 stage, RwUInt32 type, void *value)
{
    *(RwUInt32 *)value = SamplerStageStateD3D[stage][type];
}

RwBool
RwD3D9SetMaterial(const void *material)
{
    const RwUInt32 *current = (const RwUInt32 *)material;
    const RwUInt32 *last = (const RwUInt32 *)&LastMaterial;
    RwUInt32 n = sizeof(D3DMATERIAL9) / sizeof(RwUInt32);

    do
    {
        if (*last != *current)
        {
            LastMaterial = *(const D3DMATERIAL9 *)material;

            LastMaterialFlags = 0;

            return SUCCEEDED(IDirect3DDevice9_SetMaterial(_RwD3DDevice, (const D3DMATERIAL9 *)material));
        }

        current++;
        last++;
    }
    while (--n);

    return TRUE;
}

RwBool
RwD3D9SetClipPlane(RwUInt32 index, const RwV4d *plane)
{
    return SUCCEEDED(IDirect3DDevice9_SetClipPlane(_RwD3DDevice, index, (const float *)plane));
}

RwBool
RwD3D9SetSurfaceProperties(const RwSurfaceProperties *surfaceProps, const RwRGBA *color, RwUInt32 flags)
{
    static D3DMATERIAL9 material = {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        0.0f
    };

    flags &= (rxGEOMETRY_PRELIT | rxGEOMETRY_MODULATE);

    if (FLOATASDWORD(LastMaterialDiffuse) == FLOATASDWORD(surfaceProps->diffuse) &&
        FLOATASDWORD(LastMaterialAmbient) == FLOATASDWORD(surfaceProps->ambient) &&
        LastMaterialColor == *(const RwUInt32 *)color &&
        LastMaterialFlags == flags &&
        FLOATASDWORD(LastMaterialAmbientSaturated.red) == FLOATASDWORD(AmbientSaturated.red) &&
        FLOATASDWORD(LastMaterialAmbientSaturated.green) == FLOATASDWORD(AmbientSaturated.green) &&
        FLOATASDWORD(LastMaterialAmbientSaturated.blue) == FLOATASDWORD(AmbientSaturated.blue))
    {
        return TRUE;
    }

    LastMaterialDiffuse = surfaceProps->diffuse;
    LastMaterialAmbient = surfaceProps->ambient;
    LastMaterialColor = *(const RwUInt32 *)color;
    LastMaterialAmbientSaturated.red = AmbientSaturated.red;
    LastMaterialAmbientSaturated.green = AmbientSaturated.green;
    LastMaterialFlags = flags;
    LastMaterialAmbientSaturated.blue = AmbientSaturated.blue;

    if ((flags & rxGEOMETRY_MODULATE) && *(const RwUInt32 *)color != 0xffffffff)
    {
        RwReal diffuse = surfaceProps->diffuse * (1.0f / 255.0f);
        RwReal ambient;

        material.Diffuse.r = color->red * diffuse;
        material.Diffuse.g = color->green * diffuse;
        material.Diffuse.b = color->blue * diffuse;
        material.Diffuse.a = color->alpha * (1.0f / 255.0f);

        ambient = surfaceProps->ambient * (1.0f / 255.0f);

        if (flags & rxGEOMETRY_PRELIT)
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT,
                                 D3DCOLOR_ARGB(color->alpha, color->red, color->green, color->blue));
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, TRUE);
            RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

            material.Ambient.r = 0.0f;
            material.Ambient.g = 0.0f;
            material.Ambient.b = 0.0f;

            material.Emissive.r = color->red * AmbientSaturated.red * ambient;
            material.Emissive.g = color->green * AmbientSaturated.green * ambient;
            material.Emissive.b = color->blue * AmbientSaturated.blue * ambient;
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, FALSE);
            RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

            material.Ambient.r = color->red * AmbientSaturated.red * ambient;
            material.Ambient.g = color->green * AmbientSaturated.green * ambient;
            material.Ambient.b = color->blue * AmbientSaturated.blue * ambient;

            material.Emissive.r = 0.0f;
            material.Emissive.g = 0.0f;
            material.Emissive.b = 0.0f;
        }
    }
    else
    {
        RwReal diffuse = surfaceProps->diffuse;

        material.Diffuse.r = diffuse;
        material.Diffuse.g = diffuse;
        material.Diffuse.b = diffuse;
        material.Diffuse.a = 1.0f;

        RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
        RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);

        if (flags & rxGEOMETRY_PRELIT)
        {
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, TRUE);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_COLOR1);
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, FALSE);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

            material.Emissive.r = 0.0f;
            material.Emissive.g = 0.0f;
            material.Emissive.b = 0.0f;
        }

        if (surfaceProps->ambient != 1.0f)
        {
            material.Ambient.r = AmbientSaturated.red * surfaceProps->ambient;
            material.Ambient.g = AmbientSaturated.green * surfaceProps->ambient;
            material.Ambient.b = AmbientSaturated.blue * surfaceProps->ambient;
        }
        else
        {
            material.Ambient.r = AmbientSaturated.red;
            material.Ambient.g = AmbientSaturated.green;
            material.Ambient.b = AmbientSaturated.blue;
        }
    }

    LastMaterial = material;

    return SUCCEEDED(IDirect3DDevice9_SetMaterial(_RwD3DDevice, &material));
}

/* FAKEMATCH (#2167): this function's name, its extent and its `__inline` are inferred. _rwD3D9RenderStateOpen and
   _rwD3D9RenderStateReset both start with these statements, and VC6's inline budgets (docs/decompiling.md#vc6s-inliner)
   say they're a function of their own in the original: charged to each caller (237, off a budget of twice the caller's
   own size) it leaves Open room for the original's sixteen RwD3D9SetRenderState and one RwD3D9SetSamplerState, and Reset
   for its nineteen, where with the statements in each body VC6 expands eighteen and twenty-three. It has no copy in the
   original, so the name is a placeholder. `__inline`, as a static with two callers that's 175 or more isn't expanded
   at all without it; two functions under 175 would do the same */
static __inline void
inlined_7fcac0(void)
{
    RwUInt32 i, stage;

    memset(RenderStateD3D, 0xffffffff, sizeof(RenderStateD3D));
    RenderStateD3D[D3DRS_FOGCOLOR] = 0;
    RenderStateD3D[D3DRS_AMBIENT] = 0;
    RenderStateD3D[D3DRS_STENCILMASK] = 0;
    RenderStateD3D[D3DRS_STENCILWRITEMASK] = 0;

    for (i = 0; i < MAX_RENDERSTATE_CACHED; i++)
    {
        RenderStateCache[i].value = RenderStateD3D[i];
        RenderStateCache[i].changed = FALSE;
    }

    NumRenderStateChanges = 0;

    memset(TextureStageStateD3D, 0xffffffff, sizeof(TextureStageStateD3D));

    for (stage = 0; stage < RWD3D9_MAX_TEXTURE_STAGES; stage++)
    {
        for (i = 0; i < MAX_TEXTURESTAGESTATE_CACHED; i++)
        {
            TextureStageStateCache[stage][i].value = 0xffffffff;
            TextureStageStateCache[stage][i].changed = FALSE;
        }
    }

    NumTextureStageStateChanges = 0;

    memset(SamplerStageStateD3D, 0xffffffff, sizeof(SamplerStageStateD3D));

    memset(&LastMaterial, 0, sizeof(D3DMATERIAL9));
    LastMaterialDiffuse = 0.0f;
    LastMaterialAmbient = 0.0f;
    LastMaterialAmbientSaturated.red = 0.0f;
    LastMaterialAmbientSaturated.green = 0.0f;
    LastMaterialAmbientSaturated.blue = 0.0f;
    LastMaterialFlags = 0;
    LastMaterialColor = 0;
}

void
_rwD3D9RenderStateOpen(void)
{
    RwInt32 stage;

    inlined_7fcac0();

    /* Fog */
    _RwD3D9StateCache.fogEnable = FALSE;
    _RwD3D9StateCache.fogType = rwFOGTYPELINEAR;
    _RwD3D9StateCache.fogDensity = 1.0f;
    _RwD3D9StateCache.fogColor = 0;

    RwD3D9SetRenderState(D3DRS_FOGENABLE, FALSE);

    if ((_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) &&
        (_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_WFOG))
    {
        RwD3D9SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
        RwD3D9SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        RwD3D9SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    }

    RwD3D9SetRenderState(D3DRS_FOGCOLOR, 0);

    /* Shading */
    RwD3D9SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    _RwD3D9StateCache.shadeMode = rwSHADEMODEGOURAUD;

    /* Z buffer */
    RwD3D9SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    RwD3D9SetRenderState(D3DRS_ZENABLE, TRUE);
    _RwD3D9StateCache.zWriteEnable = TRUE;
    _RwD3D9StateCache.zTestEnable = TRUE;

    /* Stencil */
    RwD3D9SetRenderState(D3DRS_STENCILENABLE, FALSE);
    RwD3D9SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    RwD3D9SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
    RwD3D9SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
    RwD3D9SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    RwD3D9SetRenderState(D3DRS_STENCILREF, 0);
    RwD3D9SetRenderState(D3DRS_STENCILMASK, 0xffffffff);
    RwD3D9SetRenderState(D3DRS_STENCILWRITEMASK, 0xffffffff);
    _RwD3D9StateCache.stencilFunction = rwSTENCILFUNCTIONALWAYS;
    _RwD3D9StateCache.stencilMask = 0xffffffff;
    _RwD3D9StateCache.stencilWriteMask = 0xffffffff;
    _RwD3D9StateCache.stencilEnable = FALSE;
    _RwD3D9StateCache.stencilFail = rwSTENCILOPERATIONKEEP;
    _RwD3D9StateCache.stencilZFail = rwSTENCILOPERATIONKEEP;
    _RwD3D9StateCache.stencilPass = rwSTENCILOPERATIONKEEP;
    _RwD3D9StateCache.stencilRef = 0;

    /* Texture stages */
    for (stage = 0; stage < RWD3D9_MAX_TEXTURE_STAGES; stage++)
    {
        IDirect3DDevice9_SetTexture(_RwD3DDevice, stage, NULL);
        _RwD3D9StateCache.stage[stage].curTexRaster = NULL;

        if (_RwD3D9DeviceCaps.TextureFilterCaps & D3DPTFILTERCAPS_MINFLINEAR)
        {
            RwD3D9SetSamplerState(stage, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
            RwD3D9SetSamplerState(stage, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            _RwD3D9StateCache.stage[stage].filterMode = rwFILTERLINEAR;
        }
        else
        {
            RwD3D9SetSamplerState(stage, D3DSAMP_MINFILTER, D3DTEXF_POINT);
            RwD3D9SetSamplerState(stage, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            _RwD3D9StateCache.stage[stage].filterMode = rwFILTERNEAREST;
        }

        RwD3D9SetSamplerState(stage, D3DSAMP_MIPFILTER, D3DTEXF_NONE);

        RwD3D9SetSamplerState(stage, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        RwD3D9SetSamplerState(stage, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        _RwD3D9StateCache.stage[stage].texAddressU = rwTEXTUREADDRESSWRAP;
        _RwD3D9StateCache.stage[stage].texAddressV = rwTEXTUREADDRESSWRAP;

        RwD3D9SetSamplerState(stage, D3DSAMP_BORDERCOLOR, 0xff000000);
        _RwD3D9StateCache.stage[stage].borderColor = 0xff000000;

        _RwD3D9StateCache.stage[stage].maxAnisotropy = 1;
        RwD3D9SetSamplerState(stage, D3DSAMP_MAXANISOTROPY, 1);

        /* FAKEMATCH (#2167): `!= 0` for the two units of inline budget it costs, one of several forms that do */
        if (stage != 0)
        {
            RwD3D9SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
            RwD3D9SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        }
    }

    /* Blending */
    RwD3D9SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    RwD3D9SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    _RwD3D9StateCache.srcBlend = rwBLENDSRCALPHA;
    _RwD3D9StateCache.dstBlend = rwBLENDINVSRCALPHA;

    /* Alpha test */
    RwD3D9SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    _RwD3D9StateCache.alphaTestFunction = rwALPHATESTFUNCTIONGREATER;
    _RwD3D9StateCache.alphaTestEnable = TRUE;
    RwD3D9SetRenderState(D3DRS_ALPHAREF, 0);

    /* Alpha blending */
    RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    _RwD3D9StateCache.vertexAlphaBlendEnable = FALSE;
    _RwD3D9StateCache.textureAlphaBlendEnable = FALSE;

    RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);

    /* Culling */
    RwD3D9SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    _RwD3D9StateCache.cullMode = rwCULLMODECULLBACK;

    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    RwD3D9SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
    RwD3D9SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
    RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);

    RwD3D9SetRenderState(D3DRS_DITHERENABLE, _RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_DITHER);
    RwD3D9SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    RwD3D9SetRenderState(D3DRS_LOCALVIEWER, FALSE);
    RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
    RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);

    _rwD3D9RenderStateFlushCache();
}

void
_rwD3D9RenderStateReset(void)
{
    RwInt32 stage;
    RwUInt32 fogStart = RenderStateCache[D3DRS_FOGSTART].value;
    RwUInt32 fogEnd = RenderStateCache[D3DRS_FOGEND].value;
    RwUInt32 alphaRef = RenderStateCache[D3DRS_ALPHAREF].value;

    inlined_7fcac0();

    /* Fog */
    RwD3D9SetRenderState(D3DRS_FOGDENSITY, FLOATASDWORD(_RwD3D9StateCache.fogDensity));
    RwD3D9SetRenderState(D3DRS_FOGENABLE, _RwD3D9StateCache.fogEnable);

    if ((_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) &&
        (_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_WFOG))
    {
        RwD3D9SetRenderState(D3DRS_FOGTABLEMODE, _RwD3D9FogConvTable[_RwD3D9StateCache.fogType]);
        RwD3D9SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        RwD3D9SetRenderState(D3DRS_FOGVERTEXMODE, _RwD3D9FogConvTable[_RwD3D9StateCache.fogType]);
    }

    RwD3D9SetRenderState(D3DRS_FOGSTART, fogStart);
    RwD3D9SetRenderState(D3DRS_FOGEND, fogEnd);
    RwD3D9SetRenderState(D3DRS_FOGCOLOR, _RwD3D9StateCache.fogColor);

    /* Shading */
    RwD3D9SetRenderState(D3DRS_SHADEMODE, _RwD3D9ShadeModeConvTable[_RwD3D9StateCache.shadeMode]);

    /* Z buffer */
    RwD3D9SetRenderState(D3DRS_ZWRITEENABLE, _RwD3D9StateCache.zWriteEnable);

    if (_RwD3D9StateCache.zTestEnable)
    {
        RwD3D9SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    }

    if (_RwD3D9StateCache.zTestEnable || _RwD3D9StateCache.zWriteEnable)
    {
        RwD3D9SetRenderState(D3DRS_ZENABLE, TRUE);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_ZENABLE, FALSE);
    }

    /* Stencil */
    RwD3D9SetRenderState(D3DRS_STENCILENABLE, _RwD3D9StateCache.stencilEnable);
    RwD3D9SetRenderState(D3DRS_STENCILFAIL, _RwD3D9StencilOpConvTable[_RwD3D9StateCache.stencilFail]);
    RwD3D9SetRenderState(D3DRS_STENCILZFAIL, _RwD3D9StencilOpConvTable[_RwD3D9StateCache.stencilZFail]);
    RwD3D9SetRenderState(D3DRS_STENCILPASS, _RwD3D9StencilOpConvTable[_RwD3D9StateCache.stencilPass]);
    RwD3D9SetRenderState(D3DRS_STENCILFUNC, _RwD3D9CmpFuncConvTable[_RwD3D9StateCache.stencilFunction]);
    RwD3D9SetRenderState(D3DRS_STENCILREF, _RwD3D9StateCache.stencilRef);
    RwD3D9SetRenderState(D3DRS_STENCILMASK, _RwD3D9StateCache.stencilMask);
    RwD3D9SetRenderState(D3DRS_STENCILWRITEMASK, _RwD3D9StateCache.stencilWriteMask);

    /* Texture stages */
    for (stage = 0; stage < RWD3D9_MAX_TEXTURE_STAGES; stage++)
    {
        IDirect3DDevice9_SetTexture(_RwD3DDevice, stage, NULL);
        _RwD3D9StateCache.stage[stage].curTexRaster = NULL;

        RwD3D9SetSamplerState(stage, D3DSAMP_MINFILTER,
                              _RwD3D9FilterModeConvTable[_RwD3D9StateCache.stage[stage].filterMode].minmag);
        RwD3D9SetSamplerState(stage, D3DSAMP_MAGFILTER,
                              _RwD3D9FilterModeConvTable[_RwD3D9StateCache.stage[stage].filterMode].minmag);
        RwD3D9SetSamplerState(stage, D3DSAMP_MIPFILTER,
                              _RwD3D9FilterModeConvTable[_RwD3D9StateCache.stage[stage].filterMode].mip);

        RwD3D9SetSamplerState(stage, D3DSAMP_ADDRESSU,
                              _RwD3D9AddressConvTable[_RwD3D9StateCache.stage[stage].texAddressU]);
        RwD3D9SetSamplerState(stage, D3DSAMP_ADDRESSV,
                              _RwD3D9AddressConvTable[_RwD3D9StateCache.stage[stage].texAddressV]);

        RwD3D9SetSamplerState(stage, D3DSAMP_BORDERCOLOR, _RwD3D9StateCache.stage[stage].borderColor);
        RwD3D9SetSamplerState(stage, D3DSAMP_MAXANISOTROPY, _RwD3D9StateCache.stage[stage].maxAnisotropy);

        /* FAKEMATCH (#2167): as in _rwD3D9RenderStateOpen */
        if (stage != 0)
        {
            RwD3D9SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
            RwD3D9SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
        }
    }

    /* Blending */
    RwD3D9SetRenderState(D3DRS_SRCBLEND, _RwD3D9BlendConvTable[_RwD3D9StateCache.srcBlend]);
    RwD3D9SetRenderState(D3DRS_DESTBLEND, _RwD3D9BlendConvTable[_RwD3D9StateCache.dstBlend]);

    /* Alpha test */
    RwD3D9SetRenderState(D3DRS_ALPHAFUNC, _RwD3D9CmpFuncConvTable[_RwD3D9StateCache.alphaTestFunction]);
    RwD3D9SetRenderState(D3DRS_ALPHAREF, alphaRef);

    /* Alpha blending */
    if (_RwD3D9StateCache.vertexAlphaBlendEnable)
    {
        RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, _RwD3D9StateCache.alphaTestEnable);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    }

    _RwD3D9StateCache.textureAlphaBlendEnable = FALSE;

    RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);

    /* Culling */
    RwD3D9SetRenderState(D3DRS_CULLMODE, _RwD3D9CullModeConvTable[_RwD3D9StateCache.cullMode]);

    RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
    RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    RwD3D9SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
    RwD3D9SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
    RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);

    RwD3D9SetRenderState(D3DRS_DITHERENABLE, _RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_DITHER);
    RwD3D9SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    RwD3D9SetRenderState(D3DRS_LOCALVIEWER, FALSE);
    RwD3D9SetRenderState(D3DRS_AMBIENT, 0xffffffff);
    RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);

    _rwD3D9RenderStateFlushCache();
}

RwBool
_rwD3D9RWGetRenderState(RwRenderState state, void *param)
{
    switch (state)
    {
    case rwRENDERSTATEFOGENABLE:
        *(RwBool *)param = _RwD3D9StateCache.fogEnable;
        return TRUE;

    case rwRENDERSTATEFOGTYPE:
        *(RwFogType *)param = _RwD3D9StateCache.fogType;
        return TRUE;

    case rwRENDERSTATEFOGCOLOR:
        *(RwUInt32 *)param = _RwD3D9StateCache.fogColor;
        return TRUE;

    case rwRENDERSTATEFOGDENSITY:
        *(RwReal *)param = _RwD3D9StateCache.fogDensity;
        return TRUE;

    case rwRENDERSTATETEXTUREADDRESS:
        if (_RwD3D9StateCache.stage[0].texAddressU == _RwD3D9StateCache.stage[0].texAddressV)
        {
            *(RwTextureAddressMode *)param = _RwD3D9StateCache.stage[0].texAddressU;
            return TRUE;
        }

        *(RwTextureAddressMode *)param = rwTEXTUREADDRESSNATEXTUREADDRESS;
        break;

    case rwRENDERSTATETEXTUREADDRESSU:
        *(RwTextureAddressMode *)param = _RwD3D9StateCache.stage[0].texAddressU;
        return TRUE;

    case rwRENDERSTATETEXTUREADDRESSV:
        *(RwTextureAddressMode *)param = _RwD3D9StateCache.stage[0].texAddressV;
        return TRUE;

    case rwRENDERSTATETEXTUREFILTER:
        *(RwTextureFilterMode *)param = _RwD3D9StateCache.stage[0].filterMode;
        return TRUE;

    case rwRENDERSTATETEXTURERASTER:
        *(RwRaster **)param = _RwD3D9StateCache.stage[0].curTexRaster;
        return TRUE;

    case rwRENDERSTATEZWRITEENABLE:
        *(RwBool *)param = _RwD3D9StateCache.zWriteEnable;
        return TRUE;

    case rwRENDERSTATEZTESTENABLE:
        *(RwBool *)param = _RwD3D9StateCache.zTestEnable;
        return TRUE;

    case rwRENDERSTATESRCBLEND:
        *(RwBlendFunction *)param = _RwD3D9StateCache.srcBlend;
        return TRUE;

    case rwRENDERSTATEDESTBLEND:
        *(RwBlendFunction *)param = _RwD3D9StateCache.dstBlend;
        return TRUE;

    case rwRENDERSTATESHADEMODE:
        *(RwShadeMode *)param = _RwD3D9StateCache.shadeMode;
        return TRUE;

    case rwRENDERSTATEVERTEXALPHAENABLE:
        *(RwBool *)param = _RwD3D9StateCache.vertexAlphaBlendEnable;
        return TRUE;

    case rwRENDERSTATEBORDERCOLOR:
        *(RwUInt32 *)param = _RwD3D9StateCache.stage[0].borderColor;
        return TRUE;

    case rwRENDERSTATECULLMODE:
        *(RwCullMode *)param = _RwD3D9StateCache.cullMode;
        return TRUE;

    case rwRENDERSTATESTENCILENABLE:
        *(RwBool *)param = _RwD3D9StateCache.stencilEnable;
        return TRUE;

    case rwRENDERSTATESTENCILFAIL:
        *(RwStencilOperation *)param = _RwD3D9StateCache.stencilFail;
        return TRUE;

    case rwRENDERSTATESTENCILZFAIL:
        *(RwStencilOperation *)param = _RwD3D9StateCache.stencilZFail;
        return TRUE;

    case rwRENDERSTATESTENCILPASS:
        *(RwStencilOperation *)param = _RwD3D9StateCache.stencilPass;
        return TRUE;

    case rwRENDERSTATESTENCILFUNCTION:
        *(RwStencilFunction *)param = _RwD3D9StateCache.stencilFunction;
        return TRUE;

    case rwRENDERSTATESTENCILFUNCTIONREF:
        *(RwInt32 *)param = _RwD3D9StateCache.stencilRef;
        return TRUE;

    case rwRENDERSTATESTENCILFUNCTIONMASK:
        *(RwInt32 *)param = _RwD3D9StateCache.stencilMask;
        return TRUE;

    case rwRENDERSTATESTENCILFUNCTIONWRITEMASK:
        *(RwInt32 *)param = _RwD3D9StateCache.stencilWriteMask;
        return TRUE;

    case rwRENDERSTATEALPHATESTFUNCTION:
        *(RwAlphaTestFunction *)param = _RwD3D9StateCache.alphaTestFunction;
        return TRUE;

    case rwRENDERSTATEALPHATESTFUNCTIONREF:
        *(RwUInt32 *)param = RenderStateCache[D3DRS_ALPHAREF].value;
        return TRUE;

    default:
        break;
    }

    return FALSE;
}

RwBool
_rwD3D9RenderStateTextureAddress(RwTextureAddressMode addressMode)
{
    if (addressMode != _RwD3D9StateCache.stage[0].texAddressU)
    {
        _RwD3D9StateCache.stage[0].texAddressU = addressMode;

        SAMPLERSTATESET(0, D3DSAMP_ADDRESSU, _RwD3D9AddressConvTable[addressMode]);
    }

    if (addressMode != _RwD3D9StateCache.stage[0].texAddressV)
    {
        _RwD3D9StateCache.stage[0].texAddressV = addressMode;

        SAMPLERSTATESET(0, D3DSAMP_ADDRESSV, _RwD3D9AddressConvTable[addressMode]);
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateTextureAddressU(RwTextureAddressMode addressMode)
{
    if (addressMode != _RwD3D9StateCache.stage[0].texAddressU)
    {
        _RwD3D9StateCache.stage[0].texAddressU = addressMode;

        SAMPLERSTATESET(0, D3DSAMP_ADDRESSU, _RwD3D9AddressConvTable[addressMode]);
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateTextureAddressV(RwTextureAddressMode addressMode)
{
    if (addressMode != _RwD3D9StateCache.stage[0].texAddressV)
    {
        _RwD3D9StateCache.stage[0].texAddressV = addressMode;

        SAMPLERSTATESET(0, D3DSAMP_ADDRESSV, _RwD3D9AddressConvTable[addressMode]);
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateTextureFilter(RwTextureFilterMode filterMode)
{
    if (_RwD3D9StateCache.stage[0].maxAnisotropy > 1)
    {
        _RwD3D9StateCache.stage[0].maxAnisotropy = 1;

        SAMPLERSTATESET(0, D3DSAMP_MAXANISOTROPY, 1);
    }

    if (filterMode != _RwD3D9StateCache.stage[0].filterMode)
    {
        const D3DTEXTUREFILTERTYPE minmag = _RwD3D9FilterModeConvTable[filterMode].minmag;
        const D3DTEXTUREFILTERTYPE mip = _RwD3D9FilterModeConvTable[filterMode].mip;

        _RwD3D9StateCache.stage[0].filterMode = filterMode;

        SAMPLERSTATESET(0, D3DSAMP_MINFILTER, minmag);
        SAMPLERSTATESET(0, D3DSAMP_MAGFILTER, minmag);

        RwD3D9SetSamplerState(0, D3DSAMP_MIPFILTER, mip);
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateSrcBlend(RwBlendFunction srcBlend)
{
    if (srcBlend != _RwD3D9StateCache.srcBlend)
    {
        RENDERSTATESETCHANGED(D3DRS_SRCBLEND, _RwD3D9BlendConvTable[srcBlend]);

        _RwD3D9StateCache.srcBlend = srcBlend;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateDestBlend(RwBlendFunction dstBlend)
{
    if (dstBlend != _RwD3D9StateCache.dstBlend)
    {
        RENDERSTATESETCHANGED(D3DRS_DESTBLEND, _RwD3D9BlendConvTable[dstBlend]);

        _RwD3D9StateCache.dstBlend = dstBlend;
    }

    return TRUE;
}

RwBool
_rwD3D9RWSetRasterStage(RwRaster *raster, RwUInt32 stage)
{
    _rwD3D9RasterExt *rasExt;

    if (raster)
    {
        rasExt = RASTEREXTFROMRASTER(raster);
    }
    else
    {
        rasExt = NULL;
    }

    /* Only the first stage's raster decides the alpha blending */
    if (stage == 0)
    {
        if (raster && rasExt->alpha)
        {
            if (!_RwD3D9StateCache.textureAlphaBlendEnable)
            {
                _RwD3D9StateCache.textureAlphaBlendEnable = TRUE;

                if (!_RwD3D9StateCache.vertexAlphaBlendEnable)
                {
                    RENDERSTATESETCHANGED(D3DRS_ALPHABLENDENABLE, TRUE);
                    RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, _RwD3D9StateCache.alphaTestEnable);
                }
            }
        }
        else
        {
            if (_RwD3D9StateCache.textureAlphaBlendEnable)
            {
                _RwD3D9StateCache.textureAlphaBlendEnable = FALSE;

                if (!_RwD3D9StateCache.vertexAlphaBlendEnable)
                {
                    RENDERSTATESETCHANGED(D3DRS_ALPHABLENDENABLE, FALSE);
                    RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
                }
            }
        }
    }

    if (raster != _RwD3D9StateCache.stage[stage].curTexRaster)
    {
        _RwD3D9StateCache.stage[stage].curTexRaster = raster;

        if (raster)
        {
            IDirect3DDevice9_SetTexture(_RwD3DDevice, stage, (LPDIRECT3DBASETEXTURE9)rasExt->texture);

            if (rasExt->palette)
            {
                IDirect3DDevice9_SetCurrentTexturePalette(_RwD3DDevice, rasExt->palette->globalindex);
            }
        }
        else
        {
            IDirect3DDevice9_SetTexture(_RwD3DDevice, stage, NULL);
        }
    }

    return TRUE;
}

RwRaster *
_rwD3D9RWGetRasterStage(RwUInt32 stage)
{
    return _RwD3D9StateCache.stage[stage].curTexRaster;
}

void
_rwD3D9SetTextureAnisotropyOffset(RwInt32 anisotTextureOffset)
{
    D3D9AnisotTextureOffset = anisotTextureOffset;
}

RwBool
RwD3D9SetTexture(RwTexture *texture, RwUInt32 stage)
{
    if (texture)
    {
        RwTextureAddressMode addressingU, addressingV;
        RwTextureFilterMode filterMode;

        addressingU = RwTextureGetAddressingU(texture);

        if (addressingU != _RwD3D9StateCache.stage[stage].texAddressU)
        {
            _RwD3D9StateCache.stage[stage].texAddressU = addressingU;

            SAMPLERSTATESET(stage, D3DSAMP_ADDRESSU, _RwD3D9AddressConvTable[addressingU]);
        }

        addressingV = RwTextureGetAddressingV(texture);

        if (addressingV != _RwD3D9StateCache.stage[stage].texAddressV)
        {
            _RwD3D9StateCache.stage[stage].texAddressV = addressingV;

            SAMPLERSTATESET(stage, D3DSAMP_ADDRESSV, _RwD3D9AddressConvTable[addressingV]);
        }

        filterMode = RwTextureGetFilterMode(texture);

        if (D3D9AnisotTextureOffset > 0)
        {
            const RwInt32 anisotropy = *((const RwUInt8 *)texture + D3D9AnisotTextureOffset);

            if (_RwD3D9StateCache.stage[stage].maxAnisotropy != anisotropy)
            {
                _RwD3D9StateCache.stage[stage].maxAnisotropy = anisotropy;

                /* the first stage's, whichever stage this is */
                SAMPLERSTATESET(0, D3DSAMP_MAXANISOTROPY, anisotropy);
            }

            if (anisotropy > 1)
            {
                filterMode = (RwTextureFilterMode)7;
            }
        }

        if (_RwD3D9StateCache.stage[stage].filterMode != filterMode)
        {
            const D3DTEXTUREFILTERTYPE minmag = _RwD3D9FilterModeConvTable[filterMode].minmag;
            D3DTEXTUREFILTERTYPE mip;

            _RwD3D9StateCache.stage[stage].filterMode = filterMode;

            mip = _RwD3D9FilterModeConvTable[filterMode].mip;

            SAMPLERSTATESET(stage, D3DSAMP_MINFILTER, minmag);
            SAMPLERSTATESET(stage, D3DSAMP_MAGFILTER, minmag);
            SAMPLERSTATESET(stage, D3DSAMP_MIPFILTER, mip);
        }

        _rwD3D9RWSetRasterStage(texture->raster, stage);
    }
    else
    {
        if (stage == 0 && _RwD3D9StateCache.textureAlphaBlendEnable)
        {
            _RwD3D9StateCache.textureAlphaBlendEnable = FALSE;

            if (!_RwD3D9StateCache.vertexAlphaBlendEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ALPHABLENDENABLE, FALSE);
                RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            }
        }

        if (_RwD3D9StateCache.stage[stage].curTexRaster != NULL)
        {
            _RwD3D9StateCache.stage[stage].curTexRaster = NULL;

            IDirect3DDevice9_SetTexture(_RwD3DDevice, stage, NULL);
        }
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateVertexAlphaEnable(RwBool enable)
{
    if (enable)
    {
        if (!_RwD3D9StateCache.vertexAlphaBlendEnable)
        {
            _RwD3D9StateCache.vertexAlphaBlendEnable = TRUE;

            if (!_RwD3D9StateCache.textureAlphaBlendEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ALPHABLENDENABLE, TRUE);
                RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, _RwD3D9StateCache.alphaTestEnable);
            }
        }
    }
    else
    {
        if (_RwD3D9StateCache.vertexAlphaBlendEnable)
        {
            _RwD3D9StateCache.vertexAlphaBlendEnable = FALSE;

            if (!_RwD3D9StateCache.textureAlphaBlendEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ALPHABLENDENABLE, FALSE);
                RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            }
        }
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateIsVertexAlphaEnable(void)
{
    return _RwD3D9StateCache.vertexAlphaBlendEnable;
}

RwBool
_rwD3D9RenderStateStencilEnable(RwBool enable)
{
    if (enable != _RwD3D9StateCache.stencilEnable)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILENABLE, enable);

        _RwD3D9StateCache.stencilEnable = enable;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilFail(RwStencilOperation operation)
{
    if (operation != _RwD3D9StateCache.stencilFail)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILFAIL, _RwD3D9StencilOpConvTable[operation]);

        _RwD3D9StateCache.stencilFail = operation;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilZFail(RwStencilOperation operation)
{
    if (operation != _RwD3D9StateCache.stencilZFail)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILZFAIL, _RwD3D9StencilOpConvTable[operation]);

        _RwD3D9StateCache.stencilZFail = operation;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilPass(RwStencilOperation operation)
{
    if (operation != _RwD3D9StateCache.stencilPass)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILPASS, _RwD3D9StencilOpConvTable[operation]);

        _RwD3D9StateCache.stencilPass = operation;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilFunction(RwStencilFunction function)
{
    if (function != _RwD3D9StateCache.stencilFunction)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILFUNC, _RwD3D9CmpFuncConvTable[function]);

        _RwD3D9StateCache.stencilFunction = function;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilFunctionRef(RwInt32 ref)
{
    if (ref != _RwD3D9StateCache.stencilRef)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILREF, ref);

        _RwD3D9StateCache.stencilRef = ref;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilFunctionMask(RwInt32 mask)
{
    if (mask != _RwD3D9StateCache.stencilMask)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILMASK, mask);

        _RwD3D9StateCache.stencilMask = mask;
    }

    return TRUE;
}

RwBool
_rwD3D9RenderStateStencilFunctionWriteMask(RwInt32 writeMask)
{
    if (writeMask != _RwD3D9StateCache.stencilWriteMask)
    {
        RENDERSTATESETCHANGED(D3DRS_STENCILWRITEMASK, writeMask);

        _RwD3D9StateCache.stencilWriteMask = writeMask;
    }

    return TRUE;
}

/* FAKEMATCH (#967): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives
   a static that's only called a register of its own. Under VC6 (#1832) all five, as statics, are inlined into
   _rwD3D9RWSetRenderState's draft, even with the draft compiled in the matching build */
RwBool
rwD3D9RenderStateZWriteEnable(RwBool enable)
{
    if (enable)
    {
        if (!_RwD3D9StateCache.zWriteEnable)
        {
            if (!_RwD3D9StateCache.zTestEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ZENABLE, TRUE);
            }

            RENDERSTATESETCHANGED(D3DRS_ZWRITEENABLE, TRUE);

            _RwD3D9StateCache.zWriteEnable = TRUE;
        }
    }
    else
    {
        if (_RwD3D9StateCache.zWriteEnable)
        {
            if (!_RwD3D9StateCache.zTestEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ZENABLE, FALSE);
            }

            RENDERSTATESETCHANGED(D3DRS_ZWRITEENABLE, FALSE);

            _RwD3D9StateCache.zWriteEnable = FALSE;
        }
    }

    return TRUE;
}

/* FAKEMATCH (#967): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives
   a static that's only called a register of its own */
RwBool
rwD3D9RenderStateZTestEnable(RwBool enable)
{
    if (enable)
    {
        if (!_RwD3D9StateCache.zTestEnable)
        {
            if (!_RwD3D9StateCache.zWriteEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ZENABLE, TRUE);
            }

            RENDERSTATESETCHANGED(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);

            _RwD3D9StateCache.zTestEnable = TRUE;
        }
    }
    else
    {
        if (_RwD3D9StateCache.zTestEnable)
        {
            if (!_RwD3D9StateCache.zWriteEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_ZENABLE, FALSE);
            }

            RENDERSTATESETCHANGED(D3DRS_ZFUNC, D3DCMP_ALWAYS);

            _RwD3D9StateCache.zTestEnable = FALSE;
        }
    }

    return TRUE;
}

/* FAKEMATCH (#967): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives
   a static that's only called a register of its own */
RwBool
rwD3D9RenderStateShadeMode(RwShadeMode shadeMode)
{
    if (shadeMode != _RwD3D9StateCache.shadeMode)
    {
        RENDERSTATESETCHANGED(D3DRS_SHADEMODE, _RwD3D9ShadeModeConvTable[shadeMode]);

        _RwD3D9StateCache.shadeMode = shadeMode;
    }

    return TRUE;
}

/* FAKEMATCH (#967): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives
   a static that's only called a register of its own */
RwBool
rwD3D9RenderStateBorderColor(RwUInt32 borderColor)
{
    if (borderColor != _RwD3D9StateCache.stage[0].borderColor)
    {
        _RwD3D9StateCache.stage[0].borderColor = borderColor;

        SAMPLERSTATESET(0, D3DSAMP_BORDERCOLOR, borderColor);
    }

    return TRUE;
}

/* FAKEMATCH (#967): static in the SDK's object, whose compiler still passes its argument on the stack, where cl gives
   a static that's only called a register of its own */
RwBool
rwD3D9RenderStateCullMode(RwCullMode cullMode)
{
    if (cullMode != _RwD3D9StateCache.cullMode)
    {
        RENDERSTATESETCHANGED(D3DRS_CULLMODE, _RwD3D9CullModeConvTable[cullMode]);

        _RwD3D9StateCache.cullMode = cullMode;
    }

    return TRUE;
}

#ifdef NONMATCHING
/* (idavc6) With the exact replay of VC6's inliner and the front end's node costs (docs/symptoms/2026-11-14-1107-*):
   RwD3D9SetRenderState must stay 76 (any other size changes a verdict elsewhere in this file), so the four fog type
   expansions, TextureAddress, U, V, SrcBlend and DestBlend charge 787 (macro without do/while) and the budget left
   after DestBlend must be 0 to 71 for ShadeMode to be called. The budget is never under 1000, so the original charged
   at least 142 more nodes before ShadeMode than the form below, which charges nothing else (and is 901, budget 1802):
   something like rwsdk2's three fog statics. With them (287) this function must be 537 to 572 against 637. A node of
   the body is 2 of the budget, a node moved from the body into one of the statics -3, a node added to a static or to
   one of the expanded setters -1. The body's spellings that make no code give at most -14 (the enum casts at the
   setter calls -12, `default: break;` -2), and the alpha test case (100 nodes) can't be a static: it comes after
   ShadeMode, with under 72 left, so it would be called. So the rest has to be in the sizes of the statics and the
   expanded setters (129 to 200 more between them, with this body), not in this function's text. */
/* (rwsdk2) Inliner arithmetic against rwcore.lib's object, with sizes from the logging VC6: the fog enable, colour and
   density cases as static setters of their own (`static RwBool rwD3D9RenderStateFogEnable(RwBool)`, ...FogColor,
   ...FogDensity(const RwReal *), each `return TRUE;`, defined above this function; sizes 136, 72 and 79) and
   RENDERSTATESETCHANGED without its do/while (5 a use) take this function to 637 and 366 -> 200 instructions off the
   SDK object, 21 calls of its 22 (ShadeMode and BorderColor still expanded), and every other function of the file
   still the SDK object's. The replay (sim.py, _rwD3D9RenderStateReset ignored) then wants this function at 537 to 572:
   65 to 100 fewer nodes in the body, with nothing else changed. The linear fog block is 48 nodes, the default arm's
   `break; } return FALSE;` 1; a `value` cast at each use instead of the local is 15 more. The three statics aren't
   in the SDK object, but statics inlined at their only call aren't emitted, so it can't show them either way. */
/* (rword, 2026-11-13) Not the function order (#2285): the original has this function ahead of the five setters
   (7fea70-7fed00) only because VC6 emits a static after its first caller (docs/symptoms/2026-11-13-1535-*); the rest of
   the file is already in the binary's order. The setters defined below it change nothing: as externs the same 1240
   bytes, and as statics VC6 inlines all five whether they're above or below it (the same code either way, 1056) */
/* (sdk) rwcore.lib's d3d9rendst.obj (the same VC6, same rcsid #1) has the original's code for every function of this
   file, and all but this one already compile to it, so rw2's verdicts below are exact: the SDK object calls ShadeMode,
   VertexAlphaEnable, BorderColor, CullMode and the eight stencil setters and RwD3D9SetRenderState twice (22 calls
   against ours 14; 366 instructions off it). The inliner replay (build/sw/py/sim.py, see the PR's journal) finds no
   single size change to one function of the file that gives the SDK object's calls */
/* (rw2) With VC6's inliner logged (docs/decompiling.md#vc6s-inliner): this function is 901, so its budget is 1802. The
   original expands, in order, the four RwD3D9SetRenderState of the fog type case (76 each), TextureAddress (157),
   TextureAddressU and V (86 each), SrcBlend and DestBlend (82 each), and nothing after: ShadeMode (82), BorderColor
   (76), CullMode and the stencil setters (77 to 82) are called, so under 76 was left after DestBlend, where ours has
   1005 and expands everything up to StencilFunctionMask. ZWriteEnable and ZTestEnable (241, static in the SDK's
   object, and a static with one caller is offered whatever its size) are called too, so under 241 was left before
   SrcBlend. So the budget before TextureAddress was 493 to 568 against our 1498. Tried, in scratch copies: the fog
   enable, colour and density cases as statics of their own (146, 77 and 87, charged, and the body 651) leave 688
   there; the fog type case as one can't be, as its four RwD3D9SetRenderState would then be looked at with the budget
   divided by the calls left and stay calls; `RwBool result = FALSE` with `result = ...; break;` in each case, which
   the original's `xor eax, eax` ahead of the switch suggests, makes the body 61 bigger. With the three fog statics
   padded until the budget fits, the same calls are expanded and what's left is the original's zero in ebx (pushed on
   entry, used for every test and store of 0) and `param` read from its slot in each case. Not found: the form whose
   sizes fit unpadded */
/* (rw4) Under VC6 everything is inlined (0x93c bytes against 0x650): the original calls RwD3D9SetRenderState twice and
   about fifteen of the _rwD3D9RenderState* setters */
/* Inlining: the original inlines _rwD3D9RenderStateTextureAddress, U and V, SrcBlend and DestBlend into their cases
   and calls the rest of the setters, where cl inlines more of them (0x920 bytes against 0x650); it also reads its
   arguments through slots of its own frame differently (fogStart and fogEnd in the argument slots) */
RwBool
_rwD3D9RWSetRenderState(RwRenderState state, void *param)
{
    const RwUInt32 value = (RwUInt32)param;

    switch (state)
    {
    case rwRENDERSTATEFOGENABLE:
        if (value)
        {
            if (!_RwD3D9StateCache.fogEnable &&
                (_RwD3D9DeviceCaps.RasterCaps & (D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE)))
            {
                RENDERSTATESETCHANGED(D3DRS_FOGENABLE, TRUE);

                _RwD3D9StateCache.fogEnable = TRUE;
            }
        }
        else
        {
            if (_RwD3D9StateCache.fogEnable)
            {
                RENDERSTATESETCHANGED(D3DRS_FOGENABLE, FALSE);

                _RwD3D9StateCache.fogEnable = FALSE;
            }
        }
        return TRUE;

    case rwRENDERSTATEFOGCOLOR:
        if (value != _RwD3D9StateCache.fogColor)
        {
            RENDERSTATESETCHANGED(D3DRS_FOGCOLOR, value);

            _RwD3D9StateCache.fogColor = value;
        }
        return TRUE;

    case rwRENDERSTATEFOGTYPE:
        if (value != (RwUInt32)_RwD3D9StateCache.fogType)
        {
            if ((_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) &&
                (_RwD3D9DeviceCaps.RasterCaps & D3DPRASTERCAPS_WFOG))
            {
                RENDERSTATESETCHANGED(D3DRS_FOGTABLEMODE, _RwD3D9FogConvTable[value]);
                RwD3D9SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_NONE);
            }
            else
            {
                RwD3D9SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
                RENDERSTATESETCHANGED(D3DRS_FOGVERTEXMODE, _RwD3D9FogConvTable[value]);
            }

            _RwD3D9StateCache.fogType = (RwFogType)value;
        }

        if (value == rwFOGTYPELINEAR)
        {
            const RwReal fogStart = dgGGlobals.curCamera->fogPlane;
            const RwReal fogEnd = dgGGlobals.curCamera->farPlane;

            RwD3D9SetRenderState(D3DRS_FOGSTART, FLOATASDWORD(fogStart));
            RwD3D9SetRenderState(D3DRS_FOGEND, FLOATASDWORD(fogEnd));
        }
        return TRUE;

    case rwRENDERSTATEFOGDENSITY:
        {
            const RwReal density = *(const RwReal *)param;

            if (density != _RwD3D9StateCache.fogDensity)
            {
                RENDERSTATESETCHANGED(D3DRS_FOGDENSITY, FLOATASDWORD(density));

                _RwD3D9StateCache.fogDensity = density;
            }
        }
        return TRUE;

    case rwRENDERSTATETEXTUREADDRESS:
        return _rwD3D9RenderStateTextureAddress((RwTextureAddressMode)value);

    case rwRENDERSTATETEXTUREADDRESSU:
        return _rwD3D9RenderStateTextureAddressU((RwTextureAddressMode)value);

    case rwRENDERSTATETEXTUREADDRESSV:
        return _rwD3D9RenderStateTextureAddressV((RwTextureAddressMode)value);

    case rwRENDERSTATETEXTUREFILTER:
        return _rwD3D9RenderStateTextureFilter((RwTextureFilterMode)value);

    case rwRENDERSTATETEXTURERASTER:
        return _rwD3D9RWSetRasterStage((RwRaster *)param, 0);

    case rwRENDERSTATEZWRITEENABLE:
        return rwD3D9RenderStateZWriteEnable(value);

    case rwRENDERSTATEZTESTENABLE:
        return rwD3D9RenderStateZTestEnable(value);

    case rwRENDERSTATESRCBLEND:
        return _rwD3D9RenderStateSrcBlend((RwBlendFunction)value);

    case rwRENDERSTATEDESTBLEND:
        return _rwD3D9RenderStateDestBlend((RwBlendFunction)value);

    case rwRENDERSTATESHADEMODE:
        return rwD3D9RenderStateShadeMode((RwShadeMode)value);

    case rwRENDERSTATEVERTEXALPHAENABLE:
        return _rwD3D9RenderStateVertexAlphaEnable(value);

    case rwRENDERSTATEBORDERCOLOR:
        return rwD3D9RenderStateBorderColor(value);

    case rwRENDERSTATETEXTUREPERSPECTIVE:
        /* always on */
        return (value != FALSE);

    case rwRENDERSTATECULLMODE:
        return rwD3D9RenderStateCullMode((RwCullMode)value);

    case rwRENDERSTATESTENCILENABLE:
        return _rwD3D9RenderStateStencilEnable(value);

    case rwRENDERSTATESTENCILFAIL:
        return _rwD3D9RenderStateStencilFail((RwStencilOperation)value);

    case rwRENDERSTATESTENCILZFAIL:
        return _rwD3D9RenderStateStencilZFail((RwStencilOperation)value);

    case rwRENDERSTATESTENCILPASS:
        return _rwD3D9RenderStateStencilPass((RwStencilOperation)value);

    case rwRENDERSTATESTENCILFUNCTION:
        return _rwD3D9RenderStateStencilFunction((RwStencilFunction)value);

    case rwRENDERSTATESTENCILFUNCTIONREF:
        return _rwD3D9RenderStateStencilFunctionRef(value);

    case rwRENDERSTATESTENCILFUNCTIONMASK:
        return _rwD3D9RenderStateStencilFunctionMask(value);

    case rwRENDERSTATESTENCILFUNCTIONWRITEMASK:
        return _rwD3D9RenderStateStencilFunctionWriteMask(value);

    case rwRENDERSTATEALPHATESTFUNCTION:
        if (value != (RwUInt32)_RwD3D9StateCache.alphaTestFunction)
        {
            _RwD3D9StateCache.alphaTestFunction = (RwAlphaTestFunction)value;
            _RwD3D9StateCache.alphaTestEnable = (value != rwALPHATESTFUNCTIONALWAYS);

            if (RenderStateCache[D3DRS_ALPHABLENDENABLE].value)
            {
                RwD3D9SetRenderState(D3DRS_ALPHATESTENABLE, _RwD3D9StateCache.alphaTestEnable);
            }

            RENDERSTATESETCHANGED(D3DRS_ALPHAFUNC, _RwD3D9CmpFuncConvTable[value]);
        }
        return TRUE;

    case rwRENDERSTATEALPHATESTFUNCTIONREF:
        RwD3D9SetRenderState(D3DRS_ALPHAREF, value);
        return TRUE;

    default:
        break;
    }

    return FALSE;
}
#endif

