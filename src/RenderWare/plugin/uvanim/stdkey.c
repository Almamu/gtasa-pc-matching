#include <rwcore.h>
#include <rpworld.h>
#include "RenderWare/tool/anim/rtanim.h"
#include <rpuvanim.h>

RpUVAnimKeyFrame *RpUVAnimKeyFrameInit(const RtAnimAnimation *animation, RpUVAnimKeyFrame *keyFrame,
                                       RpUVAnimKeyFrame *prevFrame, RwReal time, const RwMatrix *matrix)
{
    keyFrame->prevFrame = prevFrame;
    keyFrame->time = time;

    if (animation->interpInfo->typeID == _rpUVAnimLinearInterpolatorInfo.typeID &&
        RpUVAnimLinearKeyFrameDataInitFromMatrix(&keyFrame->data.linear, matrix))
    {
    }
    else if (animation->interpInfo->typeID == _rpUVAnimParamInterpolatorInfo.typeID)
        RpUVAnimParamKeyFrameDataInitFromMatrix(&keyFrame->data.param, matrix);

    return NULL;
}

#ifdef NONMATCHING
/* RenderWare's compiler's frame: the game pushes ebx, ebp, esi and edi on entry and returns the first failed read's
 * NULL through an epilogue of its own, with the 0 left in eax; cl pushes ebx, ebp and edi only after the two early
 * returns and sends the loop's failures to a separate epilogue at the end. The SDK's stdkey.obj (48 build 9044) has
 * the game's bytes. */
RtAnimAnimation *RpUVAnimKeyFrameStreamRead(RwStream *stream, RtAnimAnimation *pAnimation)
{
    RwUInt32 version;
    RwInt32 i;
    RwInt32 temp;
    RpUVAnimKeyFrame *pFrames;
    _rpUVAnimCustomData *customData;

    if (!RwStreamReadInt32(stream, (RwInt32 *)&version, sizeof(RwInt32)))
        return NULL;

    customData = _rpUVAnimCustomDataStreamRead(stream);
    if (!customData)
        return NULL;

    pAnimation->customData = customData;

    pFrames = (RpUVAnimKeyFrame *)pAnimation->pFrames;
    for (i = 0; i < pAnimation->numFrames; i++)
    {
        /* the key frame's time and data, read as one block of reals */
        if (!RwStreamReadReal(stream, &pFrames[i].time, sizeof(RwReal) + sizeof(RpUVAnimKeyFrameData)))
            return NULL;

        if (!RwStreamReadInt32(stream, &temp, sizeof(RwInt32)))
            return NULL;

        /* the stream holds each frame's previous frame as an index */
        pFrames[i].prevFrame = &pFrames[temp];
    }

    return pAnimation;
}

/* RenderWare's compiler's frame: the game pushes ebx, ebp, esi and edi on entry and keeps pFrames in a stack slot of
 * an argument it has loaded (a 0x8 frame), where cl pushes ebp and esi after the first return and gives pFrames a slot
 * of its own (0xc). The SDK's stdkey.obj (48 build 9044) has the game's bytes. */
RwBool RpUVAnimKeyFrameStreamWrite(const RtAnimAnimation *pAnimation, RwStream *stream)
{
    RwUInt32 version = 0;
    RwInt32 i;
    RwInt32 temp;
    RpUVAnimKeyFrame *pFrames;

    if (!RwStreamWriteInt32(stream, (RwInt32 *)&version, sizeof(RwInt32)))
        return FALSE;

    if (!_rpUVAnimCustomDataStreamWrite((const _rpUVAnimCustomData *)pAnimation->customData, stream))
        return FALSE;

    pFrames = (RpUVAnimKeyFrame *)pAnimation->pFrames;
    for (i = 0; i < pAnimation->numFrames; i++)
    {
        if (!RwStreamWriteReal(stream, &pFrames[i].time, sizeof(RwReal) + sizeof(RpUVAnimKeyFrameData)))
            return FALSE;

        temp = pFrames[i].prevFrame - pFrames;
        if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
            return FALSE;
    }

    return TRUE;
}
#endif

RwInt32 RpUVAnimKeyFrameStreamGetSize(const RtAnimAnimation *animation)
{
    RwInt32 size;

    /* FAKEMATCH (#523): one expression, which cl folds into a single lea where the game adds the 4 first */
    size = _rpUVAnimCustomDataStreamGetSize((const _rpUVAnimCustomData *)animation->customData) + sizeof(RwInt32);
    size += animation->numFrames * (sizeof(RwReal) + sizeof(RpUVAnimKeyFrameData) + sizeof(RwInt32));

    return size;
}
