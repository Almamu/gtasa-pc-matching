#include <rwcore.h>
#include <rpworld.h>
#include "RenderWare/tool/anim/rtanim.h"
#include <rphanim.h>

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

/* RenderWare's (not in the SDK headers): rtquat.h's RtQuatNegateMacro negates the real part first */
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

#ifdef NONMATCHING
/* RenderWare's compiler's: it loads pIn2's x before pIn1's in the dot product's first term and sums the result's x
 * products the other way round; it tests bNearlyZeroTheta without setting a register to it, where cl sets eax to 0 or
 * 1 and tests that; and in RwIEEEACosfMacro's x > 0.5 branch it stores a copy of st(0) (fld st(0) / fstp) where cl
 * uses fst (#345's). The SDK's stdkey.obj (48 build 9044) has the game's bytes. */
void RpHAnimKeyFrameInterpolate(void *pVoidOut, void *pVoidIn1, void *pVoidIn2, RwReal time, void *customData)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimKeyFrame *pIn1 = (RpHAnimKeyFrame *)pVoidIn1;
    RpHAnimKeyFrame *pIn2 = (RpHAnimKeyFrame *)pVoidIn2;
    RwReal fAlpha;
    RwReal fCosTheta = (RwV3dDotProduct(&pIn1->q.imag, &pIn2->q.imag) + pIn1->q.real * pIn2->q.real);
    RwReal fBeta;
    RwBool bObtuseTheta;
    RwBool bNearlyZeroTheta;

    fAlpha = ((time - pIn1->time) / (pIn2->time - pIn1->time));

    RpV3dInterpolate(&pOut->t, &pIn1->t, fAlpha, &pIn2->t);

    bObtuseTheta = (fCosTheta < ((RwReal)0));

    if (bObtuseTheta)
    {
        fCosTheta = -fCosTheta;
        RtQuatNegate(&pIn2->q, &pIn2->q);
    }

    bNearlyZeroTheta = (fCosTheta >= (((RwReal)1) - ((RwReal)0.001)));

    fBeta = ((RwReal)1) - fAlpha;

    if (!bNearlyZeroTheta)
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
#endif

#ifdef NONMATCHING
/* RenderWare's compiler's: it tests bNearlyZeroTheta without setting a register to it, where cl sets eax to 0 or 1 and
 * tests that, and in RwIEEEACosfMacro's x > 0.5 branch it stores a copy of st(0) (fld st(0) / fstp) where cl uses fst
 * (#345's). Testing fCosTheta directly instead of the flag makes it worse (cl then reorders the dot product). The SDK's
 * stdkey.obj (48 build 9044) has the game's bytes. */
void RpHAnimKeyFrameBlend(void *pVoidOut, void *pVoidIn1, void *pVoidIn2, RwReal fAlpha)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimInterpFrame *pIn1 = (RpHAnimInterpFrame *)pVoidIn1;
    RpHAnimInterpFrame *pIn2 = (RpHAnimInterpFrame *)pVoidIn2;
    RwReal fBeta, fTheta;
    RwReal fCosTheta = (RwV3dDotProduct(&pIn1->q.imag, &pIn2->q.imag) + pIn1->q.real * pIn2->q.real);
    RwBool bObtuseTheta;
    RwBool bNearlyZeroTheta;

    RpV3dInterpolate(&pOut->t, &pIn1->t, fAlpha, &pIn2->t);

    bObtuseTheta = (fCosTheta < ((RwReal)0));

    if (bObtuseTheta)
    {
        fCosTheta = -fCosTheta;
        RtQuatNegate(&pIn2->q, &pIn2->q);
    }

    bNearlyZeroTheta = (fCosTheta >= (((RwReal)1) - ((RwReal)0.001)));

    fBeta = ((RwReal)1) - fAlpha;

    if (!bNearlyZeroTheta)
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
#endif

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

#ifdef NONMATCHING
/* RenderWare's compiler's frame: the game keeps temp in stream's argument slot (with stream in ebx), where cl gives it
 * a slot of its own (push ecx). The SDK's stdkey.obj (48 build 9044) has the game's bytes. */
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
#endif

RwInt32 RpHAnimKeyFrameStreamGetSize(const RtAnimAnimation *animation)
{
    return animation->numFrames * (sizeof(RwReal) * 8 + sizeof(RwInt32));
}

#ifdef NONMATCHING
/* RenderWare's compiler's operand order: in RtQuatReciprocalMacro's scale the game loads each component and multiplies
 * by the scale on the x87 stack (fld [ecx + 8] / fmul st, st(1)), cl the other way round (fld st(0) / fmul [ecx + 8]),
 * as in #431; and in RwV3dSub it loads pAnimFrame's t first (fld / fsub), cl pStartFrame's (fld / fsubr). The SDK's
 * stdkey.obj (48 build 9044) has the game's bytes. */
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
#endif

#ifdef NONMATCHING
/* RenderWare's compiler's operand order: in RtQuatMultiplyMacro's last RwV3dIncrementScaledMacro the game loads the
 * scale (pIn2's real) before pIn1's x and y, cl after, as in #431. The SDK's stdkey.obj (48 build 9044) has the
 * game's bytes. */
void RpHAnimKeyFrameAdd(void *pVoidOut, void *pVoidIn1, void *pVoidIn2)
{
    RpHAnimInterpFrame *pOut = (RpHAnimInterpFrame *)pVoidOut;
    RpHAnimInterpFrame *pIn1 = (RpHAnimInterpFrame *)pVoidIn1;
    RpHAnimInterpFrame *pIn2 = (RpHAnimInterpFrame *)pVoidIn2;

    RtQuatMultiply(&pOut->q, &pIn1->q, &pIn2->q);

    RwV3dAdd(&pOut->t, &pIn1->t, &pIn2->t);
}
#endif
