/* Direct3D 9 first, so that rwcore.h gives the driver's state-caching macros (RwD3D9SetIndices and the rest) */
#include "../../../../deps/dx90bsdk/sdk/Include/d3d9.h"
#include "d3d9rendst.h"

#include <string.h>

/* The D3D9 driver's Im3D submit node (the SDK's driver/d3d9/nodeD3D9SubmitNoLight.obj in rwcore.lib, stamped 48 build
   9044, which has the same bytes as the game). Android's driver is OpenGL, so only RenderWare's names carry over: the
   names here are the SDK object's symbols, and the bodies come from the asm */

void _rwD3D9RenderStateVertexAlphaEnable(RwBool enable);

/* RenderWare's primitive types (RwPrimitiveType) as D3D's */
static const D3DPRIMITIVETYPE _RwD3D9PrimConv[] = {
    (D3DPRIMITIVETYPE)0, /* rwPRIMTYPENAPRIMTYPE */
    D3DPT_LINELIST,
    D3DPT_LINESTRIP,
    D3DPT_TRIANGLELIST,
    D3DPT_TRIANGLESTRIP,
    D3DPT_TRIANGLEFAN,
};

/* The vertices the node writes to the dynamic vertex buffer, with and without texture coordinates (the SDK's headers
   don't have them, so the names are ours) */
typedef struct _rwD3D9Im3DVertexTex _rwD3D9Im3DVertexTex;

struct _rwD3D9Im3DVertexTex
{
    RwReal x, y, z;
    RwUInt32 color;
    RwReal u, v;
};

typedef struct _rwD3D9Im3DVertexNoTex _rwD3D9Im3DVertexNoTex;

struct _rwD3D9Im3DVertexNoTex
{
    RwReal x, y, z;
    RwUInt32 color;
};

/* The most indices drawn by copying their vertices out rather than with the index buffer */
#define IM3DMAXINDEXEXPAND 8

/* How many indices the Im3D index buffer holds */
#define IM3DMAXINDICES 65535

rwIm3DPool *_rwD3D9ImmPool;
static RwUInt32 CurrentBaseIndex3D;
static LPDIRECT3DVERTEXBUFFER9 CurrentVertexBuffer3D;
static RwUInt32 IB3DOffset;
static LPDIRECT3DINDEXBUFFER9 IndexBuffer3D;
static void *VertexDeclIm3DOld;
static void *VertexDeclIm3D;
static void *VertexDeclIm3DNoTex;

void _rwD3D9Im3DRenderClose(void)
{
    if (IndexBuffer3D)
    {
        IDirect3DIndexBuffer9_Release(IndexBuffer3D);
        IndexBuffer3D = NULL;
    }

    if (VertexDeclIm3DNoTex)
    {
        RwD3D9DeleteVertexDeclaration(VertexDeclIm3DNoTex);
        VertexDeclIm3DNoTex = NULL;
    }

    if (VertexDeclIm3D)
    {
        RwD3D9DeleteVertexDeclaration(VertexDeclIm3D);
        VertexDeclIm3D = NULL;
    }

    if (VertexDeclIm3DOld)
    {
        RwD3D9DeleteVertexDeclaration(VertexDeclIm3DOld);
        VertexDeclIm3DOld = NULL;
    }
}

#ifdef NONMATCHING
/* (tri4, 2026-11-13, VC6 log) Allocator. result is two ranges here as in the original: FALSE (id=4, from the top to
   the close's return) and TRUE (id=6, prio 40, set after the last declaration, so it lives across no call and takes
   eax by its `prefer: eax`). The original sets TRUE in ebp ahead of the declarations' first call, keeps FALSE in esi
   (xor esi, esi before the CreateIndexBuffer call; the success branch reuses esi for 0xFF) and returns each range on
   its own path (mov eax, ebp / mov eax, esi), so neither is folded to a constant: its TRUE range starts before the
   calls without merging with the FALSE one, which no placement of `result = TRUE` here gives (rw5b, rw6b) */
/* (rw6b) A return of result in the success branch (result = TRUE at its top or end, with or without the else) folds it
   to a constant; the failure tested first (an early return or an else) is worse (189-191 against 137 by nd). The
   original keeps two values of result in two registers (FALSE in esi, TRUE in ebp, each returned on its own path) */
/* (rw5b) With result = TRUE at the top of the success branch VC6 keeps it in esi (one register for both values,
   as one variable) and the 0xFF in an immediate, where the original has 0xFF in esi and TRUE in ebp: 23 instructions.
   A flag test (`if (!result) close`) after the if, or a return in the branch (VC6 then folds both returns to
   constants, 29), don't give two registers either */
/* Draft, 20 instructions off under VC6 (from 38; rw3b): a result flag returned once, as _rwD3D9Im2DRenderOpen has
   it, and the pool worked out into a local ahead of the call give the original's first loads, its esi for 0xFF (the end
   elements' Stream) and its shared failure path. Left: the original keeps TRUE in ebp, pushed in the success branch,
   and returns it from there, where VC6 returns an immediate 1 (result = TRUE at the branch's top, after the first or
   second declaration, or before the last, doesn't do it). The failure path is the inlined _rwD3D9Im3DRenderClose */
RwBool _rwD3D9Im3DRenderOpen(void)
{
    RwBool result = FALSE;
    D3DVERTEXELEMENT9 declaration[5];
    D3DPOOL pool;

    IB3DOffset = 0;

    pool = (_RwD3D9DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) ? D3DPOOL_DEFAULT : D3DPOOL_SYSTEMMEM;

    if (D3D_OK == IDirect3DDevice9_CreateIndexBuffer(
                      _RwD3DDevice, IM3DMAXINDICES * sizeof(RxVertexIndex), D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC,
                      D3DFMT_INDEX16,
                      pool,
                      &IndexBuffer3D, NULL))
    {
        /* The whole RwIm3DVertex, for DrawIndexedPrimitiveUP */
        declaration[0].Stream = 0;
        declaration[0].Offset = 0;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;

        declaration[1].Stream = 0;
        declaration[1].Offset = 12;
        declaration[1].Type = D3DDECLTYPE_FLOAT3;
        declaration[1].Method = D3DDECLMETHOD_DEFAULT;
        declaration[1].Usage = D3DDECLUSAGE_NORMAL;
        declaration[1].UsageIndex = 0;

        declaration[2].Stream = 0;
        declaration[2].Offset = 24;
        declaration[2].Type = D3DDECLTYPE_D3DCOLOR;
        declaration[2].Method = D3DDECLMETHOD_DEFAULT;
        declaration[2].Usage = D3DDECLUSAGE_COLOR;
        declaration[2].UsageIndex = 0;

        declaration[3].Stream = 0;
        declaration[3].Offset = 28;
        declaration[3].Type = D3DDECLTYPE_FLOAT2;
        declaration[3].Method = D3DDECLMETHOD_DEFAULT;
        declaration[3].Usage = D3DDECLUSAGE_TEXCOORD;
        declaration[3].UsageIndex = 0;

        declaration[4].Stream = 0xFF;
        declaration[4].Offset = 0;
        declaration[4].Type = D3DDECLTYPE_UNUSED;
        declaration[4].Method = 0;
        declaration[4].Usage = 0;
        declaration[4].UsageIndex = 0;

        RwD3D9CreateVertexDeclaration(declaration, &VertexDeclIm3DOld);

        /* Position, color and texture coordinates */
        declaration[0].Stream = 0;
        declaration[0].Offset = 0;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;

        declaration[1].Stream = 0;
        declaration[1].Offset = 12;
        declaration[1].Type = D3DDECLTYPE_D3DCOLOR;
        declaration[1].Method = D3DDECLMETHOD_DEFAULT;
        declaration[1].Usage = D3DDECLUSAGE_COLOR;
        declaration[1].UsageIndex = 0;

        declaration[2].Stream = 0;
        declaration[2].Offset = 16;
        declaration[2].Type = D3DDECLTYPE_FLOAT2;
        declaration[2].Method = D3DDECLMETHOD_DEFAULT;
        declaration[2].Usage = D3DDECLUSAGE_TEXCOORD;
        declaration[2].UsageIndex = 0;

        declaration[3].Stream = 0xFF;
        declaration[3].Offset = 0;
        declaration[3].Type = D3DDECLTYPE_UNUSED;
        declaration[3].Method = 0;
        declaration[3].Usage = 0;
        declaration[3].UsageIndex = 0;

        RwD3D9CreateVertexDeclaration(declaration, &VertexDeclIm3D);

        /* Position and color */
        declaration[0].Stream = 0;
        declaration[0].Offset = 0;
        declaration[0].Type = D3DDECLTYPE_FLOAT3;
        declaration[0].Method = D3DDECLMETHOD_DEFAULT;
        declaration[0].Usage = D3DDECLUSAGE_POSITION;
        declaration[0].UsageIndex = 0;

        declaration[1].Stream = 0;
        declaration[1].Offset = 12;
        declaration[1].Type = D3DDECLTYPE_D3DCOLOR;
        declaration[1].Method = D3DDECLMETHOD_DEFAULT;
        declaration[1].Usage = D3DDECLUSAGE_COLOR;
        declaration[1].UsageIndex = 0;

        declaration[2].Stream = 0xFF;
        declaration[2].Offset = 0;
        declaration[2].Type = D3DDECLTYPE_UNUSED;
        declaration[2].Method = 0;
        declaration[2].Usage = 0;
        declaration[2].UsageIndex = 0;

        RwD3D9CreateVertexDeclaration(declaration, &VertexDeclIm3DNoTex);

        result = TRUE;
    }
    else
    {
        _rwD3D9Im3DRenderClose();
    }

    return result;
}
#endif

/* How many primitives of a type the vertices or indices make */
#define IM3DPRIMCOUNT(_primCount, _primType, _num) \
    switch (_primType) \
    { \
        case D3DPT_LINELIST: \
            _primCount = (_num) / 2; \
            break; \
        case D3DPT_LINESTRIP: \
            _primCount = (_num) - 1; \
            break; \
        case D3DPT_TRIANGLELIST: \
            _primCount = (_num) / 3; \
            break; \
        case D3DPT_TRIANGLESTRIP: \
        case D3DPT_TRIANGLEFAN: \
            _primCount = (_num) - 2; \
            break; \
    }

#ifdef NONMATCHING
/* VC6 log (rwl2): allocator. The index-expanding loops are for loops again: VC6 doesn't unroll them (the old do-while
   note was cl 13's), and they give the original's test before each loop and `i = 0` hoisted above the useTexCoords
   test (252 -> 248 differing lines by nd.py). What's left starts at the entry: VC6 splits vertices, and its entry piece
   (prio -68) is coloured before the constant 0's first range and can only take ebx, so 0 lands in ebp for all the
   render-state calls; in the original the piece takes eax (the pool pointer dies at that load, after the stash's lea)
   and 0 takes ebx. Declaring or assigning vertices before stash, or apart from its declaration, changes nothing.
   Register allocation and frame: the original keeps 0 in ebx and the pool's vertices on the stack, where cl keeps them
   in ebx and 0 in ebp, and the original reuses primType's slot for the unindexed path's locked vertices once primType
   is in ebp. Static in the SDK's object; external while it's a draft, so that the
   node definition below can refer to its asm */
RwBool rxD3D9SubmitNode(RxPipelineNodeInstance *self, const RxPipelineNodeParam *params)
{
    const _rwIm3DPoolStash *stash = &_rwD3D9ImmPool->stash;
    RwIm3DVertex *vertices = (RwIm3DVertex *)_rwD3D9ImmPool->elements;
    RwBool useTexCoords;
    RwUInt32 vertexSize;
    void *vertexDecl;
    D3DPRIMITIVETYPE primType;
    RwUInt32 numVertices;
    RwUInt32 primCount;
    void *lockedVertices;
    HRESULT hr;

    if (stash->flags & rwIM3D_VERTEXUV)
    {
        vertexDecl = VertexDeclIm3D;
        useTexCoords = TRUE;
        vertexSize = sizeof(_rwD3D9Im3DVertexTex);
    }
    else
    {
        vertexDecl = VertexDeclIm3DNoTex;
        useTexCoords = FALSE;
        vertexSize = sizeof(_rwD3D9Im3DVertexNoTex);
    }

    if (stash->flags & rwIM3D_ALLOPAQUE)
    {
        _rwD3D9RenderStateVertexAlphaEnable(FALSE);
    }
    else
    {
        _rwD3D9RenderStateVertexAlphaEnable(TRUE);
    }

    RwD3D9SetTransformWorld(stash->ltm);

    RwD3D9SetRenderState(D3DRS_LIGHTING, FALSE);
    RwD3D9SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
    if (stash->flags & rwIM3D_NOCLIP)
    {
        RwD3D9SetRenderState(D3DRS_CLIPPING, FALSE);
    }
    else
    {
        RwD3D9SetRenderState(D3DRS_CLIPPING, TRUE);
    }

    if (_rwD3D9RWGetRasterStage(0) == NULL)
    {
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }
    else
    {
        RwD3D9SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        RwD3D9SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    }

    RwD3D9SetVertexDeclaration(vertexDecl);
    RwD3D9SetVertexShader(NULL);
    RwD3D9SetPixelShader(NULL);

    primType = _RwD3D9PrimConv[stash->primType];

    numVertices = _rwD3D9ImmPool->numElements;
    if (numVertices > 0)
    {
        RxVertexIndex *indices = stash->indices;
        RwUInt32 numIndices;

        if (indices != NULL && (numIndices = stash->numIndices) > 0)
        {
            IM3DPRIMCOUNT(primCount, primType, numIndices);

            if (numIndices <= numVertices && numIndices <= IM3DMAXINDEXEXPAND)
            {
                /* A few indices: their vertices are copied out in order and drawn unindexed */
                if (RwD3D9DynamicVertexBufferLock(vertexSize, numIndices, (void **)&CurrentVertexBuffer3D,
                                                  &lockedVertices, &CurrentBaseIndex3D))
                {
                    RwUInt32 i;

                    if (useTexCoords)
                    {
                        _rwD3D9Im3DVertexTex *vertex = (_rwD3D9Im3DVertexTex *)lockedVertices;

                        for (i = 0; i < numIndices; i++)
                        {
                            const RwIm3DVertex *src = &vertices[indices[i]];

                            vertex->x = src->objVertex.x;
                            vertex->y = src->objVertex.y;
                            vertex->z = src->objVertex.z;
                            vertex->color = src->color;
                            vertex->u = src->u;
                            vertex->v = src->v;
                            vertex++;
                        }
                    }
                    else
                    {
                        _rwD3D9Im3DVertexNoTex *vertex = (_rwD3D9Im3DVertexNoTex *)lockedVertices;

                        for (i = 0; i < numIndices; i++)
                        {
                            const RwIm3DVertex *src = &vertices[indices[i]];

                            vertex->x = src->objVertex.x;
                            vertex->y = src->objVertex.y;
                            vertex->z = src->objVertex.z;
                            vertex->color = src->color;
                            vertex++;
                        }
                    }

                    RwD3D9DynamicVertexBufferUnlock(CurrentVertexBuffer3D);

                    RwD3D9SetStreamSource(0, CurrentVertexBuffer3D, 0, vertexSize);

                    _rwD3D9RenderStateFlushCache();

                    hr = IDirect3DDevice9_DrawPrimitive(_RwD3DDevice, primType, CurrentBaseIndex3D, primCount);

                    if (SUCCEEDED(hr))
                    {
                        return TRUE;
                    }
                }
            }
            else if (IndexBuffer3D != NULL && numIndices <= IM3DMAXINDICES)
            {
                if (RwD3D9DynamicVertexBufferLock(vertexSize, numVertices, (void **)&CurrentVertexBuffer3D,
                                                  &lockedVertices, &CurrentBaseIndex3D))
                {
                    const RwIm3DVertex *src = vertices;
                    RwUInt32 i = numVertices;
                    RxVertexIndex *lockedIndices;

                    if (useTexCoords)
                    {
                        _rwD3D9Im3DVertexTex *vertex = (_rwD3D9Im3DVertexTex *)lockedVertices;

                        do
                        {
                            vertex->x = src->objVertex.x;
                            vertex->y = src->objVertex.y;
                            vertex->z = src->objVertex.z;
                            vertex->color = src->color;
                            vertex->u = src->u;
                            vertex->v = src->v;
                            vertex++;
                            src++;
                        } while (--i);
                    }
                    else
                    {
                        _rwD3D9Im3DVertexNoTex *vertex = (_rwD3D9Im3DVertexNoTex *)lockedVertices;

                        do
                        {
                            vertex->x = src->objVertex.x;
                            vertex->y = src->objVertex.y;
                            vertex->z = src->objVertex.z;
                            vertex->color = src->color;
                            vertex++;
                            src++;
                        } while (--i);
                    }

                    RwD3D9DynamicVertexBufferUnlock(CurrentVertexBuffer3D);

                    if (IB3DOffset + numIndices > IM3DMAXINDICES)
                    {
                        IB3DOffset = 0;

                        hr = IDirect3DIndexBuffer9_Lock(IndexBuffer3D, 0, numIndices * sizeof(RxVertexIndex),
                                                        (void **)&lockedIndices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    }
                    else
                    {
                        hr = IDirect3DIndexBuffer9_Lock(IndexBuffer3D, IB3DOffset * sizeof(RxVertexIndex),
                                                        numIndices * sizeof(RxVertexIndex), (void **)&lockedIndices,
                                                        D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
                    }

                    if (SUCCEEDED(hr))
                    {
                        memcpy(lockedIndices, indices, numIndices * sizeof(RxVertexIndex));

                        IDirect3DIndexBuffer9_Unlock(IndexBuffer3D);

                        RwD3D9SetStreamSource(0, CurrentVertexBuffer3D, 0, vertexSize);

                        RwD3D9SetIndices(IndexBuffer3D);

                        _rwD3D9RenderStateFlushCache();

                        hr = IDirect3DDevice9_DrawIndexedPrimitive(_RwD3DDevice, primType, CurrentBaseIndex3D, 0,
                                                                   numVertices, IB3DOffset, primCount);

                        IB3DOffset += numIndices;

                        if (SUCCEEDED(hr))
                        {
                            return TRUE;
                        }
                    }
                }
            }

            /* Anything else is drawn from the pool's own vertices */
            RwD3D9SetVertexDeclaration(VertexDeclIm3DOld);

            RwD3D9SetStreamSource(0, NULL, 0, 0);

            RwD3D9SetIndices(NULL);

            _rwD3D9RenderStateFlushCache();

            IDirect3DDevice9_DrawIndexedPrimitiveUP(_RwD3DDevice, primType, 0, numVertices, primCount, indices,
                                                    D3DFMT_INDEX16, vertices, sizeof(RwIm3DVertex));
        }
        else
        {
            IM3DPRIMCOUNT(primCount, primType, numVertices);

            if (RwD3D9DynamicVertexBufferLock(vertexSize, numVertices, (void **)&CurrentVertexBuffer3D,
                                              &lockedVertices, &CurrentBaseIndex3D))
            {
                const RwIm3DVertex *src = vertices;
                RwUInt32 i = numVertices;

                if (useTexCoords)
                {
                    _rwD3D9Im3DVertexTex *vertex = (_rwD3D9Im3DVertexTex *)lockedVertices;

                    do
                    {
                        vertex->x = src->objVertex.x;
                        vertex->y = src->objVertex.y;
                        vertex->z = src->objVertex.z;
                        vertex->color = src->color;
                        vertex->u = src->u;
                        vertex->v = src->v;
                        vertex++;
                        src++;
                    } while (--i);
                }
                else
                {
                    _rwD3D9Im3DVertexNoTex *vertex = (_rwD3D9Im3DVertexNoTex *)lockedVertices;

                    do
                    {
                        vertex->x = src->objVertex.x;
                        vertex->y = src->objVertex.y;
                        vertex->z = src->objVertex.z;
                        vertex->color = src->color;
                        vertex++;
                        src++;
                    } while (--i);
                }

                RwD3D9DynamicVertexBufferUnlock(CurrentVertexBuffer3D);

                RwD3D9SetStreamSource(0, CurrentVertexBuffer3D, 0, vertexSize);

                _rwD3D9RenderStateFlushCache();

                hr = IDirect3DDevice9_DrawPrimitive(_RwD3DDevice, primType, CurrentBaseIndex3D, primCount);

                if (SUCCEEDED(hr))
                {
                    return TRUE;
                }
            }

            /* Drawn from the pool's own vertices if the vertex buffer fails */
            RwD3D9SetVertexDeclaration(VertexDeclIm3DOld);

            RwD3D9SetStreamSource(0, NULL, 0, 0);

            _rwD3D9RenderStateFlushCache();

            IDirect3DDevice9_DrawPrimitiveUP(_RwD3DDevice, primType, primCount, vertices, sizeof(RwIm3DVertex));
        }
    }

    return TRUE;
}
#else
RwBool rxD3D9SubmitNode(RxPipelineNodeInstance *self, const RxPipelineNodeParam *params);
#endif

static RwBool D3D9ImmInstanceNode(RxPipelineNodeInstance *self, const RxPipelineNodeParam *params)
{
    _rwD3D9ImmPool = (rwIm3DPool *)RxPipelineNodeParamGetData(params);

    return TRUE;
}

RxNodeDefinition *RxNodeDefinitionGetD3D9ImmInstance(void)
{
    static RwChar _ImmInstance_csl[] = "ImmInstance.csl";

    static RxNodeDefinition nodeImmInstanceCSL = {
        _ImmInstance_csl,    /* Name */
        {                    /* Nodemethods */
         D3D9ImmInstanceNode, /* +-- nodebody */
         NULL,               /* +-- nodeinit */
         NULL,               /* +-- nodeterm */
         NULL,               /* +-- pipelinenodeinit */
         NULL,               /* +-- pipelineNodeTerm */
         NULL,               /* +-- pipelineNodeConfig */
         NULL},              /* +-- configMsgHandler */
        {                    /* Io */
         0,                  /* +-- NumClustersOfInterest */
         NULL,               /* +-- ClustersOfInterest */
         NULL,               /* +-- InputRequirements */
         0,                  /* +-- NumOutputs */
         NULL},              /* +-- Outputs */
        0,                   /* PipelineNodePrivateDataSize */
        rxNODEDEFCONST,      /* editable */
        0                    /* inPipes */
    };

    return &nodeImmInstanceCSL;
}

RxNodeDefinition *RxNodeDefinitionGetD3D9SubmitNoLight(void)
{
    static RwChar _SubmitNoLight_csl[] = "nodeD3D9SubmitNoLight.csl";

    static RxNodeDefinition nodeD3D9SubmitNoLight = {
        _SubmitNoLight_csl, /* Name */
        {                   /* Nodemethods */
         rxD3D9SubmitNode,  /* +-- nodebody */
         NULL,              /* +-- nodeinit */
         NULL,              /* +-- nodeterm */
         NULL,              /* +-- pipelinenodeinit */
         NULL,              /* +-- pipelineNodeTerm */
         NULL,              /* +-- pipelineNodeConfig */
         NULL},             /* +-- configMsgHandler */
        {                   /* Io */
         0,                 /* +-- NumClustersOfInterest */
         NULL,              /* +-- ClustersOfInterest */
         NULL,              /* +-- InputRequirements */
         0,                 /* +-- NumOutputs */
         NULL},             /* +-- Outputs */
        0,                  /* PipelineNodePrivateDataSize */
        rxNODEDEFCONST,      /* editable */
        0                   /* inPipes */
    };

    return &nodeD3D9SubmitNoLight;
}
