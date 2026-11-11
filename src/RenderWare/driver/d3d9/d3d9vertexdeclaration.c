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

#ifdef NONMATCHING
/* The 9044 compiler's registers: the original keeps the declaration in ecx and reaches the first Type with
   lea edx, [ecx + 4] and mov cl, [ecx + 4], where cl loads it into edx and adds 4. An index (element[i].Type), a
   copy of the pointer, a pointer to Type, the loop rotated by hand (an if round a do/while) and a for loop all gave
   cl's bytes */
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
#endif

#ifdef NONMATCHING
/* The 9044 compiler, as _rpD3D9VertexDeclarationInstV2d: the original keeps the temporaries of the inlined
   RwFastRealToUInt32 in the dead argument slots and a 16-byte frame, where cl gives them a 32-byte frame of their own;
   the loops and the D3DCOLOR and UBYTE4N cases' constants also take other registers. Each case returning on its own
   had cl fold the size to a constant */
RwUInt32
_rpD3D9VertexDeclarationInstWeights(RwUInt32 type, RwUInt8 *mem, const RwV4d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)mem) = src->x;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        for (i = 0; i < numVerts; i++)
        {
            *((RwV4d *)mem) = *src;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;
            ((RwReal *)mem)[2] = src->z;
            ((RwReal *)mem)[3] = src->w;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        for (i = 0; i < numVerts; i++)
        {
            if (src->x >= 1.0f)
            {
                mem[2] = 0xff;
                mem[1] = 0;
                mem[0] = 0;
                mem[3] = 0;
            }
            else
            {
                mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
                mem[0] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
                mem[3] = (RwUInt8)RwFastRealToUInt32(src->w * 255.0f);
                mem[2] = 0xff - mem[3] - mem[1] - mem[0];
            }

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            mem[2] = (RwUInt8)RwFastRealToUInt32(src->z);
            mem[3] = (RwUInt8)RwFastRealToUInt32(src->w);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32(src->z);
            ((RwInt16 *)mem)[3] = (RwInt16)RwFastRealToUInt32(src->w);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        for (i = 0; i < numVerts; i++)
        {
            if (src->x >= 1.0f)
            {
                mem[0] = 0xff;
                mem[1] = 0;
                mem[2] = 0;
                mem[3] = 0;
            }
            else
            {
                mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
                mem[2] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
                mem[3] = (RwUInt8)RwFastRealToUInt32(src->w * 255.0f);
                mem[0] = 0xff - mem[2] - mem[3] - mem[1];
            }

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 32767.0f);

            ((RwInt16 *)mem)[0] = (RwInt16)x;
            ((RwInt16 *)mem)[1] = (RwInt16)(32767 - x);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 y = RwFastRealToUInt32(src->y * 32767.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 32767.0f);
            const RwUInt32 w = RwFastRealToUInt32(src->w * 32767.0f);

            ((RwInt16 *)mem)[0] = (RwInt16)(32767 - w - z - y);
            ((RwInt16 *)mem)[1] = (RwInt16)y;
            ((RwInt16 *)mem)[2] = (RwInt16)z;
            ((RwInt16 *)mem)[3] = (RwInt16)w;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 65535.0f);

            ((RwUInt16 *)mem)[0] = (RwUInt16)x;
            ((RwUInt16 *)mem)[1] = (RwUInt16)(65535 - x);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 y = RwFastRealToUInt32(src->y * 65535.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 65535.0f);
            const RwUInt32 w = RwFastRealToUInt32(src->w * 65535.0f);

            ((RwUInt16 *)mem)[0] = (RwUInt16)(65535 - w - z - y);
            ((RwUInt16 *)mem)[1] = (RwUInt16)y;
            ((RwUInt16 *)mem)[2] = (RwUInt16)z;
            ((RwUInt16 *)mem)[3] = (RwUInt16)w;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x);
            const RwUInt32 y = RwFastRealToUInt32(src->y);
            const RwUInt32 z = RwFastRealToUInt32(src->z);

            *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        for (i = 0; i < numVerts; i++)
        {
            if (src->z < (1.0f / 511.0f))
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f) & 0x3ff;

                *((RwUInt32 *)mem) = ((511 - x) << 10) | x;
            }
            else
            {
                const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f) & 0x3ff;
                const RwUInt32 z = RwFastRealToUInt32(src->z * 511.0f) & 0x3ff;

                *((RwUInt32 *)mem) = (((z << 10) | y) << 10) | (511 - z - y);
            }

            src++;
            mem += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: cl unrolls the plain copy loops, and keeps the temporaries of the inlined
   RwFastRealToUInt32 in locals of its own, where the 9044 compiler reuses dead argument slots; the registers differ
   throughout */
RwUInt32
_rpD3D9VertexDeclarationInstV3d(RwUInt32 type, RwUInt8 *mem, const RwV3d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)mem) = src->x;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        if (stride == sizeof(RwV3d))
        {
            memcpy(mem, src, numVerts * sizeof(RwV3d));
        }
        else
        {
            for (i = 0; i < numVerts; i++)
            {
                *((RwV3d *)mem) = *src;

                src++;
                mem += stride;
            }
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;
            ((RwReal *)mem)[2] = src->z;
            ((RwReal *)mem)[3] = 1.0f;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        for (i = 0; i < numVerts; i++)
        {
            mem[2] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            mem[2] = (RwUInt8)RwFastRealToUInt32(src->z);
            mem[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32(src->z);
            ((RwInt16 *)mem)[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            mem[2] = (RwUInt8)RwFastRealToUInt32(src->z * 255.0f);
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32(src->z * 32767.0f);
            ((RwInt16 *)mem)[3] = 32767;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);
            ((RwUInt16 *)mem)[2] = (RwUInt16)RwFastRealToUInt32(src->z * 65535.0f);
            ((RwUInt16 *)mem)[3] = 65535;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x);
            const RwUInt32 y = RwFastRealToUInt32(src->y);
            const RwUInt32 z = RwFastRealToUInt32(src->z);

            *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        for (i = 0; i < numVerts; i++)
        {
            const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f);
            const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f);
            const RwUInt32 z = RwFastRealToUInt32(src->z * 511.0f);

            *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);

            src++;
            mem += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: cl unrolls the plain copy loops, and keeps the temporaries of the inlined
   RwFastRealToUInt32 in locals of its own, where the 9044 compiler reuses dead argument slots; the registers differ
   throughout */
RwUInt32
_rpD3D9VertexDeclarationInstV3dComp(RwUInt32 type, RwUInt8 *mem, const RpVertexNormal *src, RwInt32 numVerts,
                                    RwUInt32 stride)
{
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)mem) = (src->x * (1.0f / 128.0f));

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src->x * (1.0f / 128.0f));
            ((RwReal *)mem)[1] = (src->y * (1.0f / 128.0f));

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src->x * (1.0f / 128.0f));
            ((RwReal *)mem)[1] = (src->y * (1.0f / 128.0f));
            ((RwReal *)mem)[2] = (src->z * (1.0f / 128.0f));

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src->x * (1.0f / 128.0f));
            ((RwReal *)mem)[1] = (src->y * (1.0f / 128.0f));
            ((RwReal *)mem)[2] = (src->z * (1.0f / 128.0f));
            ((RwReal *)mem)[3] = 1.0f;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        for (i = 0; i < numVerts; i++)
        {
            mem[2] = (RwUInt8)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 255.0f);
            mem[0] = (RwUInt8)RwFastRealToUInt32((src->z * (1.0f / 128.0f)) * 255.0f);
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32((src->x * (1.0f / 128.0f)));
            mem[1] = (RwUInt8)RwFastRealToUInt32((src->y * (1.0f / 128.0f)));
            mem[2] = (RwUInt8)RwFastRealToUInt32((src->z * (1.0f / 128.0f)));
            mem[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)));
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)));

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)));
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)));
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32((src->z * (1.0f / 128.0f)));
            ((RwInt16 *)mem)[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 255.0f);
            mem[2] = (RwUInt8)RwFastRealToUInt32((src->z * (1.0f / 128.0f)) * 255.0f);
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 32767.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 32767.0f);
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32((src->z * (1.0f / 128.0f)) * 32767.0f);
            ((RwInt16 *)mem)[3] = 32767;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 65535.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 65535.0f);
            ((RwUInt16 *)mem)[2] = (RwUInt16)RwFastRealToUInt32((src->z * (1.0f / 128.0f)) * 65535.0f);
            ((RwUInt16 *)mem)[3] = 65535;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32((src->x * (1.0f / 128.0f)));
                const RwUInt32 y = RwFastRealToUInt32((src->y * (1.0f / 128.0f)));
                const RwUInt32 z = RwFastRealToUInt32((src->z * (1.0f / 128.0f)));
            
                *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);
            }

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32((src->x * (1.0f / 128.0f)) * 511.0f);
                const RwUInt32 y = RwFastRealToUInt32((src->y * (1.0f / 128.0f)) * 511.0f);
                const RwUInt32 z = RwFastRealToUInt32((src->z * (1.0f / 128.0f)) * 511.0f);
            
                *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);
            }

            src++;
            mem += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}
#endif

#ifdef NONMATCHING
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
    RwReal invScaleK, scaleK;
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)mem) = (src1->x + (src2->x - src1->x) * scale);

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)mem)[1] = (src1->y + (src2->y - src1->y) * scale);

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)mem)[1] = (src1->y + (src2->y - src1->y) * scale);
            ((RwReal *)mem)[2] = (src1->z + (src2->z - src1->z) * scale);

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = (src1->x + (src2->x - src1->x) * scale);
            ((RwReal *)mem)[1] = (src1->y + (src2->y - src1->y) * scale);
            ((RwReal *)mem)[2] = (src1->z + (src2->z - src1->z) * scale);
            ((RwReal *)mem)[3] = 1.0f;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        invScaleK = (1.0f - scale) * 255.0f;
        scaleK = scale * 255.0f;

        for (i = 0; i < numVerts; i++)
        {
            mem[2] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            mem[1] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);
            mem[0] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->z + scaleK * src2->z);
            mem[3] = 0xff;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            mem[1] = (RwUInt8)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
            mem[2] = (RwUInt8)RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            mem[3] = 1;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            ((RwInt16 *)mem)[3] = 1;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        invScaleK = (1.0f - scale) * 255.0f;
        scaleK = scale * 255.0f;

        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            mem[1] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);
            mem[2] = (RwUInt8)RwFastRealToUInt32(invScaleK * src1->z + scaleK * src2->z);
            mem[3] = 0xff;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        invScaleK = (1.0f - scale) * 32767.0f;
        scaleK = scale * 32767.0f;

        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        invScaleK = (1.0f - scale) * 32767.0f;
        scaleK = scale * 32767.0f;

        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);
            ((RwInt16 *)mem)[2] = (RwInt16)RwFastRealToUInt32(invScaleK * src1->z + scaleK * src2->z);
            ((RwInt16 *)mem)[3] = 32767;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        invScaleK = (1.0f - scale) * 65535.0f;
        scaleK = scale * 65535.0f;

        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        invScaleK = (1.0f - scale) * 65535.0f;
        scaleK = scale * 65535.0f;

        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);
            ((RwUInt16 *)mem)[2] = (RwUInt16)RwFastRealToUInt32(invScaleK * src1->z + scaleK * src2->z);
            ((RwUInt16 *)mem)[3] = 65535;

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32((src1->x + (src2->x - src1->x) * scale));
                const RwUInt32 y = RwFastRealToUInt32((src1->y + (src2->y - src1->y) * scale));
                const RwUInt32 z = RwFastRealToUInt32((src1->z + (src2->z - src1->z) * scale));
            
                *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);
            }

            src1++;
            src2++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        invScaleK = (1.0f - scale) * 511.0f;
        scaleK = scale * 511.0f;

        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32(invScaleK * src1->x + scaleK * src2->x);
                const RwUInt32 y = RwFastRealToUInt32(invScaleK * src1->y + scaleK * src2->y);
                const RwUInt32 z = RwFastRealToUInt32(invScaleK * src1->z + scaleK * src2->z);
            
                *((RwUInt32 *)mem) = D3D9PACKDEC3(x, y, z);
            }

            src1++;
            src2++;
            mem += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}
#endif

#ifdef NONMATCHING
/* The 9044 compiler: cl unrolls the plain copy loops, and keeps the temporaries of the inlined
   RwFastRealToUInt32 in locals of its own, where the 9044 compiler reuses dead argument slots; the registers differ
   throughout */
RwUInt32
_rpD3D9VertexDeclarationInstV2d(RwUInt32 type, RwUInt8 *mem, const RwV2d *src, RwInt32 numVerts, RwUInt32 stride)
{
    RwInt32 i;

    switch (type)
    {
    case D3DDECLTYPE_FLOAT1:
        for (i = 0; i < numVerts; i++)
        {
            *((RwReal *)mem) = src->x;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT2:
        if (stride == sizeof(RwV2d))
        {
            memcpy(mem, src, numVerts * sizeof(RwV2d));
        }
        else
        {
            for (i = 0; i < numVerts; i++)
            {
                *((RwV2d *)mem) = *src;

                src++;
                mem += stride;
            }
        }
        break;

    case D3DDECLTYPE_FLOAT3:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;
            ((RwReal *)mem)[2] = 0.0f;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_FLOAT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwReal *)mem)[0] = src->x;
            ((RwReal *)mem)[1] = src->y;
            ((RwReal *)mem)[2] = 0.0f;
            ((RwReal *)mem)[3] = 1.0f;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_D3DCOLOR:
        for (i = 0; i < numVerts; i++)
        {
            mem[2] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            mem[0] = 0;
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->x);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y);
            mem[2] = 0;
            mem[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y);
            ((RwInt16 *)mem)[2] = 0;
            ((RwInt16 *)mem)[3] = 1;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UBYTE4N:
        for (i = 0; i < numVerts; i++)
        {
            mem[0] = (RwUInt8)RwFastRealToUInt32(src->x * 255.0f);
            mem[1] = (RwUInt8)RwFastRealToUInt32(src->y * 255.0f);
            mem[2] = 0;
            mem[3] = 0xff;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_SHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwInt16 *)mem)[0] = (RwInt16)RwFastRealToUInt32(src->x * 32767.0f);
            ((RwInt16 *)mem)[1] = (RwInt16)RwFastRealToUInt32(src->y * 32767.0f);
            ((RwInt16 *)mem)[2] = 0;
            ((RwInt16 *)mem)[3] = 32767;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT2N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_USHORT4N:
        for (i = 0; i < numVerts; i++)
        {
            ((RwUInt16 *)mem)[0] = (RwUInt16)RwFastRealToUInt32(src->x * 65535.0f);
            ((RwUInt16 *)mem)[1] = (RwUInt16)RwFastRealToUInt32(src->y * 65535.0f);
            ((RwUInt16 *)mem)[2] = 0;
            ((RwUInt16 *)mem)[3] = 65535;

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_UDEC3:
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x);
                const RwUInt32 y = RwFastRealToUInt32(src->y);
            
                *((RwUInt32 *)mem) = ((y & 0x3ff) << 10) | (x & 0x3ff);
            }

            src++;
            mem += stride;
        }
        break;

    case D3DDECLTYPE_DEC3N:
        for (i = 0; i < numVerts; i++)
        {
            {
                const RwUInt32 x = RwFastRealToUInt32(src->x * 511.0f);
                const RwUInt32 y = RwFastRealToUInt32(src->y * 511.0f);
            
                *((RwUInt32 *)mem) = ((y & 0x3ff) << 10) | (x & 0x3ff);
            }

            src++;
            mem += stride;
        }
        break;
    }

    return D3D9VertexTypeSize[type];
}
#endif

/* FAKEMATCH (#563): mem is copied to a local, which has cl load it into esi on entry and save esi first, as the original
   does; with mem itself cl only loads it ahead of the loop and saves edi first. color is indexed, as the original walks
   it from its alpha byte (color + 3), where cl walks a stepped pointer from its start */
RwBool
_rpD3D9VertexDeclarationInstColor(RwUInt8 *memArg, const RwRGBA *color, RwInt32 numVerts, RwUInt32 stride)
{
    RwUInt8 *mem = memArg;
    RwUInt8 alpha = 0xff;
    RwInt32 i;

    for (i = 0; i < numVerts; i++)
    {
        *((RwUInt32 *)mem) = D3DCOLOR_ARGB(color[i].alpha, color[i].red, color[i].green, color[i].blue);

        alpha &= color[i].alpha;

        mem += stride;
    }

    return (alpha != 0xff);
}

/* FAKEMATCH (#563): each loop walks a copy of mem, dst, which gets the original's mem + 2 base (mem + 4 for SHORT4);
   stepping mem itself, cl walks it from its start. Each case returns, as the original gives each its own epilogue */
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
/* The 9044 compiler: the original keeps the mesh header in ebp and walks indices[n + 1] and indices[n + 2] with
   pointers of their own, reloading minVert in each branch, where cl indexes them and keeps minVert in ebx; in the
   tangent sums it keeps the edges' x and the cross product's y in memory where cl keeps them on the FPU stack, and its
   frame is 0x50 against cl's 0x48 */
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
        RwReal length2 = RwV3dDotProduct(&tangents[i], &tangents[i]);
        RwReal recip;

        rwInvSqrt(&recip, length2);

        RwV3dScale(&tangents[i], &tangents[i], recip);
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

#ifdef NONMATCHING
/* The 9044 compiler: the original saves esi ahead of the switch, for the zero it stores, and pops it
   early in each case; cl has no esi and a 12-byte frame, and keeps the integer-to-float temporaries in other slots */
void
_rpD3D9VertexDeclarationUnInstV3d(RwUInt32 type, RwV3d *dst, const RwUInt8 *src)
{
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
        {
            const RwUInt32 value = *((const RwUInt32 *)src);

            dst->x = (RwReal)(value & 0x3ff);
            dst->y = (RwReal)((value >> 10) & 0x3ff);
            dst->z = (RwReal)((value >> 20) & 0x3ff);
        }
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
#endif

#ifdef NONMATCHING
/* With dst and src copied to locals (as in #563), cl keeps the integer-to-float temporaries where the original does,
   and only the UDEC3 case differs (43 bytes): the original masks both fields of value into eax and ecx ahead of the
   first fild, where cl masks y after it. Two locals for the fields, in either order, changed nothing. Without the
   copies cl uses type's dead argument slot, where the original uses src's and then dst's (73 bytes) */
void
_rpD3D9VertexDeclarationUnInstV2d(RwUInt32 type, RwV2d *dstArg, const RwUInt8 *srcArg)
{
    RwV2d *dst = dstArg;
    const RwUInt8 *src = srcArg;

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
        {
            const RwUInt32 value = *((const RwUInt32 *)src);

            dst->x = (RwReal)(value & 0x3ff);
            dst->y = (RwReal)((value >> 10) & 0x3ff);
        }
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
#endif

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
    *min = *src;
    *max = *src;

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

#ifdef NONMATCHING
/* Tail merging: cl merges the two identical format = D3DDECLTYPE_DEC3N returns into one block, where
   the original keeps both */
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
#endif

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
