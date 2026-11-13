#include "CustomCarEnvMapPipeline.h"
#include "CustomPipelinesCommon.h"
#include "../../Maths/Vector.h"
#include "../../RwStuff/PipelinePlugin.h"
#include "../../../RenderWare/plugin/matfx/effectPipes.h"
#include <math.h>
#include <string.h>
// the original's file works out Camera.h's constants at startup (8507e0, #383)
#include "../../Core/Camera.h"

// What this file uses of D3D9, as the DirectX 9 SDK's d3d9.h and d3d9types.h declare it (they aren't on the include
// path); the interfaces as src/RenderWare/world/pipe/p2/mbr/native.c has them
typedef struct _D3DVERTEXELEMENT9
{
    RwUInt16 Stream;
    RwUInt16 Offset;
    RwUInt8 Type;
    RwUInt8 Method;
    RwUInt8 Usage;
    RwUInt8 UsageIndex;
} D3DVERTEXELEMENT9;

typedef long HRESULT;

typedef struct IDirect3DVertexDeclaration9 IDirect3DVertexDeclaration9;

typedef struct IDirect3DVertexDeclaration9Vtbl
{
    void *QueryInterface;
    void *AddRef;
    void *Release;
    void *GetDevice;
    HRESULT (__stdcall *GetDeclaration)(IDirect3DVertexDeclaration9 *This, D3DVERTEXELEMENT9 *pElement,
                                        RwUInt32 *pNumElements);
} IDirect3DVertexDeclaration9Vtbl;

struct IDirect3DVertexDeclaration9
{
    const IDirect3DVertexDeclaration9Vtbl *lpVtbl;
};

typedef struct IDirect3DVertexBuffer9 IDirect3DVertexBuffer9;

typedef struct IDirect3DVertexBuffer9Vtbl
{
    void *QueryInterface;
    void *AddRef;
    void *Release;
    void *GetDevice;
    void *SetPrivateData;
    void *GetPrivateData;
    void *FreePrivateData;
    void *SetPriority;
    void *GetPriority;
    void *PreLoad;
    void *GetType;
    HRESULT (__stdcall *Lock)(IDirect3DVertexBuffer9 *This, RwUInt32 OffsetToLock, RwUInt32 SizeToLock, void **ppbData,
                              RwUInt32 Flags);
    HRESULT (__stdcall *Unlock)(IDirect3DVertexBuffer9 *This);
} IDirect3DVertexBuffer9Vtbl;

struct IDirect3DVertexBuffer9
{
    const IDirect3DVertexBuffer9Vtbl *lpVtbl;
};

#define D3DLOCK_NOSYSLOCK 0x00000800L

#define D3DDECLTYPE_FLOAT2 1
#define D3DDECLTYPE_FLOAT3 2
#define D3DDECLTYPE_D3DCOLOR 4
#define D3DDECLTYPE_UNUSED 17
#define D3DDECLMETHOD_DEFAULT 0
#define D3DDECLUSAGE_POSITION 0
#define D3DDECLUSAGE_NORMAL 3
#define D3DDECLUSAGE_TEXCOORD 5
#define D3DDECLUSAGE_COLOR 10

#define D3DRS_TEXTUREFACTOR 60
#define D3DRS_LIGHTING 137

#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6
#define D3DTSS_TEXCOORDINDEX 11
#define D3DTSS_TEXTURETRANSFORMFLAGS 24
#define D3DTSS_COLORARG0 26

#define D3DTOP_DISABLE 1
#define D3DTOP_SELECTARG1 2
#define D3DTOP_SELECTARG2 3
#define D3DTOP_MULTIPLYADD 25

#define D3DTA_CURRENT 0x00000001
#define D3DTA_TEXTURE 0x00000002
#define D3DTA_TFACTOR 0x00000003

#define D3DTSS_TCI_CAMERASPACENORMAL 0x00010000
#define D3DTTFF_DISABLE 0

#define D3DCOLOR_ARGB(a, r, g, b) \
    ((RwUInt32)((((a) & 0xff) << 24) | (((r) & 0xff) << 16) | (((g) & 0xff) << 8) | ((b) & 0xff)))

#define D3DRS_SPECULARENABLE 29
#define D3DRS_AMBIENT 139
#define D3DRS_COLORVERTEX 141
#define D3DRS_LOCALVIEWER 142
#define D3DRS_SPECULARMATERIALSOURCE 146
#define D3DRS_AMBIENTMATERIALSOURCE 147
#define D3DRS_EMISSIVEMATERIALSOURCE 148

#define D3DMCS_MATERIAL 0
#define D3DMCS_COLOR1 1

#define D3DTS_TEXTURE1 17

#define D3DTOP_BLENDFACTORALPHA 14
#define D3DTOP_MODULATE 4
#define D3DTA_DIFFUSE 0x00000000

#define D3DTTFF_COUNT2 2
#define D3DTTFF_COUNT3 3
#define D3DTTFF_PROJECTED 256

typedef struct _D3DCOLORVALUE
{
    float r;
    float g;
    float b;
    float a;
} D3DCOLORVALUE;

typedef struct _D3DMATERIAL9
{
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Ambient;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Emissive;
    float Power;
} D3DMATERIAL9;

// 0x86BE90: 254.0f, a const global apart from the pool of literals, which the env map pipelines' render callbacks read (a
// literal would be folded into the shininess's 1/255)
extern const float unk_86be90;

// RenderWare's D3D9 driver; not in the SDK's headers
extern "C" void _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);
extern "C" RwBool RwD3D9SetLight(RwInt32 index, const void *light);
extern "C" RwBool RwD3D9EnableLight(RwInt32 index, RwBool enable);
extern "C" RwBool RwD3D9SetMaterial(const void *material);
extern "C" RwRGBAReal AmbientSaturated;

class CVisibilityPlugins
{
public:
    static int32 GetAtomicId(RpAtomic *pAtomic);
};

class Fx_c
{
public:
    int32 GetFxQuality();
};

extern Fx_c g_fx;

// in clouds.cpp's chunk
RwBool IsEnvirinmentMappingSupprted();

// 0xC02CB0, 0xC02D38, 0xC02D78: the zeroed light the specular pass sets, and the texture transforms of the two environment
// map stages
extern uint8 unk_c02cb0[0x68];
extern RwReal matrix2[4][4];
extern RwReal matrix[4][4];

// 0x8D12D8, 0x8D131C and 0x8D1328: the D3D9 material sub_5da790 fills in, and the surface sub_5daac0 puts back
extern D3DMATERIAL9 material;
extern RwSurfaceProperties surfaceProps;
extern RwRGBA unk_8d1328;

// names ours, not the original's (unconfirmed): a material's or atomic's slot in the plugins
#define ENVMAPPIPEDATAPTRPTR(_material) \
    ((CustomEnvMapPipeMaterialData **)((uint8 *)(_material) + CCustomCarEnvMapPipeline::ms_envMapPluginOffset))
#define SPECMAPPIPEDATAPTRPTR(_material) \
    ((CustomSpecMapPipeMaterialData **)((uint8 *)(_material) + CCustomCarEnvMapPipeline::ms_specularMapPluginOffset))

int32 CCustomCarEnvMapPipeline::ms_envMapPluginOffset = -1;
int32 CCustomCarEnvMapPipeline::ms_envMapAtmPluginOffset = -1;
int32 CCustomCarEnvMapPipeline::ms_specularMapPluginOffset = -1;
float CCustomCarEnvMapPipeline::m_EnvMapLightingMult = 1.0f;
RxPipeline *CCustomCarEnvMapPipeline::ObjPipeline;
CustomEnvMapPipeMaterialDataPool *CCustomCarEnvMapPipeline::m_gEnvMapPipeMatDataPool;
CustomEnvMapPipeAtomicDataPool *CCustomCarEnvMapPipeline::m_gEnvMapPipeAtmDataPool;
CustomSpecMapPipeMaterialDataPool *CCustomCarEnvMapPipeline::m_gSpecMapPipeMatDataPool;
CustomEnvMapPipeMaterialData CCustomCarEnvMapPipeline::fakeEnvMapPipeMatData;

RpMaterial *CCustomCarEnvMapPipeline::CustomPipeMaterialSetup(RpMaterial *pMaterial, void *__unused__)
{
    CARFX_SET_PASS_CFG(pMaterial, 0);

    const RpMatFXMaterialFlags effects = RpMatFXMaterialGetEffects(pMaterial);
    if (effects == rpMATFXEFFECTENVMAP)
        SetFxEnvTexture(pMaterial, NULL);

    uint32 passMask = 0;

    if (GetFxEnvShininess(pMaterial) != 0.0f)
    {
        RwTexture *pEnvMapTex = GetFxEnvTexture(pMaterial);
        if (pEnvMapTex)
        {
            if (IsTextureUsingEnvMap2FX(GetFxEnvTexture(pMaterial)))
                passMask = 2;
            else
                passMask = 1;
        }
    }

    if (GetFxSpecSpecularity(pMaterial) != 0.0f && GetFxSpecTexture(pMaterial))
        passMask |= 4;

    uint32 matPassMask = CARFX_GET_PASS_CFG(pMaterial);
    matPassMask &= ~0x7;
    matPassMask |= passMask;
    CARFX_SET_PASS_CFG(pMaterial, matPassMask);

    return pMaterial;
}

RpAtomic *CCustomCarEnvMapPipeline::CustomPipeAtomicSetup(RpAtomic *pAtomic)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);

    RpGeometryForAllMaterials(pGeometry, CustomPipeMaterialSetup, NULL);
    pAtomic->pipeline = ObjPipeline;
    SetPipelineID(pAtomic, CUSTOM_CAR_ENVMAP_PIPE_ID);

    return pAtomic;
}

// 0x5D80D0: PC's D3D9 instancing of a car's vertices (positions, both sets of texture coordinates and normals in one
// stream): CustomBuildingPipeline.cpp's sub_5D73A0, with a second set of texture coordinates in place of the colours. Not
// in Android's source, which has OpenGL's, so it keeps its placeholder. Nothing refers to it: CreateCustomD3D9ObjPipe
// keeps the all-in-one node's own instance callback
RwBool sub_5D80D0(void *object, RxD3D9ResEntryHeader *resEntryHeader, RwBool reinstance)
{
    RpAtomic *atomic = (RpAtomic *)object;
    RpGeometry *geometry = RpAtomicGetGeometry(atomic);
    RwUInt32 geometryFlags = RpGeometryGetFlags(geometry);
    RpMorphTarget *morphTarget = &geometry->morphTarget[0];
    bool textured = (geometryFlags & (rpGEOMETRYTEXTURED | rpGEOMETRYTEXTURED2)) != 0;
    bool textured2 = (geometryFlags & rpGEOMETRYTEXTURED2) != 0;
    bool normals = (geometryFlags & rpGEOMETRYNORMALS) != 0;
    D3DVERTEXELEMENT9 declaration[5];
    RxD3D9VertexStream *vertexStream;
    RwUInt8 *lockedVertexBuffer;
    RwUInt32 lockFlags;
    IDirect3DVertexBuffer9 *vertexBuffer;
    RwInt32 i;

    if (!reinstance)
    {
        RwUInt32 declarationIndex;
        RwUInt32 offset;
        RwInt32 numMeshes;
        RxD3D9InstanceData *instancedData;

        resEntryHeader->totalNumVertex = geometry->numVertices;

        vertexStream = &resEntryHeader->vertexStream[0];
        if (vertexStream->vertexBuffer != NULL)
        {
            RwD3D9DestroyVertexBuffer(vertexStream->stride, vertexStream->stride * resEntryHeader->totalNumVertex,
                                      vertexStream->vertexBuffer, vertexStream->offset);
            vertexStream->vertexBuffer = NULL;
        }

        vertexStream->offset = 0;
        vertexStream->managed = FALSE;
        vertexStream->dynamicLock = FALSE;

        declaration[0].Stream = 0;
        declaration[0].Offset = 0;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;
        declarationIndex = 1;
        offset = sizeof(RwV3d);
        vertexStream->stride = sizeof(RwV3d);
        vertexStream->geometryFlags = rpGEOMETRYLOCKVERTICES;

        if (textured)
        {
            declaration[declarationIndex].Stream = 0;
            declaration[declarationIndex].Offset = (RwUInt16)offset;
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT2;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
            declaration[declarationIndex].UsageIndex = 0;
            declarationIndex++;
            offset += sizeof(RwV2d);
            vertexStream->stride += sizeof(RwV2d);
            vertexStream->geometryFlags |= rpGEOMETRYLOCKTEXCOORDS;
        }

        if (textured2)
        {
            declaration[declarationIndex].Stream = 0;
            declaration[declarationIndex].Offset = (RwUInt16)offset;
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT2;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_TEXCOORD;
            declaration[declarationIndex].UsageIndex = 1;
            declarationIndex++;
            offset += sizeof(RwV2d);
            vertexStream->stride += sizeof(RwV2d);
            vertexStream->geometryFlags |= rpGEOMETRYLOCKTEXCOORDS2;
        }

        if (normals)
        {
            declaration[declarationIndex].Stream = 0;
            declaration[declarationIndex].Offset = (RwUInt16)offset;
            declaration[declarationIndex].Type = D3DDECLTYPE_FLOAT3;
            declaration[declarationIndex].Method = D3DDECLMETHOD_DEFAULT;
            declaration[declarationIndex].Usage = D3DDECLUSAGE_NORMAL;
            declaration[declarationIndex].UsageIndex = 0;
            declarationIndex++;
            offset += sizeof(RwV3d);
            vertexStream->stride += sizeof(RwV3d);
            vertexStream->geometryFlags |= rpGEOMETRYLOCKNORMALS;
        }

        declaration[declarationIndex].Stream = 0xFF;
        declaration[declarationIndex].Offset = 0;
        declaration[declarationIndex].Type = D3DDECLTYPE_UNUSED;
        declaration[declarationIndex].Method = 0;
        declaration[declarationIndex].Usage = 0;
        declaration[declarationIndex].UsageIndex = 0;

        if (!RwD3D9CreateVertexDeclaration(declaration, &resEntryHeader->vertexDeclaration))
            return FALSE;

        // FAKEMATCH (#687): a local only to keep &vertexStream->offset in a register for the loop below
        RwUInt32 size = vertexStream->stride * resEntryHeader->totalNumVertex;
        vertexStream->managed = TRUE;

        if (!RwD3D9CreateVertexBuffer(vertexStream->stride, size, &vertexStream->vertexBuffer, &vertexStream->offset))
            return FALSE;

        resEntryHeader->useOffsets = FALSE;

        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes-- > 0)
        {
            instancedData->baseIndex = instancedData->minVert + vertexStream->offset / vertexStream->stride;
            instancedData++;
        }
    }
    else
    {
        RwUInt32 numElements = 0;
        IDirect3DVertexDeclaration9 *vertexDeclaration = (IDirect3DVertexDeclaration9 *)resEntryHeader->vertexDeclaration;
        vertexDeclaration->lpVtbl->GetDeclaration(vertexDeclaration, declaration, &numElements);
    }

    lockedVertexBuffer = NULL;
    if (!reinstance)
    {
        lockFlags = rpGEOMETRYLOCKALL;
        vertexStream = &resEntryHeader->vertexStream[0];
        vertexBuffer = (IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer;
        vertexBuffer->lpVtbl->Lock(vertexBuffer, vertexStream->offset,
                                   vertexStream->stride * resEntryHeader->totalNumVertex, (void **)&lockedVertexBuffer,
                                   D3DLOCK_NOSYSLOCK);
    }
    else
    {
        lockFlags = geometry->lockedSinceLastInst;
        vertexStream = &resEntryHeader->vertexStream[0];
        if (lockFlags == rpGEOMETRYLOCKALL || (lockFlags & vertexStream->geometryFlags))
        {
            vertexBuffer = (IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer;
            vertexBuffer->lpVtbl->Lock(vertexBuffer, vertexStream->offset,
                                       vertexStream->stride * resEntryHeader->totalNumVertex,
                                       (void **)&lockedVertexBuffer, D3DLOCK_NOSYSLOCK);
        }
    }

    if (lockedVertexBuffer == NULL)
        return TRUE;

    if (lockFlags & rpGEOMETRYLOCKVERTICES)
    {
        const RwV3d *pos = morphTarget->verts;

        i = 0;
        while (declaration[i].Usage != D3DDECLUSAGE_POSITION || declaration[i].UsageIndex != 0)
            i++;

        _rpD3D9VertexDeclarationInstV3d(declaration[i].Type, lockedVertexBuffer + declaration[i].Offset, pos,
                                        resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[i].Stream].stride);
    }

    if (textured && (lockFlags & rpGEOMETRYLOCKTEXCOORDS))
    {
        const RwV2d *texCoord = (const RwV2d *)geometry->texCoords[0];

        i = 0;
        while (declaration[i].Usage != D3DDECLUSAGE_TEXCOORD || declaration[i].UsageIndex != 0)
            i++;

        _rpD3D9VertexDeclarationInstV2d(declaration[i].Type, lockedVertexBuffer + declaration[i].Offset, texCoord,
                                        resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[i].Stream].stride);
    }

    if (textured2 && (lockFlags & rpGEOMETRYLOCKTEXCOORDS2))
    {
        const RwV2d *texCoord = (const RwV2d *)geometry->texCoords[1];

        i = 0;
        while (declaration[i].Usage != D3DDECLUSAGE_TEXCOORD || declaration[i].UsageIndex != 1)
            i++;

        _rpD3D9VertexDeclarationInstV2d(declaration[i].Type, lockedVertexBuffer + declaration[i].Offset, texCoord,
                                        resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[i].Stream].stride);
    }

    if (normals && (lockFlags & rpGEOMETRYLOCKNORMALS))
    {
        const RwV3d *normal = morphTarget->normals;

        i = 0;
        while (declaration[i].Usage != D3DDECLUSAGE_NORMAL || declaration[i].UsageIndex != 0)
            i++;

        _rpD3D9VertexDeclarationInstV3d(declaration[i].Type, lockedVertexBuffer + declaration[i].Offset, normal,
                                        resEntryHeader->totalNumVertex,
                                        resEntryHeader->vertexStream[declaration[i].Stream].stride);
    }

    if (lockedVertexBuffer != NULL)
    {
        vertexBuffer = (IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer;
        vertexBuffer->lpVtbl->Unlock(vertexBuffer);
    }

    return TRUE;
}

// 0x5D8490: the all-in-one node's reinstance callback, as Android's name goes
RwBool CCustomCarEnvMapPipeline::CustomPipeInstanceCB(void *object, RwResEntry *resEntry,
                                                      RxD3D9AllInOneInstanceCallBack instanceCallback)
{
    if (instanceCallback && !instanceCallback(object, (RxD3D9ResEntryHeader *)(resEntry + 1), TRUE))
        return FALSE;

    return TRUE;
}

// cl only emits it for its one caller, CustomPipeRenderCB, which stays compiled for it
// Android's _rpMatFXSyncEnvMap1Data, as this binary's label names it
static RwBool D3D9GetTransScaleVector(CustomEnvMapPipeMaterialData *pEnvMatData, RpAtomic *pAtomic, RwV2d *outVec)
{
    float fTransSclX = pEnvMatData->GetfEnvTransSclX();
    float fTransSclY = pEnvMatData->GetfEnvTransSclY();
    const float WIDTH_OF_SECTOR = fTransSclX * 50.0f;
    const float DEPTH_OF_SECTOR = fTransSclY * 50.0f;

    RpClump *currentClump = RpAtomicGetClump(pAtomic);
    const RwMatrix *atomicLtm;

    if (currentClump)
        atomicLtm = RwFrameGetLTM(RpClumpGetFrame(currentClump));
    else
        atomicLtm = RwFrameGetLTM(RpAtomicGetFrame(pAtomic));

    RwV3d MapPos = atomicLtm->pos;

    float fInvWidth = 1.0f / WIDTH_OF_SECTOR;
    outVec->x = -((MapPos.x - WIDTH_OF_SECTOR * (int)(MapPos.x * fInvWidth)) * fInvWidth);
    float fInvDepth = 1.0f / DEPTH_OF_SECTOR;
    outVec->y = -((MapPos.y - DEPTH_OF_SECTOR * (int)(MapPos.y * fInvDepth)) * fInvDepth);

    return TRUE;
}

// A draft, compiled as CustomPipeRenderCB calls it. The code lines up, but for its frame: the original keeps the sizes and their
// inverses in other slots, and fst where this has fstp
// 0x5D8590: not in Android's source, which only has one environment map pass, so it keeps its placeholder. Slides the second
// pass's map along as the vehicle moves
// Tried (n4a): a parentheses search (scored by instruction count) found nothing; WIDTH/DEPTH not const, without the
// TransScl locals, in the other order, and both inverses ahead of the ftols are no better (36-44 instructions).
// Also tried (nslot, 2026-11-12): class-type locals declared at the function's top or declared and then assigned, each
// function-scope local moved into the innermost block that holds its uses or into a block of its own, and chained
// assignments split: no change.
// (solo2, 2026-11-13) The clamp at the end is MIN then MAX: the original tests `fV < 0.1f` with `test ah, 5; jnp` and
// `fV > 0.0f` with `test ah, 41h; je`, the 0.1 path jumping past the second test, which is what the two macros give
// (an if/else-if of `>=` and `<=` gives `test ah, 1` and `jp`, the other way round for NaN). 24 -> 21 instructions;
// the frame and the fstp/fld of the inverses are what's left. Each sector product as `MapPos.y * fInvDepth`, or
// MapPos as a CVector, changes nothing.
static bool sub_5d8590(RpAtomic *pAtomic, CustomEnvMapPipeMaterialData *pEnvMatData,
                       CustomEnvMapPipeAtomicData *pAtomicData, RwV2d *outVec)
{
    RpClump *currentClump = RpAtomicGetClump(pAtomic);
    const RwMatrix *atomicLtm;

    if (currentClump)
        atomicLtm = RwFrameGetLTM(RpClumpGetFrame(currentClump));
    else
        atomicLtm = RwFrameGetLTM(RpAtomicGetFrame(pAtomic));

    float fTransSclX = pEnvMatData->GetfEnvTransSclX();
    float fTransSclY = pEnvMatData->GetfEnvTransSclY();
    const float WIDTH_OF_SECTOR = fTransSclX * 50.0f;
    const float DEPTH_OF_SECTOR = fTransSclY * 50.0f;
    RwV3d MapPos = atomicLtm->pos;
    float fOffsetU = pAtomicData->fOffsetU;
    uint16 nFrame = (uint16)RWSRCGLOBAL(renderFrame);

    if (pEnvMatData->nCurrentRenderFrame != nFrame)
    {
        pEnvMatData->nCurrentRenderFrame = nFrame;

        float fInvDepth = 1.0f / DEPTH_OF_SECTOR;
        int32 nSectorY = fInvDepth * MapPos.y;
        float fInvWidth = 1.0f / WIDTH_OF_SECTOR;
        int32 nSectorX = fInvWidth * MapPos.x;

        float fU = fabs((nSectorX * WIDTH_OF_SECTOR - MapPos.x) * fInvWidth);
        if (!(nSectorX & 1))
            fU = 1.0f - fU;

        float fV = fabs((nSectorY * DEPTH_OF_SECTOR - MapPos.y) * fInvDepth);
        if (!(nSectorY & 1))
            fV = 1.0f - fV;

        float fDist = fV + fU;

        float fPrevX = pAtomicData->fPrevMapPosX;
        float fPrevY = pAtomicData->fPrevMapPosY;

        nSectorY = fInvDepth * fPrevY;
        nSectorX = fInvWidth * fPrevX;

        fU = fabs((nSectorX * WIDTH_OF_SECTOR - fPrevX) * fInvWidth);
        if (!(nSectorX & 1))
            fU = 1.0f - fU;

        fV = fabs((nSectorY * DEPTH_OF_SECTOR - fPrevY) * fInvDepth);
        if (!(nSectorY & 1))
            fV = 1.0f - fV;

        float fPrevDist = fV + fU;

        CVector vecMove;
        vecMove.x = MapPos.x - fPrevX;
        vecMove.y = MapPos.y - fPrevY;
        vecMove.z = 0.0f;

        bool bBackwards = false;
        if (vecMove.x * vecMove.x + vecMove.y * vecMove.y > 0.0f)
        {
            CVector vecForward;
            vecForward.x = atomicLtm->up.x;
            vecForward.y = atomicLtm->up.y;
            vecForward.z = atomicLtm->up.z;

            vecMove.Normalise();
            vecForward.Normalise();

            if (DotProduct(vecForward, vecMove) < 0.0f)
                bBackwards = true;
        }

        if (bBackwards)
        {
            fOffsetU -= fabs(fPrevDist - fDist);
            if (fOffsetU < 0.0f)
                fOffsetU += 1.0f;
        }
        else
        {
            fOffsetU += fabs(fPrevDist - fDist);
            if (fOffsetU >= 1.0f)
                fOffsetU -= 1.0f;
        }

        pAtomicData->fOffsetU = fOffsetU;
        pAtomicData->fPrevMapPosX = MapPos.x;
        pAtomicData->fPrevMapPosY = MapPos.y;
    }

    RwV3d vecAt = atomicLtm->at;
    float fV = vecAt.x + vecAt.y;

    fV = MIN(fV, 0.1f);
    fV = MAX(fV, 0.0f);

    if (vecAt.z < 0.0f)
        fV = 1.0f - fV;

    outVec->x = -fOffsetU;
    outVec->y = fV;

    return true;
}

extern "C" void _rwD3D9SetPixelShader(void *shader);
extern "C" void _rwD3D9SetVertexShader(void *shader);
extern "C" void _rwD3D9DrawIndexedPrimitive(RwUInt32 primitiveType, RwInt32 baseVertexIndex, RwUInt32 minVertexIndex,
                                            RwUInt32 numVertices, RwUInt32 startIndex, RwUInt32 primitiveCount);
extern "C" void _rwD3D9DrawPrimitive(RwUInt32 primitiveType, RwUInt32 startVertex, RwUInt32 primitiveCount);

// FAKEMATCH (#837): D3D9RenderNotLit's body again, as PreLit has a copy of it and the render callback calls it out of line
__forceinline void D3D9Render(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData)
{
    _rwD3D9SetPixelShader(NULL);
    _rwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
        _rwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                    instancedData->startIndex, instancedData->numPrimitives);
    else
        _rwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
}

void D3D9RenderNotLit(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData)
{
    _rwD3D9SetPixelShader(NULL);
    _rwD3D9SetVertexShader(instancedData->vertexShader);

    if (resEntryHeader->indexBuffer != NULL)
        _rwD3D9DrawIndexedPrimitive(resEntryHeader->primType, instancedData->baseIndex, 0, instancedData->numVertices,
                                    instancedData->startIndex, instancedData->numPrimitives);
    else
        _rwD3D9DrawPrimitive(resEntryHeader->primType, instancedData->baseIndex, instancedData->numPrimitives);
}

void D3D9RenderPreLit(RxD3D9ResEntryHeader *resEntryHeader, RxD3D9InstanceData *instancedData, RwUInt32 flags,
                      RwTexture *texture)
{
    if (flags & (rxGEOMETRY_TEXTURED | rxGEOMETRY_TEXTURED2))
    {
        RwD3D9SetTexture(texture, 0);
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

    D3D9Render(resEntryHeader, instancedData);
}

// 0x5DA790: sets the D3D9 material for a surface with the render callback's specular on top, the way
// RwD3D9SetSurfaceProperties does it. Not in Android's source, so it keeps its placeholder
RwBool sub_5da790(const RwSurfaceProperties *pSurfaceProps, const RwRGBA *pColor, RwUInt32 flags, float fSpecular,
                  float fPower)
{
    material.Specular.b = fSpecular;
    material.Specular.g = fSpecular;
    material.Specular.r = fSpecular;
    material.Power = fPower;

    flags &= rxGEOMETRY_MODULATE | rxGEOMETRY_PRELIT;

    if ((flags & rxGEOMETRY_MODULATE) && *(const RwUInt32 *)pColor != 0xFFFFFFFF)
    {
        float fDiffuse = pSurfaceProps->diffuse * (1.0f / 255.0f);
        material.Diffuse.r = pColor->red * fDiffuse;
        material.Diffuse.g = pColor->green * fDiffuse;
        material.Diffuse.b = pColor->blue * fDiffuse;
        material.Diffuse.a = pColor->alpha * (1.0f / 255.0f);

        float fAmbient = pSurfaceProps->ambient * (1.0f / 255.0f);

        if (flags & rxGEOMETRY_PRELIT)
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT, D3DCOLOR_ARGB(pColor->alpha, pColor->red, pColor->green, pColor->blue));
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, TRUE);
            RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

            material.Ambient.r = 0.0f;
            material.Ambient.g = 0.0f;
            material.Ambient.b = 0.0f;

            material.Emissive.r = pColor->red * AmbientSaturated.red * fAmbient;
            material.Emissive.g = pColor->green * AmbientSaturated.green * fAmbient;
            material.Emissive.b = pColor->blue * AmbientSaturated.blue * fAmbient;
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_AMBIENT, 0xFFFFFFFF);
            RwD3D9SetRenderState(D3DRS_COLORVERTEX, FALSE);
            RwD3D9SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
            RwD3D9SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

            material.Ambient.r = pColor->red * AmbientSaturated.red * fAmbient;
            material.Ambient.g = pColor->green * AmbientSaturated.green * fAmbient;
            material.Ambient.b = pColor->blue * AmbientSaturated.blue * fAmbient;

            material.Emissive.r = 0.0f;
            material.Emissive.g = 0.0f;
            material.Emissive.b = 0.0f;
        }
    }
    else
    {
        float fDiffuse = pSurfaceProps->diffuse;
        material.Diffuse.r = fDiffuse;
        material.Diffuse.g = fDiffuse;
        material.Diffuse.b = fDiffuse;
        material.Diffuse.a = 1.0f;

        RwD3D9SetRenderState(D3DRS_AMBIENT, 0xFFFFFFFF);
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

        if (pSurfaceProps->ambient != 1.0f)
        {
            material.Ambient.r = AmbientSaturated.red * pSurfaceProps->ambient;
            material.Ambient.g = AmbientSaturated.green * pSurfaceProps->ambient;
            material.Ambient.b = AmbientSaturated.blue * pSurfaceProps->ambient;
        }
        else
        {
            material.Ambient.r = AmbientSaturated.red;
            material.Ambient.g = AmbientSaturated.green;
            material.Ambient.b = AmbientSaturated.blue;
        }
    }

    RwD3D9SetMaterial(&material);

    return TRUE;
}

// 0x5DAAC0: not in Android's source, so it keeps its placeholder
void sub_5daac0()
{
    RwD3D9SetSurfaceProperties(&surfaceProps, &unk_8d1328, rxGEOMETRY_MODULATE >> 1);
}

inline bool IsGeometryFlagSet(RwUInt32 flags, RwUInt32 flag)
{
    return (flags & flag) != 0;
}

// inl2 (2026-11-12, inline cost): D3D9RenderNotLit (early 77, weighted 57) and sub_5daac0 (early 20, weighted 20)
// probably aren't in this file in the original: cl emits a caller after every callee it can see, wherever the callee is
// defined (moving the four helpers below CustomPipeAtomicSetup still puts their sections ahead of this function), yet
// the original has 5da640-5daac0 after CustomPipeAtomicSetup (5da610), and the building pipelines call the same two
// render helpers. Out of line (auto_inline off round them) this function goes from 117 normalised instructions off to
// 88, all of it the frame and bSpecMap's slot. So the natural fix is a separate source file for D3D9RenderNotLit,
// D3D9RenderPreLit, sub_5da790 and sub_5daac0 (and D3D9Render's FAKEMATCH #837 may go with it); its name isn't known.
// A draft, kept out of NONMATCHING's #ifdef as it's what makes cl emit D3D9GetTransScaleVector.
// The code lines up with a different frame: fSpecular and fPower are in slots 4 higher, and the original keeps bEnvMap1
// and bSpecMap in the argument slots of repEntry and type ([esp + 50h] and [esp + 58h] once ebp is pushed), dead by then.
// Besides the frame (0x69b bytes against 0x680): cl inlines D3D9RenderNotLit (weighted 57 against inlT 74) and
// sub_5daac0 (weighted 20) here, where the original calls both (5da640, 5daac0), and the original copies the
// material's colour byte by byte (mov al, [ecx + 4]; mov [esp + 14h], al ... then mov eax, [esp + 14h]) where this
// copies the dword; and this keeps bSpecMap in bl. noLighting set before the if, and moving the loop's declarations,
// didn't change any of it
// PC's D3D9 render callback: Android's is OpenGL's, so only the name and signature carry over and the body is the asm's
// Also tried (nslot, 2026-11-12): class-type locals declared at the function's top or declared and then assigned, each
// function-scope local moved into the innermost block that holds its uses or into a block of its own, and chained
// assignments split: no change.
// (ch25, 2026-11-13) ch23's variant with `transScale.y = 0.0f;` ahead of `transScale.x = 0.0f;` in either block (154 to
// 153 differing instructions) is not the form: the original stores x and then y in both (mov [esp+44h], 0; mov
// [esp+48h], 0 at 5d9b67 and 5d9cdb), as this does.
void CCustomCarEnvMapPipeline::CustomPipeRenderCB(RwResEntry *repEntry, void *object, RwUInt8 type, RwUInt32 flags)
{
    RxD3D9ResEntryHeader *resEntryHeader;
    RxD3D9InstanceData *instancedData;
    RwInt32 numMeshes;
    RwBool noLighting;
    RwUInt32 lighting = FALSE;
    float fLightingMult = m_EnvMapLightingMult * 1.85f;
    RpAtomic *atomic = (RpAtomic *)object;
    const RwUInt32 geometryFlags = RpGeometryGetFlags(RpAtomicGetGeometry(atomic));
    const bool bNoExtraPasses = (CVisibilityPlugins::GetAtomicId(atomic) & 0x6000) != 0;

    _rwD3D9EnableClippingIfNeeded(atomic, type);

    RwD3D9GetRenderState(D3DRS_LIGHTING, &lighting);
    if (!lighting && !(flags & rxGEOMETRY_PRELIT))
    {
        noLighting = TRUE;

        RwD3D9SetTexture(NULL, 0);
        RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, 0xFF000000);
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
    }
    else
    {
        noLighting = FALSE;
    }

    resEntryHeader = (RxD3D9ResEntryHeader *)(repEntry + 1);
    instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);

    if (resEntryHeader->indexBuffer != NULL)
        RwD3D9SetIndices(resEntryHeader->indexBuffer);

    _rwD3D9SetStreams(resEntryHeader->vertexStream, resEntryHeader->useOffsets);

    RwD3D9SetVertexDeclaration(resEntryHeader->vertexDeclaration);

    numMeshes = resEntryHeader->numMeshes;
    while (numMeshes-- > 0)
    {
        RpMaterial *pMaterial = instancedData->material;
        uint32 passMask = CARFX_GET_PASS_CFG(pMaterial);
        CustomEnvMapPipeMaterialData *pEnvMatData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
        bool bEnvMap1 = (passMask & CARFX_ENVMAP1_PASS_BIT) && !bNoExtraPasses;
        bool bEnvMap2 = (passMask & CARFX_ENVMAP2_PASS_BIT) && !bNoExtraPasses && IsGeometryFlagSet(geometryFlags, rpGEOMETRYTEXTURED2);
        bool bSpecMap;
        float fSpecular;
        float fPower;

        if (g_fx.GetFxQuality() >= 2)
            bSpecMap = (passMask >> 2) & 1;
        else
            bSpecMap = (passMask & CARFX_SPECMAP_PASS_BIT) && !bNoExtraPasses;

        if (bSpecMap && lighting)
        {
            CustomSpecMapPipeMaterialData *pSpecMatData = *SPECMAPPIPEDATAPTRPTR(pMaterial);

            RwD3D9SetLight(1, unk_c02cb0);
            RwD3D9EnableLight(1, TRUE);

            fSpecular = fLightingMult * pSpecMatData->fSpecularity * 2.0f;
            if (fSpecular > 1.0f)
                fSpecular = 1.0f;

            fPower = pSpecMatData->fSpecularity * 100.0f;

            RwD3D9SetRenderState(D3DRS_SPECULARENABLE, TRUE);
            RwD3D9SetRenderState(D3DRS_LOCALVIEWER, FALSE);
            RwD3D9SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
        }
        else
        {
            RwD3D9SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            fSpecular = 0.0f;
            fPower = 0.0f;
        }

        RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
        RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);

        if (bEnvMap1)
        {
            RwV2d transScale;

            RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSWRAP);

            transScale.x = 0.0f;
            transScale.y = 0.0f;

            matrix[0][0] = pEnvMatData->GetfEnvScaleX();
            matrix[1][1] = pEnvMatData->GetfEnvScaleY();
            matrix[2][2] = matrix[3][3] = 1.0f;

            D3D9GetTransScaleVector(pEnvMatData, atomic, &transScale);

            matrix[2][0] = transScale.x;
            matrix[2][1] = transScale.y;

            RwD3D9SetTransform(D3DTS_TEXTURE1, matrix);
            RwD3D9SetTexture(pEnvMatData->pEnvTexture, 1);

            int32 shininess = pEnvMatData->GetfShininess() * fLightingMult * unk_86be90;
            if (shininess > 255)
                shininess = 255;

            RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR,
                                 D3DCOLOR_ARGB(0xFF, (RwUInt8)shininess, (RwUInt8)shininess, (RwUInt8)shininess));
            RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MULTIPLYADD);
            RwD3D9SetTextureStageState(1, D3DTSS_COLORARG0, D3DTA_CURRENT);
            RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL | 1);
            RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT3 | D3DTTFF_PROJECTED);
            RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
        }

        if (bEnvMap2)
        {
            RwV2d transScale;

            RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSWRAP);

            transScale.x = 0.0f;
            transScale.y = 0.0f;

            CustomEnvMapPipeAtomicData *pAtomicData = AllocEnvMapPipeAtomicData(atomic);
            if (pAtomicData)
                sub_5d8590(atomic, pEnvMatData, pAtomicData, &transScale);

            matrix2[0][0] = matrix2[1][1] = matrix2[2][2] = matrix2[3][3] = 1.0f;
            matrix2[2][0] = transScale.x;
            matrix2[2][1] = transScale.y;

            RwD3D9SetTransform(D3DTS_TEXTURE1, matrix2);
            RwD3D9SetTexture(pEnvMatData->pEnvTexture, 1);

            int32 shininess = fLightingMult * 24.0f;
            if (shininess > 255)
                shininess = 255;

            RwD3D9SetRenderState(D3DRS_TEXTUREFACTOR, ((RwUInt8)shininess << 24) | 0xFFFFFF);
            RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_BLENDFACTORALPHA);
            RwD3D9SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            RwD3D9SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
            RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
            RwD3D9SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
        }

        if (instancedData->vertexAlpha || instancedData->material->color.alpha != 0xFF)
            _rwD3D9RenderStateVertexAlphaEnable(TRUE);
        else
            _rwD3D9RenderStateVertexAlphaEnable(FALSE);

        if (!noLighting)
        {
            if (lighting)
            {
                RwRGBA color = instancedData->material->color;

                // the colours the car paints stand in for
                switch (*(RwUInt32 *)&color & 0xFFFFFF)
                {
                case 0x3CFF:
                case 0xAFFF:
                case 0xFF3C:
                case 0xFFB9:
                case 0xAF00FF:
                case 0xC8FF00:
                case 0xFF00FF:
                case 0xFFFF00:
                    color.red = color.green = color.blue = 0;
                    break;
                }

                sub_5da790(&instancedData->material->surfaceProps, &color, flags, fSpecular, fPower);
            }

            D3D9RenderPreLit(resEntryHeader, instancedData, flags, instancedData->material->texture);
        }
        else
        {
            D3D9RenderNotLit(resEntryHeader, instancedData);
        }

        if (bSpecMap && lighting)
        {
            RwD3D9SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            RwD3D9EnableLight(1, FALSE);
        }

        instancedData++;
    }

    sub_5daac0();

    RwD3D9SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    RwD3D9SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    RwD3D9SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
    RwD3D9SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
}

RxPipeline *CCustomCarEnvMapPipeline::CreateCustomD3D9ObjPipe()
{
    RxPipeline *pipe = RxPipelineCreate();

    if (pipe)
    {
        RxLockedPipe *lpipe = RxPipelineLock(pipe);
        if (lpipe)
        {
            RxNodeDefinition *instanceNode = RxNodeDefinitionGetD3D9AtomicAllInOne();

            lpipe = RxLockedPipeAddFragment(lpipe, NULL, instanceNode, NULL);
            if (RxLockedPipeUnlock(lpipe))
            {
                RxPipelineNode *allinone = RxPipelineFindNodeByName(pipe, instanceNode->name, NULL, NULL);

                RxD3D9AllInOneSetInstanceCallBack(allinone, RxD3D9AllInOneGetInstanceCallBack(allinone));
                RxD3D9AllInOneSetReinstanceCallBack(allinone, CustomPipeInstanceCB);
                RxD3D9AllInOneSetRenderCallBack(allinone, CustomPipeRenderCB);

                pipe->pluginId = CUSTOM_CAR_ENVMAP_PIPE_ID;
                pipe->pluginData = CUSTOM_CAR_ENVMAP_PIPE_ID;

                return pipe;
            }
        }

        RxPipelineDestroy(pipe);
    }

    return NULL;
}

RwBool CCustomCarEnvMapPipeline::CreatePipe()
{
    ObjPipeline = CreateCustomD3D9ObjPipe();
    if (!ObjPipeline)
        return FALSE;

    if (!IsEnvirinmentMappingSupprted())
        return FALSE;

    memset(unk_c02cb0, 0, sizeof(unk_c02cb0));

    m_gEnvMapPipeMatDataPool = new CustomEnvMapPipeMaterialDataPool(4096, "CustomEnvMapPipeMatDataPool");
    m_gEnvMapPipeAtmDataPool = new CustomEnvMapPipeAtomicDataPool(1024, "CustomEnvMapPipeAtmDataPool");
    m_gSpecMapPipeMatDataPool = new CustomSpecMapPipeMaterialDataPool(4096, "CustomSpecMapPipeMaterialDataPool");

    return TRUE;
}

void CCustomCarEnvMapPipeline::DestroyPipe()
{
    delete m_gEnvMapPipeMatDataPool;
    m_gEnvMapPipeMatDataPool = NULL;

    delete m_gEnvMapPipeAtmDataPool;
    m_gEnvMapPipeAtmDataPool = NULL;

    delete m_gSpecMapPipeMatDataPool;
    m_gSpecMapPipeMatDataPool = NULL;

    if (ObjPipeline)
    {
        RxPipelineDestroy(ObjPipeline);
        ObjPipeline = NULL;
    }
}

// the material's MatFX environment map texture (its second pass's)
static RwTexture *GetFXMatEnvTexture(RpMaterial *pMaterial)
{
    if (!pMaterial)
        return NULL;

    rpMatFXMaterialData *pMaterialData = *MATFXMATERIALGETDATA(pMaterial);

    RwTexture *envTexture = pMaterialData->data[rpSECONDPASS].data.envMap.texture;
    return envTexture;
}

// PC sets the addressing before the filter mode, where Android sets the filter mode first
void CCustomCarEnvMapPipeline::SetFxEnvTexture(RpMaterial *pMaterial, RwTexture *fxTexture)
{
    CustomEnvMapPipeMaterialData *pData = DuplicateCustomEnvMapPipeMaterialData(ENVMAPPIPEDATAPTRPTR(pMaterial));
    if (!pData)
        return;

    // FAKEMATCH (#1691): Android tests fxTexture first and the Delete test plainly. With the test plain, the logging
    // compiler weighs Delete at 69 against inlT 74 and cl inlines it; compared `== true` it's 86 and stays a call, as in
    // the original, and only with the arms swapped are the blocks laid out as the original has them
    if (!fxTexture)
    {
        pData->pEnvTexture = GetFXMatEnvTexture(pMaterial);

        if ((pData->pEnvTexture == NULL || pData->GetfShininess() == 0.0f) == true)
        {
            m_gEnvMapPipeMatDataPool->Delete(pData);
            CustomEnvMapPipeMaterialData **ppData = ENVMAPPIPEDATAPTRPTR(pMaterial);
            *ppData = &fakeEnvMapPipeMatData;
            pData = *ppData;
        }
    }
    else
    {
        pData->pEnvTexture = fxTexture;
    }

    RwTexture *pTexture = pData->pEnvTexture;
    if (pTexture)
    {
        RwTextureSetAddressing(pTexture, rwTEXTUREADDRESSWRAP);
        RwTextureSetFilterMode(pTexture, rwFILTERLINEAR);
    }
}

RwTexture *CCustomCarEnvMapPipeline::GetFxEnvTexture(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return NULL;

    return pData->pEnvTexture;
}

void CCustomCarEnvMapPipeline::SetFxEnvScale(RpMaterial *pMaterial, float envScaleX, float envScaleY)
{
    CustomEnvMapPipeMaterialData *pData = DuplicateCustomEnvMapPipeMaterialData(ENVMAPPIPEDATAPTRPTR(pMaterial));
    if (!pData)
        return;

    pData->SetfEnvScaleX(envScaleX);
    pData->SetfEnvScaleY(envScaleY);
}

float CCustomCarEnvMapPipeline::GetFxEnvScaleX(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->GetfEnvScaleX();
}

float CCustomCarEnvMapPipeline::GetFxEnvScaleY(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->GetfEnvScaleY();
}

void CCustomCarEnvMapPipeline::SetFxEnvTransScl(RpMaterial *pMaterial, float envTransX, float envTransY)
{
    CustomEnvMapPipeMaterialData *pData = DuplicateCustomEnvMapPipeMaterialData(ENVMAPPIPEDATAPTRPTR(pMaterial));
    if (!pData)
        return;

    pData->SetfEnvTransSclX(envTransX);
    pData->SetfEnvTransSclY(envTransY);
}

float CCustomCarEnvMapPipeline::GetFxEnvTransSclX(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->GetfEnvTransSclX();
}

float CCustomCarEnvMapPipeline::GetFxEnvTransSclY(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->GetfEnvTransSclY();
}

void CCustomCarEnvMapPipeline::SetFxEnvShininess(RpMaterial *pMaterial, float envShininess)
{
    CustomEnvMapPipeMaterialData *pData = DuplicateCustomEnvMapPipeMaterialData(ENVMAPPIPEDATAPTRPTR(pMaterial));
    if (pData)
        pData->SetfShininess(envShininess);
}

float CCustomCarEnvMapPipeline::GetFxEnvShininess(RpMaterial *pMaterial)
{
    CustomEnvMapPipeMaterialData *pData = *ENVMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->GetfShininess();
}

void CCustomCarEnvMapPipeline::SetFxSpecTexture(RpMaterial *pMaterial, RwTexture *customTexture)
{
    CustomSpecMapPipeMaterialData *pData = *SPECMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return;

    if (customTexture)
    {
        if (pData->pSpecularTexture)
        {
            RwTextureDestroy(pData->pSpecularTexture);
            pData->pSpecularTexture = NULL;
        }

        pData->pSpecularTexture = customTexture;
        RwTextureAddRef(customTexture);
    }

    RwTexture *pSpecTexture = pData->pSpecularTexture;
    if (pSpecTexture)
    {
        RwTextureSetAddressing(pSpecTexture, rwTEXTUREADDRESSWRAP);
        RwTextureSetFilterMode(pSpecTexture, rwFILTERLINEAR);
    }
}

RwTexture *CCustomCarEnvMapPipeline::GetFxSpecTexture(RpMaterial *pMaterial)
{
    CustomSpecMapPipeMaterialData *pData = *SPECMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return NULL;

    return pData->pSpecularTexture;
}

void CCustomCarEnvMapPipeline::SetFxSpecSpecularity(RpMaterial *pMaterial, float specularity)
{
    CustomSpecMapPipeMaterialData *pData = *SPECMAPPIPEDATAPTRPTR(pMaterial);
    if (pData)
        pData->fSpecularity = specularity;
}

float CCustomCarEnvMapPipeline::GetFxSpecSpecularity(RpMaterial *pMaterial)
{
    CustomSpecMapPipeMaterialData *pData = *SPECMAPPIPEDATAPTRPTR(pMaterial);
    if (!pData)
        return 0.0f;

    return pData->fSpecularity;
}

RwBool CCustomCarEnvMapPipeline::RegisterPlugin()
{
    ms_envMapPluginOffset =
        RpMaterialRegisterPlugin(sizeof(CustomEnvMapPipeMaterialData *), 0x253F2FC, pluginEnvMatConstructorCB,
                                 pluginEnvMatDestructorCB, pluginEnvMatCopyConstructorCB);
    if (ms_envMapPluginOffset < 0)
        return FALSE;

    if (RpMaterialRegisterPluginStream(0x253F2FC, pluginEnvMatStreamReadCB, pluginEnvMatStreamWriteCB,
                                       pluginEnvMatStreamGetSizeCB) < 0)
    {
        ms_envMapPluginOffset = -1;
        return FALSE;
    }

    SetCustomEnvMapPipeMaterialDataDefaults(&fakeEnvMapPipeMatData);

    ms_envMapAtmPluginOffset =
        RpAtomicRegisterPlugin(sizeof(CustomEnvMapPipeAtomicData *), 0x253F2F4, pluginEnvAtmConstructorCB,
                               pluginEnvAtmDestructorCB, pluginEnvAtmCopyConstructorCB);
    if (ms_envMapAtmPluginOffset < 0)
        return FALSE;

    ms_specularMapPluginOffset =
        RpMaterialRegisterPlugin(sizeof(CustomSpecMapPipeMaterialData *), 0x253F2F6, pluginSpecMatConstructorCB,
                                 pluginSpecMatDestructorCB, pluginSpecMatCopyConstructorCB);
    if (ms_specularMapPluginOffset < 0)
        return FALSE;

    if (RpMaterialRegisterPluginStream(0x253F2F6, pluginSpecMatStreamReadCB, pluginSpecMatStreamWriteCB,
                                       pluginSpecMatStreamGetSizeCB) < 0)
    {
        ms_specularMapPluginOffset = -1;
        return FALSE;
    }

    return TRUE;
}

void CCustomCarEnvMapPipeline::SetCustomEnvMapPipeMaterialDataDefaults(CustomEnvMapPipeMaterialData *pData)
{
    pData->SetfEnvScaleX(1.0f);
    pData->SetfEnvScaleY(1.0f);
    pData->SetfEnvTransSclX(1.0f);
    pData->SetfEnvTransSclY(1.0f);
    pData->SetfShininess(1.0f);
    pData->pEnvTexture = NULL;
    pData->nCurrentRenderFrame = 0;
}

void *CCustomCarEnvMapPipeline::pluginEnvMatConstructorCB(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    *(CustomEnvMapPipeMaterialData **)((uint8 *)object + offsetInObject) = &fakeEnvMapPipeMatData;
    return object;
}

void *CCustomCarEnvMapPipeline::pluginEnvMatDestructorCB(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    CustomEnvMapPipeMaterialData **ppData = (CustomEnvMapPipeMaterialData **)((uint8 *)object + offsetInObject);
    CustomEnvMapPipeMaterialData *pData = *ppData;

    if (pData != &fakeEnvMapPipeMatData && pData)
    {
        m_gEnvMapPipeMatDataPool->Delete(pData);
        *ppData = NULL;
    }

    return object;
}

#ifdef NONMATCHING
// (ch20, 2026-11-13) As pluginEnvAtmCopyConstructorCB below, where the probes are. Here the original colours dstObject
// (ebx) before offsetInObject (ebp), and this text has them at 24 and 30. With the memcpy in both arms (`if
// (pDstData) memcpy(...); else { New ...; if (pDstData) memcpy(...); else <the fake store> }`, or the same with the
// test inverted) the log gives dstObject 38 -> ebx and offsetInObject 30 -> ebp (edi scores 1), the original's, but
// the first pDstData range takes edi and the two copies don't merge (80, 81 bytes). `if (pDstData) memcpy(...); if
// (!pDstData) <the fake store>` after the New block keeps offsetInObject out of edi too (free: ebx ebp), as the
// second test isn't threaded before the allocator runs, but it isn't threaded afterwards either (40 bytes).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocator: as pluginEnvAtmCopyConstructorCB,
// offsetInObject (prio 30) takes edi at a 0/0/0 tie; the original's is in ebp.
// (tiny2) Also tried, all leaving offsetInObject in edi (34 bytes or worse): ppSrcData/ppDstData locals in either order
// with the memcpy through them, a chained `*ppDstData = pDstData = New()`, `== NULL`, explicit casts on the memcpy,
// memmove, the memcpy's size or the offset in a local, a result local, the fake data stored through a pointer local,
// pSrcData/pDstData re-read before the memcpy, pDstData read inside the block, pSrcData read in the test, an early
// return on a NULL source. The sibling pluginEnvAtmCopyConstructorCB's original also leaves edi to the memcpy alone
// (offsetInObject in ebx, dstObject in ebp there), so the cause is likely shared
// (gp3c batch, ~70 variants) pDstData read at the top / inside the block / through ppSrcData+ppDstData locals, x memcpy
// plain, in its own block, with casts, writing through the slot, or through a static / inline / __forceinline copy
// helper, x a return inside the block: offsetInObject stays in edi (13 normalised, same as this). Generators
// (sink/hoist/tail/else/swap/lone/probe 1-8): nothing
// All but the register of offsetInObject: the original has ebp, and pushes edi only around the memcpy, where this keeps it in edi
// (and pops esi before the store of fakeEnvMapPipeMatData). Android's text, and it with the pointers read through ppDstData, are
// further off
// Tried (n4a): Android's text (16 instructions), a ppDstData local (15), == NULL, a return inside the block, the memcpy
// in an if/else (31), int parameters, an early return on !pSrcData, the memcpy re-reading the slot (18), the slot
// stored from New() in a chain or re-read after it (16), 1-7 valued locals: none moves offsetInObject out of edi.
void *CCustomCarEnvMapPipeline::pluginEnvMatCopyConstructorCB(void *dstObject, const void *srcObject,
                                                              RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    CustomEnvMapPipeMaterialData *pSrcData = *(CustomEnvMapPipeMaterialData **)((uint8 *)srcObject + offsetInObject);
    CustomEnvMapPipeMaterialData *pDstData = *(CustomEnvMapPipeMaterialData **)((uint8 *)dstObject + offsetInObject);

    if (pSrcData)
    {
        if (!pDstData)
        {
            pDstData = m_gEnvMapPipeMatDataPool->New();
            *(CustomEnvMapPipeMaterialData **)((uint8 *)dstObject + offsetInObject) = pDstData;
            if (!pDstData)
            {
                *(CustomEnvMapPipeMaterialData **)((uint8 *)dstObject + offsetInObject) = &fakeEnvMapPipeMatData;
                return dstObject;
            }
        }

        memcpy(pDstData, pSrcData, sizeInObject);
    }

    return dstObject;
}
#endif

void CopyCustomEnvMapPipeMaterialDataDiskToMem(CustomEnvMapPipeMaterialDiskData *pDiskData,
                                                      CustomEnvMapPipeMaterialData *pMemData)
{
    pMemData->SetfEnvScaleX(pDiskData->fEnvScaleX);
    pMemData->SetfEnvScaleY(pDiskData->fEnvScaleY);
    pMemData->SetfEnvTransSclX(pDiskData->fEnvTransSclX);
    pMemData->SetfEnvTransSclY(pDiskData->fEnvTransSclY);
    pMemData->SetfShininess(pDiskData->fShininess);
    pMemData->pEnvTexture = pDiskData->pEnvTexture;
    pMemData->nCurrentRenderFrame = 0;
}

void CopyCustomEnvMapPipeMaterialDataMemToDisk(CustomEnvMapPipeMaterialData *pMemData,
                                                      CustomEnvMapPipeMaterialDiskData *pDiskData)
{
    pDiskData->fEnvScaleX = pMemData->GetfEnvScaleX();
    pDiskData->fEnvScaleY = pMemData->GetfEnvScaleY();
    pDiskData->fEnvTransSclX = pMemData->GetfEnvTransSclX();
    pDiskData->fEnvTransSclY = pMemData->GetfEnvTransSclY();
    pDiskData->fShininess = pMemData->GetfShininess();
    pDiskData->pEnvTexture = pMemData->pEnvTexture;
}

// Android's text, without its tempDiskData.pEnvTexture = NULL before the read
RwStream *CCustomCarEnvMapPipeline::pluginEnvMatStreamReadCB(RwStream *stream, RwInt32 binaryLength, void *object,
                                                             RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    CustomEnvMapPipeMaterialDiskData tempDiskData;

    RwStreamRead(stream, &tempDiskData, binaryLength);

    CustomEnvMapPipeMaterialData **ppData = (CustomEnvMapPipeMaterialData **)((uint8 *)object + offsetInObject);

    CustomEnvMapPipeMaterialData tempData;
    CopyCustomEnvMapPipeMaterialDataDiskToMem(&tempDiskData, &tempData);

    if (IsCustomEnvMapPipeMaterialDataDefault(&tempData))
    {
        *ppData = &fakeEnvMapPipeMatData;
    }
    else
    {
        CustomEnvMapPipeMaterialData *pData = m_gEnvMapPipeMatDataPool->New();
        *ppData = pData;
        if (pData == NULL)
        {
            *ppData = &fakeEnvMapPipeMatData;
            return stream;
        }
        *pData = tempData;
    }

    return stream;
}

inline CustomEnvMapPipeMaterialData *GetEnvMapPipeDataPtr(CustomEnvMapPipeMaterialData **ppData)
{
    CustomEnvMapPipeMaterialData *pData = *ppData;
    if (pData)
        return pData;

    return NULL;
}

#ifdef NONMATCHING
// (ch22, 2026-11-13) It's one call with the select in its first argument, not two calls merged: the original pops both
// calls' arguments at once (`add esp, 14h`), where an if/else with a call in each arm pops 8 at the join (45 bytes).
// Three outcomes for the select, by form (38 bytes is this draft): folded away when the test and the value are the
// same tree once locals are substituted (every `x ? x : NULL` spelling, the value read through `void **` or the test
// through `RwInt32 *` included: 38); `neg / sbb / and` when they aren't, `*ppData ? pData : NULL` with pData a local
// read ahead (23; `== NULL`, `!`, `!= NULL`: 23; an unsigned `> 0`: 13, `cmp / sbb / and`); a real branch into a
// register, `xor ecx, ecx / test / je / mov ecx, eax`, for `pMem = NULL; if (pData) pMem = pData;` (19, the nearest:
// the loads of the two parameters and the select's place ahead of `push esi` are what's left). The original's branch
// is at the pushes, after `&diskData` is pushed, so it's a `?:` in the argument that cl neither folds nor turns into
// `sbb`: not found (`&*pData`, the address of its first member and an lvalue `?:` for the value: 42).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: source structure: the first difference is a
// scheduler tie on the parameters' loads, but the gap is the original's branch round one call (push eax; jmp; push 0),
// which every ternary form folds.
// The original has both branches of a test of the data around one call (push eax; jmp; push 0), which every form tried folds
// (Android's text with its tempData block, *ppData ? *ppData : NULL and pData through a local included), and it loads
// offsetInObject before object. Ten more spellings of the ternary in the argument (!=, ==, negated, casts, 0) all fold.
// An if/else with a call in each arm keeps the branch and the offsetInObject-first loads (with pData as a local), but
// only the call is merged, not the &diskData push the original makes ahead of the test (45 bytes).
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: no change (6).
RwStream *CCustomCarEnvMapPipeline::pluginEnvMatStreamWriteCB(RwStream *stream, RwInt32 binaryLength,
                                                              const void *object, RwInt32 offsetInObject,
                                                              RwInt32 sizeInObject)
{
    CustomEnvMapPipeMaterialData **ppData = (CustomEnvMapPipeMaterialData **)((uint8 *)object + offsetInObject);
    CustomEnvMapPipeMaterialDiskData diskData;

    CopyCustomEnvMapPipeMaterialDataMemToDisk(GetEnvMapPipeDataPtr(ppData), &diskData);

    RwStreamWrite(stream, &diskData, binaryLength);

    return stream;
}
#endif

RwInt32 CCustomCarEnvMapPipeline::pluginEnvMatStreamGetSizeCB(const void *object, RwInt32 offsetInObject,
                                                              RwInt32 sizeInObject)
{
    if (!object)
        return 0;

    return sizeof(CustomEnvMapPipeMaterialDiskData);
}

void CCustomCarEnvMapPipeline::SetCustomEnvMapPipeAtomicDataDefaults(CustomEnvMapPipeAtomicData *pData)
{
    pData->fOffsetU = 0.0f;
    pData->fPrevMapPosY = 0.0f;
    pData->fPrevMapPosX = 0.0f;
}

CustomEnvMapPipeAtomicData *CCustomCarEnvMapPipeline::AllocEnvMapPipeAtomicData(RpAtomic *pAtomic)
{
    CustomEnvMapPipeAtomicData **ppData = (CustomEnvMapPipeAtomicData **)((uint8 *)pAtomic + ms_envMapAtmPluginOffset);
    CustomEnvMapPipeAtomicData *pData = *ppData;

    if (pData)
        return pData;

    pData = m_gEnvMapPipeAtmDataPool->New();
    *ppData = pData;
    if (!pData)
        return NULL;

    SetCustomEnvMapPipeAtomicDataDefaults(pData);

    return pData;
}

void *CCustomCarEnvMapPipeline::pluginEnvAtmConstructorCB(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    *(CustomEnvMapPipeAtomicData **)((uint8 *)object + offsetInObject) = NULL;
    return object;
}

void *CCustomCarEnvMapPipeline::pluginEnvAtmDestructorCB(void *object, RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    CustomEnvMapPipeAtomicData **ppData = (CustomEnvMapPipeAtomicData **)((uint8 *)object + offsetInObject);

    if (*ppData)
    {
        m_gEnvMapPipeAtmDataPool->Delete(*ppData);
        *ppData = NULL;
    }

    return object;
}

#ifdef NONMATCHING
// (ch20, 2026-11-13) Measured, ch16's reading: a probe store of offsetInObject (to a file-scope int) after the memcpy
// gives `_offsetInObject$ free: ebx ebp -> ebx` and dstObject ebp, the original's registers; the same probe in any
// block ahead of the memcpy leaves it in edi (esi=1 edi=0). So the original's
// offsetInObject is live across the memcpy, or edi scored higher than 0 for it: a range that isn't coloured yet adds
// 1 to each register it prefers for the ranges it interferes with (esi=1 above is pSrcData's), and pDstData, which
// prefers edi and eax, is coloured first here (42 against 26). Tried for that: the memcpy in both arms (`if
// (!pDstData) { New ...; if (!pDstData) return dstObject; memcpy(...); } else memcpy(...);`), which splits pDstData
// in two ranges (28 and 18) and gives offsetInObject ebx and dstObject ebp (esi=2 edi=1 ebx=0), the original's, but
// then the first range (the one loaded at the top) takes edi, the copy that uses it has no `mov edi, eax`, and the
// two don't merge (50 bytes). Not it either: the store repeated after the memcpy (kept, 12 bytes), the slot re-read
// for the memcpy or into pDstData after it, Android's text and the same with no pDstData or pSrcData local (32-65).
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocator: offsetInObject (prio 26) takes
// edi at a 0/0/0 tie with ebx/ebp. In the original it's in ebp with edi pushed only round the memcpy, so edi wasn't
// free to it: its range reached the memcpy, or the memcpy's came first.
// As pluginEnvMatCopyConstructorCB: the register of offsetInObject
// Also tried (n4b): Android's text (pointer-to-pointer locals, chained store), the store split, an early return for the
// failed New, and the offset added on the left: no change
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: one statement move gets 9 of 10 at best; also Android's text, the dst slot read inside the test, the memcpy in an if, re-reading the slot for the memcpy, a size_t size, the store chained, and all their combinations: offsetInObject stays in edi.
void *CCustomCarEnvMapPipeline::pluginEnvAtmCopyConstructorCB(void *dstObject, const void *srcObject,
                                                              RwInt32 offsetInObject, RwInt32 sizeInObject)
{
    CustomEnvMapPipeAtomicData *pSrcData = *(CustomEnvMapPipeAtomicData **)((uint8 *)srcObject + offsetInObject);
    CustomEnvMapPipeAtomicData *pDstData = *(CustomEnvMapPipeAtomicData **)((uint8 *)dstObject + offsetInObject);

    if (pSrcData)
    {
        if (!pDstData)
        {
            pDstData = m_gEnvMapPipeAtmDataPool->New();
            *(CustomEnvMapPipeAtomicData **)((uint8 *)dstObject + offsetInObject) = pDstData;
            if (!pDstData)
                return dstObject;
        }

        memcpy(pDstData, pSrcData, sizeInObject);
    }

    return dstObject;
}
#endif

void *CCustomCarEnvMapPipeline::pluginSpecMatConstructorCB(void *object, int offsetInObject, int sizeInObject)
{
    *SPECMAPPIPEDATAPTRPTR(object) = NULL;
    return object;
}

void *CCustomCarEnvMapPipeline::pluginSpecMatDestructorCB(void *object, int offsetInObject, int sizeInObject)
{
    CustomSpecMapPipeMaterialData **ppExtData = SPECMAPPIPEDATAPTRPTR(object);
    CustomSpecMapPipeMaterialData *pExtData = *ppExtData;

    if (pExtData)
    {
        if (pExtData->pSpecularTexture)
        {
            RwTextureDestroy(pExtData->pSpecularTexture);
            pExtData->pSpecularTexture = NULL;
        }

        m_gSpecMapPipeMatDataPool->Delete(pExtData);
        *ppExtData = NULL;
    }

    return object;
}

void *CCustomCarEnvMapPipeline::pluginSpecMatCopyConstructorCB(void *dstObject, const void *srcObject,
                                                               int offsetInObject, int sizeInObject)
{
    CustomSpecMapPipeMaterialData *pSrcData = *SPECMAPPIPEDATAPTRPTR(srcObject);
    CustomSpecMapPipeMaterialData **ppDstData = SPECMAPPIPEDATAPTRPTR(dstObject);
    CustomSpecMapPipeMaterialData *pDstData = *ppDstData;

    if (pSrcData)
    {
        if (!pDstData)
        {
            pDstData = m_gSpecMapPipeMatDataPool->New();
            *ppDstData = pDstData;
            if (!pDstData)
                return dstObject;
        }

        pDstData->fSpecularity = pSrcData->fSpecularity;
        pDstData->pSpecularTexture = pSrcData->pSpecularTexture;
        if (pDstData->pSpecularTexture)
            RwTextureAddRef(pDstData->pSpecularTexture);
    }

    return dstObject;
}

// a return after the texture's block and one after the specularity's: that keeps pStream in ebx and the slot in esi,
// as the original does
RwStream *CCustomCarEnvMapPipeline::pluginSpecMatStreamReadCB(RwStream *pStream, RwInt32 len, void *pData,
                                                              RwInt32 offset, RwInt32 size)
{
    CustomSpecMapPipeMaterialData **ppExtData = SPECMAPPIPEDATAPTRPTR(pData);
    CustomSpecMapPipeMaterialData *pExtData;

    CustomSpecMapPipeMaterialDiskData diskData;
    RwStreamRead(pStream, &diskData, len);

    if (diskData.fSpecularity != 0.0f)
    {
        RwTexture *specTex = RwTextureRead(diskData.cName, NULL);
        if (specTex)
        {
            pExtData = m_gSpecMapPipeMatDataPool->New();
            *ppExtData = pExtData;
            if (pExtData)
            {
                pExtData->pSpecularTexture = specTex;
                pExtData->fSpecularity = diskData.fSpecularity;
            }
            return pStream;
        }
        return pStream;
    }

    return pStream;
}

RwStream *CCustomCarEnvMapPipeline::pluginSpecMatStreamWriteCB(RwStream *pStream, RwInt32 len, const void *pData,
                                                               RwInt32 offset, RwInt32 size)
{
    CustomSpecMapPipeMaterialData *pExtData = *SPECMAPPIPEDATAPTRPTR(pData);
    CustomSpecMapPipeMaterialDiskData diskData = {0.0f};

    if (pExtData)
    {
        diskData.fSpecularity = pExtData->fSpecularity;
        if (pExtData->pSpecularTexture)
            strncpy(diskData.cName, pExtData->pSpecularTexture->name, 24);
    }

    RwStreamWrite(pStream, &diskData, len);

    return pStream;
}

RwInt32 CCustomCarEnvMapPipeline::pluginSpecMatStreamGetSizeCB(const void *pData, RwInt32 offset, RwInt32 size)
{
    return ms_specularMapPluginOffset != -1 ? sizeof(CustomSpecMapPipeMaterialDiskData) : -1;
}

// Materials with the default settings share fakeEnvMapPipeMatData: one about to change gets its own copy from the pool
// first (and keeps the shared one if the pool is full)
CustomEnvMapPipeMaterialData *
CCustomCarEnvMapPipeline::DuplicateCustomEnvMapPipeMaterialData(CustomEnvMapPipeMaterialData **ppData)
{
    CustomEnvMapPipeMaterialData *pData = *ppData;

    if (pData == &fakeEnvMapPipeMatData)
    {
        // stored and tested through ppData: the callers that inline this test New's result in eax, then copy it
        *ppData = m_gEnvMapPipeMatDataPool->New();
        // PC returns early here, where Android's copies only if (pData)
        if (!*ppData)
            return NULL;
        pData = *ppData;
        *pData = fakeEnvMapPipeMatData;
    }

    return pData;
}
