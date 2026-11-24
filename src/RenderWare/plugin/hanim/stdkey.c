#include <rwcore.h>
#include <rpworld.h>
#include "RenderWare/tool/anim/rtanim.h"
#include <rphanim.h>

/* The file's RCS id, which the exe holds with these bytes */
static const char rcsid[] = "@@@@(#)$Id: //RenderWare/RW36Active/rwsdk/plugin/hanim/stdkey.c#1 $";

/* The standard key frame scheme of the animation plugin: the SDK's plugin/hanim/stdkey.obj in rphanim.lib, which has the
   game's bytes for all eight functions (filed under rphanim.cpp's chunk, #349). */

/* RenderWare's (bamath.h's, not in the SDK headers): one over RwSinMinusPiToPiMacro */
#define RwCosecMinusPiToPiMacro(result, x)                                                                    \
    {                                                                                                         \
        const float z = (x) * (x);                                                                            \
        const float r = (_RW_S2 + z * (_RW_S3 + z * (_RW_S4 + z * (_RW_S5 + z * _RW_S6))));                  \
        const float v = z * (x);                                                                              \
        (result) = ((RwReal)1) / ((x) + v * (_RW_S1 + z * r));                                                \
    }

/* FAKEMATCH (#4061): a variant of rtquat.h's RtQuatNegate (Android's stdkey_hanim.cpp has the same one). rtquat.h's
   (through rphanim.h) negates the real part first, which gives VC6 other code in RpHAnimKeyFrameInterpolate and
   RpHAnimKeyFrameBlend (8 bytes each); the SDK object negates the imaginary part first, so the file redefines it in
   that order */
#define RtQuatNegate(o, i)                                                                                    \
    {                                                                                                         \
        (o)->imag.x = -(i)->imag.x;                                                                           \
        (o)->imag.y = -(i)->imag.y;                                                                           \
        (o)->imag.z = -(i)->imag.z;                                                                           \
        (o)->real = -(i)->real;                                                                               \
    }

void RpHAnimKeyFrameApply(void *pMatrix, void *pVoidIFrame)
{
    RpHAnimInterpFrame *iFrame = (RpHAnimInterpFrame *)pVoidIFrame;

    RtQuatUnitConvertToMatrix(&iFrame->q, (RwMatrix *)pMatrix);
    ((RwMatrix *)pMatrix)->pos.x = iFrame->t.x;
    ((RwMatrix *)pMatrix)->pos.y = iFrame->t.y;
    ((RwMatrix *)pMatrix)->pos.z = iFrame->t.z;
}

void RpHAnimKeyFrameInterpolate(void *pVoidOut, void *pVoidIn1, void *pVoidIn2, RwReal time, void *customData)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimKeyFrame *pIn1 = (RpHAnimKeyFrame *)pVoidIn1;
    RpHAnimKeyFrame *pIn2 = (RpHAnimKeyFrame *)pVoidIn2;
    RwReal fAlpha;
    RwReal fCosTheta = (RwV3dDotProduct(&pIn1->q.imag, &pIn2->q.imag) + (pIn1->q.real * pIn2->q.real));
    RwReal fBeta;
    RwBool bObtuseTheta;

    fAlpha = ((time - pIn1->time) / (pIn2->time - pIn1->time));

    RpV3dInterpolate(&pOut->t, &pIn1->t, fAlpha, &pIn2->t);

    bObtuseTheta = (fCosTheta < ((RwReal)0));

    if (bObtuseTheta)
    {
        fCosTheta = -fCosTheta;
        RtQuatNegate(&pIn2->q, &pIn2->q);
    }

    fBeta = ((RwReal)1) - fAlpha;

    if (!(fCosTheta >= (((RwReal)1) - ((RwReal)0.001))))
    {
        RwReal fTheta;
        RwReal fCosecTheta;

        RwIEEEACosfMacro(fTheta, fCosTheta);
        RwCosecMinusPiToPiMacro(fCosecTheta, fTheta);

        fBeta *= fTheta;
        RwSinMinusPiToPiMacro(fBeta, fBeta);
        fBeta *= fCosecTheta;

        fAlpha *= fTheta;
        RwSinMinusPiToPiMacro(fAlpha, fAlpha);
        fAlpha *= fCosecTheta;
    }

    pOut->q.imag.x = fBeta * pIn1->q.imag.x + fAlpha * pIn2->q.imag.x;
    pOut->q.imag.y = fBeta * pIn1->q.imag.y + fAlpha * pIn2->q.imag.y;
    pOut->q.imag.z = fBeta * pIn1->q.imag.z + fAlpha * pIn2->q.imag.z;
    pOut->q.real = fBeta * pIn1->q.real + fAlpha * pIn2->q.real;
}

void RpHAnimKeyFrameBlend(void *pVoidOut, void *pVoidIn1, void *pVoidIn2, RwReal fAlpha)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimInterpFrame *pIn1 = (RpHAnimInterpFrame *)pVoidIn1;
    RpHAnimInterpFrame *pIn2 = (RpHAnimInterpFrame *)pVoidIn2;
    RwReal fBeta, fTheta;
    RwReal fCosTheta = (RwV3dDotProduct(&pIn1->q.imag, &pIn2->q.imag) + pIn1->q.real * pIn2->q.real);
    RwBool bObtuseTheta;

    RpV3dInterpolate(&pOut->t, &pIn1->t, fAlpha, &pIn2->t);

    bObtuseTheta = (fCosTheta < ((RwReal)0));

    if (bObtuseTheta)
    {
        fCosTheta = -fCosTheta;
        RtQuatNegate(&pIn2->q, &pIn2->q);
    }

    fBeta = ((RwReal)1) - fAlpha;

    if (!(fCosTheta >= (((RwReal)1) - ((RwReal)0.001))))
    {
        RwReal fCosecTheta;

        RwIEEEACosfMacro(fTheta, fCosTheta);
        RwCosecMinusPiToPiMacro(fCosecTheta, fTheta);

        fBeta *= fTheta;
        RwSinMinusPiToPiMacro(fBeta, fBeta);
        fBeta *= fCosecTheta;

        fAlpha *= fTheta;
        RwSinMinusPiToPiMacro(fAlpha, fAlpha);
        fAlpha *= fCosecTheta;
    }

    pOut->q.imag.x = fBeta * pIn1->q.imag.x + fAlpha * pIn2->q.imag.x;
    pOut->q.imag.y = fBeta * pIn1->q.imag.y + fAlpha * pIn2->q.imag.y;
    pOut->q.imag.z = fBeta * pIn1->q.imag.z + fAlpha * pIn2->q.imag.z;
    pOut->q.real = fBeta * pIn1->q.real + fAlpha * pIn2->q.real;
}

RtAnimAnimation *RpHAnimKeyFrameStreamRead(RwStream *stream, RtAnimAnimation *pAnimation)
{
    RwInt32 i;
    RwInt32 temp;
    RpHAnimKeyFrame *pFrames;

    pFrames = (RpHAnimKeyFrame *)pAnimation->pFrames;

    for (i = 0; i < pAnimation->numFrames; i++)
    {
        if (!RwStreamReadReal(stream, (RwReal *)&pFrames[i].time, sizeof(RwReal) * 8))
            return NULL;

        if (!RwStreamReadInt32(stream, &temp, sizeof(RwInt32)))
            return NULL;

        pFrames[i].prevFrame = &pFrames[temp / sizeof(RpHAnimKeyFrame)];
    }

    return pAnimation;
}

RwBool RpHAnimKeyFrameStreamWrite(const RtAnimAnimation *pAnimation, RwStream *stream)
{
    RwInt32 i;
    RpHAnimKeyFrame *pFrames;

    pFrames = (RpHAnimKeyFrame *)pAnimation->pFrames;

    for (i = 0; i < pAnimation->numFrames; i++)
    {
        RwInt32 temp;

        if (!RwStreamWriteReal(stream, (RwReal *)&pFrames[i].time, sizeof(RwReal) * 8))
            return FALSE;

        temp = (RwUInt32)pFrames[i].prevFrame - (RwUInt32)pFrames;

        if (!RwStreamWriteInt32(stream, &temp, sizeof(RwInt32)))
            return FALSE;
    }

    return TRUE;
}

RwInt32 RpHAnimKeyFrameStreamGetSize(const RtAnimAnimation *animation)
{
    return animation->numFrames * (sizeof(RwReal) * 8 + sizeof(RwInt32));
}

void RpHAnimKeyFrameMulRecip(void *pVoidFrame, void *pVoidStart)
{
    RpHAnimKeyFrame *pAnimFrame = (RpHAnimKeyFrame *)pVoidFrame;
    RpHAnimKeyFrame *pStartFrame = (RpHAnimKeyFrame *)pVoidStart;
    RtQuat qInverse, qFrame;

    RtQuatReciprocal(&qInverse, &pStartFrame->q);

    qFrame = pAnimFrame->q;
    RtQuatMultiply(&pAnimFrame->q, &qInverse, &qFrame);

    RwV3dSub(&pAnimFrame->t, &pAnimFrame->t, &pStartFrame->t);
}

void RpHAnimKeyFrameAdd(void *pVoidOut, void *pVoidIn1, void *pVoidIn2)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimInterpFrame *pIn1 = (RpHAnimInterpFrame *)pVoidIn1;
    RpHAnimInterpFrame *pIn2 = (RpHAnimInterpFrame *)pVoidIn2;

    RtQuatMultiply(&pOut->q, &pIn1->q, &pIn2->q);

    RwV3dAdd(&pOut->t, &pIn1->t, &pIn2->t);
}
