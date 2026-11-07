#include "BoneNode.h"
#include "../Animation/RpAnimBlend.h"
#include "../Maths/Maths.h"
#include <rtslerp.h>
#include <math.h>

#define RADTODEG(x) (((x) * 180.0f) / PI)
#define DEGTORAD(x) (((x) * PI) / 180.0f)

BoneNode_c::BoneNode_c()
{
}

BoneNode_c::~BoneNode_c()
{
}

void BoneNode_c::AddChild(BoneNode_c *pChildBoneNode)
{
    pChildBoneNode->m_parent = this;
    m_childList.AddItem(pChildBoneNode);
}

void BoneNode_c::GetLimits(int32 axis, float *min, float *max)
{
    if (axis == 0)
    {
        *min = m_minLimit.x;
        *max = m_maxLimit.x;
    }
    else if (axis == 1)
    {
        *min = m_minLimit.y;
        *max = m_maxLimit.y;
    }
    else if (axis == 2)
    {
        *min = m_minLimit.z;
        *max = m_maxLimit.z;
    }
}

void BoneNode_c::SetLimits(int32 axis, float min, float max)
{
    if (axis == 0)
    {
        m_minLimit.x = min;
        m_maxLimit.x = max;
    }
    else if (axis == 1)
    {
        m_minLimit.y = min;
        m_maxLimit.y = max;
    }
    else if (axis == 2)
    {
        m_minLimit.z = min;
        m_maxLimit.z = max;
    }
}

float BoneNode_c::GetSpeed()
{
    return m_speed;
}

void BoneNode_c::SetSpeed(float speed)
{
    m_speed = speed;
}

void BoneNode_c::CalcWldMat(RwMatrix *pParentMat)
{
    RwMatrix thisMat;

    RtQuatConvertToMatrix(&m_keyFrameQuat, &thisMat);
    thisMat.pos = m_keyFrameTrans;
    RwMatrixMultiply(&m_wldMat, &thisMat, pParentMat);

    BoneNode_c *pChildNode = (BoneNode_c *)m_childList.GetHead();
    while (pChildNode)
    {
        pChildNode->CalcWldMat(&m_wldMat);
        pChildNode = (BoneNode_c *)m_childList.GetNext(pChildNode);
    }
}

void BoneNode_c::BlendKeyframe(float blend)
{
    if (blend >= 1.0)
    {
        m_pAnimKeyFrame->q = m_keyFrameQuat;
    }
    else if (blend > 0.0f)
    {
        RtQuat q1 = m_pAnimKeyFrame->q;
        RtQuat q2 = m_keyFrameQuat;
        RtQuatSlerpCache slerpCache;

        RtQuatSetupSlerpCache(&q1, &q2, &slerpCache);
        RtQuatSlerp(&m_pAnimKeyFrame->q, &q1, &q2, blend, &slerpCache);
    }
}

int32 BoneNode_c::GetIdFromBoneTag(int32 boneTag)
{
    for (int32 i = 0; i < 32; i++)
    {
        if (boneTag == BoneNodeManager_c::ms_boneInfos[i].boneTag)
            return i;
    }

    return -1;
}

#ifdef NONMATCHING
// the frame and everything else agree, but the first half of the matrix: the original has fld real; fmul imag.x in 2 * w * x,
// and this gets fld imag.x; fmul real, however it's written, or the terms swapped with brackets. The degenerate branch's two
// halves come out in the other order too
void BoneNode_c::QuatToEuler(RtQuat *quat, RwV3d *euler)
{
    float matrix[3][3];
    float cy, sy, oneOverCy;

    float yy = 2.0f * quat->imag.y * quat->imag.y;

    matrix[0][0] = 1.0f - yy - 2.0f * quat->imag.z * quat->imag.z;

    float zw = 2.0f * quat->imag.z * quat->real;
    float xy = 2.0f * quat->imag.x * quat->imag.y;

    matrix[1][0] = zw + xy;
    matrix[2][0] = 2.0f * quat->imag.z * quat->imag.x - 2.0f * quat->real * quat->imag.y;

    float yz = 2.0f * quat->imag.z * quat->imag.y;
    float wx = 2.0f * (quat->real * quat->imag.x);

    matrix[2][1] = yz + wx;
    matrix[2][2] = 1.0f - 2.0f * quat->imag.x * quat->imag.x - yy;

    sy = -matrix[2][0];
    cy = sqrtf(1.0f - sy * sy);
    euler->y = RADTODEG(atan2f(sy, cy));

    if (sy != 1.0f && sy != -1.0f)
    {
        oneOverCy = 1.0f / cy;
        euler->x = RADTODEG(atan2f(matrix[2][1] * oneOverCy, matrix[2][2] * oneOverCy));
        euler->z = RADTODEG(atan2f(matrix[1][0] * oneOverCy, matrix[0][0] * oneOverCy));
    }
    else
    {
        float cx = 1.0f - 2.0f * quat->imag.x * quat->imag.x - 2.0f * quat->imag.z * quat->imag.z;
        float sx = -(2.0f * quat->imag.y * quat->imag.z - 2.0f * quat->real * quat->imag.x);
        euler->x = RADTODEG(atan2f(sx, cx));
        euler->z = RADTODEG(atan2(0.0, 1.0));
    }
}

#endif

#ifdef NONMATCHING
// the last few lines: the original holds oneOverMag in a stack slot and pops the magnitude, and this keeps it in a register
void BoneNode_c::EulerToQuat(RwV3d *euler, RtQuat *quat)
{
    float rx, ry, rz;
    float tx, ty, tz;
    float cx, cy, cz;
    float sx, sy, sz;
    float cc, cs, sc, ss;
    float magnitude;

    rx = DEGTORAD(euler->x);
    ry = DEGTORAD(euler->y);
    rz = DEGTORAD(euler->z);

    tx = rx * 0.5f;
    ty = ry * 0.5f;
    tz = rz * 0.5f;

    cx = CMaths::Cos(tx);
    cy = CMaths::Cos(ty);
    cz = CMaths::Cos(tz);
    sx = CMaths::Sin(tx);
    sy = CMaths::Sin(ty);
    sz = CMaths::Sin(tz);

    cc = cx * cz;
    cs = cx * sz;
    sc = cz * sx;
    ss = sx * sz;

    float qx = cy * sc - sy * cs;
    float qy = cc * sy + cy * ss;
    float qz = cy * cs - sy * sc;
    float qw = cy * cc + sy * ss;

    magnitude = qx * qx + qy * qy + qz * qz + qw * qw;
    float oneOverMag = 1.0f / magnitude;

    quat->imag.x = qx * oneOverMag;
    quat->imag.y = qy * oneOverMag;
    quat->imag.z = qz * oneOverMag;
    quat->real = qw * oneOverMag;
}
#endif

BoneNodeManager_c::BoneNodeManager_c()
{
}

BoneNodeManager_c::~BoneNodeManager_c()
{
}

bool8 BoneNodeManager_c::Init()
{
    for (int32 i = 0; i < 128; i++)
        m_boneNodePool.AddItem(&m_boneNodes[i]);

    return true;
}

void BoneNodeManager_c::Exit()
{
    m_boneNodePool.RemoveAll();
}

void BoneNodeManager_c::Reset()
{
    Exit();
    Init();
}

BoneNode_c *BoneNodeManager_c::GetBoneNode()
{
    return (BoneNode_c *)m_boneNodePool.RemoveHead();
}

void BoneNodeManager_c::ReturnBoneNode(BoneNode_c *pBoneNode)
{
    m_boneNodePool.AddItem(pBoneNode);
}

int32 BoneNodeManager_c::GetNumBoneNodesLeft()
{
    return m_boneNodePool.GetNumItems();
}

void BoneNode_c::InitLimits()
{
    BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];

    m_minLimit.x = boneInfo.poseRots[0] - boneInfo.xLimits[0];
    m_minLimit.y = boneInfo.poseRots[1] - boneInfo.yLimits[0];
    m_minLimit.z = boneInfo.poseRots[2] - boneInfo.zLimits[0];
    m_maxLimit.x = boneInfo.poseRots[0] + boneInfo.xLimits[1];
    m_maxLimit.y = boneInfo.poseRots[1] + boneInfo.yLimits[1];
    m_maxLimit.z = boneInfo.poseRots[2] + boneInfo.zLimits[1];
}

void BoneNode_c::ClampLimitsDefault(bool8 xAxis, bool8 yAxis, bool8 zAxis)
{
    static bool bTestSkipClampDefault = true;

    if (!bTestSkipClampDefault)
    {
        BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];

        if (xAxis)
            m_minLimit.x = m_maxLimit.x = boneInfo.poseRots[0];
        if (yAxis)
            m_minLimit.y = m_maxLimit.y = boneInfo.poseRots[1];
        if (zAxis)
            m_minLimit.z = m_maxLimit.z = boneInfo.poseRots[2];
    }
}

void BoneNode_c::ClampLimitsCurrent(bool8 xAxis, bool8 yAxis, bool8 zAxis)
{
    static bool bTestSkipClampCurrent = true;

    if (!bTestSkipClampCurrent)
    {
        RwV3d angles;
        QuatToEuler(&m_keyFrameQuat, &angles);

        if (xAxis)
            m_minLimit.x = m_maxLimit.x = angles.x;
        if (yAxis)
            m_minLimit.y = m_maxLimit.y = angles.y;
        if (zAxis)
            m_minLimit.z = m_maxLimit.z = angles.z;
    }
}

#ifdef NONMATCHING
// five bytes, scheduling: the last call's push ebx comes before lea ecx, [esp + 0x10] in the original, and after lea ecx,
// [esp + 0xc] here. It compares clean in --draft, with QuatToEuler and EulerToQuat in the file: it matches once they do
void BoneNode_c::Limit(float blend)
{
    RwV3d angles;
    float fTempMinY, fTempMaxY;
    float fTempMinZ, fTempMaxZ;

    QuatToEuler(&m_keyFrameQuat, &angles);

    if (angles.x < m_minLimit.x)
        angles.x = m_minLimit.x;
    if (angles.x > m_maxLimit.x)
        angles.x = m_maxLimit.x;

    fTempMinY = m_minLimit.y;
    fTempMaxY = m_maxLimit.y;

    if (angles.y < fTempMinY)
        angles.y = fTempMinY;
    if (angles.y > fTempMaxY)
        angles.y = fTempMaxY;

    fTempMinZ = m_minLimit.z;
    fTempMaxZ = m_maxLimit.z;

    if (m_boneTag == 5)
    {
        BoneInfo_t boneInfo = BoneNodeManager_c::ms_boneInfos[GetIdFromBoneTag(m_boneTag)];
        float fLimitRange = CMaths::Max(0.0f, 1.0f - CMaths::Abs(angles.x) / 45.0f);
        fTempMinZ = boneInfo.poseRots[2] + (fTempMinZ - boneInfo.poseRots[2]) * fLimitRange;
        fTempMaxZ = boneInfo.poseRots[2] + (fTempMaxZ - boneInfo.poseRots[2]) * fLimitRange;
    }

    if (angles.z < fTempMinZ)
        angles.z = fTempMinZ;
    if (angles.z > fTempMaxZ)
        angles.z = fTempMaxZ;

    EulerToQuat(&angles, &m_keyFrameQuat);
}
#endif

bool8 BoneNode_c::Init(int32 boneTag, RpHAnimBlendInterpFrame *pAnimKeyFrame)
{
    m_boneTag = boneTag;
    m_pAnimKeyFrame = pAnimKeyFrame;
    m_keyFrameQuat = pAnimKeyFrame->q;
    m_keyFrameTrans = pAnimKeyFrame->t;
    m_parent = NULL;
    m_childList.RemoveAll();

    InitLimits();

    m_speed = 1.0f;

    return true;
}
