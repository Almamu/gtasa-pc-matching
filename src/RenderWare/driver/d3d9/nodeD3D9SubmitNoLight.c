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

/* Written as _rwD3D9Im2DRenderOpen is (rwblk, VC6 blocks log): the index buffer's test only sets result, and a second
   test of result picks the arm. VC6 threads the first test's failure straight to the inlined Close (`retarget known`),
   and in the success arm result is known TRUE, so VC6 gives that TRUE a register of its own (ebp, set ahead of the
   declarations' calls) and the Close arm returns the FALSE one (esi), each path with its own epilogue, as the original
   has them. The old notes' "two ranges in two registers" was this form; with one if/else on the call VC6 kept one
   register for both (425 bytes) */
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
        result = TRUE;
    }

    if (!result)
    {
        _rwD3D9Im3DRenderClose();
    }
    else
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
    }

    return result;
}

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
/* (zcmp, 2026-11-14) The one zero-compare hunk against the SDK object (`indices != NULL`: `cmp ebp, ebx` there,
   `test ebp, ebp` here) isn't the rule's admission: indices is a variable read again in the loops, so both admit it.
   The SDK's zero is in ebx through that test; ours is in ebp, which indices takes, so the zero's range has already
   ended. Every other compare with 0 agrees, so it follows from the zero's register (the entry piece below) */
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
/* (rwsweep, 2026-11-15) COLOURING (226 off; the masked count, 448, is inflated by block shifts): the first
   difference is the entry, where the SDK object loads the pool's [+4] into eax after the `lea edi` and clears ebx
   for the zero, while ours loads it into ebx first and keeps the zero in ebp. The second is the primitive-conversion
   load order at the draw (ImmPool first in the SDK). Requirement as rwl2's note: vertices' entry piece (prio -68)
   must take eax, i.e. be coloured after the pool pointer dies, leaving ebx to the zero's first range */
/* (rwcol2, 2026-11-15) Not a hidden overlap: in the scheduler's input the stash's `lea edi, [eax+12]` already comes
   before the vertices load, so the pool pointer dies at that load as in the SDK object. VC6 splits vertices into two
   pieces. Piece 84 is the entry def, live through b1-b20 and b76-b100 (the render-state calls and the paths after the
   indexed one) and read at three of those paths' uses. Piece 83 is the indexed path. Piece 84 has weight 4, so it is
   coloured. It crosses calls, so only ebx is free, and it takes ebx as the last node of the fourth pass. The zero's
   entry range (tv0 id 23, prio 1) only comes up in the next pass, with ebp left. The SDK object reloads vertices from
   its slot at those later reads and keeps 0 in ebx, so there piece 84 gets NO register. Its
   entry load is then a scratch pick: round-robin at eax, which is free once the pool pointer dies. Requirement: the
   zero's entry range holds ebx before piece 84 is coloured (or piece 84 isn't formed). Lowering 84's prio does nothing,
   since it is already its pass's lowest. Beyond that, the SDK object gives primCount esi in the indexed path (a store
   to its slot in each case) and switches on a copy of primType, which it keeps in ecx */
/* (vc6spill, 2026-11-15) Why piece 84 is coloured: VC6 colours any range of positive WEIGHT that still has a free
   register, and the zero's piece over the render-state calls (id 21, 35 references, prio -40, free: ebx) has weight 0,
   so it is put back to the list's end and 84 (weight 4, prio -68) takes ebx first. Probe: one more zero use against
   memory in that block (a store of 0 to a global) makes 21's weight 1; it then takes ebx, 84 loses its last free
   register and is dropped, its reads become memory operands and the entry is the SDK object's (226 -> 187 off,
   the probe's own store included). The SDK object has the same zero uses there, so the requirement is that piece 21
   has weight >= 1: one more zero use against memory inside it (taken from a neighbouring zero piece, as boundaries
   set upstream allow) or one reload fewer. After that: vertices' slot 14h (SDK 18h) and the PrimConv load order */
/* (rwnat, 2026-11-15) Natural zero stores, checked against rwcore.lib's nodeD3D9SubmitNoLight.obj (226 off now):
   `RwUInt32 primCount = 0;` gives 182 (96 masked) and the SDK object's length (585), with the zero in ebx and
   vertices' pieces in memory as there, and `void *lockedVertices = NULL;` 197 (91 masked), but each keeps its own
   store of 0 at the entry (`mov [esp+10h], ebx`), which the SDK object doesn't have, so neither is its form: they are
   the "one more memory use of 0" the zero's piece needs (#2677), paid for with an extra instruction. `hr = D3D_OK`,
   `numIndices = 0`, `vertexDecl = NULL` and a zero primType are folded (226); useTexCoords = FALSE at its declaration
   with only the TRUE arm assigning gives 215 */
/* (rw17, 2026-11-16) Volatile probes against the SDK object (raw / masked; base 226 / 448). The SDK object never
   keeps vertices in a register: it reloads it from [esp+18h] at every use, even once per trip of the index-expanding
   loops. A volatile vertices gives that entry (216 / 115) but the zero then gets no entry register at all (`mov
   [esp+28h], 0`, then `xor ebx, ebx` later), so it isn't the form. A volatile primCount gives 219 / 82, the lowest
   masked count. No mix of volatile vertices, volatile primCount, `primCount = 0`, `lockedVertices = NULL` and
   `useTexCoords = FALSE` goes below 182 / 82. With the entry right (`primCount = 0`), what's left is the switches. In the
   SDK object primCount is a REGISTER range (esi), split, with a store after each case and a reload where the default
   edge enters the join (`mov esi, [esp+10h]` is the `ja` target). numVertices is in memory from the entry (`mov
   [esp+14h], eax`) and reloaded after the indexed switch and in each unindexed case. Here primCount lives only in
   memory and numVertices keeps edi */
/* (rwcol, 2026-11-16) VC6 colour and spill log (sphook). primCount is TWO webs: the unindexed path's (prio 15,
   weight 18) takes esi in the first pass, as in the SDK object. The indexed path's web (prio -46, weight 20) is
   dropped in the first pass. indices (prio -4) takes ebp, the last callee-saved register, and at that pick the
   indexed primCount, numVertices (weight 30), vertices, primType, vertexSize, useTexCoords and the zero (weight 3) all
   lose their last register together. ebx is numIndices' (prio 105) and esi and edi are vertexDecl's and stash's. In
   the second pass numVertices' piece (prio 23) has only ecx free and takes it (the SDK reloads numVertices into edi at
   the join instead). The indexed primCount's cross-block piece (9 references) is popped with NO free register: no
   node or drop line, so it stays in memory. vertexSize's piece (prio -21) then takes esi (the SDK object reloads
   vertexSize at each use). PROBES (not kept): one more read of primCount in the index-expanding loop raises the
   indexed web to prio 6, or 58 with one per loop. It is then coloured whole in the first pass and takes ebp ahead of
   indices (215 / 94 and 239 / 110), so the SDK object's web is dropped in the first pass as ours is. The difference is
   in the second pass: its piece must find esi free, which in turn means vertexSize's and numVertices' pieces must not
   be coloured over it first. A read of primCount right after the indexed switch does nothing (225 / 442). The volatile
   `vertices` (rw17) only moves the entry. So the requirement is in the SECOND pass's piece boundaries, which come from
   the split dataflow (#2677), not from first-pass weights */
/* (rwgv, 2026-11-16) Greedy VC6 volatile search (one volatile read at a time, raw / masked against the SDK object; base
   226 / 448). The only big drops are the four do-while copy loops' `src++` (111 to 131 raw). A volatile src++ keeps src
   in memory, and the entry then comes out as the SDK object's (zero in ebx, vertices' slot loaded into eax). Natural
   forms of the same loops: writing ANY ONE of the four as `for (i = 0; i < numVertices; i++)` over vertices[i] gives
   99 to 107 (64 to 72 masked), all four 171 / 75, but each for adds a `test; jbe` guard the SDK object doesn't have,
   and an indexed do-while (`while (++i < numVertices)`) counts up where the SDK counts down (235). So the loops are the
   SDK's do-while with a walking pointer, and what differs is src's web: in the SDK object the src copy is loaded from
   vertices' slot inside each arm, and vertices never has a register, not even in the small path's loops. No change
   (226 / 448) from the SDK's own `src = RwIm3DVertexGetNext(src)`, `++src`, `vertex = vertex + 1`, `src = vertices`
   inside each arm, or src set once at the top. The only other drop of note is the numIndices assignment in the test
   (186 / 92). A volatile vertices with the for-loop form is 217 / 122. Requirement unchanged: vertices' pieces get no register and the src webs don't
   pull a vertices piece into ebx; the bytes say the loops are do-while */
/* (rw80, 2026-11-16) Colour logs (sphook) of the draft, the volatile src++ (111) and the one-for variant (99). In all
   three the first pass is the same: vertices' whole web (prio -69, weight 22, nine uses) is dropped when indices takes
   ebp. The difference is in the PIECES made from it afterwards. In the draft, the entry def joins one piece with the
   unindexed path's and the fallbacks' reads (weight 4, takes ebx ahead of the zero), and the small path's loop reads
   get no piece (memory, as in the SDK object). In both better variants the entry def is in NO piece (a def and a store,
   so memory: the SDK object's entry, zero in ebx), but the small path's loop reads get esi pieces where the SDK object
   keeps primCount in esi and reloads vertices every trip. VC6's piece builder (C2 107448ef, fed by 1074449e and
   10744725) joins a block into a piece when the value is in a register on some path in and is read later on some path
   out, so the CFG decides, not only the uses: what cuts the entry def off in the one-for variant is the for's
   UNFOLDED guard (`test edi, edi; jbe`), an extra block and edge in the textured arm. Walking pointers with only the
   loop header changed show it: `for (i = 0; i < numVertices; i++)` is 99 / 64 (all four loops 171 / 75), while
   `for (i = numVertices; i > 0; i--)`, `i != 0`, `while (i-- > 0)`, and the do-while inside `if (i)` or
   `if (numVertices > 0)` compile to the draft's bytes (226), since VC6 folds a guard that the earlier
   `numVertices > 0` test already decides. The SDK object has no guard, so this isn't its form. Declaring src and i in
   each arm (or a static copy helper, which inlines to the same) gives 216 / 82: the masked count falls but the entry
   stays ours. Per-arm or renamed copies of vertices, `!useTexCoords` arms, two ifs, increments in other orders or in the
   loop test all give 226 or worse. Requirement: the SDK's CFG cuts vertices' entry def off its later reads (as the
   guard's edge does) while the small path's loop reads stay pieceless, so the indexed primCount piece takes esi */
/* (mB, 2026-11-16) Read with registers AND esp slots masked against the SDK object: 67 instructions, none of them an
   immediate, a constant or a compare's operand order. One was a statement: the SDK object ends the small path's draw
   with `jmp` into the indexed path's `test eax, eax; jge <return>; jmp <fallback>` after `IB3DOffset += numIndices`,
   where two tests gave the small path its own `jl; epilogue`. Two tests can't be cross-jumped here: VC6's scheduler
   always puts each test above the IB3DOffset store (a volatile store or an extra statement in that block leaves it
   there), and in the SDK object the test sits after the store, i.e. in a block of its own. So both draws set hr and
   ONE test follows the if/else-if, as here (226 -> 223 raw, 67 -> 59 masked; the epilogue copy is gone). The
   failure paths reach the fallback directly, as in the SDK object, because VC6 threads the initial E_FAIL through
   the test: its value never shows in the bytes (any constant gives the same code), and it is there so that a failure
   path doesn't test an unset hr. Left in that block: VC6 fuses the update into `add [IB3DOffset], ebx`, where the
   SDK object's load / add / store has primCount's split reload (`mov esi, [esp+10h]`) between them, so it follows
   from primCount's esi. PROBES on this form (raw / regs masked / regs and slots masked; not kept): hr with NO
   initialiser 94 / 57 / 28 (the failure paths then run through the test with hr in memory, so it isn't the SDK
   object's code, but the zero takes ebx and primCount esi as there); `hr = -(HRESULT)numIndices` at the top of the
   indexed block 131 / 76 / 45; one counting-up `for` in the unindexed textured arm 67 / 49 / 19 (its guard is the
   only extra code; the SDK object has none); numIndices volatile only at `IB3DOffset += numIndices` 201 / 74 / 37,
   with the SDK object's entry. A one-at-a-time volatile search over this form finds nothing else below 185 raw.
   Requirement unchanged: the CFG that cuts vertices' entry def off its later reads, with no guard code */
/* (r80c, 2026-11-16) The SDK object IS the exe: diffed instruction by instruction it differs only in relocations and
   jump-table bytes (0 with registers and esp slots kept), so every difference left is ours, not the PC game's. Its
   FRAME shows the out-pointers' scopes: the indexed path's two vertex-buffer locks and the index-buffer lock share one
   slot ([esp+20h]), while the unindexed path's lock has another ([esp+24h], primType's, dead there once primType is in
   ebp). One function-level lockedVertices plus a block-level lockedIndices can't give that (the function-level one is
   live through the whole frame, so lockedIndices took useTexCoords' slot); one variable per path, the indexed one
   reused for the index lock, gives the SDK object's sharing (same 223 / 57 masked, the slots' order follows the
   colouring). PROBES (raw / registers masked / registers and slots masked; base 223 / 445 / 57; not kept): failure
   arms assigning E_FAIL, `goto` to the fallback, `if (FAILED(hr)) { fallback }` in either path, the unindexed draw
   tested directly, hr declared or initialised inside the indexed block, three per-path lockedVertices, any declaration
   order, `vertices + indices[i]`, `indices && numIndices`, an assignment inside the indices test, a pool pointer local,
   a const vertices, numVertices read before primType (220 / 443 / 55, but its loads come in the other order), all
   unchanged or worse: VC6 threads every failure form into the same IL. hr WITHOUT an initialiser (failure paths then
   test an unset hr in memory, so not a form) is 98 / 59 / 28 with this frame, the whole unindexed path exact but for
   slots: what is left there is the small path's loops (vertices gets an esi piece where the SDK object reloads it
   every trip and keeps primCount in esi), the zero for `indices != NULL` and hr's own slot. Requirement unchanged: the
   SDK's threaded CFG with the colouring that the unthreaded one gets */
/* (r80d, 2026-11-17) Which unthreaded edge gives that colouring (raw / registers masked / registers and slots masked
   against the SDK object; base 223 / 447 / 59; probes, not kept). With hr uninitialised and `goto` to the fallback on
   every failure path, it is the base again (223), so the source-threaded CFG is what costs the colouring. Leaving
   exactly ONE failure path unthreaded: the `IndexBuffer3D == NULL || numIndices > 65535` path through the hr test is
   79 / 56 / 14 (everything but the zero for `indices != NULL`, that path's own test and one reload), the small path's
   failed lock 108 / 75 / 42, the large path's failed lock 123 / 74 / 41, the failed index-buffer lock 223. A valid
   form with an unknown hr on that one path (`hr = -(HRESULT)numIndices;` or any non-constant) is 81 / 59 / 28. Any
   constant there (E_FAIL, D3DERR_INVALIDCALL, an inlined function returning one, `*p = E_FAIL` through a helper) is
   threaded at IL time and gives 223. The SDK object sends that path straight to the fallback (`je`/`ja` to the
   fallback with primCount still in esi and numVertices in edi), so its colouring has to come from the threaded CFG:
   the outer path's join only shows WHICH pieces have to change. In every good variant the dropped ranges' pieces over
   the entry block (vertices, the zero, numVertices, vertexSize, useTexCoords) stop at the entry and no longer reach
   the unindexed path: the zero's piece over the render-state calls is then weight 2 and takes ebx (the base's runs on
   into the unindexed path at weight 0), vertices has no entry piece, and the small loops' reads join the fallback's
   in one piece of weight -2 (memory, as in the SDK object), so the indexed primCount piece takes esi. The piece
   dataflow, read from VC6's C2: only a USE makes a value "in a register" (a def kills it), a
   block's first def counts as a reference for the backward half, and both halves are unions over paths. The late
   blocks pass also threads jumps by flags (`retarget flags`), but it can't send the outer path to the fallback here,
   since `IndexBuffer3D == NULL` sets the flags that `jge` takes to the return. Requirement unchanged, now stated per
   piece: the zero's entry piece must end before the unindexed path */
/* (fwd, 2026-11-17) 223 -> 1 instruction off the SDK object (raw; 59 -> 1 with registers and esp slots masked). Three
   changes, each read off the SDK object (= the exe):
   - the large path's counter is `RwUInt32 i = useTexCoords ? numVertices : numVertices;` (INVENTED, identical arms;
     223 -> 73). In the large path OR the unindexed path alone, or both, it gives the same bytes; any other condition
     (numVertices, vertexSize, primType, primCount, vertexDecl, vertices, lockedVertices) folds back to 223, and
     `!useTexCoords` is 221. The arms are followed by `if (useTexCoords)`, which tests the same value, so the ?:
     costs no compare. i declared in each arm instead is 221, so it isn't the scope;
   - one lockedVertices per path (the small path's, the large path's reused for the index lock, the unindexed path's)
     (73 -> 31; frame now exact). The hooked frame log (vc6frame2's hk6) shows why: VC6 lists 4-byte locals by
     references, and one indexed lockedVertices has 9, reaches 9 first (in the walk) and so takes the bottom slot
     (0x10). The SDK's order (primCount, numVertices, vertices, vertexSize, then the lock at 0x20) needs it at 7 or
     fewer: two sibling-scope variables (3 and 6 references) sharing one slot;
   - the indexed path's fallback inside `if (FAILED(hr)) { ... }` (31 -> 1): with `if (SUCCEEDED(hr)) return TRUE;`
     VC6 inverts the test and copies the epilogue in (`jl fallback; pop...ret`) where the SDK has `jge return; jmp
     fallback`. `hr >= 0`, `!FAILED(hr)`, an else arm or a `return TRUE` after the fallback don't do it.
   Left: `indices != NULL` is `test ebp, ebp`, the SDK's `cmp ebp, ebx` (the zero still in ebx there). With vc6spill's
   sphook: the zero (refs 60) is dropped when indices takes ebp, and its entry piece (ebx) ends at the numVertices
   test's block; the indices test's zero use is in no piece, so it becomes an immediate. Unchanged at 1: the test
   spelled `!indices`, `0 != indices`, `NULL != indices`, through an assignment or `stash->indices`, identical-arms
   copies of indices/numIndices under any condition, every constant-first flip in the function, permutations of the
   function-level declarations, indices/numIndices at function level, primType loaded in other places (13-17) */
/* (r80f, 2026-11-17) Still 1 (probes, not kept; `cmp ebp, ebx` checked directly). More zero uses don't extend the
   zero's piece: a zero store or a call with NULL arguments in the indices block, right after the numVertices test,
   in the numIndices block or at the start of the unindexed path all come out as immediates, however many there are.
   So the piece isn't short of uses: it is CUT at the numVertices test's exit. Read from VC6's C2: the pieces are
   joined block to block by the anticipate/available masks, and the only thing besides a def that kills a value
   there is an opcode-27 tuple. Those are put (1) at pressure points by the conflict builder, holding that
   instruction's ranges, and (2) when 3 or more ranges are dropped at once (here 12, the zero among them, when indices
   takes ebp), on every boundary between block groups, holding the whole dropped set. A logging hook shows both
   kinds carry the zero here (two pressure tuples, twenty group-boundary ones), but not yet which block each sits in.
   Also unchanged: primType loaded after the test, a 32-bit numVertices read, `!= 0` / plain tests of numVertices,
   numIndices read before the test, the vertex-declaration function in place of the macro in either fallback, hr
   assigned only in the indexed block. Requirement: no 27 tuple holding the zero between the numVertices test and
   the indices test, i.e. that boundary moved to the numIndices block, as the SDK object's `cmp ebp, ebx` shows */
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
    HRESULT hr = E_FAIL;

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
                void *lockedVertices;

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
                }
            }
            else if (IndexBuffer3D != NULL && numIndices <= IM3DMAXINDICES)
            {
                void *lockedVertices;

                if (RwD3D9DynamicVertexBufferLock(vertexSize, numVertices, (void **)&CurrentVertexBuffer3D,
                                                  &lockedVertices, &CurrentBaseIndex3D))
                {
                    const RwIm3DVertex *src = vertices;
                    /* Invented (fwd): identical arms, FAKEMATCH if this is ever accepted */
                    RwUInt32 i = useTexCoords ? numVertices : numVertices;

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
                                                        &lockedVertices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    }
                    else
                    {
                        hr = IDirect3DIndexBuffer9_Lock(IndexBuffer3D, IB3DOffset * sizeof(RxVertexIndex),
                                                        numIndices * sizeof(RxVertexIndex), &lockedVertices,
                                                        D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
                    }

                    if (SUCCEEDED(hr))
                    {
                        memcpy(lockedVertices, indices, numIndices * sizeof(RxVertexIndex));

                        IDirect3DIndexBuffer9_Unlock(IndexBuffer3D);

                        RwD3D9SetStreamSource(0, CurrentVertexBuffer3D, 0, vertexSize);

                        RwD3D9SetIndices(IndexBuffer3D);

                        _rwD3D9RenderStateFlushCache();

                        hr = IDirect3DDevice9_DrawIndexedPrimitive(_RwD3DDevice, primType, CurrentBaseIndex3D, 0,
                                                                   numVertices, IB3DOffset, primCount);

                        IB3DOffset += numIndices;
                    }
                }
            }

            if (FAILED(hr))
            {
                /* Anything else is drawn from the pool's own vertices */
                RwD3D9SetVertexDeclaration(VertexDeclIm3DOld);

                RwD3D9SetStreamSource(0, NULL, 0, 0);

                RwD3D9SetIndices(NULL);

                _rwD3D9RenderStateFlushCache();

                IDirect3DDevice9_DrawIndexedPrimitiveUP(_RwD3DDevice, primType, 0, numVertices, primCount, indices,
                                                        D3DFMT_INDEX16, vertices, sizeof(RwIm3DVertex));
            }
        }
        else
        {
            void *lockedVertices;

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
