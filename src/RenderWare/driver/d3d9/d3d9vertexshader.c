#include "D3D9pipe.h"
#include "d3d9device.h"

#include <string.h>

/* D3DX's matrix types, from the DirectX 9.0b SDK in deps, as d3d9device.h reaches d3d9.h */
#include "../../../../deps/dx90bsdk/sdk/Include/d3dx9math.h"

/* The D3D9 vertex shader cache and the default vertex shader pipeline callbacks (the SDK's
   world/pipe/p2/d3d9/d3d9vertexshader.c, rpworld.lib's d3d9vertexshader.obj, which has the game's bytes but for
   _rpD3D9VertexShaderUpdateFogData and _rpD3D9GenerateVertexShader, the latter only two fog range tests and register
   colouring off). Android's driver is OpenGL, so only RenderWare's names carry over: function and global names are
   the SDK object's symbols, and the bodies come from the asm */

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

/* (rwcol, 2026-11-14) _rpD3D9GetVertexShader matches with the cache hit as an early return of its own, its three
   statements repeated in the found arm, where the draft had both arms fall into one tail under a test of index (index
   = 0 for a hit). VC6 allocates registers before it cross-jumps the two identical tails into one, so before the merge
   the found arm's block (`&VertexShaderCache[index]`) also holds the tail's LastVertexShaderDesc load (n 2 -> 3, +4):
   index rises from 72 to 76, above the search's low bound (74), is coloured first and takes esi as the original's
   does. The code after the merge is the old draft's apart from those registers. */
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
    RwInt32 index;
    void *shader;

    if (LastVertexShaderDesc->desc == *(const RwUInt32 *)desc)
    {
        LastVertexShaderDesc->lastUsed = RWSRCGLOBAL(renderFrame);

        *dispatch = LastVertexShaderDesc->dispatch;

        return LastVertexShaderDesc->shader;
    }

    index = D3D9VertexShaderCacheFind(*(const RwUInt32 *)desc);

    if (index >= 0)
    {
        LastVertexShaderDesc = &VertexShaderCache[index];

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

#ifdef NONMATCHING
/* D3DX's shader assembler, for the draft below only */
#include "../../../../deps/dx90bsdk/sdk/Include/d3dx9shader.h"

/* Writes a vertex shader for the descriptor in assembly, works out where its constants go (dispatch) and assembles
   it. rpworld.lib's d3d9vertexshader.obj is NOT a later revision (an older note here said so): it's 67-96 masked
   instructions off the exe, and it guides the statements and the names of the statics (TextArray, elements,
   maskelements, replicateelements). From it, the condition codes (numTexCoords > 0), the skinning loops' mad arm
   first, each light type's loop inside its count's test with the clamp written 4-first, the effect switch's case
   order (ENVMAP ahead of BUMPENVMAP and BUMPMAP), the -1 offsets set ahead of the descriptor's fields, effect read
   first of the five fields, and the six FAKEMATCH (#2898) parts below take it from 605 to 63 masked instructions
   (registers and esp slots masked). With effect read first (the other 119 orders are all further off) the prologue
   has the exe's registers throughout: desc in ebx up to the memset, then dispatch in esi, and no constant 1 in ebx.

   Where it differs from the SDK's object (its text isn't available): the object tests the device's
   D3DPRASTERCAPS_FOGRANGE (_RwD3D9DeviceCaps.RasterCaps & 0x100000) twice, before giving fog a range constant and
   before writing "dp4 oFog"; the exe has neither test, so neither has this. The object also keeps modulateMaterial
   in esi in the prologue, where the exe (and this) keep it in its frame slot. Everything else left is register
   colouring, with the same statements in the same order: the exe keeps desc in eax from the prelit test into the
   texture coordinate switch (reloading it after each rwsprintf), so the switch's first two arms load
   RwEngineInstance into different registers and keep two rwsprintf calls, where this reloads desc in each arm and
   cross-jumps the two calls into one (likely a piece of desc that VC6 leaves in memory here at weight 0 or below,
   with three reloads against three uses); the spot lights' first loop keeps numLightsGroup in ebx in the exe and
   on the stack here, where this gives ebx to the "+ 2 + i * 4" offset that it shares with "+ 1 + i * 4" (the exe
   works out both from the "+ 3" counter at each use; every spelling of the three offsets compiles the same). Those
   shift VC6's round-robin scratch picks, which gives most of the single-register differences further down, and one
   frame slot (useTangents) is placed lower here than in the exe.

   (r75c, 2026-11-16) VC6 colour log with the spill hook, on desc's piece from the prelit test to the switch's first
   two arms. Its blocks are the same as the exe's (the prelit test, the three prints, the two flag tests, the switch
   head and dispatch, the two arms; the default arm and the morphing test after the switch are other pieces in both),
   and it comes up in the second round at prio 1 with weight -2 and eax, ecx and edx free. -2 is 2 for each of its
   three uses less 2 for each of its four loads (the entry plus one reload per print), so VC6 leaves it in memory and
   splits it at its loads. It needs weight 1 or more, i.e. two more references to desc inside it that make no code.
   Probes (volatile byte reads, not kept) show it: one read before the useNormals test and one before the useTangents
   test give weight 2, and desc takes eax through the whole stretch with the exe's registers for all three prints
   (rotor "dac"); a read placed after a print's rwsprintf, in the call's block, adds nothing. One read at the switch
   head alone (weight 0) splits it so that the arms' piece takes eax: the two calls stop being cross-jumped and the
   RwEngineInstance rotor matches the exe's from the first arm to the end of the function (238 -> 213 masked, the
   probe's own load included). Splitting the texcoord0 case into three arms with the same body also gives weight 2 and
   eax at the prelit test, but VC6 keeps the extra arms. Adding the SDK object's two FOGRANGE tests makes everything up
   to the prelit test equal to the SDK object register for register, but desc still isn't in eax there, so the SDK's
   text differs from this inside the stretch too. Without effect on the weight: the switch's case order (any of the
   three arms first), the tangent test nested inside the normal one, `!= 0` on prelit, `>= 2` on the DUAL arm.
   useTangents' slot: the exe's frame from 0x08 up is useNormals, numWeights, the two -1 offsets, modulateMaterial,
   effect, fogMode, useTangents, normalizeNormals; this puts useTangents right after useNormals. Moving its declaration
   (first, after the five fields, after offset, between the fields) only reorders the initialising stores.

   (r75d, 2026-11-16) 266 -> 68 masked (cut copy: 238 -> 38, and 222 -> 58 against the SDK object). No natural text
   gives desc the two references it needs: every code-free reference is folded before the weights are counted, the
   exe has no extra instruction anywhere in the stretch, there's no SDK text and Android has no D3D9 code, and the
   natural forms that carry code (switch (desc->effect), `useNormals && desc->normals` on one or both flag tests) are
   all further off. So two tagged volatile reads stay: one before the useTangents test and one at the switch head.
   Of all 21 placements of one or two reads (before the prelit, useNormals or useTangents test, at the switch head,
   in either arm), these two give the stretch the exe's registers but for one rotor pick (the read's own byte
   register moves the tangent print's RwEngineInstance load from ecx to edx). The pair named in r75c's note (before
   the useNormals and useTangents tests) is weight 2 too but pulls the default arm into the piece (+37). The spot
   loop has the same kind of cause: in the first round its numLightsGroup piece (prio 276) loses ebx to the
   "+ 2 + i * 4" temp (prio 384; it's a common subexpression of the "+ 3" counter less 1, with "+ 1" taken from it),
   and VC6's drop takes numLightsGroup's last free register. prio here is each reference times its block's weight
   (ranges times loop depth) less the weights of the blocks it is only live through, so one more reference in the
   inner loop's body (block weight 64) gives numLightsGroup 404 and ebx; the temp then gets no register and VC6 works
   out both offsets from ebp ("+ 3") as the exe does. Every spelling of the offsets compiles the same, so the
   reference is a third tagged volatile read, placed before the "dp3 r7.w" print (of the eight places in the body,
   the one that moves the fewest instructions). With it numLightsGroup leaves the frame and the whole function's
   registers match the exe's apart from the reads themselves and the scratch picks right after them (the tangent
   print's RwEngineInstance load, and eax for edx in the spot loop's "+ 2" lea).
   Left: the reads (3 instructions, 4 picks) and the frame, which now has the exe's 14 slots but other
   pairings: here useNormals shares with base, numLights with useTangents, and numLightsType with numWeights and
   offset; in the exe useNormals shares with the directional constant (the slot it sets to 6), numLights with
   numWeights, useTangents with base and numLightsType with normalizeNormals.

   (r75e, 2026-11-17) The spot loop's read is gone and the frame is the exe's. The spot loop takes the light's first
   constant into offset and writes the other two as offset + 1 and offset + 2 (tagged above): VC6 then forms no
   "+ 2" temp, numLightsGroup keeps ebx and the loop is the exe's instruction for instruction with no extra
   reference. The frame came from the exe's slot sharing read through VC6's packer (each local goes, in reference
   order, into the newest slot it doesn't conflict with): base (12 memory references) can only sit in useTangents'
   slot (4) if it is not one variable with 12 references but three with 4 each, so numLightsType, base and
   numLightsGroup are declared in each light type's block, as the exe's slots show (numLightsType then joins
   normalizeNormals, numLights numWeights and the directional constant useNormals). useNormals and useTangents are
   declared ahead of normalReg, the order of the exe's zero stores. Cut copy: 38 -> 33 masked and 124 -> 47 raw,
   which is the two desc reads, the one rotor pick after them and relocations. The desc reads still have no
   code-free replacement: copies of desc are propagated, and dead reads, empty ifs, `desc = desc`, `x && x` and
   `?:` forms are all folded before the weights are counted (the piece stays at weight -2). */
void *
_rpD3D9GenerateVertexShader(const _rpD3D9VertexShaderDescriptor *desc, _rpD3D9VertexShaderDispatchDescriptor *dispatch)
{
    static RwChar TextArray[4096];
    static const RwChar elements[4] = {'x', 'y', 'z', 'w'};
    static const RwChar *maskelements[4] = {"x", "xy", "xyz", "xyzw"};
    static const RwChar *replicateelements[4] = {"xxx", "yyy", "zzz", "www"};

    RwBool useNormals = FALSE;
    RwBool useTangents = FALSE;
    const RwChar *normalReg = NULL;
    const RwChar *posReg;
    RwChar *pText;
    LPD3DXBUFFER code = NULL;
    void *shader = NULL;
    RwUInt32 numWeights, normalizeNormals, modulateMaterial, effect, fogMode;
    RwUInt32 offsetPointLights = (RwUInt32)-1;
    RwUInt32 offsetSpotLights = (RwUInt32)-1;
    RwUInt32 constant;
    RwUInt32 numLights, i;
    RwUInt32 offset;

    effect = desc->effect;
    numWeights = desc->numWeights;
    normalizeNormals = desc->normalizeNormals;
    modulateMaterial = desc->modulateMaterial;
    fogMode = desc->fogMode;

    /* Lighting and the effects that need normals */
    if (desc->numDirectionalLights || desc->numPointLights || desc->numSpotLights ||
        effect == rwD3D9VERTEXSHADEREFFECT_BUMPMAP || effect == rwD3D9VERTEXSHADEREFFECT_ENVMAP ||
        effect == rwD3D9VERTEXSHADEREFFECT_BUMPENVMAP || effect == rwD3D9VERTEXSHADEREFFECT_NORMALMAP ||
        effect == rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP || effect == rwD3D9VERTEXSHADEREFFECT_CUBEMAP ||
        effect == rwD3D9VERTEXSHADEREFFECT_BUMPCUBEMAP)
    {
        if (desc->normals)
        {
            useNormals = TRUE;

            if (effect == rwD3D9VERTEXSHADEREFFECT_NORMALMAP || effect == rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP)
            {
                useTangents = TRUE;
            }
        }
    }

    /* Where the constants go */
    memset(dispatch, 0xFF, sizeof(_rpD3D9VertexShaderDispatchDescriptor));

    constant = RWD3D9VSCONST_LIGHTS_OFFSET;

    if (desc->numDirectionalLights)
    {
        constant = RWD3D9VSCONST_LIGHTS_OFFSET + desc->numDirectionalLights * 2;
    }

    if (desc->numPointLights)
    {
        offsetPointLights = constant;
        constant += ((RwInt32)(desc->numPointLights + 3)) / 4 + desc->numPointLights * 2;
    }

    if (desc->numSpotLights)
    {
        offsetSpotLights = constant;
        constant += ((RwInt32)(desc->numSpotLights + 3)) / 4 + desc->numSpotLights * 4;
    }

    if (modulateMaterial)
    {
        dispatch->offsetMaterialColor = (RwUInt8)constant;
        constant++;
    }

    if ((RwInt32)fogMode > 0)
    {
        dispatch->offsetFogRange = (RwUInt8)constant;
        constant++;
    }

    if (desc->morphing)
    {
        dispatch->offsetMorphingCoef = (RwUInt8)constant;
        constant++;
    }

    if (numWeights > 0)
    {
        dispatch->offsetBoneMatrices = (RwUInt8)constant;
    }

    if (effect != rwD3D9VERTEXSHADEREFFECT_NONE)
    {
        /* FAKEMATCH (#2898): a local the object's register shows across the byte store, name invented */
        const RwUInt32 numConstantsEffect = D3D9NumConstantsEffect[effect];

        if (numConstantsEffect != 0)
        {
            if (numWeights > 0)
            {
                dispatch->offsetEffect = (RwUInt8)(_rwD3D9VertexShaderMaxConstants - numConstantsEffect);
            }
            else
            {
                dispatch->offsetEffect = (RwUInt8)constant;
                constant += numConstantsEffect;
            }
        }
    }

    /* The version */
    switch (D3D9UseVersion)
    {
        case 0x0a:
            pText = TextArray + rwsprintf(TextArray, "vs_1_1\n");
            break;

        case 0x14:
            pText = TextArray + rwsprintf(TextArray, "vs_2_0\n");
            break;

        case 0x19:
            pText = TextArray + rwsprintf(TextArray, "vs_2_x\n");
            break;

        default:
            return NULL;
    }

    /* The declarations */
    pText += rwsprintf(pText, "dcl_position0 v0\n");

    if (numWeights > 0)
    {
        if (numWeights > 1)
        {
            pText += rwsprintf(pText, "dcl_blendweight0 v1\n");
        }

        pText += rwsprintf(pText, "dcl_blendindices0 v2\n");
    }

    if (desc->prelit)
    {
        pText += rwsprintf(pText, "dcl_color0 v4\n");
    }

    if (useNormals)
    {
        pText += rwsprintf(pText, "dcl_normal0 v3\n");
    }

    /* FAKEMATCH (#2898): a volatile read of desc here and at the switch (two more references in blocks without a
       call), so desc's piece from the prelit test to the switch arms has weight 2 and stays in eax as in the exe */
    *(volatile RwUInt8 *)desc;
    if (useTangents)
    {
        pText += rwsprintf(pText, "dcl_tangent0 v13\n");
    }

    *(volatile RwUInt8 *)desc;
    switch (effect)
    {
        case rwD3D9VERTEXSHADEREFFECT_BUMPMAP:
        case rwD3D9VERTEXSHADEREFFECT_ENVMAP:
        case rwD3D9VERTEXSHADEREFFECT_BUMPENVMAP:
        case rwD3D9VERTEXSHADEREFFECT_DUALREPLICATE:
        case rwD3D9VERTEXSHADEREFFECT_UVANIM:
        case rwD3D9VERTEXSHADEREFFECT_CUBEMAP:
        case rwD3D9VERTEXSHADEREFFECT_BUMPCUBEMAP:
            if (desc->numTexCoords > 0)
            {
                pText += rwsprintf(pText, "dcl_texcoord0 v5\n");
            }
            break;

        case rwD3D9VERTEXSHADEREFFECT_DUAL:
        case rwD3D9VERTEXSHADEREFFECT_DUALUVANIM:
            if (desc->numTexCoords > 1)
            {
                pText += rwsprintf(pText, "dcl_texcoord1 v6\n");
            }
            break;

        default:
            for (i = 0; i < desc->numTexCoords; i++)
            {
                pText += rwsprintf(pText, "dcl_texcoord%u v%u\n", i, i + 5);
            }
            break;
    }

    if (desc->morphing)
    {
        pText += rwsprintf(pText, "dcl_position1 v14\n");

        if (useNormals)
        {
            pText += rwsprintf(pText, "dcl_normal1 v15\n");
        }
    }

    /* The position (and normal): morphed, skinned, or as they are */
    posReg = "v0";

    if (useNormals)
    {
        normalReg = "v3";
    }

    if (!desc->morphing && numWeights == 0)
    {
        pText += rwsprintf(pText, "m4x4 oPos.xyzw, v0, c[0]\n");
    }
    else
    {
        if (desc->morphing)
        {
            offset = dispatch->offsetMorphingCoef;

            if (numWeights == 0)
            {
                pText += rwsprintf(pText, "mul r3, v0, c[%d].x\n", offset);
                pText += rwsprintf(pText, "mad r3, v14, c[%d].y, r3\n", offset);
                posReg = "r3";

                if (useNormals)
                {
                    pText += rwsprintf(pText, "mul r5, v3, c[%d].x\n", offset);
                    pText += rwsprintf(pText, "mad r5, v15, c[%d].y, r5\n", offset);
                    normalReg = "r5";
                }
            }
            else
            {
                pText += rwsprintf(pText, "mul r2, v0, c[%d].x\n", offset);
                pText += rwsprintf(pText, "mad r2, v14, c[%d].y, r2\n", offset);
                posReg = "r2";

                if (useNormals)
                {
                    pText += rwsprintf(pText, "mul r4, v3, c[%d].x\n", offset);
                    pText += rwsprintf(pText, "mad r4, v15, c[%d].y, r4\n", offset);
                    normalReg = "r4";
                }
            }
        }

        if (numWeights > 0)
        {
            if (numWeights == 1)
            {
                if (D3D9UseVersion == 0x0a)
                {
                    pText += rwsprintf(pText, "mov a0.x, v2.x\n");
                }
                else
                {
                    pText += rwsprintf(pText, "mova a0.x, v2.x\n");
                }

                pText += rwsprintf(pText, "m4x3 r3.xyz, %s, c[a0.x + %d]\n", posReg, constant);

                if (useNormals)
                {
                    pText += rwsprintf(pText, "m3x3 r5.xyz, %s, c[a0.x + %d]\n", normalReg, constant);
                }
            }
            else if (useNormals)
            {
                /* Blend the bone matrices first, then transform both */
                if (D3D9UseVersion >= 0x14)
                {
                    pText += rwsprintf(pText, "mova a0.%s, v2\n", maskelements[numWeights - 1]);

                    for (i = 0; i < numWeights; i++)
                    {
                        if (i != 0)
                        {
                            pText += rwsprintf(pText, "mad r8, v1.%c, c[a0.%c + %d], r8\n", elements[i], elements[i],
                                               constant);
                            pText += rwsprintf(pText, "mad r9, v1.%c, c[a0.%c + %d], r9\n", elements[i], elements[i],
                                               constant + 1);
                            pText += rwsprintf(pText, "mad r10, v1.%c, c[a0.%c + %d], r10\n", elements[i],
                                               elements[i], constant + 2);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mul r8, v1.%c, c[a0.%c + %d]\n", elements[i], elements[i],
                                               constant);
                            pText += rwsprintf(pText, "mul r9, v1.%c, c[a0.%c + %d]\n", elements[i], elements[i],
                                               constant + 1);
                            pText += rwsprintf(pText, "mul r10, v1.%c, c[a0.%c + %d]\n", elements[i], elements[i],
                                               constant + 2);
                        }
                    }
                }
                else
                {
                    for (i = 0; i < numWeights; i++)
                    {
                        pText += rwsprintf(pText, "mov a0.x, v2.%c\n", elements[i]);

                        if (i != 0)
                        {
                            pText += rwsprintf(pText, "mad r8, v1.%c, c[a0.x + %d], r8\n", elements[i], constant);
                            pText += rwsprintf(pText, "mad r9, v1.%c, c[a0.x + %d], r9\n", elements[i], constant + 1);
                            pText += rwsprintf(pText, "mad r10, v1.%c, c[a0.x + %d], r10\n", elements[i],
                                               constant + 2);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mul r8, v1.%c, c[a0.x + %d]\n", elements[i], constant);
                            pText += rwsprintf(pText, "mul r9, v1.%c, c[a0.x + %d]\n", elements[i], constant + 1);
                            pText += rwsprintf(pText, "mul r10, v1.%c, c[a0.x + %d]\n", elements[i], constant + 2);
                        }
                    }
                }

                pText += rwsprintf(pText, "m4x3 r3.xyz, %s, r8\n", posReg);
                pText += rwsprintf(pText, "m3x3 r5.xyz, %s, r8\n", normalReg);
            }
            else
            {
                /* Transform by each bone and blend the results */
                if (D3D9UseVersion >= 0x14)
                {
                    pText += rwsprintf(pText, "mova a0.%s, v2\n", maskelements[numWeights - 1]);

                    for (i = 0; i < numWeights; i++)
                    {
                        pText += rwsprintf(pText, "m4x3 r5.xyz, %s, c[a0.%c + %d]\n", posReg, elements[i], constant);

                        if (i == 0)
                        {
                            pText += rwsprintf(pText, "mul r3.xyz, v1.%c, r5.xyz\n", elements[i]);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mad r3.xyz, v1.%c, r5.xyz, r3.xyz\n", elements[i]);
                        }
                    }
                }
                else
                {
                    for (i = 0; i < numWeights; i++)
                    {
                        pText += rwsprintf(pText, "mov a0.x, v2.%c\n", elements[i]);
                        pText += rwsprintf(pText, "m4x3 r5.xyz, %s, c[a0.x + %d]\n", posReg, constant);

                        if (i == 0)
                        {
                            pText += rwsprintf(pText, "mul r3.xyz, v1.%c, r5.xyz\n", elements[i]);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mad r3.xyz, v1.%c, r5.xyz, r3.xyz\n", elements[i]);
                        }
                    }
                }
            }

            posReg = "r3";

            if (useNormals)
            {
                normalReg = "r5";
            }
        }

        pText += rwsprintf(pText, "mov r3.w, v0.w\n");
        pText += rwsprintf(pText, "m4x4 oPos.xyzw, r3, c[0]\n");
    }

    /* Fog */
    if ((RwInt32)fogMode > 0)
    {
        offset = dispatch->offsetFogRange;

        pText += rwsprintf(pText, "dp4 r0.w, %s, c[3]\n", posReg);

        switch (fogMode)
        {
            case rwD3D9VERTEXSHADERFOG_LINEAR:
                pText += rwsprintf(pText, "mad oFog, r0.w, c[%d].x, c[%d].y\n", offset, offset);
                break;

            case rwD3D9VERTEXSHADERFOG_EXP:
                pText += rwsprintf(pText, "mul r0.w, r0.w, c[%d].x\n", offset);
                pText += rwsprintf(pText, "expp r0.w, r0.w\n");
                pText += rwsprintf(pText, "rcp oFog, r0.w\n");
                break;

            case rwD3D9VERTEXSHADERFOG_EXP2:
                pText += rwsprintf(pText, "mul r0.w, r0.w, c[%d].x\n", offset);
                pText += rwsprintf(pText, "mul r0.w, r0.w, r0.w\n");
                pText += rwsprintf(pText, "expp r0.w, r0.w\n");
                pText += rwsprintf(pText, "rcp oFog, r0.w\n");
                break;
        }
    }

    if (useNormals && normalizeNormals)
    {
        pText += rwsprintf(pText, "dp3 r5.w, %s, %s\n", normalReg, normalReg);
        pText += rwsprintf(pText, "rsq r5.w, r5.w\n");
        pText += rwsprintf(pText, "mul r5.xyz, %s, r5.w\n", normalReg);
        normalReg = "r5";
    }

    if (!useTangents)
    {
        /* Vertex lighting */
        numLights = desc->numDirectionalLights + desc->numPointLights + desc->numSpotLights;

        if (useNormals && numLights > 0)
        {
            if (desc->prelit)
            {
                pText += rwsprintf(pText, "add r11, v4, c[4]\n");
            }
            else
            {
                pText += rwsprintf(pText, "mov r11, c[4]\n");
            }

            /* Directional lights, four at a time */
            if (desc->numDirectionalLights)
            {
                RwUInt32 numLightsType, base, numLightsGroup;

                numLightsType = desc->numDirectionalLights;

                for (base = 0; base < numLightsType; base += 4)
                {
                    /* FAKEMATCH (#2898): the object sets the constant up after the loop's guard and steps it by 8
                       with base, as a strength-reduced base * 2 does */
                    constant = RWD3D9VSCONST_LIGHTS_OFFSET + 1 + base * 2;
                    numLightsGroup = 4;
                    if (numLightsType - base < 4)
                    {
                        numLightsGroup = numLightsType - base;
                    }

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        pText += rwsprintf(pText, "dp3 r6.%c, c[%d], %s\n", elements[i], constant - 1 + i * 2,
                                           normalReg);
                    }

                    pText += rwsprintf(pText, "max r6.%s, c[5].w, -r6.%s\n", maskelements[numLightsGroup - 1],
                                       maskelements[numLightsGroup - 1]);

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        if (numLights <= 1 && !modulateMaterial)
                        {
                            pText += rwsprintf(pText, "mad oD0, c[%d], r6.%c, r11\n", constant + i * 2, elements[i]);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mad r11.xyz, c[%d].xyz, r6.%s, r11.xyz\n", constant + i * 2,
                                               replicateelements[i]);
                        }

                        numLights--;
                    }
                }
            }

            /* Point lights, four at a time, each group with its ranges in a constant of its own */
            if (desc->numPointLights)
            {
                RwUInt32 numLightsType, base, numLightsGroup;

                numLightsType = desc->numPointLights;

                for (base = 0; base < numLightsType; base += 4)
                {
                    const RwChar *mask;

                    numLightsGroup = 4;
                    if (numLightsType - base < 4)
                    {
                        numLightsGroup = numLightsType - base;
                    }

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        pText += rwsprintf(pText, "add r7.xyz, -c[%d].xyz, %s.xyz\n", offsetPointLights + 1 + i * 2,
                                           posReg);
                        pText += rwsprintf(pText, "dp3 r1.%c, r7, r7\n", elements[i]);
                        pText += rwsprintf(pText, "rsq r1.%c, r1.%c\n", elements[i], elements[i]);
                        pText += rwsprintf(pText, "dp3 r6.%c, %s, r7\n", elements[i], normalReg);
                    }

                    mask = maskelements[numLightsGroup - 1];

                    pText += rwsprintf(pText, "max r8.%s, c[%d].%s, r1.%s\n", mask, offsetPointLights, mask, mask);
                    pText += rwsprintf(pText, "max r6.%s, c[%d].wwww, -r6.%s\n", mask, offsetPointLights + 1, mask);
                    pText += rwsprintf(pText, "add r8.%s, -c[%d].%s, r8.%s\n", mask, offsetPointLights, mask, mask);
                    pText += rwsprintf(pText, "mul r6.%s, r6.%s, r8.%s\n", mask, mask, mask);

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        if (numLights <= 1 && !modulateMaterial)
                        {
                            pText += rwsprintf(pText, "mad oD0, c[%d], r6.%c, r11\n", offsetPointLights + 2 + i * 2,
                                               elements[i]);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mad r11.xyz, c[%d].xyz, r6.%s, r11.xyz\n",
                                               offsetPointLights + 2 + i * 2, replicateelements[i]);
                        }

                        numLights--;
                    }

                    offsetPointLights += numLightsGroup * 2 + 1;
                }
            }

            /* Spot lights, four at a time */
            if (desc->numSpotLights)
            {
                RwUInt32 numLightsType, base, numLightsGroup;

                numLightsType = desc->numSpotLights;

                for (base = 0; base < numLightsType; base += 4)
                {
                    const RwChar *mask;

                    numLightsGroup = 4;
                    if (numLightsType - base < 4)
                    {
                        numLightsGroup = numLightsType - base;
                    }

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        /* FAKEMATCH (#2898): the light's first constant in offset, with the other two as offset + 1
                           and + 2, so VC6 has no "+ 2" temp to give ebx and keeps numLightsGroup there as the exe
                           does; the direct "offsetSpotLights + K + i * 4" spellings all leave it on the stack */
                        offset = offsetSpotLights + 1 + i * 4;
                        pText += rwsprintf(pText, "add r7.xyz, -c[%d].xyz, %s.xyz\n", offset,
                                           posReg);
                        pText += rwsprintf(pText, "dp3 r1.%c, r7, r7\n", elements[i]);
                        pText += rwsprintf(pText, "rsq r1.%c, r1.%c\n", elements[i], elements[i]);
                        pText += rwsprintf(pText, "dp3 r6.%c, %s, r7\n", elements[i], normalReg);
                        pText += rwsprintf(pText, "mul r7.xyz, r7.xyz, r1.%c\n", elements[i]);
                        pText += rwsprintf(pText, "dp3 r7.w, r7, c[%d]\n", offset + 1);
                        pText += rwsprintf(pText, "mad r9.%c, r7.w, c[%d].x, c[%d].y\n", elements[i],
                                           offset + 2, offset + 2);
                    }

                    mask = maskelements[numLightsGroup - 1];

                    pText += rwsprintf(pText, "max r8.%s, c[%d].%s, r1.%s\n", mask, offsetSpotLights, mask, mask);
                    pText += rwsprintf(pText, "max r9.%s, c[%d].wwww, r9.%s\n", mask, offsetSpotLights + 1, mask);
                    pText += rwsprintf(pText, "max r6.%s, c[%d].wwww, -r6.%s\n", mask, offsetSpotLights + 1, mask);
                    pText += rwsprintf(pText, "add r8.%s, -c[%d].%s, r8.%s\n", mask, offsetSpotLights, mask, mask);
                    pText += rwsprintf(pText, "mul r6.%s, r6.%s, r8.%s\n", mask, mask, mask);
                    pText += rwsprintf(pText, "mul r6.%s, r6.%s, r9.%s\n", mask, mask, mask);

                    for (i = 0; i < numLightsGroup; i++)
                    {
                        if (numLights <= 1 && !modulateMaterial)
                        {
                            pText += rwsprintf(pText, "mad oD0, c[%d], r6.%c, r11\n", offsetSpotLights + 4 + i * 4,
                                               elements[i]);
                        }
                        else
                        {
                            pText += rwsprintf(pText, "mad r11.xyz, c[%d].xyz, r6.%s, r11.xyz\n",
                                               offsetSpotLights + 4 + i * 4, replicateelements[i]);
                        }

                        numLights--;
                    }

                    offsetSpotLights += numLightsGroup * 4 + 1;
                }
            }

            if (modulateMaterial)
            {
                pText += rwsprintf(pText, "mul oD0, r11, c[%d]\n", dispatch->offsetMaterialColor);
            }
        }
        else if (modulateMaterial)
        {
            if (desc->prelit)
            {
                pText += rwsprintf(pText, "add r11, v4, c[4]\n");
            }
            else
            {
                pText += rwsprintf(pText, "mov r11, c[4]\n");
            }

            pText += rwsprintf(pText, "mul oD0, r11, c[%d]\n", dispatch->offsetMaterialColor);
        }
        else if (desc->prelit)
        {
            pText += rwsprintf(pText, "add oD0, v4, c[4]\n");
        }
        else
        {
            pText += rwsprintf(pText, "mov oD0, c[4]\n");
        }
    }
    else
    {
        /* Normal maps: the light in tangent space, into a texture coordinate (or the colours) */
        if (numWeights > 0)
        {
            if (numWeights == 1)
            {
                pText += rwsprintf(pText, "m3x3 r4.xyz, v13, c[a0.x + %d]\n", constant);
            }
            else
            {
                pText += rwsprintf(pText, "m3x3 r4.xyz, v13, r8\n");
            }

            if (normalizeNormals)
            {
                pText += rwsprintf(pText, "dp3 r4.w, r4, r4\n");
                pText += rwsprintf(pText, "rsq r4.w, r4.w\n");
                pText += rwsprintf(pText, "mul r4.xyz, r4, r4.w\n");
            }

            pText += rwsprintf(pText, "slt r4.w, v13.w, v13.w\n");
        }
        else
        {
            pText += rwsprintf(pText, "mov r4, v13\n");
        }

        if (desc->morphing || numWeights > 0)
        {
            pText += rwsprintf(pText, "mov %s.w, v3.w\n", normalReg);
        }

        pText += rwsprintf(pText, "mul r2, r4.zxyw, %s.yzxw\n", normalReg);
        pText += rwsprintf(pText, "mad r2, r4.yzxw, %s.zxyw, -r2\n", normalReg);

        if (normalizeNormals)
        {
            pText += rwsprintf(pText, "dp3 r2.w, r2, r2\n");
            pText += rwsprintf(pText, "rsq r2.w, r2.w\n");
            pText += rwsprintf(pText, "mul r2.xyz, r2, r2.w\n");
        }

        if (desc->prelit)
        {
            pText += rwsprintf(pText, "mov oD0, v4\n");
        }

        if (desc->numDirectionalLights)
        {
            pText += rwsprintf(pText, "dp3 r1.x, c[5], r4\n");
            pText += rwsprintf(pText, "dp3 r1.y, c[5], r2\n");
            pText += rwsprintf(pText, "dp3 r1.z, c[5], %s\n", normalReg);
            pText += rwsprintf(pText, "dp3 r1.w, r1, r1\n");
            pText += rwsprintf(pText, "rsq r1.w, r1.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r1.w\n");

            if (effect != rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP)
            {
                pText += rwsprintf(pText, "mad oT2.xyz, r1, c[5].w, c[5].w\n");
            }
            else if (desc->prelit)
            {
                pText += rwsprintf(pText, "mad oD1.xyz, r1, c[5].w, c[5].w\n");
            }
            else
            {
                pText += rwsprintf(pText, "mad oD0.xyz, r1, c[5].w, c[5].w\n");
            }
        }
        else if (desc->numPointLights)
        {
            pText += rwsprintf(pText, "add r7.xyz, -c[1 + 5].xyz, %s.xyz\n", posReg);
            pText += rwsprintf(pText, "dp3 r7.w, r7, r7\n");
            pText += rwsprintf(pText, "rsq r7.w, r7.w\n");
            pText += rwsprintf(pText, "mul r7.xyz, r7, r7.w\n");
            pText += rwsprintf(pText, "rcp r7.w, r7.w\n");
            pText += rwsprintf(pText, "mad r7.w, r7.w, c[5].x, c[5].y\n");
            pText += rwsprintf(pText, "max r7.w, r7.w, c[5].w\n");
            pText += rwsprintf(pText, "dp3 r1.x, r7, r4\n");
            pText += rwsprintf(pText, "dp3 r1.y, r7, r2\n");
            pText += rwsprintf(pText, "dp3 r1.z, r7, %s\n", normalReg);
            pText += rwsprintf(pText, "dp3 r1.w, r1, r1\n");
            pText += rwsprintf(pText, "rsq r1.w, r1.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r1.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r7.w\n");

            if (effect != rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP)
            {
                pText += rwsprintf(pText, "mad oT2.xyz, r1, c[5].z, c[5].z\n");
            }
            else if (desc->prelit)
            {
                pText += rwsprintf(pText, "mad oD1.xyz, r1, c[5].z, c[5].z\n");
            }
            else
            {
                pText += rwsprintf(pText, "mad oD0.xyz, r1, c[5].z, c[5].z\n");
            }
        }
        else if (desc->numSpotLights)
        {
            pText += rwsprintf(pText, "add r7.xyz, -c[1 + 5].xyz, %s.xyz\n", posReg);
            pText += rwsprintf(pText, "dp3 r7.w, r7, r7\n");
            pText += rwsprintf(pText, "rsq r7.w, r7.w\n");
            pText += rwsprintf(pText, "mul r7.xyz, r7, r7.w\n");
            pText += rwsprintf(pText, "dp3 r9.w, r7, c[2 + 5]\n");
            pText += rwsprintf(pText, "mad r9.w, r9.w, c[3 + 5].x, c[3 + 5].y\n");
            pText += rwsprintf(pText, "rcp r7.w, r7.w\n");
            pText += rwsprintf(pText, "mad r7.w, r7.w, c[5].x, c[5].y\n");
            pText += rwsprintf(pText, "max r7.w, r7.w, c[5].w\n");
            pText += rwsprintf(pText, "max r9.w, r9.w, c[5].w\n");
            pText += rwsprintf(pText, "dp3 r1.x, r7, r4\n");
            pText += rwsprintf(pText, "dp3 r1.y, r7, r2\n");
            pText += rwsprintf(pText, "dp3 r1.z, r7, %s\n", normalReg);
            pText += rwsprintf(pText, "dp3 r1.w, r1, r1\n");
            pText += rwsprintf(pText, "rsq r1.w, r1.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r1.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r7.w\n");
            pText += rwsprintf(pText, "mul r1.xyz, r1, r9.w\n");

            if (effect != rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP)
            {
                pText += rwsprintf(pText, "mad oT2.xyz, r1, c[5].z, c[5].z\n");
            }
            else if (desc->prelit)
            {
                pText += rwsprintf(pText, "mad oD1.xyz, r1, c[5].z, c[5].z\n");
            }
            else
            {
                pText += rwsprintf(pText, "mad oD0.xyz, r1, c[5].z, c[5].z\n");
            }
        }

        if (effect == rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP)
        {
            offset = dispatch->offsetEffect;

            pText += rwsprintf(pText, "dp3 oT2.x, c[%d], r4\n", offset);
            pText += rwsprintf(pText, "dp3 oT2.y, c[%d], r2\n", offset);
            pText += rwsprintf(pText, "dp3 oT2.z, c[%d], %s\n", offset, normalReg);
            offset++;
            pText += rwsprintf(pText, "dp3 oT3.x, c[%d], r4\n", offset);
            pText += rwsprintf(pText, "dp3 oT3.y, c[%d], r2\n", offset);
            pText += rwsprintf(pText, "dp3 oT3.z, c[%d], %s\n", offset, normalReg);
        }

        pText += rwsprintf(pText, "mov oT0.xy, v%d\n", desc->numTexCoords + 4);
        pText += rwsprintf(pText, "mov oT1.xy, v5\n");
    }

    /* The texture coordinates for the effect */
    if (effect != rwD3D9VERTEXSHADEREFFECT_NONE)
    {
        offset = dispatch->offsetEffect;

        switch (effect)
        {
            case rwD3D9VERTEXSHADEREFFECT_ENVMAP:
                if (desc->numTexCoords > 0)
                {
                    pText += rwsprintf(pText, "mov oT0.xy, v5\n");
                    pText += rwsprintf(pText, "dp4 oT1.x, %s, c[%d]\n", normalReg, offset);
                    pText += rwsprintf(pText, "dp4 oT1.y, %s, c[%d]\n", normalReg, offset + 1);
                }
                else
                {
                    pText += rwsprintf(pText, "dp4 oT0.x, %s, c[%d]\n", normalReg, offset);
                    pText += rwsprintf(pText, "dp4 oT0.y, %s, c[%d]\n", normalReg, offset + 1);
                }
                break;

            case rwD3D9VERTEXSHADEREFFECT_BUMPENVMAP:
                pText += rwsprintf(pText, "dp4 oT2.x, %s, c[%d]\n", normalReg, offset + 2);
                pText += rwsprintf(pText, "dp4 oT2.y, %s, c[%d]\n", normalReg, offset + 3);
                /* and the bump map's */

            case rwD3D9VERTEXSHADEREFFECT_BUMPMAP:
                pText += rwsprintf(pText, "dp3 r9.x, %s, c[%d]\n", normalReg, offset);
                pText += rwsprintf(pText, "dp3 r9.y, %s, c[%d]\n", normalReg, offset + 1);
                pText += rwsprintf(pText, "mov oT0.xy, v5\n");
                pText += rwsprintf(pText, "add oT1.xy, r9.xy, v5.xy\n");
                break;

            case rwD3D9VERTEXSHADEREFFECT_DUAL:
                pText += rwsprintf(pText, "mov oT0.xy, v6\n");
                break;

            case rwD3D9VERTEXSHADEREFFECT_DUALREPLICATE:
                pText += rwsprintf(pText, "mov oT0.xy, v5\n");
                pText += rwsprintf(pText, "mov oT1.xy, v5\n");
                break;

            case rwD3D9VERTEXSHADEREFFECT_UVANIM:
                pText += rwsprintf(pText, "dp4 oT0.x, v5, c[%d]\n", offset);
                pText += rwsprintf(pText, "dp4 oT0.y, v5, c[%d]\n", offset + 1);
                break;

            case rwD3D9VERTEXSHADEREFFECT_DUALUVANIM:
                pText += rwsprintf(pText, "dp4 oT0.x, v6, c[%d]\n", offset);
                pText += rwsprintf(pText, "dp4 oT0.y, v6, c[%d]\n", offset + 1);
                break;

            case rwD3D9VERTEXSHADEREFFECT_NORMALMAP:
            case rwD3D9VERTEXSHADEREFFECT_NORMALENVMAP:
                break;

            case rwD3D9VERTEXSHADEREFFECT_CUBEMAP:
                pText += rwsprintf(pText, "add r7.xyz, c[%d].xyz, -%s.xyz\n", offset, posReg);
                pText += rwsprintf(pText, "dp3 r7.w, r7, r7\n");
                pText += rwsprintf(pText, "rsq r7.w, r7.w\n");
                pText += rwsprintf(pText, "mul r7.xyz, r7, r7.w\n");
                pText += rwsprintf(pText, "dp3 r7.w, r7, %s\n", normalReg);
                pText += rwsprintf(pText, "add r7.w, r7.w, r7.w\n");
                pText += rwsprintf(pText, "mad r7, r7.w, %s, -r7\n", normalReg);

                if (desc->numTexCoords > 0)
                {
                    pText += rwsprintf(pText, "mov oT0.xy, v5\n");
                    pText += rwsprintf(pText, "dp3 oT1.x, r7, c[%d]\n", offset + 1);
                    pText += rwsprintf(pText, "dp3 oT1.y, r7, c[%d]\n", offset + 2);
                    pText += rwsprintf(pText, "dp3 oT1.z, r7, c[%d]\n", offset + 3);
                }
                else
                {
                    pText += rwsprintf(pText, "dp3 oT0.x, r7, c[%d]\n", offset + 1);
                    pText += rwsprintf(pText, "dp3 oT0.y, r7, c[%d]\n", offset + 2);
                    pText += rwsprintf(pText, "dp3 oT0.z, r7, c[%d]\n", offset + 3);
                }
                break;

            case rwD3D9VERTEXSHADEREFFECT_BUMPCUBEMAP:
                pText += rwsprintf(pText, "dp3 r9.x, %s, c[%d]\n", normalReg, offset);
                pText += rwsprintf(pText, "dp3 r9.y, %s, c[%d]\n", normalReg, offset + 1);
                pText += rwsprintf(pText, "mov oT0.xy, v5\n");
                pText += rwsprintf(pText, "add oT1.xy, r9.xy, v5.xy\n");
                pText += rwsprintf(pText, "add r7.xyz, c[%d].xyz, -%s.xyz\n", offset + 2, posReg);
                pText += rwsprintf(pText, "dp3 r7.w, r7, r7\n");
                pText += rwsprintf(pText, "rsq r7.w, r7.w\n");
                pText += rwsprintf(pText, "mul r7.xyz, r7, r7.w\n");
                pText += rwsprintf(pText, "dp3 r7.w, r7, %s\n", normalReg);
                pText += rwsprintf(pText, "add r7.w, r7.w, r7.w\n");
                pText += rwsprintf(pText, "mad r7, r7.w, %s, -r7\n", normalReg);
                pText += rwsprintf(pText, "dp3 oT2.x, r7, c[%d]\n", offset + 3);
                pText += rwsprintf(pText, "dp3 oT2.y, r7, c[%d]\n", offset + 4);
                pText += rwsprintf(pText, "dp3 oT2.z, r7, c[%d]\n", offset + 5);
                break;

            default:
                for (i = 0; i < desc->numTexCoords; i++)
                {
                    pText += rwsprintf(pText, "mov oT%u.xy, v%u\n", i, i + 5);
                }
                break;
        }
    }
    else
    {
        for (i = 0; i < desc->numTexCoords; i++)
        {
            pText += rwsprintf(pText, "mov oT%u.xy, v%u\n", i, i + 5);
        }
    }

    /* Assemble it */
    if (SUCCEEDED(D3DXAssembleShader(TextArray, pText - TextArray, NULL, NULL, D3DXSHADER_SKIPVALIDATION, &code, NULL)))
    {
        /* FAKEMATCH (#2898): a local for the call the object makes ahead of pushing &shader, name invented */
        const RwUInt32 *function = (const RwUInt32 *)code->lpVtbl->GetBufferPointer(code);

        RwD3D9CreateVertexShader(function, &shader);
    }

    if (code != NULL)
    {
        code->lpVtbl->Release(code);
    }

    return shader;
}
#endif

/* The version chain only picks D3D9UseVersion, and the constants' limit is set once after it, under a test of the
   version picked: VC6 threads the jumps (the 0 arm straight to the return, the others into the first arm's copy of
   the limit), which gives the original's layout and registers. With the limit written in each arm it's 64 bytes off. */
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
    }
    else if (vertexShaderVersion >= 0x100)
    {
        D3D9UseVersion = 10;

        _RwD3D9DeviceCaps.DeclTypes &= ~(D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT2N | D3DDTCAPS_SHORT4N |
                                          D3DDTCAPS_USHORT2N | D3DDTCAPS_USHORT4N);
    }
    else
    {
        D3D9UseVersion = 0;
    }

    /* How many constants the vertex shaders can use, at most 256 */
    if (D3D9UseVersion)
    {
        _rwD3D9VertexShaderMaxConstants = _RwD3D9DeviceCaps.MaxVertexShaderConst;
        if (_rwD3D9VertexShaderMaxConstants >= 256)
        {
            _rwD3D9VertexShaderMaxConstants = 256;
        }
    }
}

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
/* (zcmp, 2026-11-14) The SDK object's spot loop entry `test ecx, ecx` (where this had `cmp eax, ebx` against n's
   zero) comes from the loop's shape, not the zero-compare rule: numRadius is tested, then incremented after the
   if (`test al, 3; jne; ...; inc eax`, so not `numRadius++ & 3`), and one uninitialised radius serves both loops (the
   SDK loads it from its slot once ahead of the point lights and the spot loop finds it in ebp). 210 -> 197 lines off
   the SDK object (98 -> 85 masked). Left: the zero is in ebx from the start where the SDK's is edx, so `light` and
   `normals` (both variables, so both admitted) get `test` here and `cmp reg, edx` there - an allocation difference;
   and the SDK pushes shaderConstantPtr after the RwFrameGetLTM call in every light loop (`call; add eax, 20h; push
   esi; push eax`): an `ltm` local gives that order, but each added local moves the light lists in the frame (231) */
/* (rw27, VC6) The spot cone's test is the spot-or-narrow case first, `== rpLIGHTSPOT || cosAngle >= 0.999f`: the
   original tests C0 alone (`and eax, 100h; je`), so a NaN takes the invRange arm, where `!= rpLIGHTSPOT && cosAngle <
   0.999f` gives `test ah, 5; jp`. The two -cosAngle products: the original negates first (`fchs; fmul`), VC6 here
   multiplies and negates, or folds the sign into 1/0.001f; only `x * (-cosAngle)` (brackets that change nothing in C)
   gives the original's, so it's not kept. Android's `sphere->radius + light->radius` compiles the same as ours. Still
   the zero in ebx (edx in the original) from the start */
/* (sdk) Correction to free4's note below: the SDK object is built by the build's own VC6 (#2310), so it's an exact
   compile target, not another compiler. The file's rcsid in the SDK object is #2 against the game's #1, but this
   function is the same in both. Compiled with NONMATCHING and compared function by function with relocations named,
   this draft is 210 instructions off the SDK object, 98 with registers masked; its calls are the same. The masked
   differences: the SDK object holds 0 and 0x1/0xf in registers (`and reg, reg`, `cmp reg, reg` where ours uses
   immediates), loads `[+0x14]` before adding `[+0xc]` in the sphere test's sum where ours has the other order, and
   reads the light count through a register it reloads in the loop tests */
/* (free4, 2026-11-13) rpworld.lib's d3d9vertexshader.obj (48 build 9044) has this function's 465 instructions as the
   original has them (a sequence diff with relocations and llvm-objdump's spelling normalised finds no difference), so what's left here is VC6 against the SDK's compiler, as #418/#425 describe, and it stays a
   draft */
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

/* (rwsweep, 2026-11-15) COLOURING (197 off, 85 masked): the first difference is the zero, `xor edx, edx` ahead of
   the pushes in the SDK object against `xor ebx, ebx` here. The next hunk (the SDK's single `mov eax, [ecx+8]` after
   the type test's join, ours one per arm) follows from it: VC6 cross-jumps the flags read only when both arms leave
   the pointer in the same register. The zero's tv0 pieces in our colour log all go to memory or eax, so
   the ebx zero isn't one of them (not traced further). Requirement: the entry zero held in edx, as the SDK object
   has it */
/* (rwcol2, 2026-11-15) The zero's register follows from `lighting`. In the SDK object lighting is a register variable
   from its `= FALSE` in the atomic arm (`xor ebx, ebx`, then `mov ebx, 1` at each TRUE). Here it lives in [esp+18h]
   (stores of the zero and of 1, a reload later). In our log lighting is one range of prio -58 in the first pass (it
   is live through every light loop). It isn't coloured until the 5th pass, and then only a piece (id 16, prio -4,
   free: ebx). The zero's entry range (tv0 id 33, b0-b21, prio 3, weight 4) comes in the 7th pass with edx and ebx
   free and `prefer: ebx:2` from the copy into lighting, so it takes ebx. With lighting's whole range in ebx across the
   zero's, as the SDK object has it, ebx conflicts and edx (the first free) is the zero's, which is the SDK's
   `xor edx, edx`. Requirement: lighting coloured as one range ahead of the zero's entry range */
/* (rwcol3, 2026-11-15) #2648's lever doesn't reach this one. Dropping the atomic, world, sector, tie or lightTie
   locals (each expression written at its uses) gives the same object byte for byte: VC6 folds a copy of a parameter
   or of an address worked out with no call in between before it counts references, so those copies add nothing to
   the priorities. In the SDK object lighting is not one range either: the atomic arm keeps it in ebx, the sector arm
   in edi (with 15 in ebx), and each arm ends `mov eax, ebx` / `mov eax, edi` into the `if (lighting)` test, i.e. VC6
   split it per arm. The two arms as static helpers returning lighting (inlined) are worse (216 off) */
/* (vc6spill, 2026-11-15) Where lighting loses its register: in the 4th colouring pass lighting (one range over both
   arms, prio -58, weight 38) has only ebx left, and curLight (prio -28) takes ebx, so lighting is dropped at that
   pick and cut into pieces; its piece 16 gets ebx in the next pass. In the SDK object lighting is ebx in the atomic
   arm and edi in the sector arm. Requirement: lighting keeps a free register past curLight's pick (a neighbour that
   takes edi or ebp now must not overlap it), or it is cut per arm before curLight is coloured */
/* (rwnat, 2026-11-15) Where the light-loop links are declared doesn't matter (VC6 builds ranges from def-use webs):
   the atomic arm walking its lights with cur/end, or curLight/endLight or curSector/endSector declared with cur/end,
   give the same object (197 off, 85 masked). One `lighting = FALSE;` ahead of the type test instead of one per arm is
   worse (245): the SDK object's per-arm ranges need the per-arm assignments */
/* (rw17, 2026-11-16) In the SDK object curLight and endLight live in memory ([esp+18h], [esp+14h]) and the sector
   loop's links are split (`cmp reg, reg`, then a store), so curLight never takes the register that lighting needs.
   Volatile probes (raw / masked; base 197 / 85): volatile curLight gives 180 / 73, curLight plus curSector 167 / 76,
   but each volatile turns a `cmp reg, reg` into `cmp [esp+N], reg`, which the SDK object doesn't have. Neither is
   the form. Each arm accumulating its own local and copying it into lighting at its end (the SDK's `mov eax, ebx`
   and `mov eax, edi`) is worse (211 / 267). The SDK's `and eax, edi` for normals' `& 1` reuses edi, which still holds
   type == 1 there. That needs the `shr`/`and` scheduled ahead of the directional list's `lea edi`, which follows
   from the colouring */
/* (rwcol, 2026-11-16) VC6 colour and spill log (sphook). The first pass is one sorted pass (prio 870 down to -28); no
   range is split inside it. curLight (prio -28, weight 40) comes up with only ebx free: shaderConstantPtr has esi,
   light and pos edi and ebp, and normals (prio -8) takes ebp rather than ebx because lighting, with ebx as its only
   register left, puts 100 x 38 on ebx. curLight then takes ebx, and at that pick lighting (prio -58, weight 38, one
   range over both arms), curSector (weight 20), the directional list, endLight's address temp and the zero all lose
   their last register and are dropped. In the SDK object curLight, endLight and curSector have no register and
   lighting is ebx in the atomic arm, so curLight cannot have been coloured in this pass. PROBE (not kept): one read of
   lighting at the top of the inner light loop (a store of it to a global) adds 44 to its prio (-58 -> -14, above
   curLight's -28). lighting is then coloured first and takes ebx, curLight is dropped, and its pieces get ecx and eax.
   The whole atomic-arm sector loop then matches the SDK object (197 / 85 -> 148 / 69 with the probe's own store).
   Stores of 0, 1, 4 or 15 to a global in the loop, the arm or the frame-counter block don't move curLight (189 or 179).
   What's left with the probe: lighting is still ONE range, so it is ebx in the sector arm too, where the SDK object has
   edi (with 15 in ebx), and the entry zero is still ebx (SDK: edx). Requirement: lighting must lose its whole range in
   the first pass (as here), and its atomic-arm piece must then be coloured ahead of curLight's range in the next pass.
   That means curLight must also be dropped in the first pass: a neighbour with prio above -28 must take ebx. The only
   candidates in that window are three constant pieces (prio 0, 0, -5; weight -1, so they are deferred). The one at -5
   has only ebx free and needs weight >= 1, two more memory uses of its constant. Forms tried with no change (197 / 85):
   normals declared at the top, the light-tie read folded, endLight first, the light loop as a for, the world sector
   in a local, lighting = TRUE first. normals assigned after lighting = FALSE gives 192 / 87, and normals' test inlined
   244, so neither is the form */
/* (r76, 2026-11-16) CORRECTION to rwcol: the -5 constant piece lives only in the `if (lighting)` block and the
   directional output loop (most likely the zero for `w`, which ends up in ebx there). It doesn't overlap curLight, so
   it can't take curLight's ebx. Nothing in
   the SDK object holds ebx across the atomic sector loop except lighting, so lighting itself must outrank curLight.
   The SDK object's `mov eax, ebx` / `mov eax, edi` at the arms' ends look like two variables: each arm keeps its own
   flag, copied into lighting at the arm's end (VC6 joins a split variable's pieces through its stack slot, not with
   a register copy). With that form (`lit`, our name; it is invented, so it would be tagged), lit's atomic range has
   prio -49 and the sector one -9, against curLight's -28 and the sector directional end's (tv611) 16. PROBES (not
   kept; raw / masked): a store of lit to a global at the top of the atomic inner light loop gives 192 / 260 and puts
   the atomic arm's join copy right (`mov eax, ebx`). Adding the same store at the top of each sector-arm light loop
   (lit -9 -> 35, so it takes edi ahead of tv611, which then takes ebp; 15 goes into ebx) gives 118 / 47. The
   atomic-arm sector loop and the sector arm's directional loop then match the SDK object, apart from the probes'
   own stores. Left at 118: the joined lighting takes edi (it prefers lit's edi) where the SDK object has eax; in the
   sector local-light loop the SDK keeps the end in ebp and 15 in ebx, and ours reloads the end and puts the point
   and spot counts in ebp and ebx; and the output loops' known differences (push order, the spot cone's fchs, the zero
   for `w`, the bitfield's dl/cl). Requirement: lit's atomic range needs +22 prio and the sector one +26 with no code
   of its own. Every code-free reference tried is removed before the prio count and changes nothing (prios and object
   the same): `(void)lit;`, `if (lit) {}`, `lit = lit;`, `lit |= 0;`, `lit = TRUE` through a local, and a local copy
   of light, of the count or of the list pointer in the case blocks. `lit = lit ? TRUE : FALSE;` raises lit to 27 but
   costs code (212). `point.lights[point.numLights] = light; point.numLights++;` (and `= point.numLights + 1`) compile
   the same */
/* (rwgv, 2026-11-16) Greedy VC6 volatile search over all 287 occurrences of the locals and parameters (raw / masked
   against the SDK object; base 197 / 85). No statement stands out: the best is curLight's read in the light-tie line
   (172 / 66, curLight in memory as rw17 found), then the directional loop's `cur != end` (179 / 74), and everything else is
   181 or more. So no single statement is written differently in a way a read locates; what's left is
   r76's per-arm flag priority (a colouring requirement, not a wrong statement) */
/* (r761, 2026-11-16) 197 / 85 -> 7 / 0 against the SDK object (byte-identical to the exe, so the target). Five changes,
   each checked first with r76's three lighting probes in place (they hold the colouring still: 118 -> 84 / 14) and
   then without them:
   - the three light lists are ONE ARRAY, lists[3] (directional, point, spot; our name). As three named structs (or
     three counts and arrays) VC6 makes each count a register candidate: the sector arm then keeps the point and spot
     counts in registers, and every block that reads a count has more ranges, which is what kept curLight above lighting.
     An array element's count is never a candidate, as in the SDK object, which reloads every count. The array alone
     takes the old draft from 197 / 85 to 151 / 71 and raises lighting's first-pass prio from -58 to 6. A struct holding
     the three lists by name compiles the same as the array.
   - one flag per arm (lit, our name), copied into lighting at the arm's end (r76's lead; the SDK's `mov eax, ebx` /
     `mov eax, edi`). With the array the atomic flag's prio is -10 and curLight's -44, so the flag keeps ebx and
     curLight lives in memory, as in the SDK object. Without the array it is worse (211).
   - an ltm local at each of the four output calls (the SDK calls RwFrameGetLTM before pushing shaderConstantPtr);
   - the spot cone's products as `(-cosAngle) * k` (the brackets stop VC6 folding the sign into 1/0.001f and give the
     fxch/fchs order), with z and w stored in each arm (VC6 then merges the arms' identical z/w tails as the SDK has
     them, and the w zero after the colour stays an immediate);
   - `distance = light->radius; distance += sphere->radius;` (the SDK loads light->radius first; `a + b` in either
     order gives sphere first).
   LEFT (7 raw, 0 with registers masked; the frame matches): the point count's bitfield store has desc in ecx and the
   count byte in al where the SDK has eax and cl. Tried with no change: a (RwUInt8) cast, `& 0xf`, a desc copy, a
   volatile-cast desc, the store's place, the output block's declaration orders and scopes, numRadius' scope, every
   order of the initial stores (desc bitfields, ambient, list counts). The order sweeps and the arm-entry orders (24
   and 6) also change nothing on the old draft. The rotor check now agrees (acaaac in both). The only copied tail in
   the block log is the epilogue, as in the SDK. The array and the per-arm flag are invented and would be tagged
   FAKEMATCH on a match */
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
        D3D9VSLightList lists[3];
        const RwLLLink *cur, *end;

        lists[0].numLights = 0;
        lists[1].numLights = 0;
        lists[2].numLights = 0;

        if (type == rpATOMIC)
        {
            RpAtomic *atomic = (RpAtomic *)object;
            const RwBool normals = (flags & rxGEOMETRY_NORMALS) != 0;
            RwBool lit = FALSE;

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
                        if (normals && lists[0].numLights < D3D9MAXLIGHTS)
                        {
                            lists[0].lights[lists[0].numLights++] = light;
                            lit = TRUE;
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

                            distance = light->radius;
                            distance += sphere->radius;

                            if (distanceSquare < distance * distance)
                            {
                                switch (RpLightGetType(light))
                                {
                                case rpLIGHTPOINT:
                                    if (lists[1].numLights < D3D9MAXLIGHTS)
                                    {
                                        lists[1].lights[lists[1].numLights++] = light;
                                        lit = TRUE;
                                    }
                                    break;

                                case rpLIGHTSPOT:
                                case rpLIGHTSPOTSOFT:
                                    if (lists[2].numLights < D3D9MAXLIGHTS)
                                    {
                                        lists[2].lights[lists[2].numLights++] = light;
                                        lit = TRUE;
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

            lighting = lit;
        }
        else
        {
            const RpWorldSector *sector = (const RpWorldSector *)object;
            RwBool lit = FALSE;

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
                        if (lists[0].numLights < D3D9MAXLIGHTS)
                        {
                            lists[0].lights[lists[0].numLights++] = light;
                            lit = TRUE;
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
                        if (lists[1].numLights < D3D9MAXLIGHTS)
                        {
                            lists[1].lights[lists[1].numLights++] = light;
                            lit = TRUE;
                        }
                        break;

                    case rpLIGHTSPOT:
                    case rpLIGHTSPOTSOFT:
                        if (lists[2].numLights < D3D9MAXLIGHTS)
                        {
                            lists[2].lights[lists[2].numLights++] = light;
                            lit = TRUE;
                        }
                        break;
                    }
                }

                cur = rwLLLinkGetNext(cur);
            }

            lighting = lit;
        }

        shaderConstantPtr++;

        if (lighting)
        {
            RwUInt32 n;
            RwReal *radius;
            const RwMatrix *ltm;

            /* Directional lights: the direction, then the color */
            if (lists[0].numLights)
            {
                for (n = 0; n < lists[0].numLights; n++)
                {
                    const RpLight *light = lists[0].lights[n];

                    ltm = RwFrameGetLTM(RpLightGetFrame(light));
                    _rwD3D9VSGetNormalInLocalSpace(RwMatrixGetAt(ltm), (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    shaderConstantPtr->x = light->color.red;
                    shaderConstantPtr->y = light->color.green;
                    shaderConstantPtr->z = light->color.blue;
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;
                }

                desc->numDirectionalLights = lists[0].numLights;
            }

            /* Point lights: a vector of four inverse radii for every four lights, then the position and the color */
            if (lists[1].numLights)
            {

                for (n = 0; n < lists[1].numLights; n++)
                {
                    const RpLight *light = lists[1].lights[n];

                    if ((n & 3) == 0)
                    {
                        radius = (RwReal *)shaderConstantPtr;
                        shaderConstantPtr++;
                    }

                    ltm = RwFrameGetLTM(RpLightGetFrame(light));
                    _rwD3D9VSGetPointInLocalSpace(RwMatrixGetPos(ltm), (RwV3d *)shaderConstantPtr);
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

                desc->numPointLights = lists[1].numLights;
            }

            /* Spot lights: the inverse radii, then the position, the direction, the cone and the color */
            if (lists[2].numLights)
            {
                RwUInt32 numRadius = 0;

                for (n = 0; n < lists[2].numLights; n++)
                {
                    const RpLight *light = lists[2].lights[n];
                    RwReal cosAngle;

                    if ((numRadius & 3) == 0)
                    {
                        radius = (RwReal *)shaderConstantPtr;
                        shaderConstantPtr++;
                    }
                    numRadius++;

                    ltm = RwFrameGetLTM(RpLightGetFrame(light));
                    _rwD3D9VSGetPointInLocalSpace(RwMatrixGetPos(ltm), (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    ltm = RwFrameGetLTM(RpLightGetFrame(light));
                    _rwD3D9VSGetNormalInLocalSpace(RwMatrixGetAt(ltm), (RwV3d *)shaderConstantPtr);
                    shaderConstantPtr->w = 0.0f;
                    shaderConstantPtr++;

                    cosAngle = (RwReal)RwCos(RpLightGetConeAngle(light));

                    if (RpLightGetType(light) == rpLIGHTSPOT || cosAngle >= 0.999f)
                    {
                        shaderConstantPtr->x = 1.0f / 0.001f;
                        shaderConstantPtr->y = (-cosAngle) * (1.0f / 0.001f);
                        shaderConstantPtr->z = 0.5f;
                        shaderConstantPtr->w = 0.0f;
                    }
                    else
                    {
                        const RwReal invRange = 1.0f / (1.0f - cosAngle);

                        shaderConstantPtr->x = invRange;
                        shaderConstantPtr->y = (-cosAngle) * invRange;
                        shaderConstantPtr->z = 0.5f;
                        shaderConstantPtr->w = 0.0f;
                    }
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

                desc->numSpotLights = lists[2].numLights;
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
