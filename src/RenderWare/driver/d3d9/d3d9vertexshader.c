#include "D3D9pipe.h"
#include "d3d9device.h"

#include <string.h>

/* D3DX's matrix types, from the DirectX 9.0b SDK in deps, as d3d9device.h reaches d3d9.h */
#include "../../../../deps/dx90bsdk/sdk/Include/d3dx9math.h"

/* The D3D9 vertex shader cache and the default vertex shader pipeline callbacks (the SDK's
   world/pipe/p2/d3d9/d3d9vertexshader.c, rpworld.lib's d3d9vertexshader.obj, which has the game's bytes but for
   _rpD3D9GenerateVertexShader and _rpD3D9VertexShaderUpdateFogData). Android's driver is OpenGL, so only RenderWare's
   names carry over: function and global names are the SDK object's symbols, and the bodies come from the asm */

/* How many vertex shaders the cache keeps */
#define VERTEXSHADERCACHESIZE 256

/* A vertex shader in the cache, kept sorted by its descriptor. The SDK's headers don't have it, so the type and field
   names are ours */
typedef struct _rpD3D9VertexShaderCacheEntry _rpD3D9VertexShaderCacheEntry;

struct _rpD3D9VertexShaderCacheEntry
{
    RwUInt32 desc; /* the _rpD3D9VertexShaderDescriptor, as one value to compare */
    RwUInt32 lastUsed; /* the render frame it was last asked for in */
    void *shader;
    _rpD3D9VertexShaderDispatchDescriptor dispatch;
};

/* Declared, not defined, as a defined C global written at several offsets fails the build's data check, and a defined
   C global would be allocated a second time. All are zero at start, in .bss */
extern _rpD3D9VertexShaderCacheEntry VertexShaderCache[VERTEXSHADERCACHESIZE];
extern RwUInt32 D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_MAX];
extern RwInt32 NumShadersInCache;
extern _rpD3D9VertexShaderCacheEntry *LastVertexShaderDesc;
extern RwUInt32 D3D9UseVersion;
extern RwUInt32 _rwD3D9VertexShaderMaxConstants;

void *_rpD3D9GenerateVertexShader(const _rpD3D9VertexShaderDescriptor *desc,
                                  _rpD3D9VertexShaderDispatchDescriptor *dispatch);

RwUInt32
_rpD3D9GetNumConstantsUsed(const _rpD3D9VertexShaderDescriptor *desc)
{
    RwUInt32 numConstants = RWD3D9VSCONST_LIGHTS_OFFSET;

    if (desc->numDirectionalLights)
    {
        numConstants += desc->numDirectionalLights * 2;
    }

    if (desc->numPointLights)
    {
        numConstants += (desc->numPointLights + 3) / 4 + desc->numPointLights * 2;
    }

    if (desc->numSpotLights)
    {
        numConstants += (desc->numSpotLights + 3) / 4 + desc->numSpotLights * 4;
    }

    if (desc->modulateMaterial)
    {
        numConstants++;
    }

    if (desc->fogMode > rwD3D9VERTEXSHADERFOG_NONE)
    {
        numConstants++;
    }

    if (desc->effect)
    {
        numConstants += D3D9NumConstantsEffect[desc->effect];
    }

    if (desc->morphing)
    {
        numConstants++;
    }

    return numConstants;
}

void
_rpD3D9VertexShaderCachePurge(void)
{
    RwInt32 n;

    for (n = 0; n < NumShadersInCache; n++)
    {
        if (VertexShaderCache[n].shader)
        {
            RwD3D9DeleteVertexShader(VertexShaderCache[n].shader);
            VertexShaderCache[n].shader = NULL;
        }
    }

    NumShadersInCache = 0;

    memset(&VertexShaderCache[0], 0xff, sizeof(_rpD3D9VertexShaderCacheEntry));

    LastVertexShaderDesc = &VertexShaderCache[0];
}

#ifdef NONMATCHING
/* (rw5b) The search written out in _rpD3D9GetVertexShader with low, high and count as its own function-level locals
   (no helper) keeps the same swap and is worse (48 instructions); the generic sweep (block locals hoisted, locals
   initialised at their declarations) changes nothing */
/* Not matching, 24 bytes under VC6: the SDK's d3d9vertexshader.obj (48 build 9044) has the game's bytes, which keep the
   descriptor in esi and the search's low bound in edi, where VC6 swaps the two. The high bound is worked out after the
   count's first test, as in the original, only with that test written ahead of a do-while (29 bytes with a while loop
   and high set at the top; rw3b). The found arm falls into the shared tail as in the original once the tail is under a
   test of index after the search (index = 0 when the last shader is the one asked for). Declaration and assignment
   orders in the search (also initialised at the declarations, rw3b), the descriptor in a local, the helper taking the
   descriptor, a const parameter, `static __inline`, index set in an else and swapped comparison sides don't move the
   registers */
/* Where desc is in the cache, or -1 - where it would go */
static RwInt32
D3D9VertexShaderCacheFind(RwUInt32 desc)
{
    RwInt32 low, high, count;

    low = 0;
    count = NumShadersInCache;

    if (count > 0)
    {
        high = count - 1;

        do
        {
            if (count > 1)
            {
                const RwInt32 mid = low + count / 2 + (count & 1) - 1;
                const RwUInt32 midDesc = VertexShaderCache[mid].desc;

                if (desc == midDesc)
                {
                    return mid;
                }

                if (desc < midDesc)
                {
                    high = mid - 1;
                }
                else
                {
                    low = mid + 1;
                }

                count = high - low + 1;
            }
            else
            {
                const RwUInt32 lowDesc = VertexShaderCache[low].desc;

                if (desc == lowDesc)
                {
                    return low;
                }

                if (desc < lowDesc)
                {
                    return -1 - low;
                }

                return -1 - (low + 1);
            }
        }
        while (count > 0);
    }

    return -1 - low;
}

void *
_rpD3D9GetVertexShader(const _rpD3D9VertexShaderDescriptor *desc, _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwInt32 index = 0;
    void *shader;

    if (LastVertexShaderDesc->desc != *(const RwUInt32 *)desc)
    {
        index = D3D9VertexShaderCacheFind(*(const RwUInt32 *)desc);

        if (index >= 0)
        {
            LastVertexShaderDesc = &VertexShaderCache[index];
        }
    }

    if (index >= 0)
    {
        LastVertexShaderDesc->lastUsed = RWSRCGLOBAL(renderFrame);

        *dispatch = LastVertexShaderDesc->dispatch;

        return LastVertexShaderDesc->shader;
    }

    shader = _rpD3D9GenerateVertexShader(desc, dispatch);

    if (NumShadersInCache >= VERTEXSHADERCACHESIZE)
    {
        /* The cache is full: the shader takes the place of the one used longest ago */
        _rpD3D9VertexShaderCacheEntry *oldest = &VertexShaderCache[0];
        RwInt32 n;

        for (n = 1; n < NumShadersInCache; n++)
        {
            if (VertexShaderCache[n].lastUsed < oldest->lastUsed)
            {
                oldest = &VertexShaderCache[n];
            }
        }

        oldest->desc = *(const RwUInt32 *)desc;
        oldest->lastUsed = RWSRCGLOBAL(renderFrame);

        if (oldest->shader)
        {
            RwD3D9DeleteVertexShader(oldest->shader);
        }

        oldest->shader = shader;
        oldest->dispatch = *dispatch;

        LastVertexShaderDesc = oldest;
    }
    else
    {
        const RwInt32 position = -1 - index;

        if (position < NumShadersInCache)
        {
            memmove(&VertexShaderCache[position + 1], &VertexShaderCache[position],
                    (RwUInt8 *)&VertexShaderCache[NumShadersInCache] - (RwUInt8 *)&VertexShaderCache[position]);
        }

        LastVertexShaderDesc = &VertexShaderCache[position];
        LastVertexShaderDesc->desc = *(const RwUInt32 *)desc;
        LastVertexShaderDesc->lastUsed = RWSRCGLOBAL(renderFrame);
        LastVertexShaderDesc->shader = shader;
        LastVertexShaderDesc->dispatch = *dispatch;

        NumShadersInCache++;
    }

    return shader;
}
#endif

/* How many constants the vertex shaders can use, at most 256 */
#define D3D9VERTEXSHADERSETMAXCONSTANTS()                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        _rwD3D9VertexShaderMaxConstants = _RwD3D9DeviceCaps.MaxVertexShaderConst;                                     \
        if (_rwD3D9VertexShaderMaxConstants >= 256)                                                                    \
        {                                                                                                              \
            _rwD3D9VertexShaderMaxConstants = 256;                                                                     \
        }                                                                                                              \
    } while (0)

#ifdef NONMATCHING
/* (rw3a, VC6) `DynamicFlowControlDepth != 0` gives the original's early pop edi and register for that branch but a
   neg/sbb where it has setle (24 against 29 instructions); no local for the version, the depth in a local, `>= 1`,
   `0 <`, the max constants as a static __inline/__forceinline function, and a return in the last else didn't help. */
/* Not matching, 64 bytes under VC6 (#1832): with LastVertexShaderDesc set before the constants' memset, its store and
   the constants' come in the original's order. Left: the original pops edi right after the stores and loads
   DynamicFlowControlDepth and DeclTypes into eax (so `and al, 0C1h`), where VC6 keeps edi for the first and uses edx
   for the second (`and edx, -3Fh`). A ternary for D3D9UseVersion, no vertexShaderVersion local, or RwInt32 don't move it;
   nor does the max-constants code as a static function, a braced block or a ternary. One D3D9VERTEXSHADERSETMAXCONSTANTS
   after the chain (the else returning) gives the original's registers and early pop edi, but puts that code after the
   chain instead of in the first branch (57 bytes) */
void
_rpD3D9VertexShaderCacheOpen(void)
{
    RwUInt32 vertexShaderVersion;

    memset(&VertexShaderCache[0], 0xff, sizeof(_rpD3D9VertexShaderCacheEntry));

    NumShadersInCache = 0;
    LastVertexShaderDesc = &VertexShaderCache[0];

    memset(D3D9NumConstantsEffect, 0, sizeof(D3D9NumConstantsEffect));
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_BUMPMAP] = 2;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_ENVMAP] = 2;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_BUMPENVMAP] = 4;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_UVANIM] = 2;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_DUALUVANIM] = 2;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP] = 2;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_CUBEMAP] = 4;
    D3D9NumConstantsEffect[rwD3D9VERTEXSHADEREFFECT_BUMPCUBEMAP] = 6;

    vertexShaderVersion = _RwD3D9DeviceCaps.VertexShaderVersion & 0xffff;

    if (vertexShaderVersion >= 0x300)
    {
        D3D9UseVersion = 25;

        D3D9VERTEXSHADERSETMAXCONSTANTS();
    }
    else if (vertexShaderVersion >= 0x200)
    {
        if (_RwD3D9DeviceCaps.VS20Caps.DynamicFlowControlDepth > 0)
        {
            D3D9UseVersion = 25;
        }
        else
        {
            D3D9UseVersion = 20;
        }

        D3D9VERTEXSHADERSETMAXCONSTANTS();
    }
    else if (vertexShaderVersion >= 0x100)
    {
        D3D9UseVersion = 10;

        _RwD3D9DeviceCaps.DeclTypes &= ~(D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT2N | D3DDTCAPS_SHORT4N |
                                          D3DDTCAPS_USHORT2N | D3DDTCAPS_USHORT4N);

        D3D9VERTEXSHADERSETMAXCONSTANTS();
    }
    else
    {
        D3D9UseVersion = 0;
    }
}
#endif

/* Whether a vector's squared length (a float, compared by its bits) is outside [min, max] */
#define D3D9LENGTHSQOUTSIDE(v, minBits, maxBits)                                                                       \
    (*(const RwInt32 *)&(v) > (maxBits) || *(const RwInt32 *)&(v) < (minBits))

void
_rxD3D9VertexShaderDefaultBeginCallBack(void *object, RwUInt32 type, _rpD3D9VertexShaderDescriptor *desc)
{
    RwUInt32 fogEnabled;

    *(RwUInt32 *)desc = 0;

    if (type == rpATOMIC)
    {
        const RpAtomic *atomic = (const RpAtomic *)object;
        const RpGeometry *geometry = atomic->geometry;
        const RwUInt32 flags = geometry->flags;

        if (geometry->numMorphTargets != 1)
        {
            if (atomic->interpolator.startMorphTarget != atomic->interpolator.endMorphTarget)
            {
                if (atomic->interpolator.recipTime * atomic->interpolator.position != 0.0f)
                {
                    desc->morphing = 1;
                }
            }
        }

        desc->numTexCoords = geometry->numTexCoordSets;

        if (flags & rpGEOMETRYPRELIT)
        {
            desc->prelit = 1;
        }

        if (flags & rpGEOMETRYNORMALS)
        {
            const RwUInt32 usageFlags = RpD3D9GeometryGetUsageFlags(geometry);

            desc->normals = 1;

            if (usageFlags & 0xfff)
            {
                desc->normalizeNormals = 1;
            }
            else
            {
                const RwMatrix *ltm = RwFrameGetLTM(RpAtomicGetFrame(atomic));

                if ((rwMatrixGetFlags(ltm) & (rwMATRIXTYPENORMAL | rwMATRIXINTERNALIDENTITY)) == 0)
                {
                    const RwReal max = 1.1f;
                    const RwReal min = 0.9f;
                    RwReal lengthSq;

                    lengthSq = RwV3dDotProduct(&ltm->right, &ltm->right);
                    if (D3D9LENGTHSQOUTSIDE(lengthSq, *(const RwInt32 *)&min, *(const RwInt32 *)&max))
                    {
                        desc->normalizeNormals = 1;
                    }
                    else
                    {
                        lengthSq = RwV3dDotProduct(&ltm->up, &ltm->up);
                        if (D3D9LENGTHSQOUTSIDE(lengthSq, *(const RwInt32 *)&min, *(const RwInt32 *)&max))
                        {
                            desc->normalizeNormals = 1;
                        }
                        else
                        {
                            lengthSq = RwV3dDotProduct(&ltm->at, &ltm->at);
                            if (D3D9LENGTHSQOUTSIDE(lengthSq, *(const RwInt32 *)&min, *(const RwInt32 *)&max))
                            {
                                desc->normalizeNormals = 1;
                            }
                        }
                    }
                }
            }
        }

        if (flags & rpGEOMETRYMODULATEMATERIALCOLOR)
        {
            desc->modulateMaterial = 1;
        }
    }
    else
    {
        const RwUInt32 flags = RpWorldGetFlags((const RpWorld *)RWSRCGLOBAL(curWorld));

        if (flags & rpWORLDTEXTURED2)
        {
            desc->numTexCoords = 2;
        }
        else if (flags & rpWORLDTEXTURED)
        {
            desc->numTexCoords = 1;
        }

        if (flags & rpWORLDPRELIT)
        {
            desc->prelit = 1;
        }

        if (flags & rpWORLDNORMALS)
        {
            desc->normals = 1;
        }

        if (flags & rpWORLDMODULATEMATERIALCOLOR)
        {
            desc->modulateMaterial = 1;
        }
    }

    RwD3D9GetRenderState(D3DRS_FOGENABLE, &fogEnabled);

    if (fogEnabled)
    {
        RwFogType fogType;

        RwRenderStateGet(rwRENDERSTATEFOGTYPE, (void *)&fogType);

        switch (fogType)
        {
        case rwFOGTYPELINEAR:
            desc->fogMode = rwD3D9VERTEXSHADERFOG_LINEAR;
            break;

        case rwFOGTYPEEXPONENTIAL:
            desc->fogMode = rwD3D9VERTEXSHADERFOG_EXP;
            break;

        case rwFOGTYPEEXPONENTIAL2:
            desc->fogMode = rwD3D9VERTEXSHADERFOG_EXP2;
            break;
        }
    }
}

void
_rxD3D9VertexShaderDefaultEndCallBack(void *object, RwUInt32 type, _rpD3D9VertexShaderDescriptor *desc)
{
}

void *
_rxD3D9VertexShaderDefaultGetMaterialShaderCallBack(const RpMaterial *material, _rpD3D9VertexShaderDescriptor *desc,
                                                    _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    return _rpD3D9GetVertexShader(desc, dispatch);
}

void
_rxD3D9VertexShaderDefaultMeshRenderCallBack(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedMesh,
                                             const _rpD3D9VertexShaderDescriptor *desc,
                                             const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    const RpMaterial *material;

    RwD3D9SetPixelShader(NULL);

    material = instancedMesh->material;
    if (material->texture)
    {
        RwD3D9SetTexture(material->texture, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        RwD3D9SetTexture(NULL, 0);

        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }

    RwD3D9SetVertexShader(instancedMesh->vertexShader);

    if (resEntryHeader->indexBuffer)
    {
        RwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedMesh->baseIndex, 0, instancedMesh->numVertices,
                                   instancedMesh->startIndex, instancedMesh->numPrimitives);
    }
    else
    {
        RwD3D9DrawPrimitive(resEntryHeader->primType, instancedMesh->baseIndex, instancedMesh->numPrimitives);
    }
}

#ifdef NONMATCHING
/* Draft, from the asm, with nodeD3D9AtomicAllInOne.c's _rwD3D9AtomicDefaultLightingCallback for the light walks. The
   frame keeps each count just before its 15 lights, three times, so they're a struct here; that brought it to 0x5a6
   bytes of the original's 0x5b0. What's left is the 9044 compiler's allocation: the original keeps the counts in
   memory and the list terminators in registers or slots where cl does the reverse, holds zero in ebx where cl uses
   edx, and computes -cos * (1 / 0.001f) as fchs and a multiply where cl folds the sign into the constant */
#define D3D9MAXLIGHTS 15

/* The lights of one type found for the shader (our name) */
typedef struct D3D9VSLightList
{
    RwUInt32 numLights;
    const RpLight *lights[D3D9MAXLIGHTS];
} D3D9VSLightList;

RwV4d *
_rxD3D9VertexShaderDefaultLightingCallBack(void *object, RwUInt32 type, RwV4d *shaderConstantPtr,
                                           _rpD3D9VertexShaderDescriptor *desc)
{
    const RpGeometry *geometry;
    RwUInt32 flags;
    RwBool lighting;

    desc->numDirectionalLights = 0;
    desc->numPointLights = 0;
    desc->numSpotLights = 0;

    if (type == rpATOMIC)
    {
        flags = RpGeometryGetFlags(RpAtomicGetGeometry((RpAtomic *)object));
    }
    else
    {
        flags = RpWorldGetFlags((const RpWorld *)RWSRCGLOBAL(curWorld));
    }

    /* The ambient */
    shaderConstantPtr->x = 0.0f;
    shaderConstantPtr->y = 0.0f;
    shaderConstantPtr->z = 0.0f;
    if (flags & rxGEOMETRY_PRELIT)
    {
        shaderConstantPtr->w = 0.0f;
    }
    else
    {
        shaderConstantPtr->w = 1.0f;
    }

    if ((flags & rxGEOMETRY_LIGHT) && (NULL != RWSRCGLOBAL(curWorld)))
    {
        const RpWorld *world = (const RpWorld *)RWSRCGLOBAL(curWorld);
        D3D9VSLightList directional;
        D3D9VSLightList point;
        D3D9VSLightList spot;
        const RwLLLink *cur, *end;

        directional.numLights = 0;
        point.numLights = 0;
        spot.numLights = 0;

        if (type == rpATOMIC)
        {
            RpAtomic *atomic = (RpAtomic *)object;
            const RwBool normals = (flags & rxGEOMETRY_NORMALS) != 0;

            lighting = FALSE;

            /* Global lights */
            cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
            end = rwLinkListGetTerminator(&world->directionalLightList);
            while (cur != end)
            {
                const RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

                if (light && (rwObjectTestFlags(light, rpLIGHTLIGHTATOMICS)))
                {
                    switch (RpLightGetType(light))
                    {
                    case rpLIGHTDIRECTIONAL:
                        if (normals && directional.numLights < D3D9MAXLIGHTS)
                        {
                            directional.lights[directional.numLights++] = light;
                            lighting = TRUE;
                        }
                        break;

                    case rpLIGHTAMBIENT:
                        shaderConstantPtr->x += light->color.red;
                        shaderConstantPtr->y += light->color.green;
                        shaderConstantPtr->z += light->color.blue;
                        break;
                    }
                }

                cur = rwLLLinkGetNext(cur);
            }

            /* Local lights */
            if (normals)
            {
                const RwLLLink *curSector, *endSector;

                RWSRCGLOBAL(lightFrame)++;

                curSector = rwLinkListGetFirstLLLink(&atomic->llWorldSectorsInAtomic);
                endSector = rwLinkListGetTerminator(&atomic->llWorldSectorsInAtomic);
                while (curSector != endSector)
                {
                    const RpTie *tie = rwLLLinkGetData(curSector, RpTie, lWorldSectorInAtomic);
                    const RwLLLink *curLight, *endLight;

                    curLight = rwLinkListGetFirstLLLink(&tie->worldSector->lightsInWorldSector);
                    endLight = rwLinkListGetTerminator(&tie->worldSector->lightsInWorldSector);
                    while (curLight != endLight)
                    {
                        const RpLightTie *lightTie = rwLLLinkGetData(curLight, RpLightTie, lightInWorldSector);
                        RpLight *light = lightTie->light;

                        if (light && (rwObjectTestFlags(light, rpLIGHTLIGHTATOMICS)) &&
                            light->lightFrame != RWSRCGLOBAL(lightFrame))
                        {
                            const RwV3d *pos;
                            const RwSphere *sphere;
                            RwV3d distanceVector;
                            RwReal distanceSquare;
                            RwReal distance;

                            light->lightFrame = RWSRCGLOBAL(lightFrame);

                            /* Does the light intersect the atomic's bounding sphere */
                            pos = RwMatrixGetPos(RwFrameGetLTM(RpLightGetFrame(light)));
                            sphere = RpAtomicGetWorldBoundingSphere(atomic);

                            RwV3dSub(&distanceVector, &(sphere->center), pos);

                            distanceSquare = RwV3dDotProduct(&distanceVector, &distanceVector);

                            distance = light->radius + sphere->radius;

                            if (distanceSquare < distance * distance)
                            {
                                switch (RpLightGetType(light))
                                {
                                case rpLIGHTPOINT:
                                    if (point.numLights < D3D9MAXLIGHTS)
                                    {
                                        point.lights[point.numLights++] = light;
                                        lighting = TRUE;
                                    }
                                    break;

                                case rpLIGHTSPOT:
                                case rpLIGHTSPOTSOFT:
                                    if (spot.numLights < D3D9MAXLIGHTS)
                                    {
                                        spot.lights[spot.numLights++] = light;
                                        lighting = TRUE;
                                    }
                                    break;
                                }
                            }
                        }

                        curLight = rwLLLinkGetNext(curLight);
                    }

                    curSector = rwLLLinkGetNext(curSector);
                }
            }
        }
        else
        {
            const RpWorldSector *sector = (const RpWorldSector *)object;

            lighting = FALSE;

            /* Global lights */
            cur = rwLinkListGetFirstLLLink(&world->directionalLightList);
            end = rwLinkListGetTerminator(&world->directionalLightList);
            while (cur != end)
            {
                const RpLight *light = rwLLLinkGetData(cur, RpLight, inWorld);

                if (light && (rwObjectTestFlags(light, rpLIGHTLIGHTWORLD)))
                {
                    switch (RpLightGetType(light))
                    {
                    case rpLIGHTDIRECTIONAL:
                        if (directional.numLights < D3D9MAXLIGHTS)
                        {
                            directional.lights[directional.numLights++] = light;
                            lighting = TRUE;
                        }
                        break;

                    case rpLIGHTAMBIENT:
                        shaderConstantPtr->x += light->color.red;
                        shaderConstantPtr->y += light->color.green;
                        shaderConstantPtr->z += light->color.blue;
                        break;
                    }
                }

                cur = rwLLLinkGetNext(cur);
            }

            /* Local lights */
            RWSRCGLOBAL(lightFrame)++;

            cur = rwLinkListGetFirstLLLink(&sector->lightsInWorldSector);
            end = rwLinkListGetTerminator(&sector->lightsInWorldSector);
            while (cur != end)
            {
                const RpLightTie *lightTie = rwLLLinkGetData(cur, RpLightTie, lightInWorldSector);
                RpLight *light = lightTie->light;

                if (light && (rwObjectTestFlags(light, rpLIGHTLIGHTWORLD)) &&
                    light->lightFrame != RWSRCGLOBAL(lightFrame))
                {
                    light->lightFrame = RWSRCGLOBAL(lightFrame);

                    switch (RpLightGetType(light))
                    {
                    case rpLIGHTPOINT:
                        if (point.numLights < D3D9MAXLIGHTS)
                        {
                            point.lights[point.numLights++] = light;
                            lighting = TRUE;
                        }
                        break;

                    case rpLIGHTSPOT:
                    case rpLIGHTSPOTSOFT:
                        if (spot.numLights < D3D9MAXLIGHTS)
                        {
                            spot.lights[spot.numLights++] = light;
                            lighting = TRUE;
                        }
                        break;
                    }
                }

                cur = rwLLLinkGetNext(cur);
            }
        }

        shaderConstantPtr++;

        if (lighting)
        {
            RwUInt32 n;

            /* Directional lights: the direction, then the color */
            if (directional.numLights)
            {
                for (n = 0; n < directional.numLights; n++)
                {
                    const RpLight *light = directional.lights[n];

                    _rwD3D9VSGetNormalInLocalSpace(RwMatrixGetAt(RwFrameGetLTM(RpLightGetFrame(light))),
                                                   (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    shaderConstantPtr->x = light->color.red;
                    shaderConstantPtr->y = light->color.green;
                    shaderConstantPtr->z = light->color.blue;
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;
                }

                desc->numDirectionalLights = directional.numLights;
            }

            /* Point lights: a vector of four inverse radii for every four lights, then the position and the color */
            if (point.numLights)
            {
                RwReal *radius = (RwReal *)shaderConstantPtr;

                for (n = 0; n < point.numLights; n++)
                {
                    const RpLight *light = point.lights[n];

                    if ((n & 3) == 0)
                    {
                        radius = (RwReal *)shaderConstantPtr;
                        shaderConstantPtr++;
                    }

                    _rwD3D9VSGetPointInLocalSpace(RwMatrixGetPos(RwFrameGetLTM(RpLightGetFrame(light))),
                                                  (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    shaderConstantPtr->x = light->color.red;
                    shaderConstantPtr->y = light->color.green;
                    shaderConstantPtr->z = light->color.blue;
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    _rwD3D9VSGetRadiusInLocalSpace(RpLightGetRadius(light), radius);
                    *radius = 1.0f / *radius;
                    radius++;
                }

                desc->numPointLights = point.numLights;
            }

            /* Spot lights: the inverse radii, then the position, the direction, the cone and the color */
            if (spot.numLights)
            {
                RwReal *radius;
                RwUInt32 numRadius = 0;

                for (n = 0; n < spot.numLights; n++)
                {
                    const RpLight *light = spot.lights[n];
                    RwReal cosAngle;

                    if ((numRadius++ & 3) == 0)
                    {
                        radius = (RwReal *)shaderConstantPtr;
                        shaderConstantPtr++;
                    }

                    _rwD3D9VSGetPointInLocalSpace(RwMatrixGetPos(RwFrameGetLTM(RpLightGetFrame(light))),
                                                  (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    _rwD3D9VSGetNormalInLocalSpace(RwMatrixGetAt(RwFrameGetLTM(RpLightGetFrame(light))),
                                                   (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    cosAngle = (RwReal)RwCos(RpLightGetConeAngle(light));

                    if (RpLightGetType(light) != rpLIGHTSPOT && cosAngle < 0.999f)
                    {
                        const RwReal invRange = 1.0f / (1.0f - cosAngle);

                        shaderConstantPtr->x = invRange;
                        shaderConstantPtr->y = -cosAngle * invRange;
                    }
                    else
                    {
                        shaderConstantPtr->x = 1.0f / 0.001f;
                        shaderConstantPtr->y = -cosAngle * (1.0f / 0.001f);
                    }
                    shaderConstantPtr->z = 0.5f;
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    shaderConstantPtr->x = light->color.red;
                    shaderConstantPtr->y = light->color.green;
                    shaderConstantPtr->z = light->color.blue;
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    _rwD3D9VSGetRadiusInLocalSpace(RpLightGetRadius(light), radius);
                    *radius = 1.0f / *radius;
                    radius++;
                }

                desc->numSpotLights = spot.numLights;
            }
        }
    }
    else
    {
        shaderConstantPtr++;
    }

    return shaderConstantPtr;
}
#endif

void
_rpD3D9VertexShaderUpdateLightsColors(RwV4d *shaderConstantPtr, const _rpD3D9VertexShaderDescriptor *desc,
                                      RwReal ambientCoef, RwReal diffuseCoef)
{
    RwV4d *const start = shaderConstantPtr;
    RwUInt32 numLights, n;

    /* The ambient */
    shaderConstantPtr->x *= ambientCoef;
    shaderConstantPtr->y *= ambientCoef;
    shaderConstantPtr->z *= ambientCoef;
    shaderConstantPtr++;

    /* The directional lights: a direction and a color each */
    for (n = desc->numDirectionalLights; n > 0; n--)
    {
        shaderConstantPtr++;

        shaderConstantPtr->x *= diffuseCoef;
        shaderConstantPtr->y *= diffuseCoef;
        shaderConstantPtr->z *= diffuseCoef;
        shaderConstantPtr++;
    }

    /* The point lights: a vector of four ranges every four, then a position and a color each */
    numLights = desc->numPointLights;
    for (n = 0; n < numLights; n++)
    {
        if ((n & 3) == 0)
        {
            shaderConstantPtr++;
        }

        shaderConstantPtr++;

        shaderConstantPtr->x *= diffuseCoef;
        shaderConstantPtr->y *= diffuseCoef;
        shaderConstantPtr->z *= diffuseCoef;
        shaderConstantPtr++;
    }

    /* The spot lights: the ranges again, then three vectors and a color each */
    numLights = desc->numSpotLights;
    for (n = 0; n < numLights; n++)
    {
        if ((n & 3) == 0)
        {
            shaderConstantPtr++;
        }

        shaderConstantPtr += 3;

        shaderConstantPtr->x *= diffuseCoef;
        shaderConstantPtr->y *= diffuseCoef;
        shaderConstantPtr->z *= diffuseCoef;
        shaderConstantPtr++;
    }

    RwD3D9SetVertexShaderConstant(RWD3D9VSCONST_AMBIENT_OFFSET, start,
                                  (RwUInt32)((RwUInt8 *)shaderConstantPtr - (RwUInt8 *)start) / sizeof(RwV4d));
}

void
_rpD3D9VertexShaderUpdateMaterialColor(const RwRGBA *color, const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwV4d materialColor;

    materialColor.x = color->red * (1.0f / 255.0f);
    materialColor.y = color->green * (1.0f / 255.0f);
    materialColor.z = color->blue * (1.0f / 255.0f);
    materialColor.w = color->alpha * (1.0f / 255.0f);

    RwD3D9SetVertexShaderConstant(dispatch->offsetMaterialColor, &materialColor, 1);
}

/* Rockstar's: the SDK's tests the device's D3DPRASTERCAPS_FOGRANGE first, and works out the linear fog's terms with the
   other signs */
void
_rpD3D9VertexShaderUpdateFogData(const _rpD3D9VertexShaderDescriptor *desc,
                                 const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwV4d fogData;

    switch (desc->fogMode)
    {
    case rwD3D9VERTEXSHADERFOG_LINEAR:
    {
        const RwCamera *camera = (const RwCamera *)RWSRCGLOBAL(curCamera);

        const RwReal fogPlane = camera->fogPlane;

        fogData.x = 1.0f / (camera->farPlane - fogPlane);
        fogData.y = -(fogData.x * fogPlane);
        fogData.z = 0.0f;
        fogData.w = 1.0f;
        break;
    }

    case rwD3D9VERTEXSHADERFOG_EXP:
    case rwD3D9VERTEXSHADERFOG_EXP2:
    {
        RwReal fogDensity;

        RwD3D9GetRenderState(D3DRS_FOGDENSITY, &fogDensity);

        fogData.x = fogDensity * 1.442695f; /* log2(e) */
        fogData.y = 0.0f;
        fogData.z = 0.0f;
        fogData.w = 1.0f;
        break;
    }
    }

    RwD3D9SetVertexShaderConstant(dispatch->offsetFogRange, &fogData, 1);
}

void
_rpD3D9VertexShaderUpdateMorphingCoef(RwReal morphingCoef, const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwV4d morphingCoefs;

    morphingCoefs.x = morphingCoef;
    morphingCoefs.y = 1.0f - morphingCoef;
    morphingCoefs.z = 1.0f;
    morphingCoefs.w = 0.0f;

    RwD3D9SetVertexShaderConstant(dispatch->offsetMorphingCoef, &morphingCoefs, 1);
}

void
_rpD3DVertexShaderSetUVAnimMatrix(RwMatrix *matrix, const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwV4d uvAnimMatrix[2];

    uvAnimMatrix[0].x = matrix->right.x;
    uvAnimMatrix[0].y = matrix->up.x;
    uvAnimMatrix[0].z = matrix->at.x;
    uvAnimMatrix[0].w = matrix->pos.x;

    uvAnimMatrix[1].x = matrix->right.y;
    uvAnimMatrix[1].y = matrix->up.y;
    uvAnimMatrix[1].z = matrix->at.y;
    uvAnimMatrix[1].w = matrix->pos.y;

    RwD3D9SetVertexShaderConstant(dispatch->offsetEffect, uvAnimMatrix, 2);
}

void
_rpD3D9VertexShaderSetEnvMatrix(RwFrame *frame, const _rpD3D9VertexShaderDescriptor *desc,
                                const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    /* Takes a normal's x and y in camera space from [-1, 1] to texture coordinates */
    static const RwMatrix texMat = {
        {0.5f, 0.0f, 0.0f}, 0,
        {0.0f, -0.5f, 0.0f}, 0,
        {0.0f, 0.0f, 1.0f}, 0,
        {0.0f, 0.0f, 0.0f}, 0};

    const RwUInt32 effect = desc->effect;

    if (effect == rwD3D9VERTEXSHADEREFFECT_ENVMAP || effect == rwD3D9VERTEXSHADEREFFECT_BUMPENVMAP)
    {
        __declspec(align(16)) D3DXMATRIX result;

        if (frame)
        {
            RwMatrix invMtx;
            RwMatrix tmpMtx;

            RwMatrixInvert(&invMtx, RwFrameGetLTM(frame));
            RwMatrixMultiply(&tmpMtx, &invMtx, &texMat);

            _rwD3D9VSGetWorldNormalizedMultiplyTransposeMatrix(&result, &tmpMtx);
        }
        else
        {
            _rwD3D9VSGetWorldNormalizedViewMultiplyTransposeMatrix(&result, &texMat);
        }

        result._14 = 0.5f;
        result._24 = 0.5f;

        if (effect == rwD3D9VERTEXSHADEREFFECT_ENVMAP)
        {
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect, &result, 2);
        }
        else
        {
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect + 2, &result, 2);
        }
    }
    else
    {
        RwFrame *cameraFrame;
        const RwMatrix *cameraLTM;
        RwV3d cameraPosition;
        __declspec(align(16)) D3DXMATRIX result;

        cameraFrame = RwCameraGetFrame((RwCamera *)RWSRCGLOBAL(curCamera));
        cameraLTM = RwFrameGetLTM(cameraFrame);
        _rwD3D9VSGetPointInLocalSpace(RwMatrixGetPos(cameraLTM), &cameraPosition);

        _rwD3D9VSGetWorldNormalizedTransposeMatrix(&result);

        if (effect == rwD3D9VERTEXSHADEREFFECT_CUBEMAP)
        {
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect, &cameraPosition, 1);
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect + 1, &result, 3);
        }
        else
        {
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect + 2, &cameraPosition, 1);
            RwD3D9SetVertexShaderConstant(dispatch->offsetEffect + 3, &result, 3);
        }
    }
}

void
_rpD3D9VertexShaderSetBumpMatrix(RwFrame *frame, RwReal factor, const _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    RwMatrix invMtx;
    __declspec(align(16)) D3DXMATRIX result;

    if (frame == NULL)
    {
        frame = RwCameraGetFrame(RWSRCGLOBAL(curCamera));
    }

    RwMatrixInvert(&invMtx, RwFrameGetLTM(frame));

    _rwD3D9VSGetWorldMultiplyTransposeMatrix(&result, &invMtx);

    result._11 *= factor;
    result._12 *= factor;
    result._13 *= factor;
    result._14 = 0.0f;

    result._21 *= factor;
    result._22 *= factor;
    result._23 *= factor;
    result._24 = 0.0f;

    RwD3D9SetVertexShaderConstant(dispatch->offsetEffect, &result, 2);
}
