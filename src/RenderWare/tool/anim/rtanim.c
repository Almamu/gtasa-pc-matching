#include <rwcore.h>
#include "RenderWare/tool/anim/rtanim.h"

/* The rest of the file is #354's: RtAnimAnimationFreeListCreateParams was listed in #353 (rpuvanim), but the SDK's
 * rtanim.obj starts with it. */

static RwInt32 _rtAnimAnimationFreeListBlockSize = 128;
static RwInt32 _rtAnimAnimationFreeListPreallocBlocks = 1;

void RtAnimAnimationFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rtAnimAnimationFreeListBlockSize = blockSize;
    _rtAnimAnimationFreeListPreallocBlocks = numBlocksToPrealloc;
}
