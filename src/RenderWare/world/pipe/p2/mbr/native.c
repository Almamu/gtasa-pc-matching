#include <rwcore.h>
#include <rpworld.h>

/* PC's native geometry and world sector streaming, the D3D9 driver's (the SDK's world/pipe/p2/d3d9/native.obj in
   rpworld.lib, which has the game's bytes). Android's native.cpp is its OpenGL driver's, so only the names and signatures
   come from it, and the bodies come from the asm. */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the world plugin's ID */
#define rwPLUGIN_ID rwID_WORLDPLUGIN

#define RWERROR(ecode)                                  \
do                                                      \
{                                                       \
    RwError _rwErrorCode;                               \
                                                        \
    _rwErrorCode.pluginID = rwPLUGIN_ID;                \
    _rwErrorCode.errorCode = _rwerror ecode;            \
                                                        \
    RwErrorSet(&_rwErrorCode);                          \
}                                                       \
while (0)

/* What this file uses of D3D9's C interfaces, as the DirectX 9 SDK's d3d9.h and d3d9types.h declare them (they aren't on
   the include path) */
typedef struct _D3DVERTEXELEMENT9
{
    RwUInt16 Stream;
    RwUInt16 Offset;
    RwUInt8 Type;
    RwUInt8 Method;
    RwUInt8 Usage;
    RwUInt8 UsageIndex;
} D3DVERTEXELEMENT9;

/* only DevCaps2 is used here */
typedef struct _D3DCAPS9
{
    RwUInt8 pad[0xd4];
    RwUInt32 DevCaps2;
} D3DCAPS9;

#define D3DDEVCAPS2_STREAMOFFSET 0x00000001L

#define D3DLOCK_DISCARD 0x00002000L
#define D3DLOCK_NOSYSLOCK 0x00000800L

#define D3D_OK 0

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

/* IDirect3DVertexBuffer9 and IDirect3DIndexBuffer9 have the same methods up to Unlock */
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

typedef struct IDirect3DIndexBuffer9 IDirect3DIndexBuffer9;

typedef struct IDirect3DIndexBuffer9Vtbl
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
    HRESULT (__stdcall *Lock)(IDirect3DIndexBuffer9 *This, RwUInt32 OffsetToLock, RwUInt32 SizeToLock, void **ppbData,
                              RwUInt32 Flags);
    HRESULT (__stdcall *Unlock)(IDirect3DIndexBuffer9 *This);
} IDirect3DIndexBuffer9Vtbl;

struct IDirect3DIndexBuffer9
{
    const IDirect3DIndexBuffer9Vtbl *lpVtbl;
};

#define IDirect3DVertexDeclaration9_GetDeclaration(p, a, b) (p)->lpVtbl->GetDeclaration(p, a, b)
#define IDirect3DVertexBuffer9_Lock(p, a, b, c, d) (p)->lpVtbl->Lock(p, a, b, c, d)
#define IDirect3DVertexBuffer9_Unlock(p) (p)->lpVtbl->Unlock(p)
#define IDirect3DIndexBuffer9_Lock(p, a, b, c, d) (p)->lpVtbl->Lock(p, a, b, c, d)
#define IDirect3DIndexBuffer9_Unlock(p) (p)->lpVtbl->Unlock(p)

/* defined in the D3D9 driver, still in asm */
extern D3DCAPS9 _RwD3D9DeviceCaps;
extern void _rwD3D9ResourceEntryInstanceDataDestroy(RwResEntry *repEntry);

/* The platform's ID, written before the instanced data. It's static in the SDK's object, but a C global would have the
   same name as the asm's label (_Id), so it's only declared: its value is rwID_PCD3D9 (9). */
extern RwUInt32 Id;

#ifdef NONMATCHING
/* The SDK's native.obj (48 build 9044) has the game's bytes, and what's left is that compiler's: it gives each early
   return after a failed write its own epilogue, returning the 0 the call left in eax, where cl sends them all to one
   epilogue with an xor eax, eax, and it schedules the loads of the material loops' arguments into other registers
   (mov ecx, [geometry]; push eax; lea eax, [ecx + 20h] against cl's push eax; mov eax, [geometry]; add eax, 20h). */
RwStream *_rpGeometryNativeWrite(RwStream *stream, const RpGeometry *geometry)
{
    if (RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE)
    {
        RxD3D9ResEntryHeader *resEntryHeader;
        RxD3D9InstanceData *instancedData;
        RxD3D9VertexStream *vertexStream;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 numElements;
        RwUInt32 size;
        RwUInt32 numMeshes;
        RwUInt32 n;

        resEntryHeader = (RxD3D9ResEntryHeader *)(geometry->repEntry + 1);

        size = sizeof(RwUInt32) + sizeof(RwUInt32) + geometry->repEntry->size;

        IDirect3DVertexDeclaration9_GetDeclaration((IDirect3DVertexDeclaration9 *)resEntryHeader->vertexDeclaration,
                                                   declaration, &numElements);

        size += sizeof(RwUInt32) + numElements * sizeof(D3DVERTEXELEMENT9);

        if (resEntryHeader->indexBuffer != NULL)
        {
            size += resEntryHeader->totalNumIndex * sizeof(RwUInt16);
        }

        /* FAKEMATCH (#440): a for loop, as in the Size functions */
        n = 0;
        do
        {
            size += sizeof(RxD3D9VertexStream);

            if (resEntryHeader->vertexStream[n].vertexBuffer != NULL)
            {
                size += resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[n].stride;
            }
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);

        /* the materials are written as their indices in the geometry's list */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material =
                (RpMaterial *)_rpMaterialListFindMaterialIndex(&geometry->matList, instancedData->material);
            instancedData++;
        }

        if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &Id, sizeof(Id)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &geometry->repEntry->size, sizeof(RwInt32)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, geometry->repEntry + 1, geometry->repEntry->size))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &numElements, sizeof(RwUInt32)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, declaration, numElements * sizeof(D3DVERTEXELEMENT9)))
        {
            return NULL;
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwUInt16 *indices = NULL;
            RwStream *written;

            IDirect3DIndexBuffer9_Lock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer, 0, 0, (void **)&indices,
                                       0);

            if (indices == NULL)
            {
                return NULL;
            }

            written = RwStreamWrite(stream, indices, resEntryHeader->totalNumIndex * sizeof(RwUInt16));

            IDirect3DIndexBuffer9_Unlock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer);

            if (written == NULL)
            {
                return NULL;
            }
        }

        for (n = 0; n < RWD3D9_MAX_VERTEX_STREAMS; n++)
        {
            vertexStream = &resEntryHeader->vertexStream[n];

            if (!RwStreamWrite(stream, vertexStream, sizeof(RxD3D9VertexStream)))
            {
                return NULL;
            }

            if (vertexStream->vertexBuffer != NULL)
            {
                RwUInt8 *vertices;
                RwStream *written;

                if (IDirect3DVertexBuffer9_Lock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer,
                                                vertexStream->offset,
                                                vertexStream->stride * resEntryHeader->totalNumVertex,
                                                (void **)&vertices, D3DLOCK_NOSYSLOCK) != D3D_OK)
                {
                    return NULL;
                }

                written = RwStreamWrite(stream, vertices, vertexStream->stride * resEntryHeader->totalNumVertex);

                IDirect3DVertexBuffer9_Unlock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer);

                if (written == NULL)
                {
                    return NULL;
                }
            }
        }

        /* and back to the materials */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material = _rpMaterialListGetMaterial(&geometry->matList, (RwInt32)instancedData->material);
            instancedData++;
        }
    }

    return stream;
}
#endif

#ifdef NONMATCHING
/* The SDK's native.obj (48 build 9044) has the game's bytes, and what's left is that compiler's: it puts the shared
   failure return of the index buffer's creation and reading inline after the creation, where cl puts it after the
   reading, it schedules the loads of the material loop's arguments into other registers, as in the writes, and it has
   a few of the frame's locals in other slots. */
RpGeometry *_rpGeometryNativeRead(RwStream *stream, RpGeometry *geometry)
{
    RwUInt32 size;
    RwUInt32 version;

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RxD3D9ResEntryHeader *resEntryHeader;
        RxD3D9InstanceData *instancedData;
        RxD3D9VertexStream *vertexStream;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 id;
        RwUInt32 resEntrySize;
        RwUInt32 numElements;
        RwUInt32 numStreams;
        RwUInt32 numMeshes;
        RwBool failed;
        RwUInt32 n;

        if (RwStreamRead(stream, &id, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        if (id != rwID_PCD3D9)
        {
            return NULL;
        }

        if (RwStreamRead(stream, &resEntrySize, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        geometry->repEntry =
            (RwResEntry *)RwMalloc(sizeof(RwResEntry) + resEntrySize, rwMEMHINTDUR_EVENT | rwID_WORLDPIPEMODULE);
        geometry->repEntry->link.next = NULL;
        geometry->repEntry->link.prev = NULL;
        geometry->repEntry->owner = (void *)geometry;
        geometry->repEntry->size = resEntrySize;
        geometry->repEntry->ownerRef = &geometry->repEntry;
        geometry->repEntry->destroyNotify = _rwD3D9ResourceEntryInstanceDataDestroy;

        if (RwStreamRead(stream, geometry->repEntry + 1, resEntrySize) != resEntrySize)
        {
            return NULL;
        }

        size -= resEntrySize;

        resEntryHeader = (RxD3D9ResEntryHeader *)(geometry->repEntry + 1);

        /* none of the pointers that were written are any good */
        resEntryHeader->indexBuffer = NULL;
        /* FAKEMATCH (#440): a for loop, as in the Size functions */
        n = 0;
        do
        {
            resEntryHeader->vertexStream[n].vertexBuffer = NULL;
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);
        resEntryHeader->vertexDeclaration = NULL;

        if (RwStreamRead(stream, &numElements, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        if (RwStreamRead(stream, declaration, numElements * sizeof(D3DVERTEXELEMENT9)) !=
            numElements * sizeof(D3DVERTEXELEMENT9))
        {
            return NULL;
        }

        size -= numElements * sizeof(D3DVERTEXELEMENT9);

        RwD3D9CreateVertexDeclaration(declaration, &resEntryHeader->vertexDeclaration);

        if (resEntryHeader->totalNumIndex != 0)
        {
            if (!RwD3D9IndexBufferCreate(resEntryHeader->totalNumIndex, &resEntryHeader->indexBuffer))
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(geometry->repEntry);
                return NULL;
            }
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwUInt16 *indices = NULL;
            RwUInt32 bytesRead = 0;
            RwUInt32 indicesSize;

            IDirect3DIndexBuffer9_Lock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer, 0, 0, (void **)&indices,
                                       0);

            indicesSize = resEntryHeader->totalNumIndex * sizeof(RwUInt16);

            if (indices != NULL)
            {
                bytesRead = RwStreamRead(stream, indices, indicesSize);

                IDirect3DIndexBuffer9_Unlock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer);
            }

            if (bytesRead != indicesSize)
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(geometry->repEntry);
                return NULL;
            }

            size -= bytesRead;
        }

        numStreams = 0;
        failed = TRUE;
        for (n = 0; n < RWD3D9_MAX_VERTEX_STREAMS; n++)
        {
            vertexStream = &resEntryHeader->vertexStream[n];

            if (RwStreamRead(stream, vertexStream, sizeof(RxD3D9VertexStream)) != sizeof(RxD3D9VertexStream))
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(geometry->repEntry);
                return NULL;
            }

            size -= sizeof(RxD3D9VertexStream);

            if (vertexStream->vertexBuffer != NULL)
            {
                RwUInt32 vertexBufferSize;
                RwBool created;

                numStreams++;

                vertexBufferSize = resEntryHeader->totalNumVertex * vertexStream->stride;

                if (geometry->numMorphTargets > 1)
                {
                    vertexStream->managed = FALSE;
                    created = RwD3D9DynamicVertexBufferCreate(vertexBufferSize, &vertexStream->vertexBuffer);
                }
                else
                {
                    vertexStream->managed = TRUE;
                    created = RwD3D9CreateVertexBuffer(vertexStream->stride, vertexBufferSize,
                                                       &vertexStream->vertexBuffer, &vertexStream->offset);
                }

                /* a stream that can't be created is skipped, unless the one before it was read (and then it's locked
                   anyway): that's what the game does */
                if (created || !failed)
                {
                    RwUInt8 *vertices;
                    RwUInt32 bytesRead;

                    failed = TRUE;

                    if (vertexStream->managed)
                    {
                        IDirect3DVertexBuffer9_Lock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer,
                                                    vertexStream->offset, vertexBufferSize, (void **)&vertices,
                                                    D3DLOCK_NOSYSLOCK);
                    }
                    else
                    {
                        IDirect3DVertexBuffer9_Lock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer,
                                                    vertexStream->offset, vertexBufferSize, (void **)&vertices,
                                                    D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
                    }

                    bytesRead = RwStreamRead(stream, vertices, vertexBufferSize);

                    IDirect3DVertexBuffer9_Unlock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer);

                    if (bytesRead == vertexBufferSize)
                    {
                        failed = FALSE;
                        size -= bytesRead;
                    }
                }
            }
        }

        if (failed)
        {
            _rwD3D9ResourceEntryInstanceDataDestroy(geometry->repEntry);
            return NULL;
        }

        /* with more than one stream, each mesh's base index is in its own vertices */
        if (numStreams > 1)
        {
            if (_RwD3D9DeviceCaps.DevCaps2 & D3DDEVCAPS2_STREAMOFFSET)
            {
                resEntryHeader->useOffsets = TRUE;
            }

            instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
            numMeshes = resEntryHeader->numMeshes;
            do
            {
                instancedData->baseIndex = instancedData->minVert;
                instancedData++;
            }
            while (--numMeshes);
        }
        else
        {
            resEntryHeader->useOffsets = FALSE;

            instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
            numMeshes = resEntryHeader->numMeshes;
            do
            {
                instancedData->baseIndex =
                    instancedData->minVert + resEntryHeader->vertexStream[0].offset / resEntryHeader->vertexStream[0].stride;
                instancedData++;
            }
            while (--numMeshes);
        }

        /* the materials were written as their indices in the geometry's list */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material = _rpMaterialListGetMaterial(&geometry->matList, (RwInt32)instancedData->material);
            instancedData++;
        }

        return geometry;
    }

    RWERROR((E_RW_BADVERSION));

    return NULL;
}
#endif

RwInt32 _rpGeometryNativeSize(const RpGeometry *geometry)
{
    RwInt32 size = 0;

    if (RpGeometryGetFlags(geometry) & rpGEOMETRYNATIVE)
    {
        const RxD3D9ResEntryHeader *resEntryHeader;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 numElements;
        RwUInt32 n;

        resEntryHeader = (const RxD3D9ResEntryHeader *)(geometry->repEntry + 1);

        size = rwCHUNKHEADERSIZE + sizeof(RwUInt32) + sizeof(RwUInt32) + geometry->repEntry->size;

        IDirect3DVertexDeclaration9_GetDeclaration((IDirect3DVertexDeclaration9 *)resEntryHeader->vertexDeclaration,
                                                   declaration, &numElements);

        size += sizeof(RwUInt32) + numElements * sizeof(D3DVERTEXELEMENT9);

        size += resEntryHeader->totalNumIndex * sizeof(RwUInt16);

        /* FAKEMATCH (#440): a for loop, which the original's compiler keeps as a loop and cl 13 unrolls */
        n = 0;
        do
        {
            size += sizeof(RxD3D9VertexStream);

            if (resEntryHeader->vertexStream[n].vertexBuffer != NULL)
            {
                size += resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[n].stride;
            }
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);
    }

    return size;
}

#ifdef NONMATCHING
/* The SDK's native.obj (48 build 9044) has the game's bytes, and what's left is that compiler's: it gives each early
   return after a failed write its own epilogue, returning the 0 the call left in eax, where cl sends them all to one
   epilogue with an xor eax, eax, and it schedules the loads of the material loops' arguments into other registers
   (mov ecx, [world]; push eax; lea eax, [ecx + 10h] against cl's push eax; mov eax, [world]; add eax, 10h). */
RwStream *_rpWorldSectorNativeWrite(RwStream *stream, const RpWorldSector *sector)
{
    RpWorld *world;

    world = RpWorldSectorGetWorld(sector);

    if (RpWorldGetFlags(world) & rpWORLDNATIVE)
    {
        RxD3D9ResEntryHeader *resEntryHeader;
        RxD3D9InstanceData *instancedData;
        RxD3D9VertexStream *vertexStream;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 numElements;
        RwUInt32 size;
        RwUInt32 numMeshes;
        RwUInt32 n;

        resEntryHeader = (RxD3D9ResEntryHeader *)(sector->repEntry + 1);

        size = sizeof(RwUInt32) + sizeof(RwUInt32) + sector->repEntry->size;

        IDirect3DVertexDeclaration9_GetDeclaration((IDirect3DVertexDeclaration9 *)resEntryHeader->vertexDeclaration,
                                                   declaration, &numElements);

        size += sizeof(RwUInt32) + numElements * sizeof(D3DVERTEXELEMENT9);

        if (resEntryHeader->indexBuffer != NULL)
        {
            size += resEntryHeader->totalNumIndex * sizeof(RwUInt16);
        }

        /* FAKEMATCH (#440): a for loop, as in the Size functions */
        n = 0;
        do
        {
            size += sizeof(RxD3D9VertexStream);

            if (resEntryHeader->vertexStream[n].vertexBuffer != NULL)
            {
                size += resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[n].stride;
            }
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);

        /* the materials are written as their indices in the world's list */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material =
                (RpMaterial *)_rpMaterialListFindMaterialIndex(&world->matList, instancedData->material);
            instancedData++;
        }

        if (!RwStreamWriteChunkHeader(stream, rwID_STRUCT, size))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &Id, sizeof(Id)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &sector->repEntry->size, sizeof(RwInt32)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, sector->repEntry + 1, sector->repEntry->size))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, &numElements, sizeof(RwUInt32)))
        {
            return NULL;
        }

        if (!RwStreamWrite(stream, declaration, numElements * sizeof(D3DVERTEXELEMENT9)))
        {
            return NULL;
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwUInt16 *indices = NULL;
            RwStream *written = NULL;

            IDirect3DIndexBuffer9_Lock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer, 0, 0, (void **)&indices,
                                       0);

            if (indices != NULL)
            {
                written = RwStreamWrite(stream, indices, resEntryHeader->totalNumIndex * sizeof(RwUInt16));
            }

            IDirect3DIndexBuffer9_Unlock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer);

            if (written == NULL)
            {
                return NULL;
            }
        }

        for (n = 0; n < RWD3D9_MAX_VERTEX_STREAMS; n++)
        {
            vertexStream = &resEntryHeader->vertexStream[n];

            if (!RwStreamWrite(stream, vertexStream, sizeof(RxD3D9VertexStream)))
            {
                return NULL;
            }

            if (vertexStream->vertexBuffer != NULL)
            {
                RwUInt8 *vertices;
                RwStream *written;

                if (IDirect3DVertexBuffer9_Lock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer,
                                                vertexStream->offset,
                                                vertexStream->stride * resEntryHeader->totalNumVertex,
                                                (void **)&vertices, D3DLOCK_NOSYSLOCK) != D3D_OK)
                {
                    return NULL;
                }

                written = RwStreamWrite(stream, vertices, vertexStream->stride * resEntryHeader->totalNumVertex);

                IDirect3DVertexBuffer9_Unlock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer);

                if (written == NULL)
                {
                    return NULL;
                }
            }
        }

        /* and back to the materials */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material = _rpMaterialListGetMaterial(&world->matList, (RwInt32)instancedData->material);
            instancedData++;
        }
    }

    return stream;
}
#endif

RwInt32 _rpWorldSectorNativeSize(const RpWorldSector *sector)
{
    RwInt32 size = 0;

    if (sector->repEntry != NULL && (RpWorldGetFlags(RpWorldSectorGetWorld(sector)) & rpWORLDNATIVE))
    {
        const RxD3D9ResEntryHeader *resEntryHeader;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 numElements;
        RwUInt32 n;

        resEntryHeader = (const RxD3D9ResEntryHeader *)(sector->repEntry + 1);

        size = rwCHUNKHEADERSIZE + sizeof(RwUInt32) + sizeof(RwUInt32) + sector->repEntry->size;

        IDirect3DVertexDeclaration9_GetDeclaration((IDirect3DVertexDeclaration9 *)resEntryHeader->vertexDeclaration,
                                                   declaration, &numElements);

        size += sizeof(RwUInt32) + numElements * sizeof(D3DVERTEXELEMENT9);

        size += resEntryHeader->totalNumIndex * sizeof(RwUInt16);

        /* FAKEMATCH (#440): a for loop, which the original's compiler keeps as a loop and cl 13 unrolls */
        n = 0;
        do
        {
            size += sizeof(RxD3D9VertexStream);

            if (resEntryHeader->vertexStream[n].vertexBuffer != NULL)
            {
                size += resEntryHeader->totalNumVertex * resEntryHeader->vertexStream[n].stride;
            }
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);
    }

    return size;
}

#ifdef NONMATCHING
/* The SDK's native.obj (48 build 9044) has the game's bytes, and what's left is that compiler's: it puts the shared
   failure return of the index buffer's creation and reading inline after the creation, where cl puts it after the
   reading, and it schedules the loads of the material loop's arguments into other registers, as in the writes. */
RpWorldSector *_rpWorldSectorNativeRead(RwStream *stream, RpWorldSector *sector)
{
    RpWorld *world;
    RwUInt32 size;
    RwUInt32 version;

    world = RpWorldSectorGetWorld(sector);

    if (!RwStreamFindChunk(stream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if ((version >= rwLIBRARYBASEVERSION) && (version <= rwLIBRARYCURRENTVERSION))
    {
        RxD3D9ResEntryHeader *resEntryHeader;
        RxD3D9InstanceData *instancedData;
        RxD3D9VertexStream *vertexStream;
        D3DVERTEXELEMENT9 declaration[20]; /* the most elements a declaration is read into or out of */
        RwUInt32 id;
        RwUInt32 resEntrySize;
        RwUInt32 numElements;
        RwUInt32 numStreams;
        RwUInt32 numMeshes;
        RwBool failed;
        RwUInt32 n;

        if (RwStreamRead(stream, &id, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        if (id != rwID_PCD3D9)
        {
            return NULL;
        }

        if (RwStreamRead(stream, &resEntrySize, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        sector->repEntry =
            (RwResEntry *)RwMalloc(sizeof(RwResEntry) + resEntrySize, rwMEMHINTDUR_EVENT | rwID_WORLDPIPEMODULE);
        sector->repEntry->link.next = NULL;
        sector->repEntry->link.prev = NULL;
        sector->repEntry->owner = (void *)sector;
        sector->repEntry->size = resEntrySize;
        sector->repEntry->ownerRef = &sector->repEntry;
        sector->repEntry->destroyNotify = _rwD3D9ResourceEntryInstanceDataDestroy;

        if (RwStreamRead(stream, sector->repEntry + 1, resEntrySize) != resEntrySize)
        {
            return NULL;
        }

        size -= resEntrySize;

        resEntryHeader = (RxD3D9ResEntryHeader *)(sector->repEntry + 1);

        /* none of the pointers that were written are any good */
        resEntryHeader->indexBuffer = NULL;
        /* FAKEMATCH (#440): a for loop, as in the Size functions */
        n = 0;
        do
        {
            resEntryHeader->vertexStream[n].vertexBuffer = NULL;
        }
        while (++n < RWD3D9_MAX_VERTEX_STREAMS);
        resEntryHeader->vertexDeclaration = NULL;

        if (RwStreamRead(stream, &numElements, sizeof(RwUInt32)) != sizeof(RwUInt32))
        {
            return NULL;
        }

        size -= sizeof(RwUInt32);

        if (RwStreamRead(stream, declaration, numElements * sizeof(D3DVERTEXELEMENT9)) !=
            numElements * sizeof(D3DVERTEXELEMENT9))
        {
            return NULL;
        }

        size -= numElements * sizeof(D3DVERTEXELEMENT9);

        RwD3D9CreateVertexDeclaration(declaration, &resEntryHeader->vertexDeclaration);

        if (resEntryHeader->totalNumIndex != 0)
        {
            if (!RwD3D9IndexBufferCreate(resEntryHeader->totalNumIndex, &resEntryHeader->indexBuffer))
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(sector->repEntry);
                return NULL;
            }
        }

        if (resEntryHeader->indexBuffer != NULL)
        {
            RwUInt16 *indices = NULL;
            RwUInt32 bytesRead = 0;
            RwUInt32 indicesSize;

            IDirect3DIndexBuffer9_Lock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer, 0, 0, (void **)&indices,
                                       0);

            indicesSize = resEntryHeader->totalNumIndex * sizeof(RwUInt16);

            if (indices != NULL)
            {
                bytesRead = RwStreamRead(stream, indices, indicesSize);

                IDirect3DIndexBuffer9_Unlock((IDirect3DIndexBuffer9 *)resEntryHeader->indexBuffer);
            }

            if (bytesRead != indicesSize)
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(sector->repEntry);
                return NULL;
            }

            size -= bytesRead;
        }

        numStreams = 0;
        failed = TRUE;
        for (n = 0; n < RWD3D9_MAX_VERTEX_STREAMS; n++)
        {
            vertexStream = &resEntryHeader->vertexStream[n];

            if (RwStreamRead(stream, vertexStream, sizeof(RxD3D9VertexStream)) != sizeof(RxD3D9VertexStream))
            {
                _rwD3D9ResourceEntryInstanceDataDestroy(sector->repEntry);
                return NULL;
            }

            /* unlike the geometry's, size isn't kept up to date here */

            if (vertexStream->vertexBuffer != NULL)
            {
                RwUInt32 vertexBufferSize;

                numStreams++;

                vertexBufferSize = resEntryHeader->totalNumVertex * vertexStream->stride;

                vertexStream->managed = TRUE;

                /* as the geometry's: a stream that can't be created is skipped, unless the one before it was read */
                if (RwD3D9CreateVertexBuffer(vertexStream->stride, vertexBufferSize, &vertexStream->vertexBuffer,
                                             &vertexStream->offset) ||
                    !failed)
                {
                    RwUInt8 *vertices;
                    RwUInt32 bytesRead;

                    failed = TRUE;

                    IDirect3DVertexBuffer9_Lock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer,
                                                vertexStream->offset, vertexBufferSize, (void **)&vertices,
                                                D3DLOCK_NOSYSLOCK);

                    bytesRead = RwStreamRead(stream, vertices, vertexBufferSize);

                    IDirect3DVertexBuffer9_Unlock((IDirect3DVertexBuffer9 *)vertexStream->vertexBuffer);

                    if (bytesRead == vertexBufferSize)
                    {
                        failed = FALSE;
                        size -= bytesRead;
                    }
                }
            }
        }

        if (failed)
        {
            _rwD3D9ResourceEntryInstanceDataDestroy(sector->repEntry);
            return NULL;
        }

        /* with more than one stream, each mesh's base index is in its own vertices */
        if (numStreams > 1)
        {
            if (_RwD3D9DeviceCaps.DevCaps2 & D3DDEVCAPS2_STREAMOFFSET)
            {
                resEntryHeader->useOffsets = TRUE;
            }

            instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
            numMeshes = resEntryHeader->numMeshes;
            do
            {
                instancedData->baseIndex = instancedData->minVert;
                instancedData++;
            }
            while (--numMeshes);
        }
        else
        {
            resEntryHeader->useOffsets = FALSE;

            instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
            numMeshes = resEntryHeader->numMeshes;
            do
            {
                instancedData->baseIndex =
                    instancedData->minVert + resEntryHeader->vertexStream[0].offset / resEntryHeader->vertexStream[0].stride;
                instancedData++;
            }
            while (--numMeshes);
        }

        /* the materials were written as their indices in the world's list */
        instancedData = (RxD3D9InstanceData *)(resEntryHeader + 1);
        numMeshes = resEntryHeader->numMeshes;
        while (numMeshes--)
        {
            instancedData->material = _rpMaterialListGetMaterial(&world->matList, (RwInt32)instancedData->material);
            instancedData++;
        }

        return sector;
    }

    RWERROR((E_RW_BADVERSION));

    return NULL;
}
#endif
