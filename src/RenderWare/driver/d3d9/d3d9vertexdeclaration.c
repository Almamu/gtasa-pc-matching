#include "d3d9device.h"
#include <rpworld.h>

#include <string.h>

/* Instancing into the vertex formats of D3D9 vertex declarations (the SDK's world/pipe/p2/d3d9/d3d9vertexdeclaration.c,
   rpworld.lib's d3d9vertexdeclaration.obj, which has the game's bytes). Android's driver is OpenGL, so only RenderWare's
   names carry over: function and global names are the SDK object's symbols, and the bodies come from the asm */

/* The size of each D3DDECLTYPE, in bytes */
static const RwUInt32 D3D9VertexTypeSize[D3DDECLTYPE_UNUSED] = {
    4,  /* D3DDECLTYPE_FLOAT1 */
    8,  /* D3DDECLTYPE_FLOAT2 */
    12, /* D3DDECLTYPE_FLOAT3 */
    16, /* D3DDECLTYPE_FLOAT4 */
    4,  /* D3DDECLTYPE_D3DCOLOR */
    4,  /* D3DDECLTYPE_UBYTE4 */
    4,  /* D3DDECLTYPE_SHORT2 */
    8,  /* D3DDECLTYPE_SHORT4 */
    4,  /* D3DDECLTYPE_UBYTE4N */
    4,  /* D3DDECLTYPE_SHORT2N */
    8,  /* D3DDECLTYPE_SHORT4N */
    4,  /* D3DDECLTYPE_USHORT2N */
    8,  /* D3DDECLTYPE_USHORT4N */
    4,  /* D3DDECLTYPE_UDEC3 */
    4,  /* D3DDECLTYPE_DEC3N */
    4,  /* D3DDECLTYPE_FLOAT16_2 */
    8   /* D3DDECLTYPE_FLOAT16_4 */
};

/* The three 10-bit fields of D3DDECLTYPE_UDEC3 and D3DDECLTYPE_DEC3N */
#define D3D9PACKDEC3(x, y, z) ((((((z) & 0x3ff) << 10) | ((y) & 0x3ff)) << 10) | ((x) & 0x3ff))

RwUInt32
_rpD3D9VertexDeclarationGetSize(RwUInt32 type)
{
    return D3D9VertexTypeSize[type];
}

RwUInt32
_rpD3D9VertexDeclarationGetStride(const void *vertexDeclaration)
{
    const D3DVERTEXELEMENT9 *element = (const D3DVERTEXELEMENT9 *)vertexDeclaration;
    RwUInt32 stride = 0;

    while (element->Type < D3DDECLTYPE_UNUSED)
    {
        stride += D3D9VertexTypeSize[element->Type];

        element++;
    }

    return stride;
}

/* (rwcom, 2026-11-13) Why the last 4 lines can't come from the bracket classes found so far: read the four temporaries'
   numbers mod 4 off the last `commute` lines of the D3DCOLOR (line of dst[2]) and UBYTE4N (dst[0]) remainders, one
   compile per class. Each class adds a fixed vector to (D3DCOLOR dst+1, D3DCOLOR dst[0], UBYTE4N dst[2],
   UBYTE4N dst[1]) per bracket pair: D3DCOLOR y or w (1,3,1,1), D3DCOLOR z or UBYTE4N z (1,3,3,3), UBYTE4N y or w
   (0,0,0,2), and any later case's product, FLOAT4's `(src->w)` copy or DEC3N's `(src->z)` compare (1,1,1,1) (UBYTE4N's
   dst[1] temporary jumps by 32 between pools, 1604 against 1572, keeping its number mod 4). Now (0,1,2,0); the SDK
   object needs D3DCOLOR's two at 0 or 1 with dst+1's the higher (tv numbers' ranks 0x0022/0x4022 below _res's 0x451b)
   and UBYTE4N's at >= 1 and 0. With t and g the counts of the first two classes and of the last, D3DCOLOR's pair differs by
   -1 - 2t (always odd, so never a tie), dst+1 > dst[0] needs dst+1 at 1, i.e. t + g odd, and UBYTE4N's dst[1] is then
   t + g + 2(...), odd too: no count of these brackets can do it. It needs a node that moves UBYTE4N's dst[1] temporary by an odd amount against the others. No node: brackets
   round the `src->x >= 1.0f` compares, FLOAT1's copy, `(RwReal)(255)` for 255.0f, and the remainders' terms in any
   of the six orders (the same temporaries, the same 4 lines) */
/* (rwsdk3, 2026-11-13) rpworld.lib's object equals the exe (sdk-vs-exe 26 was the jump table after the code). 40 lines
   off it -> 4 with ONE bracket, round D3DCOLOR's `src->y * 255.0f`: the 0xff - ... remainders are sorted by rank, the
   inlined RwFastRealToUInt32's _res (2.451b in UBYTE4N's case 2.3f7b) against two [tv<n>+0] reads ranked by n mod 4
   (0x0022, 0x4022, 0x8022, 0xc022); one paren node renumbers the temporaries (967/1026 -> 968/1029, 1445/1535 ->
   1450/1604), which puts _res first in D3DCOLOR and gives UBYTE4N the SDK object's dst[2], _res, dst[1] exactly. Left:
   D3DCOLOR subtracts dst[0] (tv1029, 0x4022) before dst[1] (tv968, 0x0022), the SDK object dst[1] first: it wants
   dst+1's temporary at 1 mod 4 and dst[0]'s at 0. A bracket at D3DCOLOR's y or w moves them +1/+3, at D3DCOLOR's z or
   UBYTE4N's z another way, at UBYTE4N's y or w another (the renumbering isn't in source order); 64 combinations of
   0-3 brackets in those three classes and the remainder line bracketed every way (integer brackets are no node)
   reach 4 at best (y bracketed; or D3DCOLOR y 3 + z 2). The bracket is a probe, not the original's text */
/* (rw5a) SHORT4N/USHORT4N match with the remainder (dst[0]) stored after the three others. D3DCOLOR matches written
   `dst[2] = 0xff - dst[3]; dst[2] -= dst[1]; dst[2] -= dst[0];` (not kept: UBYTE4N, the one byte case left, matched no
   such split, order of terms, casts or store order in a batch of ~1000 forms: the original subtracts dst[2] from
   memory, then dst[3] from al, then loads dst[1]; VC6 picks dst[1] first whatever the source says). */
/* (rw4) 300 -> 55 instructions under VC6 with each loop walking a copy of mem, as the matched InstV3d does (FAKEMATCH
   #563). Left: D3DCOLOR's and UBYTE4N's 0xff - ... remainder, where the original loads each byte into al and
   subtracts it and VC6 subtracts them from memory, and the SHORT4N/USHORT4N remainders' register order. Unchanged:
   a cast, the three summed in brackets, other orders, each bracketed, and the fields as function-level locals */
/* The 9044 compiler, as _rpD3D9VertexDeclarationInstV2d: the original keeps the temporaries of the inlined
   RwFastRealToUInt32 in the dead argument slots and a 16-byte frame, where cl gives them a 32-byte frame of their own;
   the loops and the D3DCOLOR and UBYTE4N cases' constants also take other registers. Each case returning on its own
   had cl fold the size to a constant */
/* (rwtag, 2026-11-15) MATCHES (0 against rpworld.lib's d3d9vertexdeclaration.obj) with volatile byte reads in the
   D3DCOLOR and UBYTE4N remainders (FAKEMATCH #2668), which keep the subtraction order; rwsdk3's probe bracket round
   `src->y * 255.0f` isn't needed with them. (rwnat, 2026-11-15) UBYTE4N's volatile read is not needed and is gone;
   D3DCOLOR's two remain. There the SDK object loads dst[1] and dst[0] into al and subtracts the register, where VC6
   folds each plain load into `sub bl, [mem]` (FoldLoadIntoUse: a temp with a def and one use that can take memory).
   Unchanged (36 lines): casts of the sum or each byte to RwUInt8/RwUInt32/RwInt32, 255, 0xff - (a + b + c), the
   remainder as `-=` statements (c4: 37) */
/* FAKEMATCH (#563): as _rpD3D9VertexDeclarationInstV3d, each loop walks a copy of mem, dst */
/* (rwsweep, 2026-11-15) OPERAND RANK (commute), not scheduling or allocation: still 4 lines off
   d3d9vertexdeclaration.obj, all in D3DCOLOR's `0xff - ...` remainder, where the SDK object subtracts dst[0] ([ecx])
   before dst[-1] and every register is already the SDK's. The requirement is rwcom's below: dst+1's temporary at 1
   mod 4 and dst[0]'s at 0, with UBYTE4N's kept, which no count of the known bracket classes reaches. #2618's stepped
   pointer doesn't apply: the remainder's operands are loads, and the stores are already in the SDK's order */
RwUInt32
_rpD3D9VertexDeclarationInstWeights(RwUInt32 type, RwUInt8 *mem, const RwV4d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)dst) = src->x;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            *((RwV4d *)dst) = *src;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;
            ((RwReal *)dst)[2] = src->z;
            ((RwReal *)dst)[3] = src->w;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            if (src->x >= 1.0f)
            {
                dst[2] = 0xff;
                dst[1] = 0;
                dst[0] = 0;
                dst[3] = 0;
            }
            else
            {
                dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
                dst[0] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
                dst[3] = (RwUInt8)RwFastRealToUInt32(src->w * 255.0f);
                /* FAKEMATCH (#2668): volatile reads keep the SDK object's subtraction order */
                dst[2] = 0xff - dst[3] - *(volatile RwUInt8 *)&dst[1] - *(volatile RwUInt8 *)&dst[0];
            }

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            dst[2] = (RwUInt8)RwFastRealToUInt32(src->z);
            dst[3] = (RwUInt8)RwFastRealToUInt32(src->w);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(src->z);
            ((RwInt16 *)dst)[3] = (RwInt16)RwFastRealToUInt32(src->w);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            if (src->x >= 1.0f)
            {
                dst[0] = 0xff;
                dst[1] = 0;
                dst[2] = 0;
                dst[3] = 0;
            }
            else
            {
                dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
                dst[2] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
                dst[3] = (RwUInt8)RwFastRealToUInt32(src->w * 255.0f);
                /* (rwnat, 2026-11-15) plain reads: with D3DCOLOR's volatile reads this remainder keeps the SDK
                   object's order by itself (both plain: 40 lines off; only D3DCOLOR's plain: 36) */
                dst[0] = 0xff - dst[2] - dst[3] - dst[1];
            }

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 32767.0f);

            ((RwInt16 *)dst)[0] = (RwInt16)x;
            ((RwInt16 *)dst)[1] = (RwInt16)(32767 - x);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 y = RwFastRealToUInt32(src->y * 32767.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 32767.0f);
            const RwUInt32 w = RwFastRealToUInt32(src->w * 32767.0f);

            ((RwInt16 *)dst)[1] = (RwInt16)y;
            ((RwInt16 *)dst)[2] = (RwInt16)z;
            ((RwInt16 *)dst)[3] = (RwInt16)w;
            ((RwInt16 *)dst)[0] = (RwInt16)(32767 - w - z - y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 65535.0f);

            ((RwUInt16 *)dst)[0] = (RwUInt16)x;
            ((RwUInt16 *)dst)[1] = (RwUInt16)(65535 - x);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 y = RwFastRealToUInt32(src->y * 65535.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 65535.0f);
            const RwUInt32 w = RwFastRealToUInt32(src->w * 65535.0f);

            ((RwUInt16 *)dst)[1] = (RwUInt16)y;
            ((RwUInt16 *)dst)[2] = (RwUInt16)z;
            ((RwUInt16 *)dst)[3] = (RwUInt16)w;
            ((RwUInt16 *)dst)[0] = (RwUInt16)(65535 - w - z - y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x);
            const RwUInt32 y = RwFastRealToUInt32(src->y);
            const RwUInt32 z = RwFastRealToUInt32(src->z);

            *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            if (src->z < (1.0f / 511.0f))
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f) & 0x3ff;

                *((RwUInt32 *)dst) = ((511 - x) << 10) | x;
            }
            else
            {
                const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f) & 0x3ff;
                const RwUInt32 z = RwFastRealToUInt32(src->z * 511.0f) & 0x3ff;

                *((RwUInt32 *)dst) = (((z << 10) | y) << 10) | (511 - z - y);
            }

            src++;
            dst += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}

/* FAKEMATCH (#563): as _rpD3D9VertexDeclarationInstIndices, each loop walks a copy of mem, dst; stepping mem itself,
   VC6 loads it after testing numVerts where the original loads it before (300 instructions off) */
RwUInt32
_rpD3D9VertexDeclarationInstV3d(RwUInt32 type, RwUInt8 *mem, const RwV3d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)dst) = src->x;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        if (stride == sizeof(RwV3d))
        {
            memcpy(mem, src, numVerts * sizeof(RwV3d));
        }
        else
        {
            dst = mem;
            for (i = 0; i < numVerts; i++)
            {
                *((RwV3d *)dst) = *src;

                src++;
                dst += stride;
            }
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;
            ((RwReal *)dst)[2] = src->z;
            ((RwReal *)dst)[3] = 1.0f;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[2] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            dst[2] = (RwUInt8)RwFastRealToUInt32(src->z);
            dst[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(src->z);
            ((RwInt16 *)dst)[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            dst[2] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(src->z * 32767.0f);
            ((RwInt16 *)dst)[3] = 32767;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);
            ((RwUInt16 *)dst)[2] = (RwUInt16)RwFastRealToUInt32(src->z * 65535.0f);
            ((RwUInt16 *)dst)[3] = 65535;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x);
            const RwUInt32 y = RwFastRealToUInt32(src->y);
            const RwUInt32 z = RwFastRealToUInt32(src->z);

            *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f);
            const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 511.0f);

            *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);

            src++;
            dst += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}

/* Each normal is unpacked with the SDK's RPV3DFROMVERTEXNORMAL, into a local (the original's 12-byte frame) or, for
   FLOAT3 and FLOAT4, straight into the vertex; FAKEMATCH (#563): as _rpD3D9VertexDeclarationInstIndices, each loop walks
   a copy of mem */
RwUInt32
_rpD3D9VertexDeclarationInstV3dComp(RwUInt32 type, RwUInt8 *mem, const RpVertexNormal *src, RwInt32 numVerts,
                                    RwUInt32 stride)
{
    RwUInt8 *dst;
    RwInt32 i;
    RwV3d normal;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            *((RwReal *)dst) = normal.x;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwReal *)dst)[0] = normal.x;
            ((RwReal *)dst)[1] = normal.y;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(*((RwV3d *)dst), *src);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(*((RwV3d *)dst), *src);
            ((RwReal *)dst)[3] = 1.0f;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            dst[2] = (RwUInt8)RwFastRealToUInt32(normal.x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(normal.y * 255.0f);
            dst[0] = (RwUInt8)RwFastRealToUInt32(normal.z * 255.0f);
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            dst[0] = (RwUInt8)RwFastRealToUInt32(normal.x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(normal.y);
            dst[2] = (RwUInt8)RwFastRealToUInt32(normal.z);
            dst[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(normal.x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(normal.y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(normal.x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(normal.y);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(normal.z);
            ((RwInt16 *)dst)[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            dst[0] = (RwUInt8)RwFastRealToUInt32(normal.x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(normal.y * 255.0f);
            dst[2] = (RwUInt8)RwFastRealToUInt32(normal.z * 255.0f);
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(normal.x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(normal.y * 32767.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(normal.x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(normal.y * 32767.0f);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(normal.z * 32767.0f);
            ((RwInt16 *)dst)[3] = 32767;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(normal.x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(normal.y * 65535.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(normal.x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(normal.y * 65535.0f);
            ((RwUInt16 *)dst)[2] = (RwUInt16)RwFastRealToUInt32(normal.z * 65535.0f);
            ((RwUInt16 *)dst)[3] = 65535;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            {
                const RwUInt32 x = RwFastRealToUInt32(normal.x);
                const RwUInt32 y = RwFastRealToUInt32(normal.y);
                const RwUInt32 z = RwFastRealToUInt32(normal.z);
            
                *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);
            }

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            RPV3DFROMVERTEXNORMAL(normal, *src);

            {
                const RwUInt32 x = RwFastRealToUInt32(normal.x * 511.0f);
                const RwUInt32 y = RwFastRealToUInt32(normal.y * 511.0f);
                const RwUInt32 z = RwFastRealToUInt32(normal.z * 511.0f);
            
                *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);
            }

            src++;
            dst += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}

/* (rwop) VC6's commute log: in the normalized formats' blends VC6 sums the two products by rank, and with a scaleK
   local (numbered $11, first used after invScaleK's $10) the y and z blends' scaleK product ranked 104.0398 against
   invScaleK's 104.0378, so VC6 loaded scaleK first where the original loads invScaleK. Scaling the scale argument in
   place (`scale *= 255.0f`, as the original keeps that weight in scale's own slot) makes it $3, which ranks below
   invScaleK in every blend (60 -> 12 bytes). What was left is the x blend of USHORT2N, USHORT4N and DEC3N only, where
   the original loads the scale product first and VC6 the invScaleK one in every case ([_src1+0] a007 against [_src2+0]
   8007, the same numbers in every case, so no uniform source form can tell the cases apart): bracketing the scale
   product in those three lines makes it a deeper tree (104.810c against 103.a2b0), which matches. Bracketing it in
   every blend, every x blend or all three lines of those cases doesn't (64, 16 and 20 bytes): FAKEMATCH (#2265) */
/* (rw4) 373 -> 90 instructions under VC6 with each loop walking a copy of mem (FAKEMATCH #563). */
/* The 9044 compiler: cl unrolls the plain copy loops, and keeps the temporaries of the inlined
   RwFastRealToUInt32 in locals of its own, where the 9044 compiler reuses dead argument slots; the registers differ
   throughout.
   The original works the normalized formats' two weights out ahead of each loop, keeping one in the scale argument's
   slot */
RwUInt32
_rpD3D9VertexDeclarationInstV3dMorph(RwUInt32 type, RwUInt8 *mem, const RwV3d *src1, const RwV3d *src2, RwReal scale,
                                     RwInt32 numVerts, RwUInt32 stride)
{
    /* the normalized formats blend with both weights scaled to the format's range first */
    RwReal invScaleK;
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)dst) = (src1->x + (src2->x - src1->x) * scale);

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)dst)[1] = (src1->y + (src2->y - src1->y) * scale);

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)dst)[1] = (src1->y + (src2->y - src1->y) * scale);
            ((RwReal *)dst)[2] = (src1->z + (src2->z - src1->z) * scale);

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)dst)[1] = (src1->y + (src2->y - src1->y) * scale);
            ((RwReal *)dst)[2] = (src1->z + (src2->z - src1->z) * scale);
            ((RwReal *)dst)[3] = 1.0f;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        invScaleK = (1.0f - scale) * 255.0f;
        scale *= 255.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[2] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->x + scale * src2->x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);
            dst[0] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->z + scale * src2->z);
            dst[3] = 0xff;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            dst[1] = (RwUInt8)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
            dst[2] = (RwUInt8)RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            dst[3] = 1;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            ((RwInt16 *)dst)[3] = 1;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        invScaleK = (1.0f - scale) * 255.0f;
        scale *= 255.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->x + scale * src2->x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);
            dst[2] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->z + scale * src2->z);
            dst[3] = 0xff;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        invScaleK = (1.0f - scale) * 32767.0f;
        scale *= 32767.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->x + scale * src2->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        invScaleK = (1.0f - scale) * 32767.0f;
        scale *= 32767.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->x + scale * src2->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);
            ((RwInt16 *)dst)[2] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->z + scale * src2->z);
            ((RwInt16 *)dst)[3] = 32767;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        invScaleK = (1.0f - scale) * 65535.0f;
        scale *= 65535.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            /* FAKEMATCH (#2265): only the bracket loads the scale product first */
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->x + (scale * src2->x));
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        invScaleK = (1.0f - scale) * 65535.0f;
        scale *= 65535.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            /* FAKEMATCH (#2265): only the bracket loads the scale product first */
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->x + (scale * src2->x));
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);
            ((RwUInt16 *)dst)[2] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->z + scale * src2->z);
            ((RwUInt16 *)dst)[3] = 65535;

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
                const RwUInt32 y = RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
                const RwUInt32 z = RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            
                *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);
            }

            src1++;
            src2++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        invScaleK = (1.0f - scale) * 511.0f;
        scale *= 511.0f;

        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            {
                /* FAKEMATCH (#2265): only the bracket loads the scale product first */
                const RwUInt32 x = RwFastRealToUInt32(invScaleK * src1->x + (scale * src2->x));
                const RwUInt32 y = RwFastRealToUInt32(invScaleK * src1->y + scale * src2->y);
                const RwUInt32 z = RwFastRealToUInt32(invScaleK * src1->z + scale * src2->z);
            
                *((RwUInt32 *)dst) = D3D9PACKDEC3(x, y, z);
            }

            src1++;
            src2++;
            dst += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}

/* FAKEMATCH (#563): as _rpD3D9VertexDeclarationInstIndices, each loop walks a copy of mem, dst; stepping mem itself,
   VC6 loads it after testing numVerts where the original loads it before (300 instructions off) */
RwUInt32
_rpD3D9VertexDeclarationInstV2d(RwUInt32 type, RwUInt8 *mem, const RwV2d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)dst) = src->x;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        if (stride == sizeof(RwV2d))
        {
            memcpy(mem, src, numVerts * sizeof(RwV2d));
        }
        else
        {
            dst = mem;
            for (i = 0; i < numVerts; i++)
            {
                *((RwV2d *)dst) = *src;

                src++;
                dst += stride;
            }
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;
            ((RwReal *)dst)[2] = 0.0f;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)dst)[0] = src->x;
            ((RwReal *)dst)[1] = src->y;
            ((RwReal *)dst)[2] = 0.0f;
            ((RwReal *)dst)[3] = 1.0f;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[2] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            dst[0] = 0;
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            dst[2] = 0;
            dst[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)dst)[2] = 0;
            ((RwInt16 *)dst)[3] = 1;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            dst[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            dst[2] = 0;
            dst[3] = 0xff;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)dst)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);
            ((RwInt16 *)dst)[2] = 0;
            ((RwInt16 *)dst)[3] = 32767;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)dst)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)dst)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);
            ((RwUInt16 *)dst)[2] = 0;
            ((RwUInt16 *)dst)[3] = 65535;

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x);
                const RwUInt32 y = RwFastRealToUInt32(src->y);
            
                *((RwUInt32 *)dst) = ((y & 0x3ff) << 10) | (x & 0x3ff);
            }

            src++;
            dst += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f);
                const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f);
            
                *((RwUInt32 *)dst) = ((y & 0x3ff) << 10) | (x & 0x3ff);
            }

            src++;
            dst += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}

/* Each colour is written through a dword pointer, which VC6 loads into esi on entry, as the original does (stepping mem
   itself, it loads it ahead of the loop and saves edi first). color is indexed, as the original walks it from its alpha
   byte (color + 3), where a stepped pointer is walked from its start */
RwBool
_rpD3D9VertexDeclarationInstColor(RwUInt8 *mem, const RwRGBA *color, RwInt32 numVerts, RwUInt32 stride)
{
    RwUInt32 *dst = (RwUInt32 *)mem;
    RwUInt8 alpha = 0xff;
    RwInt32 i;

    for (i = 0; i < numVerts; i++)
    {
        *dst = D3DCOLOR_ARGB(color[i].alpha, color[i].red, color[i].green, color[i].blue);

        alpha &= color[i].alpha;

        dst = (RwUInt32 *)((RwUInt8 *)dst + stride);
    }

    return (alpha != 0xff);
}

/* FAKEMATCH (#563): each loop walks a copy of mem, dst, which gets the original's mem + 2 base (mem + 4 for SHORT4);
   stepping mem itself, cl walks it from its start. Each case returns, as the original gives each its own epilogue. Under
   VC6 (#1832) stepping mem is still 44 instructions off (no +2 base), as are mem + i * stride forms */
RwUInt32
_rpD3D9VertexDeclarationInstIndices(RwUInt32 type, RwUInt8 *mem, const RwUInt32 *indices, RwInt32 numVerts,
                                    RwUInt32 stride)
{
    const RwUInt8 *src = (const RwUInt8 *)indices;
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = src[2];
            dst[1] = src[1];
            dst[2] = src[0];
            dst[3] = src[3];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = src[0];
            ((RwInt16 *)dst)[1] = src[1];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = src[0];
            ((RwInt16 *)dst)[1] = src[1];
            ((RwInt16 *)dst)[2] = src[2];
            ((RwInt16 *)dst)[3] = src[3];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];
    }

    return D3D9VertexTypeSize[type];
}

/* FAKEMATCH (#563): as _rpD3D9VertexDeclarationInstIndices, each loop walks a copy of mem */
RwUInt32
_rpD3D9VertexDeclarationInstIndicesRemap(RwUInt32 type, RwUInt8 *mem, const RwUInt32 *indices, const RwUInt8 *remap,
                                         RwInt32 numVerts, RwUInt32 stride)
{
    const RwUInt8 *src = (const RwUInt8 *)indices;
    RwUInt8 *dst;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_D3DCOLOR:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = remap[src[2]];
            dst[1] = remap[src[1]];
            dst[2] = remap[src[0]];
            dst[3] = remap[src[3]];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_UBYTE4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            dst[0] = remap[src[0]];
            dst[1] = remap[src[1]];
            dst[2] = remap[src[2]];
            dst[3] = remap[src[3]];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_SHORT2:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = remap[src[0]];
            ((RwInt16 *)dst)[1] = remap[src[1]];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];

    case D3DDECLTYPE_SHORT4:
        dst = mem;
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)dst)[0] = remap[src[0]];
            ((RwInt16 *)dst)[1] = remap[src[1]];
            ((RwInt16 *)dst)[2] = remap[src[2]];
            ((RwInt16 *)dst)[3] = remap[src[3]];

            src += 4;
            dst += stride;
        }
        return D3D9VertexTypeSize[type];
    }

    return D3D9VertexTypeSize[type];
}

#ifdef NONMATCHING
/* CURRENT (stalecom, 2026-11-15): 810 bytes, 212 masked instructions off (rank-drafts on 0233fa941); against
   d3d9vertexdeclaration.obj of the SDK, 265 lines (163 masked, rwsweep). Rule: VC6's colouring and spill decision
   (weight decides, docs/symptoms/2026-11-15-2027-vc6-a-range-gets-no-register-*) and its frame sort, which counts only
   operands still in memory after allocation, so the slots follow the colouring (#2641,
   docs/symptoms/2026-11-15-1320-*). Requirement: colouring first. meshHeader in ebp, loaded after `push ebp` (ebx here,
   loaded before it), and RwMalloc's result (tangents) in ebx and spilled to [esp+2ch], the SDK's extra 4-byte slot
   (frame 0x50 against our 0x4c; tangents stays in ebp here); with that the 12-byte vectors should sort cp, edge1,
   edge2 (cp needs more memory references than the edges). Evidence: the SDK object has the game's code, so the gap is
   this source; no form, backed or invented, has given meshHeader ebp yet. Next lever: ida/vc6frame2's fsim.py and
   greedy6.py once the colouring moves, with ida/vc6spill's sphook.py for the spill.
   History: */
/* (fwd, 2026-11-17) Still 80 masked (259 raw). #2993's forwarding rule doesn't reach the triangle body: it has no
   plain local copies, and a copy of tangents as `t = C ? tangents : tangents` (per x/y/z block, per triangle or per
   mesh; C = tangents, a, instancedData, indices, numIndex, numVerts) folds back to these bytes, since nothing tests
   tangents after it. Kept as ranges (no extra compare) but no closer: `ta = C ? &texCoord[a] : &texCoord[a]` in the
   edge block (C = texCoord 251 raw / 78 masked; b, c or pos 267 / 78); a plain `&texCoord[a].v` pointer read as *tv
   is 257 / 76 (the plain copy is forwarded, but the reads change shape); C = n is worse (94-102 masked) */
/* (r754b, 2026-11-17) Still 80 masked. The first colouring pass, read with vc6spill's sphook (the per-block sums give
   every logged prio): a 1112, b 1040, c 992, a*12 680 (edx), b*12 and c*12 608 (edi, ecx), tangents 466 (ebp). The
   pass ENDS at tangents' pick: the &texCoord[a].v temporary (prio 216) loses its last register (ebp) and is
   rematerialised (sphook's `remat`), and everything still uncoloured is split. Three facts for the requirement:
   (1) In the SDK object the first &texCoord[a].v read is folded (`fsub [ebx+8*eax+4]`) and the lea comes after it, so
   texCoord's piece in the edge block already held ebx when that temporary was rematerialised: the SDK's
   rematerialisation is NOT the first pass's, so its first pass ends earlier or keeps that temporary coloured.
   (2) Taking tangents out of the triangle body altogether (a global pointer, probe) still gives c*12 ecx (94 masked):
   b doesn't overlap c*12, so c*12 takes ecx in the first pass whatever tangents does. c*12 gets ebp only when it is
   coloured in a LATER pass with ecx held by the temporary's or pos's piece (the SDK's ecx in that stretch).
   (3) Keeping b live past c*12's definition (probe) ends the first pass after b*12, but in the second pass tangents'
   prio is 1076: the split puts 15 cost-free references in the z block (19 ranges, block weight 76), so tangents takes
   ebp first again and c*12 gets ebx. So the requirement is both: the first pass ends before c*12's turn, and the split
   leaves tangents below the edge block's texCoord/pos pieces and c*12. These change nothing: (1.0f / cp.x) * cp.y in
   the x block; the updates as `x = x - tangent` or through a pointer to .z; RwInt32 a, b, c; minVert + indices[n];
   the degenerate test bracketed or as three ifs; a block-scope copy of tangents (copy-propagated); probe reads of
   tangents, pos or texCoord in the edge block (the first pass is unchanged). A named minVert local in the do-loop
   gives 73 masked but loads minVert ahead of the loop (the SDK reads it in each arm), so it isn't taken. Kit:
   ~/.cache/gtasa-pc/helpers/r754b/ (pl.py pass decisions, pp.py per-pass prio sums, blk.py block dumps). */
/* (r754, 2026-11-16) 80 instructions off with registers and esp slots masked (86 before), against the SDK object,
   which is byte-identical to the exe. The normalise loop now matches the SDK's instruction for instruction: it goes
   through a pointer local (`RwV3d *tangent = &tangents[i]`). Any pointer form gives the same bytes: a walking pointer,
   or `_rwV3dNormalizeMacro(recip, tangent, tangent)` from rwplcore.h. Indexing tangents[i] directly multiplies x*x
   before y*y and loads x before scaling it by recip. The SDK's text doesn't back the pointer, but this is a draft.
   #2953's frame rules give no lever here. The SDK's frame (0x50, bottom up: n, &indices[n + 2], instancedData,
   &indices[n + 1], indices, the tangents spill, numIndex, numMeshes, indexBuffer, the &texCoord[a].v temporary,
   numVerts, cp, edge1, edge2) has one variable per slot: no twins and no 8-byte half. Its locals total under 128
   bytes, so VC6 doesn't sort them and the order is the reference-list order. That order follows the colouring (n has
   8 memory references there and 4 here). These made no difference: block scope against function scope for every
   local (indices/numIndex/n, a/b/c/edge1/edge2/cp, one shared `tangent`, cp per block); the size, hint, numVerts and
   memset forms in the prologue; the x block's tangent as (1/x)*y, through a recip local, or as `tangent *= cp.y`. Two
   forms are worse: cp.y / cp.x (78 masked, but it loses the 1.0 load) and the index loads reordered in the arms
   (84-95). Still needed, all colouring: tangents' register is dropped in the triangle body (the SDK spills ebx to
   [esp+2ch] and reloads it before the x block). That lets c*12 take ebp and the strip arms' minVert be cut into
   reloads, so the RwEngineInstance rotor reads eax,ecx. Here tangents keeps ebp for the whole function (prio 466,
   the 7th node coloured). */
/* (asm26, 2026-11-16) With registers and slots masked, 189 lines are still off, and two of them are shapes, not
   registers. (1) The strip arms' minVert: the SDK object loads it in each arm after the list test (`mov edi, [edi+4]`
   in the list arm, `mov esi, [edi+4]` in the even arm) and once more where the strip arms join (`mov edx, [edi+4];
   add esi, edx`, c's add merged by cross-jumping), where VC6 here hoists one load above the list test's `jne`. So
   the SDK's minVert temporary is dropped and cut into reloads, with the triangle's indices pointers taking the
   registers (n + 1's in ebp, n + 2's in edx); a shared `a/b/c += minVert` after the strip arms is 408 lines (944
   bytes). (2) The x tangent's block stores cp.y and reads it back (`fstp [esp+40h]` ... `fmul [esp+40h]`), keeping
   cp.x on the stack (`fdivr fOne`), where the y and z blocks store cp.x and keep cp.y, as ours does in all three;
   bracketing cp.y there gives 179 masked, a volatile cp.y read 161 (but 960 bytes). The minVert reloads and the
   tangents spill are both what more pressure in the inner loop gives, so the colouring requirement above stands */
/* (zcmp, 2026-11-14) The scan's zero-compare hunk here is the loop bound (`cmp eax, ecx; jl`, a count in a
   register), not a compare with 0: nothing for the zero-compare rule; the frame and meshHeader's register come first */
/* (rw4; its figures are old) Under VC6: 228 of 316 instructions off, frame 0x4c against the original's 0x50,
   meshHeader in ebx where the original has ebp; InstV3d now compiled and hoisting the loop-scope declarations change
   nothing */
/* The 9044 compiler: the original keeps the mesh header in ebp and walks indices[n + 1] and indices[n + 2] with
   pointers of their own, reloading minVert in each branch, where cl indexes them and keeps minVert in ebx; in the
   tangent sums it keeps the edges' x and the cross product's y in memory where cl keeps them on the FPU stack, and its
   frame is 0x50 against cl's 0x48 */
/* (rwsweep, 2026-11-15) FRAME LAYOUT first, then COLOURING: 265 lines off d3d9vertexdeclaration.obj (163 masked).
   The SDK object's frame is 0x50 against our 0x4c and nearly every slot is 4 bytes higher there (0x2c->0x30,
   0x24->0x28, 0x40->0x50 ...), so the original has one more 4-byte local or temporary at the bottom of the frame;
   and it loads meshHeader into ebp after `push ebp` (ebx here, loaded before it), with the allocation buffer then in
   ebx (ebp here). Requirement: the extra slot first (most masked lines are slot offsets), then meshHeader coloured
   ebp */
/* (vc6frame2, 2026-11-15, VC6 frame log hook) The SDK object's extra 4-byte slot is a register spill, not a source
   variable: after `mov ebx, eax` (RwMalloc's result, tangents) it stores ebx to [esp+2ch], which nothing here does
   (tangents stays in ebp). Its 12-byte vectors also come in another order (cp, edge1, edge2 against edge1, edge2, cp),
   which needs cp to have more memory references than the edges; both follow the colouring (meshHeader in ebp) */
/* (arms, 2026-11-17) Still 206 / 94 masked against the exe. Statements after a join written into each arm, which VC6
   merges back when the copies are call-free: n++ in both strip arms 200/100 (merged, 323 instructions), with the
   degenerate test 212/118, the next component's edge statements in both arms of the x and y fabs tests 214/102 and
   202/126 (189/99 with only edge1), b's load hoisted ahead of or after the n & 1 arms 205/105 and 222/91. None moves
   tangents out of its register in the triangle body. */
/* (rlab, 2026-11-17) Still 206 / 94 masked. #3012's label form (copy the call-free TEST after a join into each arm, the
   body reached through a label) at every join in the triangle body, with the statements up to the test copied too
   (helpers/rlab/lgen.py --run): the list arm's edge block and x test 249/146, the strip arms' n++ and degenerate test
   212/118, the x block's y edges and test 213/100, the y block's z edges and test 204/103. None moves tangents out
   of its register; only the last merges back (322 instructions against our 323; the others keep 330-354). A greedy
   round mixing these with the arms sweep's plain copies found nothing below 206/94 but the xy1 copy (189/99). */
RwUInt32
_rpD3D9VertexDeclarationInstTangent(RwUInt32 type, RwUInt8 *mem, const RwV3d *pos, const RwTexCoords *texCoord,
                                    RxD3D9ResEntryHeader *meshHeader, RwUInt32 stride)
{
    const RwUInt32 numVerts = meshHeader->totalNumVertex;
    RwV3d *tangents;
    RwUInt16 *indexBuffer;
    RxD3D9InstanceData *instancedData;
    RwUInt32 numMeshes;
    RwUInt32 size;
    RwInt32 i;

    tangents = (RwV3d *)RwMalloc(numVerts * sizeof(RwV3d), rwMEMHINTDUR_FUNCTION | rwID_WORLDPIPEMODULE);

    memset(tangents, 0, numVerts * sizeof(RwV3d));

    IDirect3DIndexBuffer9_Lock((LPDIRECT3DINDEXBUFFER9)meshHeader->indexBuffer, 0,
                               meshHeader->totalNumIndex * sizeof(RwUInt16), (void **)&indexBuffer, 0);

    numMeshes = meshHeader->numMeshes;
    instancedData = (RxD3D9InstanceData *)(meshHeader + 1);
    do
    {
        const RwUInt16 *indices = indexBuffer + instancedData->startIndex;
        RwInt32 numIndex = instancedData->numIndex;
        RwInt32 n;

        if (meshHeader->primType == D3DPT_TRIANGLESTRIP)
        {
            numIndex -= 2;
        }

        for (n = 0; n < numIndex;)
        {
            RwUInt32 a, b, c;
            RwV3d edge1, edge2, cp;

            if (meshHeader->primType == D3DPT_TRIANGLELIST)
            {
                a = indices[n] + instancedData->minVert;
                b = indices[n + 1] + instancedData->minVert;
                c = indices[n + 2] + instancedData->minVert;

                n += 3;
            }
            else
            {
                if (n & 1)
                {
                    a = indices[n + 2] + instancedData->minVert;
                    b = indices[n + 1] + instancedData->minVert;
                    c = indices[n] + instancedData->minVert;
                }
                else
                {
                    a = indices[n] + instancedData->minVert;
                    b = indices[n + 1] + instancedData->minVert;
                    c = indices[n + 2] + instancedData->minVert;
                }

                n++;

                if (a == b || a == c || b == c)
                {
                    continue;
                }
            }

            edge1.x = pos[b].x - pos[a].x;
            edge1.y = texCoord[b].u - texCoord[a].u;
            edge1.z = texCoord[b].v - texCoord[a].v;
            edge2.x = pos[c].x - pos[a].x;
            edge2.y = texCoord[c].u - texCoord[a].u;
            edge2.z = texCoord[c].v - texCoord[a].v;
            RwV3dCrossProduct(&cp, &edge1, &edge2);
            if ((RwReal)fabs(cp.x) > 1e-12f)
            {
                const RwReal tangent = cp.y * (1.0f / cp.x);

                tangents[a].x -= tangent;
                tangents[b].x -= tangent;
                tangents[c].x -= tangent;
            }

            edge1.x = pos[b].y - pos[a].y;
            edge2.x = pos[c].y - pos[a].y;
            RwV3dCrossProduct(&cp, &edge1, &edge2);
            if ((RwReal)fabs(cp.x) > 1e-12f)
            {
                const RwReal tangent = cp.y * (1.0f / cp.x);

                tangents[a].y -= tangent;
                tangents[b].y -= tangent;
                tangents[c].y -= tangent;
            }

            edge1.x = pos[b].z - pos[a].z;
            edge2.x = pos[c].z - pos[a].z;
            RwV3dCrossProduct(&cp, &edge1, &edge2);
            if ((RwReal)fabs(cp.x) > 1e-12f)
            {
                const RwReal tangent = cp.y * (1.0f / cp.x);

                tangents[a].z -= tangent;
                tangents[b].z -= tangent;
                tangents[c].z -= tangent;
            }
        }

        instancedData++;
    }
    while (--numMeshes);

    IDirect3DIndexBuffer9_Unlock((LPDIRECT3DINDEXBUFFER9)meshHeader->indexBuffer);

    for (i = 0; i < (RwInt32)numVerts; i++)
    {
        RwV3d *tangent = &tangents[i];
        RwReal length2 = RwV3dDotProduct(tangent, tangent);
        RwReal recip;

        rwInvSqrt(&recip, length2);

        RwV3dScale(tangent, tangent, recip);
    }

    size = _rpD3D9VertexDeclarationInstV3d(type, mem, tangents, numVerts, stride);

    RwFree(tangents);

    return size;
}
#endif

/* A 10-bit field of D3DDECLTYPE_DEC3N, sign extended */
#define D3D9UNPACKDEC3N(value, field)                                                                                  \
    field = (value) & 0x3ff;                                                                                           \
    if (field & 0x200)                                                                                                 \
    {                                                                                                                  \
        field |= 0xfffffc00;                                                                                           \
    }

/* The UDEC3 case matches under VC6 with the fields in function-level locals, each read from src: VC6 then masks
   every field into a register ahead of the first fild, as the original does, and keeps the conversions' zero high
   word in esi (pushed ahead of the switch) */
void
_rpD3D9VertexDeclarationUnInstV3d(RwUInt32 type, RwV3d *dst, const RwUInt8 *src)
{
    RwUInt32 x, y, z;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst->x = ((const RwReal *)src)[0];
        dst->y = 0.0f;
        dst->z = 0.0f;
        break;

    case D3DDECLTYPE_FLOAT2:
        dst->x = ((const RwReal *)src)[0];
        dst->y = ((const RwReal *)src)[1];
        dst->z = 0.0f;
        break;

    case D3DDECLTYPE_FLOAT3:
    case D3DDECLTYPE_FLOAT4:
        dst->x = ((const RwReal *)src)[0];
        dst->y = ((const RwReal *)src)[1];
        dst->z = ((const RwReal *)src)[2];
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst->x = src[2] * (1.0f / 255.0f);
        dst->y = src[1] * (1.0f / 255.0f);
        dst->z = src[0] * (1.0f / 255.0f);
        break;

    case D3DDECLTYPE_UBYTE4:
        dst->x = src[0];
        dst->y = src[1];
        dst->z = src[2];
        break;

    case D3DDECLTYPE_SHORT2:
        dst->x = ((const RwInt16 *)src)[0];
        dst->y = ((const RwInt16 *)src)[1];
        dst->z = 0.0f;
        break;

    case D3DDECLTYPE_SHORT4:
        dst->x = ((const RwInt16 *)src)[0];
        dst->y = ((const RwInt16 *)src)[1];
        dst->z = ((const RwInt16 *)src)[2];
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst->x = src[0] * (1.0f / 255.0f);
        dst->y = src[1] * (1.0f / 255.0f);
        dst->z = src[2] * (1.0f / 255.0f);
        break;

    case D3DDECLTYPE_SHORT2N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 32767.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 32767.0f);
        dst->z = 0.0f;
        break;

    case D3DDECLTYPE_SHORT4N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 32767.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 32767.0f);
        dst->z = ((const RwInt16 *)src)[2] * (1.0f / 32767.0f);
        break;

    /* read as signed, as the original does */
    case D3DDECLTYPE_USHORT2N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 65535.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 65535.0f);
        dst->z = 0.0f;
        break;

    case D3DDECLTYPE_USHORT4N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 65535.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 65535.0f);
        dst->z = ((const RwInt16 *)src)[2] * (1.0f / 65535.0f);
        break;

    case D3DDECLTYPE_UDEC3:
        x = *((const RwUInt32 *)src) & 0x3ff;
        y = (*((const RwUInt32 *)src) >> 10) & 0x3ff;
        z = (*((const RwUInt32 *)src) >> 20) & 0x3ff;
        dst->x = (RwReal)x;
        dst->y = (RwReal)y;
        dst->z = (RwReal)z;
        break;

    case D3DDECLTYPE_DEC3N:
        {
            const RwInt32 value = *((const RwInt32 *)src);
            RwInt32 x, y, z;

            D3D9UNPACKDEC3N(value, x);
            D3D9UNPACKDEC3N(value >> 10, y);
            D3D9UNPACKDEC3N(value >> 20, z);

            dst->x = x * (1.0f / 511.0f);
            dst->y = y * (1.0f / 511.0f);
            dst->z = z * (1.0f / 511.0f);
        }
        break;

    default:
        dst->x = 0.0f;
        dst->y = 0.0f;
        dst->z = 0.0f;
        break;
    }
}

/* The UDEC3 case matches under VC6 with the fields in function-level locals, each read from src: VC6 then masks
   both fields into eax and ecx ahead of the first fild, as the original does (block-scope locals, one read of src
   into a value local, a temporary RwV2d or a bitfield struct don't) */
void
_rpD3D9VertexDeclarationUnInstV2d(RwUInt32 type, RwV2d *dst, const RwUInt8 *src)
{
    RwUInt32 x, y;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        dst->x = ((const RwReal *)src)[0];
        dst->y = 0.0f;
        break;

    case D3DDECLTYPE_FLOAT2:
    case D3DDECLTYPE_FLOAT3:
    case D3DDECLTYPE_FLOAT4:
        dst->x = ((const RwReal *)src)[0];
        dst->y = ((const RwReal *)src)[1];
        break;

    case D3DDECLTYPE_D3DCOLOR:
        dst->x = src[2] * (1.0f / 255.0f);
        dst->y = src[1] * (1.0f / 255.0f);
        break;

    case D3DDECLTYPE_UBYTE4:
        dst->x = src[0];
        dst->y = src[1];
        break;

    case D3DDECLTYPE_SHORT2:
    case D3DDECLTYPE_SHORT4:
        dst->x = ((const RwInt16 *)src)[0];
        dst->y = ((const RwInt16 *)src)[1];
        break;

    case D3DDECLTYPE_UBYTE4N:
        dst->x = src[0] * (1.0f / 255.0f);
        dst->y = src[1] * (1.0f / 255.0f);
        break;

    case D3DDECLTYPE_SHORT2N:
    case D3DDECLTYPE_SHORT4N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 32767.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 32767.0f);
        break;

    /* read as signed, as the original does */
    case D3DDECLTYPE_USHORT2N:
    case D3DDECLTYPE_USHORT4N:
        dst->x = ((const RwInt16 *)src)[0] * (1.0f / 65535.0f);
        dst->y = ((const RwInt16 *)src)[1] * (1.0f / 65535.0f);
        break;

    case D3DDECLTYPE_UDEC3:
        x = *((const RwUInt32 *)src) & 0x3ff;
        y = (*((const RwUInt32 *)src) >> 10) & 0x3ff;
        dst->x = (RwReal)x;
        dst->y = (RwReal)y;
        break;

    case D3DDECLTYPE_DEC3N:
        {
            const RwInt32 value = *((const RwInt32 *)src);
            RwInt32 x, y;

            D3D9UNPACKDEC3N(value, x);
            D3D9UNPACKDEC3N(value >> 10, y);

            dst->x = x * (1.0f / 511.0f);
            dst->y = y * (1.0f / 511.0f);
        }
        break;

    default:
        dst->x = 0.0f;
        dst->y = 0.0f;
        break;
    }
}

void
_rpD3D9GetMinMaxValuesV3d(const RwV3d *src, RwInt32 numElements, RwV3d *min, RwV3d *max)
{
    min->x = src->x;
    min->y = src->y;
    min->z = src->z;

    max->x = src->x;
    max->y = src->y;
    max->z = src->z;

    while (numElements-- > 1)
    {
        if (min->x > src->x)
        {
            min->x = src->x;
        }
        else if (max->x < src->x)
        {
            max->x = src->x;
        }

        if (min->y > src->y)
        {
            min->y = src->y;
        }
        else if (max->y < src->y)
        {
            max->y = src->y;
        }

        if (min->z > src->z)
        {
            min->z = src->z;
        }
        else if (max->z < src->z)
        {
            max->z = src->z;
        }

        src++;
    }
}

void
_rpD3D9GetMinMaxValuesV2d(const RwV2d *src, RwInt32 numElements, RwV2d *min, RwV2d *max)
{
    min->x = src->x;
    min->y = src->y;

    max->x = src->x;
    max->y = src->y;

    while (numElements-- > 1)
    {
        if (min->x > src->x)
        {
            min->x = src->x;
        }
        else if (max->x < src->x)
        {
            max->x = src->x;
        }

        if (min->y > src->y)
        {
            min->y = src->y;
        }
        else if (max->y < src->y)
        {
            max->y = src->y;
        }

        src++;
    }
}

RwUInt32
_rpD3D9FindFormatV3d(const RwV3d *src, RwInt32 numElements)
{
    RwV3d min, max;
    RwUInt32 format;

    _rpD3D9GetMinMaxValuesV3d(src, numElements, &min, &max);

    format = D3DDECLTYPE_FLOAT3;

    if (max.x <= 1.0f && max.y <= 1.0f && max.z <= 1.0f)
    {
        if (min.x >= 0.0f && min.y >= 0.0f && min.z >= 0.0f)
        {
            if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N)
            {
                format = D3DDECLTYPE_DEC3N;
            }
            else if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_USHORT4N)
            {
                format = D3DDECLTYPE_USHORT4N;
            }
        }
        else if (min.x >= -1.0f && min.y >= -1.0f && min.z >= -1.0f)
        {
            if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N)
            {
                format = D3DDECLTYPE_DEC3N;
            }
            else if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_SHORT4N)
            {
                format = D3DDECLTYPE_SHORT4N;
            }
        }
    }

    return format;
}

RwUInt32
_rpD3D9FindFormatV2d(const RwV2d *src, RwInt32 numElements)
{
    RwV2d min, max;
    RwUInt32 format;

    _rpD3D9GetMinMaxValuesV2d(src, numElements, &min, &max);

    format = D3DDECLTYPE_FLOAT2;

    if (max.x <= 1.0f && max.y <= 1.0f)
    {
        if (min.x >= 0.0f && min.y >= 0.0f)
        {
            if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_USHORT2N)
            {
                format = D3DDECLTYPE_USHORT2N;
            }
            else
            {
                format = (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N) ? D3DDECLTYPE_DEC3N : D3DDECLTYPE_D3DCOLOR;
            }
        }
        else if (min.x >= -1.0f && min.y >= -1.0f)
        {
            if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_SHORT2N)
            {
                format = D3DDECLTYPE_SHORT2N;
            }
            else if (_RwD3D9DeviceCaps.DeclTypes & D3DDTCAPS_DEC3N)
            {
                format = D3DDECLTYPE_DEC3N;
            }
        }
    }

    return format;
}
