#ifndef SKIN_H
#define SKIN_H

#include <rwcore.h>
#include <rpworld.h>
#include <rpskin.h>

/* The skin plugin's private types (Android's plugin/skin2/skin.h), as far as bsplit.c needs them. Offsets are this
   binary's: skinSplitData is at 0x24 */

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

#endif /* SKIN_H */
