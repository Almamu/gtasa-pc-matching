#include <math.h>

#include <rwcore.h>
#include <rpcriter.h>
#include <rtquat.h>
#include <rtslerp.h>

/* The slerp toolkit (the SDK's tool/slerp/rtslerp.obj in rtslerp.lib, which has the game's bytes). Its seven functions
   were filed under rtbmp's chunk (#355) as sub_7ebd50 to sub_7ec5e0: rtslerp.obj's functions have the same sizes in the
   same order, and Android's rtslerp.cpp has the same seven in that order, which gives them their names. */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the toolkit's ID */
#define rwPLUGIN_ID rwID_SLERPPLUGIN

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

RtSlerp *RtSlerpCreate(RwInt32 nMatRefMask)
{
    RtSlerp *spSlerp;

    spSlerp = (RtSlerp *)RwMalloc(sizeof(RtSlerp), rwID_SLERPPLUGIN | rwMEMHINTDUR_EVENT);
    if (!spSlerp)
    {
        RWERROR((E_RW_NOMEM, sizeof(RtSlerp)));
        return (RtSlerp *)NULL;
    }

    spSlerp->matRefMask = nMatRefMask;

    if (spSlerp->matRefMask & rtSLERPREFSTARTMAT)
    {
        spSlerp->startMat = (RwMatrix *)NULL;
    }
    else
    {
        spSlerp->startMat = RwMatrixCreate();
    }

    if (spSlerp->matRefMask & rtSLERPREFENDMAT)
    {
        spSlerp->endMat = (RwMatrix *)NULL;
    }
    else
    {
        spSlerp->endMat = RwMatrixCreate();
    }

    return spSlerp;
}

RtSlerp *RtSlerpInitialize(RtSlerp *spSlerp, RwMatrix *mpMat1, RwMatrix *mpMat2)
{
    RwV3d vCentre;
    RwMatrix mScratch;

    RwMatrixSetIdentityMacro(&mScratch);

    if (spSlerp->matRefMask & rtSLERPREFSTARTMAT)
    {
        spSlerp->startMat = mpMat1;
    }
    else
    {
        RwMatrixCopy(spSlerp->startMat, mpMat1);
    }

    if (spSlerp->matRefMask & rtSLERPREFENDMAT)
    {
        spSlerp->endMat = mpMat2;
    }
    else
    {
        RwMatrixCopy(spSlerp->endMat, mpMat2);
    }

    RwMatrixInvert(&mScratch, spSlerp->startMat);
    RwMatrixTransform(&mScratch, spSlerp->endMat, rwCOMBINEPOSTCONCAT);

    RwMatrixQueryRotate(&mScratch, &spSlerp->axis, &spSlerp->angle, &vCentre);

    /* rotations under 2 degrees interpolate the matrices linearly */
    spSlerp->useLerp = (spSlerp->angle < ((RwReal)2));

    return spSlerp;
}

void RtSlerpDestroy(RtSlerp *spSlerp)
{
    if (!(spSlerp->matRefMask & rtSLERPREFSTARTMAT))
    {
        RwMatrixDestroy(spSlerp->startMat);
    }
    if (!(spSlerp->matRefMask & rtSLERPREFENDMAT))
    {
        RwMatrixDestroy(spSlerp->endMat);
    }

    RwFree(spSlerp);
}

#ifdef NONMATCHING
/* Not matching: the SDK's rtslerp.obj (48 build 9044) has the game's bytes, which push ebx on entry and return straight
 * after the first copy, where cl 13 pushes ebx only in the interpolating branches and jumps to a copy shared by both
 * ends (docs/symptoms/*renderwares-compiler-saves-registers-and-returns-differently*). */
RwMatrix *RtSlerpGetMatrix(RtSlerp *spSlerp, RwMatrix *mpResultMat, RwReal nDelta)
{
    if (nDelta <= ((RwReal)0))
    {
        if (mpResultMat != spSlerp->startMat)
        {
            RwMatrixCopy(mpResultMat, spSlerp->startMat);
        }
    }
    else if (nDelta >= ((RwReal)1))
    {
        if (mpResultMat != spSlerp->endMat)
        {
            RwMatrixCopy(mpResultMat, spSlerp->endMat);
        }
    }
    else if (spSlerp->useLerp)
    {
        RwMatrix mLerpMat;

        RwV3dSub(&mLerpMat.right, &spSlerp->endMat->right, &spSlerp->startMat->right);
        RwV3dSub(&mLerpMat.up, &spSlerp->endMat->up, &spSlerp->startMat->up);
        RwV3dSub(&mLerpMat.at, &spSlerp->endMat->at, &spSlerp->startMat->at);
        RwV3dSub(&mLerpMat.pos, &spSlerp->endMat->pos, &spSlerp->startMat->pos);

        RwV3dScale(&mLerpMat.right, &mLerpMat.right, nDelta);
        RwV3dScale(&mLerpMat.up, &mLerpMat.up, nDelta);
        RwV3dScale(&mLerpMat.at, &mLerpMat.at, nDelta);
        RwV3dScale(&mLerpMat.pos, &mLerpMat.pos, nDelta);

        RwV3dAdd(&mpResultMat->right, &spSlerp->startMat->right, &mLerpMat.right);
        RwV3dAdd(&mpResultMat->up, &spSlerp->startMat->up, &mLerpMat.up);
        RwV3dAdd(&mpResultMat->at, &spSlerp->startMat->at, &mLerpMat.at);
        RwV3dAdd(&mpResultMat->pos, &spSlerp->startMat->pos, &mLerpMat.pos);

        RwV3dNormalize(&mpResultMat->right, &mpResultMat->right);
        RwV3dNormalize(&mpResultMat->up, &mpResultMat->up);
        RwV3dNormalize(&mpResultMat->at, &mpResultMat->at);
    }
    else
    {
        RwV3d vStartPos;
        RwV3d vEndPos;

        vStartPos = spSlerp->startMat->pos;
        vEndPos = spSlerp->endMat->pos;

        RwMatrixCopy(mpResultMat, spSlerp->startMat);
        mpResultMat->pos.x = ((RwReal)0);
        mpResultMat->pos.y = ((RwReal)0);
        mpResultMat->pos.z = ((RwReal)0);

        RwMatrixRotate(mpResultMat, &spSlerp->axis, spSlerp->angle * nDelta, rwCOMBINEPOSTCONCAT);

        RwV3dSub(&vEndPos, &vEndPos, &vStartPos);
        RwV3dScale(&vEndPos, &vEndPos, nDelta);
        RwV3dAdd(&mpResultMat->pos, &vStartPos, &vEndPos);
    }

    return mpResultMat;
}
#endif

RtSlerp *RtSlerpSetLerp(RtSlerp *spSlerp, RwBool useLerp)
{
    spSlerp->useLerp = useLerp;

    return spSlerp;
}

#ifdef NONMATCHING
/* Not matching: the SDK's compiler keeps the acos and sine polynomials' terms in another order (RwIEEEACosfMacro's and
 * RwSinMinusPiToPiMacro's constants are added and subtracted in a different sequence, and its _rwSqrt result is copied
 * before it's stored), and sets nearlyZeroOm's 0 before the test where cl 13 sets it after. The rest is the same.
 * The clamp to 1 is written `cosOm > 1`, not Android's RwRealMin2(cosOm, 1): the original compares that way round. */
void RtQuatSetupSlerpCache(RtQuat *qpFrom, RtQuat *qpTo, RtQuatSlerpCache *sCache)
{
    RwReal cosOm;
    RwBool obtuseOm;

    sCache->raFrom = *qpFrom;

    cosOm = RwV3dDotProduct(&qpFrom->imag, &qpTo->imag) + qpFrom->real * qpTo->real;

    obtuseOm = (cosOm < ((RwReal)0));

    if (obtuseOm)
    {
        cosOm = (cosOm < ((RwReal)-1)) ? ((RwReal)1) : -cosOm;
        RtQuatNegateMacro(&sCache->raTo, qpTo);
    }
    else
    {
        cosOm = (cosOm > ((RwReal)1)) ? ((RwReal)1) : cosOm;
        sCache->raTo = *qpTo;
    }

    RwIEEEACosfMacro(sCache->omega, cosOm);

    sCache->nearlyZeroOm = (cosOm >= ((RwReal)0.99999));

    if (!sCache->nearlyZeroOm)
    {
        const RwReal omega = sCache->omega;
        RwReal cosecOm;

        RwSinMinusPiToPiMacro(cosecOm, omega);
        cosecOm = ((RwReal)1) / cosecOm;

        RtQuatScaleMacro(&sCache->raFrom, &sCache->raFrom, cosecOm);
        RtQuatScaleMacro(&sCache->raTo, &sCache->raTo, cosecOm);
    }
}

/* Not matching: the SDK's compiler loads qpTo before making its frame and starts the dot product with x, where cl 13
 * starts it with y (as it does, like the original, in RtQuatSetupSlerpCache). The rest is the same. */
void RtQuatSetupSlerpArgandCache(RtQuat *qpFrom, RtQuat *qpTo, RtQuatSlerpArgandCache *sArgandCache)
{
    RwReal cosOm;
    RwBool obtuseOm;
    RtQuat raTo;

    cosOm = RwV3dDotProduct(&qpFrom->imag, &qpTo->imag) + qpFrom->real * qpTo->real;

    obtuseOm = (cosOm < ((RwReal)0));

    if (obtuseOm)
    {
        RtQuatNegateMacro(&raTo, qpTo);
    }
    else
    {
        raTo = *qpTo;
    }

    RtQuatUnitLogMacro(&sArgandCache->logTo, &raTo);
    RtQuatUnitLogMacro(&sArgandCache->logBase, qpFrom);
    RtQuatSubMacro(&sArgandCache->logBase, &sArgandCache->logTo, &sArgandCache->logBase);
}
#endif
