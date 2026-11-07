#include <rwcore.h>

/* The D3D9 driver's Im3D submit node (the SDK's driver/d3d9/nodeD3D9SubmitNoLight.obj in rwcore.lib, stamped 48 build
   9044, which has the same bytes as the game). Partial: only _rwD3D9Im3DRenderClose so far. Names are the SDK
   object's symbols */

/* What this file uses of D3D9's C interfaces, as the DirectX 9 SDK's d3d9.h declares them (they aren't on the include
   path) */
typedef unsigned long ULONG;

typedef struct IDirect3DIndexBuffer9 IDirect3DIndexBuffer9;

typedef struct IDirect3DIndexBuffer9Vtbl
{
    void *QueryInterface;
    void *AddRef;
    ULONG (__stdcall *Release)(IDirect3DIndexBuffer9 *This);
} IDirect3DIndexBuffer9Vtbl;

struct IDirect3DIndexBuffer9
{
    const IDirect3DIndexBuffer9Vtbl *lpVtbl;
};

#define IDirect3DIndexBuffer9_Release(p) (p)->lpVtbl->Release(p)

static IDirect3DIndexBuffer9 *IndexBuffer3D;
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
