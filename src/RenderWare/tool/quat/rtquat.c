#include <math.h>

#include <rwcore.h>
#include <rpcriter.h>
#include <rtquat.h>

/* The quaternion toolkit (the SDK's tool/quat/rtquat.obj in rtquat.lib, which has the game's bytes). Its functions
   were filed under rtbmp's chunk (#355). */

/* RenderWare's release RWERROR (rpdbgerr.h, which needs an rpplugin.h the SDK doesn't ship), with the toolkit's ID */
#define rwPLUGIN_ID rwID_QUATPLUGIN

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

typedef RtQuat *(*RwQuatFromDiagDomMatrixFunc)(RtQuat *const, const RwMatrix *const);

#ifdef NONMATCHING
static RtQuat *QuatFromPositiveDiagMatrix(RtQuat *const qpQuat, const RwMatrix *const mpMatrix, RwReal rTR)
{
    RwReal rS;

    rS = _rwSqrt(rTR + ((RwReal)1));

    qpQuat->real = rS * ((RwReal)0.5);
    rS = ((RwReal)0.5) / rS;
    qpQuat->imag.x = rS * (mpMatrix->up.z - mpMatrix->at.y);
    qpQuat->imag.y = rS * (mpMatrix->at.x - mpMatrix->right.z);
    qpQuat->imag.z = rS * (mpMatrix->right.y - mpMatrix->up.x);

    return qpQuat;
}
#endif

/* RtQuatConvertFromMatrix, their only caller, is a draft: they're external in the matching build, or cl would drop them
 * (docs/symptoms/*a-static-only-drafts-call-is-dropped*). The original has them static. */
#ifdef NONMATCHING
static
#endif
RtQuat *QuatFromXDiagDomMatrix(RtQuat *const qpQuat, const RwMatrix *const mpMatrix)
{
    RwReal rS;

    rS = mpMatrix->right.x - (mpMatrix->up.y + mpMatrix->at.z) + ((RwReal)1);

    rS = _rwSqrt(rS);

    qpQuat->imag.x = rS * ((RwReal)0.5);
    rS = ((RwReal)0.5) / rS;
    qpQuat->real = rS * (mpMatrix->up.z - mpMatrix->at.y);
    qpQuat->imag.y = rS * (mpMatrix->right.y + mpMatrix->up.x);
    qpQuat->imag.z = rS * (mpMatrix->right.z + mpMatrix->at.x);

    return qpQuat;
}

#ifdef NONMATCHING
static
#endif
RtQuat *QuatFromYDiagDomMatrix(RtQuat *const qpQuat, const RwMatrix *const mpMatrix)
{
    RwReal rS;

    rS = mpMatrix->up.y - (mpMatrix->at.z + mpMatrix->right.x) + ((RwReal)1);

    rS = _rwSqrt(rS);

    qpQuat->imag.y = rS * ((RwReal)0.5);
    rS = ((RwReal)0.5) / rS;
    qpQuat->real = rS * (mpMatrix->at.x - mpMatrix->right.z);
    qpQuat->imag.z = rS * (mpMatrix->up.z + mpMatrix->at.y);
    qpQuat->imag.x = rS * (mpMatrix->up.x + mpMatrix->right.y);

    return qpQuat;
}

#ifdef NONMATCHING
static
#endif
RtQuat *QuatFromZDiagDomMatrix(RtQuat *const qpQuat, const RwMatrix *const mpMatrix)
{
    RwReal rS;

    rS = mpMatrix->at.z - (mpMatrix->right.x + mpMatrix->up.y) + ((RwReal)1);

    rS = _rwSqrt(rS);

    qpQuat->imag.z = rS * ((RwReal)0.5);
    rS = ((RwReal)0.5) / rS;
    qpQuat->real = rS * (mpMatrix->right.y - mpMatrix->up.x);
    qpQuat->imag.x = rS * (mpMatrix->at.x + mpMatrix->right.z);
    qpQuat->imag.y = rS * (mpMatrix->at.y + mpMatrix->up.z);

    return qpQuat;
}

#ifdef NONMATCHING
/* Not matching: only where ebx is saved differs. The SDK's rtquat.obj (48 build 9044) has the game's bytes, which push
 * ebx with esi and edi on entry; cl 13 pushes it only once both pointers are known not to be NULL, and pops it first
 * (docs/symptoms/*renderwares-compiler-saves-registers-and-returns-differently*). */
RwBool RtQuatConvertFromMatrix(RtQuat *const qpQuat, const RwMatrix *const mpMatrix)
{
    RwBool result;

    result = ((NULL != qpQuat) && (NULL != mpMatrix));

    if (result)
    {
        const RwReal rTR = mpMatrix->right.x + mpMatrix->up.y + mpMatrix->at.z;

        if (rTR > ((RwReal)0))
        {
            QuatFromPositiveDiagMatrix(qpQuat, mpMatrix, rTR);
        }
        else
        {
            const RwQuatFromDiagDomMatrixFunc QuatFromDiagDomMatrixFunc =
                (mpMatrix->right.x > mpMatrix->up.y)
                    ? ((mpMatrix->right.x > mpMatrix->at.z) ? QuatFromXDiagDomMatrix : QuatFromZDiagDomMatrix)
                    : ((mpMatrix->up.y > mpMatrix->at.z) ? QuatFromYDiagDomMatrix : QuatFromZDiagDomMatrix);

            QuatFromDiagDomMatrixFunc(qpQuat, mpMatrix);
        }
    }

    return result;
}

static RtQuat *QuatRotate(RtQuat *quat, const RwV3d *axis, RwReal angle)
{
    /* angle is in degrees; the quaternion holds half of it */
    const RwReal radians = angle * (rwPI / ((RwReal)360));

    const RwReal sin_radians = sin(radians);

    quat->real = cos(radians);

    RwV3dNormalize(&quat->imag, axis);
    RwV3dScale(&quat->imag, &quat->imag, sin_radians);

    return quat;
}

/* Not matching: the SDK's compiler loads the non-shared operand first in RwV3dScale's products (`fld imag.y` /
 * `fmul sin`, where cl 13 has `fld sin` / `fmul imag.y`), and keeps sin_radians 8 bytes higher in the frame
 * (#431's float operand order). */
RtQuat *RtQuatRotate(RtQuat *quat, const RwV3d *axis, RwReal angle, RwOpCombineType combineOp)
{
    if ((NULL != quat) && (NULL != axis))
    {
        switch (combineOp)
        {
        case rwCOMBINEREPLACE:
            QuatRotate(quat, axis, angle);
            break;
        case rwCOMBINEPRECONCAT:
        {
            RtQuat compose;
            RtQuat source;

            source = *quat;
            QuatRotate(&compose, axis, angle);
            RtQuatMultiplyMacro(quat, &source, &compose);
            break;
        }
        case rwCOMBINEPOSTCONCAT:
        {
            RtQuat compose;
            RtQuat source;

            source = *quat;
            QuatRotate(&compose, axis, angle);
            RtQuatMultiplyMacro(quat, &compose, &source);
            break;
        }
        default:
            RWERROR((E_RW_BADPARAM, "Invalid combination type"));
            quat = (RtQuat *)NULL;
            break;
        }
    }
    else
    {
        RWERROR((E_RW_NULLP));
        quat = (RtQuat *)NULL;
    }

    return quat;
}

/* Not matching: the SDK's compiler keeps _rwSqrt's result and factor in other places (a stack slot where cl 13 keeps
 * the x87 stack, and the other way round) and loads its products' operands in the other order (#431's float operand
 * order). */
const RtQuat *RtQuatQueryRotate(const RtQuat *quat, RwV3d *unitAxis, RwReal *angle)
{
    if ((NULL != quat) && (NULL != unitAxis) && (NULL != angle))
    {
        RwReal R_sin_half_theta;
        RwReal factor;
        RwReal radians;

        R_sin_half_theta = RwV3dDotProduct(&quat->imag, &quat->imag);

        R_sin_half_theta = _rwSqrt(R_sin_half_theta);

        factor = (R_sin_half_theta > ((RwReal)0)) ? (((RwReal)1) / R_sin_half_theta) : ((RwReal)0);

        radians = atan2(R_sin_half_theta, quat->real);

        if (radians > (rwPI / ((RwReal)2)))
        {
            const RwReal invert = -factor;

            RwV3dScale(unitAxis, &quat->imag, invert);
            radians = rwPI - radians;
        }
        else
        {
            RwV3dScale(unitAxis, &quat->imag, factor);
        }

        *angle = radians * (((RwReal)360) / rwPI);
    }
    else
    {
        RWERROR((E_RW_NULLP));
        quat = (const RtQuat *)NULL;
    }

    return quat;
}

/* Not matching: cl 13 unrolls the loop (0x44e bytes against 0x160), and the SDK's compiler loads its products'
 * operands in the other order (#431's float operand order). */
RwV3d *RtQuatTransformVectors(RwV3d *vectorsOut, const RwV3d *vectorsIn, const RwInt32 numPoints, const RtQuat *quat)
{
    RwV3d *target = vectorsOut;
    const RwV3d *source = vectorsIn;

    {
        const RwReal CosTwoTheta = quat->real * quat->real - RwV3dDotProduct(&quat->imag, &quat->imag);
        RwV3d TwoSinThetaAxis;
        RwV3d SinTwoThetaAxis;
        RwInt32 i;

        RwV3dAdd(&TwoSinThetaAxis, &quat->imag, &quat->imag);
        RwV3dScale(&SinTwoThetaAxis, &TwoSinThetaAxis, quat->real);

        for (i = 0; i < numPoints; i++)
        {
            RwV3d temp;
            const RwReal dot = RwV3dDotProduct(&TwoSinThetaAxis, source);

            RwV3dCrossProduct(&temp, &SinTwoThetaAxis, source);

            *target = temp;
            RwV3dIncrementScaled(target, &quat->imag, dot);
            RwV3dIncrementScaled(target, source, CosTwoTheta);

            target++;
            source++;
        }
    }

    return vectorsOut;
}
#endif

RwReal RtQuatModulus(RtQuat *q)
{
    RwReal result;

    RtQuatModulusMacro(result, q);

    return result;
}
