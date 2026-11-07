#ifndef SKIN_H
#define SKIN_H

#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>
#include <rphanim.h>

/* The skin plugin's private types (Android's plugin/skin2/skin.h). Offsets are this binary's: skinSplitData is at 0x24,
   and _rpSkinGlobals (0x54 bytes, from the SDK's skind3d9.obj) is at c978a0 */

enum SkinPipeline
{
    rpNASKINPIPELINE = 0,
    rpSKINPIPELINESKINGENERIC = 1,
    rpSKINPIPELINESKINMATFX = 2,
    rpSKINPIPELINESKINTOON = 4,
    rpSKINPIPELINEFORCEENUMSIZEINT = RWFORCEENUMSIZEINT
};
typedef enum SkinPipeline SkinPipeline;

typedef struct SkinSplitData SkinSplitData;

struct SkinSplitData
{
    RwUInt32 boneLimit;
    RwUInt32 numMeshes;
    RwUInt32 numRLE;
    RwUInt8 *matrixRemapIndices;
    RwUInt8 *meshRLECount;
    RwUInt8 *meshRLE;
};

typedef struct SkinBoneData SkinBoneData;

struct SkinBoneData
{
    RwUInt32 numBones;
    RwUInt32 numUsedBones;
    RwUInt8 *usedBoneList;
    RwMatrix *invBoneToSkinMat;
};

typedef struct SkinVertexMaps SkinVertexMaps;

struct SkinVertexMaps
{
    RwUInt32 maxWeights;
    RwUInt32 *matrixIndices;
    RwMatrixWeights *matrixWeights;
};

typedef struct SkinPlatformData SkinPlatformData;

/* D3D9's is 8 bytes here (Android's OpenGL one has a single maxWeights); its fields aren't known yet */
struct SkinPlatformData
{
    RwUInt8 pad[8];
};

typedef void *SkinUnaligned;

struct RpSkin
{
    SkinBoneData boneData;
    SkinVertexMaps vertexMaps;
    SkinPlatformData platformData;
    SkinSplitData skinSplitData;
    SkinUnaligned *unaligned;
};

typedef struct SkinAtomicData SkinAtomicData;

struct SkinAtomicData
{
    RpHAnimHierarchy *hierarchy;
};

typedef struct SkinMatrixCache SkinMatrixCache;

struct SkinMatrixCache
{
    RwMatrix *aligned;
    SkinUnaligned unaligned;
};

typedef struct SkinGlobalPlatform SkinGlobalPlatform;

/* D3D9's is 0x2c bytes here (Android's OpenGL one has its four pipelines and two more fields); its fields past the
   pipelines aren't known yet */
struct SkinGlobalPlatform
{
    /* indexed by RpSkinD3D9Pipeline - 1, as Android's are by its OpenGL one: _rpSkinPipelinesDestroy (7c86f0) clears
       all four, c978c4-c978d3 */
    RxPipeline *pipelines[rpSKIND3D9PIPELINEMAX - 1];
    RwUInt8 pad[0x1c];
};

typedef struct SkinGlobals SkinGlobals;

struct SkinGlobals
{
    RwInt32 engineOffset;
    RwInt32 atomicOffset;
    RwInt32 geometryOffset;
    SkinMatrixCache matrixCache;
    RwUInt32 numMatrices;
    RwFreeList *freeList;
    RwModuleInfo module;
    SkinGlobalPlatform platform;
    SkinSplitData *skinSplitData;
};

/* defined with the platform code (the SDK's skind3d9.obj) */
extern SkinGlobals _rpSkinGlobals;

#define RPSKINATOMICGETDATA(atomic) ((SkinAtomicData *)(((RwUInt8 *)(atomic)) + _rpSkinGlobals.atomicOffset))
#define RPSKINATOMICGETCONSTDATA(atomic) \
    ((const SkinAtomicData *)(((const RwUInt8 *)(atomic)) + _rpSkinGlobals.atomicOffset))
#define RPSKINGEOMETRYGETDATA(geometry) ((RpSkin **)(((RwUInt8 *)(geometry)) + _rpSkinGlobals.geometryOffset))
#define RPSKINGEOMETRYGETCONSTDATA(geometry) \
    ((const RpSkin *const *)(((const RwUInt8 *)(geometry)) + _rpSkinGlobals.geometryOffset))

/* rpskin.c */
extern RwMatrix *_rpSkinGetAlignedMatrixCache(void);

/* the platform code (Android's mbr/skinmbr.h, the SDK's skind3d9*.obj here) */
extern RwBool _rpSkinPipelinesCreate(RwUInt32 pipes);
extern RwBool _rpSkinPipelinesDestroy(void);
extern RpAtomic *_rpSkinPipelinesAttach(RpAtomic *atomic, RpSkinType type);
extern RwInt32 _rpSkinGeometryNativeSize(const RpGeometry *geometry);
extern RwStream *_rpSkinGeometryNativeWrite(RwStream *stream, const RpGeometry *geometry);
extern RwStream *_rpSkinGeometryNativeRead(RwStream *stream, RpGeometry *geometry);

#endif /* SKIN_H */
